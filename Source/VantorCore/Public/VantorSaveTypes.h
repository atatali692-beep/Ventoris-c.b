// Copyright VANTORIS. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/SaveGame.h"
#include "VantorCoreTypes.h"
#include "VantorSaveTypes.generated.h"

/** Persistent offline player profile store (local only; no backend required). */
UCLASS()
class VANTORCORE_API UVantorProfileSaveGame : public USaveGame
{
	GENERATED_BODY()

public:
	static constexpr int32 CurrentSchemaVersion = 1;

	UPROPERTY()
	int32 SchemaVersion = CurrentSchemaVersion;

	UPROPERTY()
	FVantorPlayerProfile ActiveProfile;

	UPROPERTY()
	TArray<FVantorPlayerProfile> Profiles;

	UPROPERTY()
	bool bHasValidProfile = false;
};

/** Audio mix settings mapped to Sound Classes in Stage 10/14. */
USTRUCT(BlueprintType)
struct VANTORCORE_API FVantorAudioSettings
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Vantor|Settings|Audio", meta = (ClampMin = "0.0", ClampMax = "1.0"))
	float MasterVolume = 0.85f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Vantor|Settings|Audio", meta = (ClampMin = "0.0", ClampMax = "1.0"))
	float MusicVolume = 0.65f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Vantor|Settings|Audio", meta = (ClampMin = "0.0", ClampMax = "1.0"))
	float SFXVolume = 0.90f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Vantor|Settings|Audio", meta = (ClampMin = "0.0", ClampMax = "1.0"))
	float VoiceAlertVolume = 0.90f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Vantor|Settings|Audio", meta = (ClampMin = "0.0", ClampMax = "1.0"))
	float UIVolume = 0.80f;
};

/** Mobile touch and strategic camera settings (defaults match TD-006 / TD-007). */
USTRUCT(BlueprintType)
struct VANTORCORE_API FVantorInputSettings
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Vantor|Settings|Input", meta = (ClampMin = "0.25", ClampMax = "3.0"))
	float CameraPanSensitivity = 1.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Vantor|Settings|Input", meta = (ClampMin = "0.25", ClampMax = "3.0"))
	float CameraZoomSensitivity = 1.0f;

	// TD-007: Fixed angled RTS camera by default; rotation is an explicit optional toggle.
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Vantor|Settings|Input")
	bool bAllowCameraRotation = false;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Vantor|Settings|Input", meta = (ClampMin = "0.0", ClampMax = "1.0"))
	float SafeAreaScale = 1.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Vantor|Settings|Input")
	bool bEnableHaptics = true;
};

/** Persistent user settings independent of active player profile. */
UCLASS()
class VANTORCORE_API UVantorSettingsSaveGame : public USaveGame
{
	GENERATED_BODY()

public:
	static constexpr int32 CurrentSchemaVersion = 1;

	UPROPERTY()
	int32 SchemaVersion = CurrentSchemaVersion;

	// 0 = Low, 1 = Medium, 2 = High (mirrors EVantorQualityTier).
	UPROPERTY()
	int32 QualityTierIndex = 1;

	UPROPERTY()
	bool bBatterySaver30FPS = false;

	UPROPERTY()
	FVantorAudioSettings Audio;

	UPROPERTY()
	FVantorInputSettings Input;

	UPROPERTY()
	FString LanguageCode = TEXT("en");
};
