// Copyright VANTORIS. All Rights Reserved.

#include "VantorSettingsSubsystem.h"
#include "Kismet/GameplayStatics.h"

void UVantorSettingsSubsystem::Initialize(FSubsystemCollectionBase& Collection)
{
	Super::Initialize(Collection);
	LoadSettings();
}

void UVantorSettingsSubsystem::LoadSettings()
{
	if (UGameplayStatics::DoesSaveGameExist(SettingsSaveSlot, SettingsUserIndex))
	{
		CurrentSettings = Cast<UVantorSettingsSaveGame>(
			UGameplayStatics::LoadGameFromSlot(SettingsSaveSlot, SettingsUserIndex));
	}

	if (!CurrentSettings)
	{
		CurrentSettings = Cast<UVantorSettingsSaveGame>(
			UGameplayStatics::CreateSaveGameObject(UVantorSettingsSaveGame::StaticClass()));
	}
}

bool UVantorSettingsSubsystem::SaveSettings()
{
	if (!CurrentSettings)
	{
		return false;
	}

	CurrentSettings->SchemaVersion = UVantorSettingsSaveGame::CurrentSchemaVersion;
	const bool bSaved = UGameplayStatics::SaveGameToSlot(CurrentSettings, SettingsSaveSlot, SettingsUserIndex);
	OnSettingsChanged.Broadcast(CurrentSettings);
	return bSaved;
}

void UVantorSettingsSubsystem::SetCameraRotationEnabled(bool bEnabled)
{
	if (!CurrentSettings)
	{
		return;
	}
	CurrentSettings->Input.bAllowCameraRotation = bEnabled;
	SaveSettings();
}

void UVantorSettingsSubsystem::SetQualityTierIndex(int32 TierIndex)
{
	if (!CurrentSettings)
	{
		return;
	}
	CurrentSettings->QualityTierIndex = FMath::Clamp(TierIndex, 0, 2);
	SaveSettings();
}

void UVantorSettingsSubsystem::SetBatterySaver(bool bEnabled)
{
	if (!CurrentSettings)
	{
		return;
	}
	CurrentSettings->bBatterySaver30FPS = bEnabled;
	SaveSettings();
}

void UVantorSettingsSubsystem::SetMasterVolume(float Volume)
{
	if (!CurrentSettings)
	{
		return;
	}
	CurrentSettings->Audio.MasterVolume = FMath::Clamp(Volume, 0.0f, 1.0f);
	SaveSettings();
}
