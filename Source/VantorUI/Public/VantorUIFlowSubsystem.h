// Copyright VANTORIS. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "VantorMatchConfigTypes.h"
#include "VantorUIFlowTypes.h"
#include "VantorUIFlowSubsystem.generated.h"

DECLARE_MULTICAST_DELEGATE_OneParam(FOnVantorScreenChanged, EVantorScreenId);
DECLARE_MULTICAST_DELEGATE_TwoParams(FOnVantorLoadingProgress, float, const FText&);
DECLARE_MULTICAST_DELEGATE_OneParam(FOnVantorStatusNotice, const FVantorStatusNotice&);

/**
 * Navigation state machine for VANTORIS front-end shell.
 * Keeps UI flow data-driven, deterministic, and independent of specific Widget Blueprints.
 */
UCLASS()
class VANTORUI_API UVantorUIFlowSubsystem : public UGameInstanceSubsystem
{
	GENERATED_BODY()

public:
	virtual void Initialize(FSubsystemCollectionBase& Collection) override;

	UFUNCTION(BlueprintCallable, Category = "Vantor|UI")
	void NavigateTo(EVantorScreenId TargetScreen, bool bPushHistory = true);

	UFUNCTION(BlueprintCallable, Category = "Vantor|UI")
	bool NavigateBack();

	UFUNCTION(BlueprintPure, Category = "Vantor|UI")
	EVantorScreenId GetCurrentScreen() const { return CurrentScreen; }

	UFUNCTION(BlueprintCallable, Category = "Vantor|UI")
	void UpdateLoadingProgress(float NormalizedProgress, const FText& StatusMessage);

	UFUNCTION(BlueprintCallable, Category = "Vantor|UI")
	void ShowInDevelopmentNotice(const FText& FeatureName, const FText& Description, const FText& PlannedStage);

	UFUNCTION(BlueprintCallable, Category = "Vantor|UI")
	void DismissStatusNotice();

	UFUNCTION(BlueprintCallable, Category = "Vantor|UI")
	void SetPendingMatchConfig(const FVantorMatchSetupConfig& Config);

	UFUNCTION(BlueprintPure, Category = "Vantor|UI")
	FVantorMatchSetupConfig GetPendingMatchConfig() const { return PendingMatchConfig; }

	/**
	 * Attempts to launch configured Skirmish match.
	 * Stage 2 gate: battlefield gameplay (Stage 3–13) is NOT built yet, so this
	 * honestly opens an In-Development notice instead of pretending to load a match.
	 */
	UFUNCTION(BlueprintCallable, Category = "Vantor|UI")
	bool RequestLaunchSkirmish();

	FOnVantorScreenChanged OnScreenChanged;
	FOnVantorLoadingProgress OnLoadingProgress;
	FOnVantorStatusNotice OnStatusNoticeShown;

private:
	UPROPERTY()
	EVantorScreenId CurrentScreen = EVantorScreenId::StartupLogo;

	UPROPERTY()
	TArray<EVantorScreenId> NavigationStack;

	UPROPERTY()
	FVantorMatchSetupConfig PendingMatchConfig;

	UPROPERTY()
	FVantorStatusNotice ActiveNotice;

	// Flip to true only once Stage 3+ battlefield map and gameplay systems are verified.
	bool bBattlefieldGameplayImplemented = false;
};
