// Copyright VANTORIS. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "VantorWaterSurfaceActor.generated.h"

class UStaticMeshComponent;
class UMaterialInstanceDynamic;

/**
 * Custom lightweight Android water surface actor (ZERO Single Layer Water plugin!).
 * Shares deterministic CPU Gerstner wave math with the mobile shader so future
 * naval vessels bob in exact sync with rendered waves.
 */
UCLASS()
class VANTORWORLD_API AVantorWaterSurfaceActor : public AActor
{
	GENERATED_BODY()

public:
	AVantorWaterSurfaceActor();

	/** Applies quality-tier visual cost scaling (0=Low opaque, 1=Mid Gerstner+foam, 2=High full). */
	UFUNCTION(BlueprintCallable, Category = "Vantor|Water")
	void ApplyWaterQualityTier(int32 QualityTierIndex);

	/** Shared CPU Gerstner vertical displacement synced with Shaders/VantorMobileWater.hlsl. */
	UFUNCTION(BlueprintPure, Category = "Vantor|Water")
	float SampleWaveHeightCm(const FVector2D& WorldXYCm, float WorldTimeSeconds) const;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Vantor|Water")
	float WaveAmplitudeCm = 14.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Vantor|Water")
	float WaveFrequency = 0.0022f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Vantor|Water")
	float WaveSpeed = 1.35f;

protected:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Vantor|Water")
	TObjectPtr<UStaticMeshComponent> WaterMesh = nullptr;

	UPROPERTY(Transient)
	TObjectPtr<UMaterialInstanceDynamic> DynamicWaterMaterial = nullptr;
};
