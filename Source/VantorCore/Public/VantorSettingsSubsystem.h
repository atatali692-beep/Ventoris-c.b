// Copyright VANTORIS. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "VantorSaveTypes.h"
#include "VantorSettingsSubsystem.generated.h"

DECLARE_MULTICAST_DELEGATE_OneParam(FOnVantorSettingsChanged, const UVantorSettingsSaveGame*);

/**
 * Persistent local user settings (audio, touch, camera rotation toggle, quality tier).
 * Separated from profile stats so device settings persist across local profiles.
 */
UCLASS()
class VANTORCORE_API UVantorSettingsSubsystem : public UGameInstanceSubsystem
{
	GENERATED_BODY()

public:
	static constexpr const TCHAR* SettingsSaveSlot = TEXT("VantorDeviceSettings");
	static constexpr int32 SettingsUserIndex = 0;

	virtual void Initialize(FSubsystemCollectionBase& Collection) override;

	UFUNCTION(BlueprintPure, Category = "Vantor|Settings")
	UVantorSettingsSaveGame* GetSettings() const { return CurrentSettings; }

	UFUNCTION(BlueprintCallable, Category = "Vantor|Settings")
	bool SaveSettings();

	UFUNCTION(BlueprintCallable, Category = "Vantor|Settings")
	void SetCameraRotationEnabled(bool bEnabled);

	UFUNCTION(BlueprintCallable, Category = "Vantor|Settings")
	void SetQualityTierIndex(int32 TierIndex);

	UFUNCTION(BlueprintCallable, Category = "Vantor|Settings")
	void SetBatterySaver(bool bEnabled);

	UFUNCTION(BlueprintCallable, Category = "Vantor|Settings")
	void SetMasterVolume(float Volume);

	FOnVantorSettingsChanged OnSettingsChanged;

private:
	void LoadSettings();

	UPROPERTY()
	TObjectPtr<UVantorSettingsSaveGame> CurrentSettings = nullptr;
};
