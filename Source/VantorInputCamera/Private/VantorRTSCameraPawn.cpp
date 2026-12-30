// Copyright VANTORIS. All Rights Reserved.

#include "VantorRTSCameraPawn.h"
#include "Camera/CameraComponent.h"
#include "Engine/GameInstance.h"
#include "Engine/World.h"
#include "GameFramework/PlayerController.h"
#include "GameFramework/SpringArmComponent.h"
#include "VantorMinimapMath.h"
#include "VantorSettingsSubsystem.h"
#include "VantorTerrainGridSubsystem.h"
#include "VantorTouchCameraComponent.h"

AVantorRTSCameraPawn::AVantorRTSCameraPawn()
{
	PrimaryActorTick.bCanEverTick = true;

	USceneComponent* Root = CreateDefaultSubobject<USceneComponent>(TEXT("CameraRoot"));
	RootComponent = Root;

	SpringArm = CreateDefaultSubobject<USpringArmComponent>(TEXT("SpringArm"));
	SpringArm->SetupAttachment(RootComponent);
	SpringArm->bDoCollisionTest = false;
	SpringArm->bEnableCameraLag = false; // Handled deterministically in Tick.
	SpringArm->TargetArmLength = Config.DefaultArmLengthCm;
	SpringArm->SetRelativeRotation(FRotator(Config.DefaultPitchDegrees, Config.DefaultYawDegrees, 0.0f));

	Camera = CreateDefaultSubobject<UCameraComponent>(TEXT("StrategicCamera"));
	Camera->SetupAttachment(SpringArm, USpringArmComponent::SocketName);
	Camera->bUsePawnControlRotation = false;
	Camera->FieldOfView = 48.0f;

	TouchCameraComponent = CreateDefaultSubobject<UVantorTouchCameraComponent>(TEXT("TouchCameraComponent"));
}

void AVantorRTSCameraPawn::BeginPlay()
{
	Super::BeginPlay();

	TargetArmLengthCm = Config.DefaultArmLengthCm;
	TargetYawDegrees = Config.DefaultYawDegrees;
	SyncOptionalRotationFromSettings();

	// Center on the rectangular battlefield by default.
	FocusOnMinimapUV(FVector2D(0.5, 0.5), true);
}

void AVantorRTSCameraPawn::SyncOptionalRotationFromSettings()
{
	if (UGameInstance* GI = GetGameInstance())
	{
		if (UVantorSettingsSubsystem* SettingsSub = GI->GetSubsystem<UVantorSettingsSubsystem>())
		{
			if (const UVantorSettingsSaveGame* S = SettingsSub->GetSettings())
			{
				Config.bAllowOptionalYawRotation = S->Input.bAllowCameraRotation;
			}
		}
	}

	if (!Config.bAllowOptionalYawRotation)
	{
		TargetYawDegrees = Config.DefaultYawDegrees;
	}
}

FVector2D AVantorRTSCameraPawn::ComputeClampedTarget(const FVector2D& DesiredXY) const
{
	const UWorld* World = GetWorld();
	const UVantorTerrainGridSubsystem* Grid = World ? World->GetSubsystem<UVantorTerrainGridSubsystem>() : nullptr;
	if (!Grid)
	{
		return DesiredXY;
	}

	// Approximate ground footprint margin proportional to zoom arm length so void is not exposed.
	const float HalfSpanCm = TargetArmLengthCm * 0.25f;
	return VantorMinimapMath::ClampCameraTargetToBounds(
		DesiredXY,
		Grid->GetMapBounds(),
		FVector2D(HalfSpanCm, HalfSpanCm * 0.6f));
}

void AVantorRTSCameraPawn::AddPanDeltaWorldXY(const FVector2D& DeltaCm)
{
	const float ZoomFactor = FMath::Max(0.4f, TargetArmLengthCm / FMath::Max(1.0f, Config.DefaultArmLengthCm));
	const FVector2D Rotated = DeltaCm.GetRotated(TargetYawDegrees);
	TargetFocusXYCm = ComputeClampedTarget(TargetFocusXYCm + Rotated * (Config.PanSpeedScale * ZoomFactor));
}

