// Copyright VANTORIS. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "VantorUIFlowTypes.h"
#include "VantorShellRootWidget.generated.h"

class UBorder;
class UButton;
class UEditableTextBox;
class UProgressBar;
class UTextBlock;
class UVerticalBox;
class UWidgetSwitcher;
class UVantorUIFlowSubsystem;
class UVantorLocalIdentitySubsystem;
class UVantorSettingsSubsystem;

/**
 * Complete programmatic C++ UI shell for Stage 2:
 *   Startup Logo -> Loading -> Offline Entry/Profile -> Main Menu
 *   -> Match Setup | Settings | Profile & Stats | Credits | In-Development Modal
 *
 * Uses unified VantorUITheme tokens and minimum 56dp mobile touch targets.
 * Runs without binary .uasset Widget Blueprints; can be visually themed later in Editor.
 */
UCLASS()
class VANTORUI_API UVantorShellRootWidget : public UUserWidget
{
	GENERATED_BODY()

protected:
	virtual TSharedRef<SWidget> RebuildWidget() override;
	virtual void NativeConstruct() override;
	virtual void NativeDestruct() override;

private:
	void BuildShellTree();
	UWidget* BuildStartupPage();
	UWidget* BuildLoadingPage();
	UWidget* BuildEntryProfilePage();
	UWidget* BuildMainMenuPage();
	UWidget* BuildMatchSetupPage();
	UWidget* BuildSettingsPage();
	UWidget* BuildProfileStatsPage();
	UWidget* BuildCreditsPage();
	UWidget* BuildStatusNoticePage();

	// Shared styling helpers
	UBorder* CreateStyledPanel(const FLinearColor& BgColor, const FMargin& Padding);
	UButton* CreateTacticalButton(const FString& Label, const FLinearColor& AccentColor, float HeightOverride = 0.0f);
	UTextBlock* CreateLabel(const FString& Text, int32 FontSize, const FLinearColor& Color, bool bBold = false);
	void AddMenuSpacer(UVerticalBox* Box, float Height);

	// Event handlers
	void HandleScreenChanged(EVantorScreenId NewScreen);
	void HandleLoadingProgress(float NormalizedProgress, const FText& StatusMessage);
	void HandleStatusNotice(const FVantorStatusNotice& Notice);
	void RefreshDynamicLabels();

	UFUNCTION()
	void OnStartupContinueClicked();
	UFUNCTION()
	void OnCreateProfileClicked();
	UFUNCTION()
	void OnContinueProfileClicked();
	UFUNCTION()
	void OnMenuCampaignClicked();
	UFUNCTION()
	void OnMenuSkirmishClicked();
	UFUNCTION()
	void OnMenuContinueSaveClicked();
	UFUNCTION()
	void OnMenuProfileClicked();
	UFUNCTION()
	void OnMenuSettingsClicked();
	UFUNCTION()
	void OnMenuCreditsClicked();
	UFUNCTION()
	void OnMenuExitClicked();
	UFUNCTION()
	void OnLaunchSkirmishClicked();
	UFUNCTION()
	void OnToggleFactionClicked();
	UFUNCTION()
	void OnCycleDifficultyClicked();
	UFUNCTION()
	void OnCycleQualityClicked();
	UFUNCTION()
	void OnToggleCameraRotationClicked();
	UFUNCTION()
	void OnToggleBatterySaverClicked();
	UFUNCTION()
	void OnBackClicked();

	int32 GetPageIndex(EVantorScreenId ScreenId) const;

	UPROPERTY()
	TObjectPtr<UWidgetSwitcher> ScreenSwitcher = nullptr;

	UPROPERTY()
	TObjectPtr<UProgressBar> LoadingProgressBar = nullptr;

	UPROPERTY()
	TObjectPtr<UTextBlock> LoadingStatusText = nullptr;

	UPROPERTY()
	TObjectPtr<UEditableTextBox> CallsignInput = nullptr;

	UPROPERTY()
	TObjectPtr<UTextBlock> ProfileFeedbackText = nullptr;

	UPROPERTY()
	TObjectPtr<UTextBlock> MenuProfileBannerText = nullptr;

	UPROPERTY()
	TObjectPtr<UTextBlock> MatchFactionText = nullptr;

	UPROPERTY()
	TObjectPtr<UTextBlock> MatchDifficultyText = nullptr;

	UPROPERTY()
	TObjectPtr<UTextBlock> SettingsQualityText = nullptr;

	UPROPERTY()
	TObjectPtr<UTextBlock> SettingsCameraRotText = nullptr;

	UPROPERTY()
	TObjectPtr<UTextBlock> SettingsBatteryText = nullptr;

	UPROPERTY()
	TObjectPtr<UTextBlock> ProfileStatsBodyText = nullptr;

	UPROPERTY()
	TObjectPtr<UTextBlock> NoticeTitleText = nullptr;

	UPROPERTY()
	TObjectPtr<UTextBlock> NoticeBodyText = nullptr;

	UPROPERTY()
	TObjectPtr<UTextBlock> NoticeStageText = nullptr;

	TWeakObjectPtr<UVantorUIFlowSubsystem> FlowSub;
	TWeakObjectPtr<UVantorLocalIdentitySubsystem> IdentitySub;
	TWeakObjectPtr<UVantorSettingsSubsystem> SettingsSub;

	FDelegateHandle ScreenChangedHandle;
	FDelegateHandle LoadingProgressHandle;
	FDelegateHandle StatusNoticeHandle;
};
