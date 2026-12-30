// Copyright VANTORIS. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "VantorCoreTypes.generated.h"

/** High-level match runtime state. */
UENUM(BlueprintType)
enum class EVantorMatchMode : uint8
{
	OfflineSkirmish UMETA(DisplayName = "Offline Skirmish"),
	OfflineCampaign UMETA(DisplayName = "Offline Campaign"),
	// Reserved for future approved multiplayer phase (not implemented in v1).
	ReservedOnline  UMETA(Hidden)
};

/** Expandable combat/navigation domains for units and terrain. */
UENUM(BlueprintType)
enum class EVantorDomain : uint8
{
	Infantry,
	GroundVehicle,
	Air,
	NavalSurface,
	Submarine
};

/** Canonical command types executed through UVantorCommandSubsystem. */
UENUM(BlueprintType)
enum class EVantorCommandType : uint8
{
	None,
	Move,
	AttackMove,
	AttackTarget,
	Stop,
	Guard,
	DeployMCV,
	// Architectural hook for future repack support (disabled in v1 per TD-008).
	RepackMCV,
	PlaceBuilding,
	QueueProduction,
	CancelProduction,
	SetRallyPoint,
	ToggleSubmerge
};

/**
 * Compact, deterministic-ready command packet.
 * All player touch UI inputs and AI decisions will submit this structure.
 */
USTRUCT(BlueprintType)
struct VANTORCORE_API FVantorCommand
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Vantor|Command")
	int64 SimTick = 0;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Vantor|Command")
	FName FactionId = NAME_None;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Vantor|Command")
	EVantorCommandType CommandType = EVantorCommandType::None;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Vantor|Command")
	TArray<int32> EntityIds;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Vantor|Command")
	int32 TargetEntityId = INDEX_NONE;

	// Integer centimeter grid coordinates to keep future determinism float-free.
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Vantor|Command")
	FIntVector TargetCellCm = FIntVector::ZeroValue;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Vantor|Command")
	FName PayloadId = NAME_None;

	bool IsValidCommand() const
	{
		return CommandType != EVantorCommandType::None && !FactionId.IsNone();
	}
};

/** Local or future remote player profile snapshot. */
USTRUCT(BlueprintType)
struct VANTORCORE_API FVantorPlayerProfile
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Vantor|Profile")
	FString ProfileId;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Vantor|Profile")
	FString Callsign = TEXT("Commander");

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Vantor|Profile")
	FName AvatarId = FName(TEXT("Avatar_Default"));

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Vantor|Profile")
	bool bIsOfflineLocal = true;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Vantor|Profile")
	int32 MatchesPlayed = 0;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Vantor|Profile")
	int32 MatchesWon = 0;
};
