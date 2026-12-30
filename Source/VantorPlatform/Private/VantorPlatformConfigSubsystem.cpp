// Copyright VANTORIS. All Rights Reserved.

#include "VantorPlatformConfigSubsystem.h"
#include "Engine/Engine.h"
#include "GameFramework/GameUserSettings.h"

void UVantorPlatformConfigSubsystem::Initialize(FSubsystemCollectionBase& Collection)
{
	Super::Initialize(Collection);
	ActiveTier = EVantorQualityTier::Medium;
}

void UVantorPlatformConfigSubsystem::SetQualityTier(EVantorQualityTier NewTier)
{
	ActiveTier = NewTier;

	if (UGameUserSettings* Settings = GEngine ? GEngine->GetGameUserSettings() : nullptr)
	{
		const int32 ScalabilityLevel = static_cast<int32>(NewTier);
		Settings->SetViewDistanceQuality(ScalabilityLevel);
		Settings->SetShadowQuality(ScalabilityLevel);
		Settings->SetTextureQuality(ScalabilityLevel);
		Settings->SetVisualEffectQuality(ScalabilityLevel);
		Settings->SetFoliageQuality(ScalabilityLevel);
		Settings->SetFrameRateLimit(static_cast<float>(GetTargetFPS()));
		Settings->ApplySettings(false);
	}
}

void UVantorPlatformConfigSubsystem::SetBatterySaverEnabled(bool bEnabled)
{
	bBatterySaverEnabled = bEnabled;
	if (UGameUserSettings* Settings = GEngine ? GEngine->GetGameUserSettings() : nullptr)
	{
		Settings->SetFrameRateLimit(static_cast<float>(GetTargetFPS()));
		Settings->ApplySettings(false);
	}
}

int32 UVantorPlatformConfigSubsystem::GetTargetFPS() const
{
	if (bBatterySaverEnabled)
	{
		return 30;
	}

	switch (ActiveTier)
	{
	case EVantorQualityTier::Low:    return 30;
	case EVantorQualityTier::Medium: return 60;
	case EVantorQualityTier::High:   return 60;
	default:                         return 30;
	}
}
