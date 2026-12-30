// Copyright VANTORIS. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "VantorPlatformConfigSubsystem.generated.h"

/** Matches DefaultScalability.ini and PERFORMANCE_BASELINE.md. */
UENUM(BlueprintType)
enum class EVantorQualityTier : uint8
{
	Low    UMETA(DisplayName = "Low (Battery / 4GB)"),
	Medium UMETA(DisplayName = "Medium (Balanced)"),
	High   UMETA(DisplayName = "High (Performance)")
};

/**
 * Manages mobile quality tier defaults and future thermal guard hooks.
 * Stage 1 scaffold: stores active tier and enforces safe-area/FPS caps.
 */
UCLASS()
class VANTORPLATFORM_API UVantorPlatformConfigSubsystem : public UGameInstanceSubsystem
{
	GENERATED_BODY()

public:
	virtual void Initialize(FSubsystemCollectionBase& Collection) override;

	UFUNCTION(BlueprintCallable, Category = "Vantor|Platform")
	void SetQualityTier(EVantorQualityTier NewTier);

	UFUNCTION(BlueprintPure, Category = "Vantor|Platform")
	EVantorQualityTier GetQualityTier() const { return ActiveTier; }

	UFUNCTION(BlueprintCallable, Category = "Vantor|Platform")
	void SetBatterySaverEnabled(bool bEnabled);

	UFUNCTION(BlueprintPure, Category = "Vantor|Platform")
	int32 GetTargetFPS() const;

private:
	UPROPERTY()
	EVantorQualityTier ActiveTier = EVantorQualityTier::Medium;

	UPROPERTY()
	bool bBatterySaverEnabled = false;
};
