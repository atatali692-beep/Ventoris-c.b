// Copyright VANTORIS. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "VantorCameraTypes.generated.h"

/**
 * Strategic RTS camera tuning preserving classic Red Alert 2 angled composition
 * while honoring TD-007 (fixed yaw default, optional rotation toggle in Settings).
 */
USTRUCT(BlueprintType)
struct VANTORINPUTCAMERA_API FVantorCameraConfig
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Vantor|Camera")
	float DefaultPitchDegrees = -52.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Vantor|Camera")
	float DefaultYawDegrees = 0.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Vantor|Camera")
	float DefaultArmLengthCm = 14000.0f; // 140 m elevated tactical overview

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Vantor|Camera")
	float MinArmLengthCm = 5500.0f; // 55 m close-up vehicle/infantry detail

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Vantor|Camera")
	float MaxArmLengthCm = 32000.0f; // 320 m broad strategic view

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Vantor|Camera")
	float PanSpeedScale = 1.15f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Vantor|Camera")
	float ZoomSpeedCm = 1800.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Vantor|Camera")
	float DampingInterpSpeed = 10.0f;

	// TD-007: Synced dynamically from UVantorSettingsSubsystem::Input.bAllowCameraRotation.
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Vantor|Camera")
	bool bAllowOptionalYawRotation = false;
};