void AVantorRTSCameraPawn::AddZoomDelta(float NormalizedZoomDelta)
{
	TargetArmLengthCm = FMath::Clamp(
		TargetArmLengthCm - NormalizedZoomDelta * Config.ZoomSpeedCm,
		Config.MinArmLengthCm,
		Config.MaxArmLengthCm);
	TargetFocusXYCm = ComputeClampedTarget(TargetFocusXYCm);
}

void AVantorRTSCameraPawn::AddYawDeltaDegrees(float DeltaDegrees)
{
	if (!Config.bAllowOptionalYawRotation)
	{
		return;
	}
	TargetYawDegrees = FMath::UnwindDegrees(TargetYawDegrees + DeltaDegrees);
}

void AVantorRTSCameraPawn::FocusOnWorldXYCm(const FVector2D& WorldXYCm, bool bSnapImmediately)
{
	TargetFocusXYCm = ComputeClampedTarget(WorldXYCm);
	if (bSnapImmediately)
	{
		SetActorLocation(FVector(TargetFocusXYCm.X, TargetFocusXYCm.Y, 0.0f));
		SpringArm->TargetArmLength = TargetArmLengthCm;
		SpringArm->SetRelativeRotation(FRotator(Config.DefaultPitchDegrees, TargetYawDegrees, 0.0f));
	}
}

void AVantorRTSCameraPawn::FocusOnMinimapUV(const FVector2D& MinimapUV, bool bSnapImmediately)
{
	const UWorld* World = GetWorld();
	const UVantorTerrainGridSubsystem* Grid = World ? World->GetSubsystem<UVantorTerrainGridSubsystem>() : nullptr;
	if (!Grid)
	{
		return;
	}
	const FVector2D WorldXY = VantorMinimapMath::MinimapUVToWorldCm(MinimapUV, Grid->GetMapBounds());
	FocusOnWorldXYCm(WorldXY, bSnapImmediately);
}

FVector2D AVantorRTSCameraPawn::GetCameraFocusMinimapUV() const
{
	const UWorld* World = GetWorld();
	const UVantorTerrainGridSubsystem* Grid = World ? World->GetSubsystem<UVantorTerrainGridSubsystem>() : nullptr;
	if (!Grid)
	{
		return FVector2D(0.5, 0.5);
	}
	const FVector Loc = GetActorLocation();
	return VantorMinimapMath::WorldCmToMinimapUV(FVector2D(Loc.X, Loc.Y), Grid->GetMapBounds());
}

bool AVantorRTSCameraPawn::ScreenPointToGroundCm(const APlayerController* PC, const FVector2D& ScreenPosition, FVector& OutWorldPosCm) const
{
	if (!PC)
	{
		return false;
	}

	FVector WorldOrigin;
	FVector WorldDir;
	if (!PC->DeprojectScreenPositionToWorld(ScreenPosition.X, ScreenPosition.Y, WorldOrigin, WorldDir))
	{
		return false;
	}
	if (FMath::IsNearlyZero(WorldDir.Z))
	{
		return false;
	}

	const float T = (0.0f - WorldOrigin.Z) / WorldDir.Z;
	if (T <= 0.0f)
	{
		return false;
	}

	OutWorldPosCm = WorldOrigin + WorldDir * T;
	return true;
}

void AVantorRTSCameraPawn::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);

	const float Speed = Config.DampingInterpSpeed;
	const FVector CurLoc = GetActorLocation();
	const FVector2D NewXY = FMath::Vector2DInterpTo(FVector2D(CurLoc.X, CurLoc.Y), TargetFocusXYCm, DeltaSeconds, Speed);
	SetActorLocation(FVector(NewXY.X, NewXY.Y, 0.0f));

	SpringArm->TargetArmLength = FMath::FInterpTo(SpringArm->TargetArmLength, TargetArmLengthCm, DeltaSeconds, Speed);
	const FRotator CurRot = SpringArm->GetRelativeRotation();
	const float NewYaw = FMath::FInterpTo(CurRot.Yaw, TargetYawDegrees, DeltaSeconds, Speed);
	SpringArm->SetRelativeRotation(FRotator(Config.DefaultPitchDegrees, NewYaw, 0.0f));
}
