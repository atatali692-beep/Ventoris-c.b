// Copyright VANTORIS. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Subsystems/WorldSubsystem.h"
#include "VantorCoreTypes.h"
#include "VantorWorldTypes.h"
#include "VantorTerrainGridSubsystem.generated.h"

DECLARE_MULTICAST_DELEGATE(FOnVantorWorldGridUpdated);

/**
 * World-scoped owner of the single rectangular battlefield simulation grid.
 * Memory-efficient (~98 KB for 1200x900m at 10m cells).
 * Reused by RTS Camera, Building Placement, Multi-Domain Navigation, and Fog of War.
 */
UCLASS()
class VANTORWORLD_API UVantorTerrainGridSubsystem : public UWorldSubsystem
{
	GENERATED_BODY()

public:
	virtual void Initialize(FSubsystemCollectionBase& Collection) override;

	UFUNCTION(BlueprintCallable, Category = "Vantor|World")
	void InitializeGrid(const FVantorMapBounds& InBounds, EVantorBiomeType InBiome);

	/** Deterministic prototype generator matching Data/Maps/maps_v1.json (Straitline Bay). */
	UFUNCTION(BlueprintCallable, Category = "Vantor|World")
	void BuildStraitlineBayPrototype();

	UFUNCTION(BlueprintPure, Category = "Vantor|World")
	const FVantorMapBounds& GetMapBounds() const { return Bounds; }

	UFUNCTION(BlueprintPure, Category = "Vantor|World")
	EVantorBiomeType GetBiome() const { return Biome; }

	UFUNCTION(BlueprintPure, Category = "Vantor|World")
	bool IsValidCell(const FIntPoint& Cell) const;

	bool GetCell(const FIntPoint& Cell, FVantorWorldCell& OutCell) const;
	bool SetCell(const FIntPoint& Cell, const FVantorWorldCell& InCell);

	UFUNCTION(BlueprintPure, Category = "Vantor|World")
	float GetSurfaceHeightCmAtWorldXY(const FVector2D& WorldXYCm) const;

	/** Shared multi-domain traversal rule consumed by Navigation (Stages 7–9). */
	UFUNCTION(BlueprintPure, Category = "Vantor|World")
	bool CanDomainTraverseCell(EVantorDomain Domain, const FIntPoint& Cell) const;

	/** Validates coastal shipyard anchor: footprint touches both CoastBeach and navigable water. */
	UFUNCTION(BlueprintPure, Category = "Vantor|World")
	bool CanPlaceCoastalStructure(const FIntPoint& AnchorCell, int32 FootprintWidth, int32 FootprintHeight) const;

	UFUNCTION(BlueprintPure, Category = "Vantor|World")
	int32 GetCellCount() const { return Cells.Num(); }

	UFUNCTION(BlueprintPure, Category = "Vantor|World")
	int32 CountCellsByTerrain(EVantorCellTerrain TerrainType) const;

	FOnVantorWorldGridUpdated OnGridUpdated;

private:
	int32 ToIndex(const FIntPoint& Cell) const { return Cell.Y * GridWidth + Cell.X; }

	UPROPERTY()
	FVantorMapBounds Bounds;

	UPROPERTY()
	EVantorBiomeType Biome = EVantorBiomeType::TemperateCoastal;

	UPROPERTY()
	TArray<FVantorWorldCell> Cells;

	int32 GridWidth = 0;
	int32 GridHeight = 0;
};
