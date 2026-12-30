// Copyright VANTORIS. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "VantorWorldTypes.generated.h"

/**
 * Compact terrain classification stored per grid cell (1 byte per cell for mobile RAM efficiency).
 * Designed Day 1 to support Ground, Air, Surface Naval, Submarines, and coastal shipyards.
 */
UENUM(BlueprintType)
enum class EVantorCellTerrain : uint8
{
	FlatLand        = 0, // Build-ready & full ground movement
	Road            = 1, // Faster ground vehicle traversal
	Forest          = 2, // Infantry cover; slower vehicles; no heavy building
	HighGround      = 3, // Elevation advantage; buildable on plateaus
	Urban           = 4, // Industrial/city zone; garrisonable cover
	CliffImpassable = 5, // Blocks ground/naval movement & building
	CoastBeach      = 6, // Amphibious disembark & coastal shipyard anchor
	Bridge          = 7, // Land choke point over navigable water
	ShallowWater    = 8, // Surface ships & landing craft; blocks heavy ground & submerged subs
	DeepWater       = 9  // Capital ships & submerged submarines
};

/** Environmental biome classification for shared modular asset kits (zero duplicate bloat). */
UENUM(BlueprintType)
enum class EVantorBiomeType : uint8
{
	TemperateCoastal,
	IndustrialHarbor,
	DesertCoast,
	ArcticFjord
};

/**
 * Memory-compact per-cell simulation record (8 bytes per cell).
 * A 128x96 grid costs only ~98 KB of RAM — ideal for low-end 4 GB Android devices.
 */
USTRUCT(BlueprintType)
struct VANTORWORLD_API FVantorWorldCell
{
	GENERATED_BODY()

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Vantor|World")
	EVantorCellTerrain Terrain = EVantorCellTerrain::FlatLand;

	// Discrete elevation in decimeters (e.g., 10 = +1.0 m above sea level; negative = seabed depth).
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Vantor|World")
	int16 ElevationDm = 0;

	// Bitflags: bit0 = OccupiedByBuilding, bit1 = HasResourceOre, bit2 = BridgeClearanceForShips.
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Vantor|World")
	uint8 Flags = 0;

	// Slope grade (0 = flat, 1..255 scaled degrees approximation).
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Vantor|World")
	uint8 SlopeGrade = 0;

	static constexpr uint8 FlagOccupiedBuilding = 1 << 0;
	static constexpr uint8 FlagHasResourceOre   = 1 << 1;
	static constexpr uint8 FlagHighBridge       = 1 << 2;

	bool IsOccupiedByBuilding() const { return (Flags & FlagOccupiedBuilding) != 0; }
	bool HasResourceOre() const { return (Flags & FlagHasResourceOre) != 0; }
	bool IsHighBridge() const { return (Flags & FlagHighBridge) != 0; }
};

/** Integer centimeter rectangular bounds guaranteeing 1:1 minimap alignment. */
USTRUCT(BlueprintType)
struct VANTORWORLD_API FVantorMapBounds
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Vantor|World")
	int32 OriginXCm = 0;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Vantor|World")
	int32 OriginYCm = 0;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Vantor|World")
	int32 SizeXCm = 120000; // 1200 m

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Vantor|World")
	int32 SizeYCm = 90000;  // 900 m

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Vantor|World")
	int32 CellSizeCm = 1000; // 10 m per tactical simulation cell

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Vantor|World")
	int32 SeaLevelZCm = 0;

	int32 GetGridWidth() const { return (CellSizeCm > 0) ? (SizeXCm / CellSizeCm) : 0; }
	int32 GetGridHeight() const { return (CellSizeCm > 0) ? (SizeYCm / CellSizeCm) : 0; }
};
