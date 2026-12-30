// Copyright VANTORIS. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Pawn.h"
#include "VantorCameraTypes.h"
#include "VantorRTSCameraPawn.generated.h"

class USpringArmComponent;
class UCameraComponent;
class UVantorTouchCameraComponent;

/**
 * Elevated angled strategic RTS camera pawn.
 * Features:
 *   - Smooth damped pan & zoom
 *   - Strict rectangular map bounds clamping (no void exposure)
 *   - 1:1 Minimap UV jump (FocusOnMinimapUV)
 *   - Screen-to-ground plane intersection helper for Stage 4 selection/commands
 *   - Optional yaw rotation strictly gated by UVantorSettingsSubsystem (TD-007)
 */
UCLASS()
class VANTORINPUTCAMERA_API AVantorRTSCameraPawn : public APawn
{
	GENERATED_BODY()

public:
	AVantorRTSCameraPawn();

	virtual void Tick(float DeltaSeconds) override;

	UFUNCTION(BlueprintCallable, Category = "Vantor|Camera")
	void AddPanDeltaWorldXY(const FVector2D& DeltaCm);

	UFUNCTION(BlueprintCallable, Category = "Vantor|Camera")
	void AddZoomDelta(float NormalizedZoomDelta);

	UFUNCTION(BlueprintCallable, Category = "Vantor|Camera")
	void AddYawDeltaDegrees(float DeltaDegrees);

	UFUNCTION(BlueprintCallable, Category = "Vantor|Camera")
	void FocusOnWorldXYCm(const FVector2D& WorldXYCm, bool bSnapImmediately = false);

	UFUNCTION(BlueprintCallable, Category = "Vantor|Camera")
	void FocusOnMinimapUV(const FVector2D& MinimapUV, bool bSnapImmediately = false);

	UFUNCTION(BlueprintPure, Category = "Vantor|Camera")
	FVector2D GetCameraFocusMinimapUV() const;

	/** Projects a screen pixel position onto the horizontal sea-level plane (used by Stage 4). */
	UFUNCTION(BlueprintPure, Category = "Vantor|Camera")
	bool ScreenPointToGroundCm(const APlayerController* PC, const FVector2D& ScreenPosition, FVector& OutWorldPosCm) const;

	UFUNCTION(BlueprintCallable, Category = "Vantor|Camera")
	void SyncOptionalRotationFromSettings();

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Vantor|Camera")
	FVantorCameraConfig Config;

protected:
	virtual void BeginPlay() override;

private:
	FVector2D ComputeClampedTarget(const FVector2D& DesiredXY) const;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Vantor|Camera", meta = (AllowPrivateAccess = "true"))
	TObjectPtr<USpringArmComponent> SpringArm = nullptr;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Vantor|Camera", meta = (AllowPrivateAccess = "true"))
	TObjectPtr<UCameraComponent> Camera = nullptr;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Vantor|Camera", meta = (AllowPrivateAccess = "true"))
	TObjectPtr<UVantorTouchCameraComponent> TouchCameraComponent = nullptr;

	FVector2D TargetFocusXYCm = FVector2D::ZeroVector;
	float TargetArmLengthCm = 14000.0f;
	float TargetYawDegrees = 0.0f;
};
