// Copyright VANTORIS. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "VantorCoreTypes.h"
#include "VantorMatchConfigTypes.generated.h"

/** Adjustable offline AI difficulty driven by behavior, not unfair infinite money. */
UENUM(BlueprintType)
enum class EVantorAIDifficulty : uint8
{
	Recruit   UMETA(DisplayName = "Easy (Recruit)"),
	Commander UMETA(DisplayName = "Normal (Commander)"),
	Marshal   UMETA(DisplayName = "Hard (Marshal)")
};

/** Victory condition presets for Skirmish setup. */
UENUM(BlueprintType)
enum class EVantorVictoryRule : uint8
{
	Annihilation UMETA(DisplayName = "Destroy All Structures & Units"),
	HQElimination UMETA(DisplayName = "Destroy Enemy Command Center")
};

/** Expandable data-driven faction definition (2 launch factions in v1). */
UCLASS(BlueprintType)
class VANTORCORE_API UVantorFactionDefinition : public UPrimaryDataAsset
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Vantor|Faction")
	FName FactionId = NAME_None;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Vantor|Faction")
	FText DisplayName;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Vantor|Faction")
	FText ShortDescription;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Vantor|Faction")
	FText DoctrineSummary;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Vantor|Faction")
	FLinearColor PrimaryColor = FLinearColor(0.22f, 0.74f, 0.97f, 1.0f);

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Vantor|Faction")
	FLinearColor AccentColor = FLinearColor(0.96f, 0.62f, 0.04f, 1.0f);

	// Architectural hook for future asymmetric tech/audio/unit rosters.
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Vantor|Faction")
	FName StartingMCVId = NAME_None;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Vantor|Faction")
	bool bSupportsNavalDoctrine = true;
};

/** Expandable data-driven rectangular battlefield map descriptor. */
UCLASS(BlueprintType)
class VANTORCORE_API UVantorMapDefinition : public UPrimaryDataAsset
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Vantor|Map")
	FName MapId = NAME_None;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Vantor|Map")
	FText DisplayName;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Vantor|Map")
	FText EnvironmentSummary;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Vantor|Map")
	int32 MaxPlayers = 2;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Vantor|Map")
	int32 MapSizeMetersX = 1200;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Vantor|Map")
	int32 MapSizeMetersY = 900;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Vantor|Map")
	bool bHasNavigableSea = true;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Vantor|Map")
	bool bHasSubmarineDepth = true;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Vantor|Map")
	FSoftObjectPath LevelAsset;
};

/** Complete immutable configuration selected in Match Setup before launch. */
USTRUCT(BlueprintType)
struct VANTORCORE_API FVantorMatchSetupConfig
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Vantor|MatchSetup")
	EVantorMatchMode MatchMode = EVantorMatchMode::OfflineSkirmish;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Vantor|MatchSetup")
	FName SelectedMapId = FName(TEXT("Map_Straitline"));

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Vantor|MatchSetup")
	FName PlayerFactionId = FName(TEXT("Faction_Vanguard"));

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Vantor|MatchSetup")
	FName OpponentFactionId = FName(TEXT("Faction_IronCoalition"));

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Vantor|MatchSetup", meta = (ClampMin = "1", ClampMax = "7"))
	int32 AIOpponentCount = 1;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Vantor|MatchSetup")
	EVantorAIDifficulty AIDifficulty = EVantorAIDifficulty::Commander;

	// Integer starting credits for future deterministic simulation parity.
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Vantor|MatchSetup", meta = (ClampMin = "1000", ClampMax = "50000"))
	int32 StartingCredits = 10000;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Vantor|MatchSetup")
	EVantorVictoryRule VictoryRule = EVantorVictoryRule::Annihilation;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Vantor|MatchSetup")
	int32 PlayerStartSlot = 0;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Vantor|MatchSetup")
	bool bAllowNavalWarfare = true;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Vantor|MatchSetup")
	bool bFogOfWarEnabled = true;

	// TD-008: One-way deploy in v1; future repack option exposed cleanly.
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Vantor|MatchSetup")
	bool bAllowMCVRepack = false;
};
