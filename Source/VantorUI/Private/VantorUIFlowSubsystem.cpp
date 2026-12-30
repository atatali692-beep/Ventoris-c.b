// Copyright VANTORIS. All Rights Reserved.

#include "VantorUIFlowSubsystem.h"

void UVantorUIFlowSubsystem::Initialize(FSubsystemCollectionBase& Collection)
{
	Super::Initialize(Collection);
	CurrentScreen = EVantorScreenId::StartupLogo;
	NavigationStack.Reset();
	PendingMatchConfig = FVantorMatchSetupConfig();
}

void UVantorUIFlowSubsystem::NavigateTo(EVantorScreenId TargetScreen, bool bPushHistory)
{
	if (TargetScreen == EVantorScreenId::None || TargetScreen == CurrentScreen)
	{
		return;
	}

	if (bPushHistory && CurrentScreen != EVantorScreenId::None && CurrentScreen != EVantorScreenId::InDevelopmentNotice)
	{
		NavigationStack.Add(CurrentScreen);
	}

	CurrentScreen = TargetScreen;
	OnScreenChanged.Broadcast(CurrentScreen);
}

bool UVantorUIFlowSubsystem::NavigateBack()
{
	if (NavigationStack.Num() == 0)
	{
		return false;
	}

	CurrentScreen = NavigationStack.Pop(EAllowShrinking::No);
	OnScreenChanged.Broadcast(CurrentScreen);
	return true;
}

void UVantorUIFlowSubsystem::UpdateLoadingProgress(float NormalizedProgress, const FText& StatusMessage)
{
	const float Clamped = FMath::Clamp(NormalizedProgress, 0.0f, 1.0f);
	OnLoadingProgress.Broadcast(Clamped, StatusMessage);
}

void UVantorUIFlowSubsystem::ShowInDevelopmentNotice(const FText& FeatureName, const FText& Description, const FText& PlannedStage)
{
	ActiveNotice.Title = FeatureName;
	ActiveNotice.Body = Description;
	ActiveNotice.PlannedStageLabel = PlannedStage;
	OnStatusNoticeShown.Broadcast(ActiveNotice);
	NavigateTo(EVantorScreenId::InDevelopmentNotice, true);
}

void UVantorUIFlowSubsystem::DismissStatusNotice()
{
	NavigateBack();
}

void UVantorUIFlowSubsystem::SetPendingMatchConfig(const FVantorMatchSetupConfig& Config)
{
	PendingMatchConfig = Config;
}

bool UVantorUIFlowSubsystem::RequestLaunchSkirmish()
{
	if (!bBattlefieldGameplayImplemented)
	{
		ShowInDevelopmentNotice(
			FText::FromString(TEXT("Battlefield Not Yet Implemented")),
			FText::FromString(TEXT("Match configuration is saved. The 3D battlefield, RTS camera, MCV, units, and AI opponents are scheduled in subsequent stages.")),
			FText::FromString(TEXT("Planned: Stages 3 – 13"))
		);
		return false;
	}

	return true;
}
