// Copyright VANTORIS. All Rights Reserved.

#include "VantorWaterSurfaceActor.h"
#include "Components/StaticMeshComponent.h"
#include "Materials/MaterialInstanceDynamic.h"

AVantorWaterSurfaceActor::AVantorWaterSurfaceActor()
{
	PrimaryActorTick.bCanEverTick = false;

	WaterMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("WaterMesh"));
	RootComponent = WaterMesh;
	WaterMesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	WaterMesh->SetCastShadow(false);
}

void AVantorWaterSurfaceActor::ApplyWaterQualityTier(int32 QualityTierIndex)
{
	if (!DynamicWaterMaterial)
	{
		DynamicWaterMaterial = WaterMesh->CreateDynamicMaterialInstance(0);
	}
	if (!DynamicWaterMaterial)
	{
		return;
	}

	const int32 ClampedTier = FMath::Clamp(QualityTierIndex, 0, 2);
	DynamicWaterMaterial->SetScalarParameterValue(TEXT("WaveEnable"), ClampedTier >= 1 ? 1.0f : 0.0f);
	DynamicWaterMaterial->SetScalarParameterValue(TEXT("FoamEnable"), ClampedTier >= 1 ? 1.0f : 0.0f);
	DynamicWaterMaterial->SetScalarParameterValue(TEXT("SpecularBoost"), ClampedTier >= 2 ? 1.0f : 0.35f);
}

float AVantorWaterSurfaceActor::SampleWaveHeightCm(const FVector2D& WorldXYCm, float WorldTimeSeconds) const
{
	// Matches dual-wave math documented in Shaders/VantorMobileWater.hlsl.
	const float PhaseA = (WorldXYCm.X * 0.85f + WorldXYCm.Y * 0.52f) * WaveFrequency + WorldTimeSeconds * WaveSpeed;
	const float PhaseB = (WorldXYCm.X * -0.41f + WorldXYCm.Y * 0.91f) * (WaveFrequency * 1.65f) - WorldTimeSeconds * (WaveSpeed * 0.82f);
	return WaveAmplitudeCm * (0.65f * FMath::Sin(PhaseA) + 0.35f * FMath::Sin(PhaseB));
}
