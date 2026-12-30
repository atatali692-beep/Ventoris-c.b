// Copyright VANTORIS. All Rights Reserved.

#include "VantorTerrainGridSubsystem.h"
#include "VantorMinimapMath.h"

void UVantorTerrainGridSubsystem::Initialize(FSubsystemCollectionBase& Collection)
{
	Super::Initialize(Collection);
	BuildStraitlineBayPrototype();
}

void UVantorTerrainGridSubsystem::InitializeGrid(const FVantorMapBounds& InBounds, EVantorBiomeType InBiome)
{
	Bounds = InBounds;
	Biome = InBiome;
	GridWidth = FMath::Max(1, Bounds.GetGridWidth());
	GridHeight = FMath::Max(1, Bounds.GetGridHeight());
	Cells.Init(FVantorWorldCell(), GridWidth * GridHeight);
	OnGridUpdated.Broadcast();
}

bool UVantorTerrainGridSubsystem::IsValidCell(const FIntPoint& Cell) const
{
	return Cell.X >= 0 && Cell.X < GridWidth && Cell.Y >= 0 && Cell.Y < GridHeight;
}

bool UVantorTerrainGridSubsystem::GetCell(const FIntPoint& Cell, FVantorWorldCell& OutCell) const
{
	if (!IsValidCell(Cell))
	{
		return false;
	}
	OutCell = Cells[ToIndex(Cell)];
	return true;
}

bool UVantorTerrainGridSubsystem::SetCell(const FIntPoint& Cell, const FVantorWorldCell& InCell)
{
	if (!IsValidCell(Cell))
	{
		return false;
	}
	Cells[ToIndex(Cell)] = InCell;
	return true;
}

void UVantorTerrainGridSubsystem::BuildStraitlineBayPrototype()
{
	// Matches Data/Maps/maps_v1.json -> Map_Straitline (1200x900m, 10m cell = 120x90 grid = 10,800 cells, ~86 KB RAM).
	FVantorMapBounds StraitBounds;
	StraitBounds.OriginXCm = 0;
	StraitBounds.OriginYCm = 0;
	StraitBounds.SizeXCm = 120000;
	StraitBounds.SizeYCm = 90000;
	StraitBounds.CellSizeCm = 1000;
	StraitBounds.SeaLevelZCm = 0;

	InitializeGrid(StraitBounds, EVantorBiomeType::TemperateCoastal);

	for (int32 Y = 0; Y < GridHeight; ++Y)
	{
		for (int32 X = 0; X < GridWidth; ++X)
		{
			FVantorWorldCell Cell;

			// Central north-south navigable strait separating West & East peninsulas.
			const int32 DistFromCenterX = FMath::Abs(X - (GridWidth / 2));
			const bool bIsCentralIsland =
				(DistFromCenterX <= 5) && (Y >= 36 && Y <= 54);

			if (bIsCentralIsland)
			{
				const bool bIslandCoast = (DistFromCenterX == 5) || (Y == 36) || (Y == 54);
				Cell.Terrain = bIslandCoast ? EVantorCellTerrain::CoastBeach : EVantorCellTerrain::HighGround;
				Cell.ElevationDm = bIslandCoast ? 4 : 45;
				if (DistFromCenterX <= 2 && Y >= 42 && Y <= 48)
				{
					Cell.Flags |= FVantorWorldCell::FlagHasResourceOre;
				}
			}
			else if (DistFromCenterX <= 12)
			{
				// Deep submarine trench along outer lanes of the strait; shallow water near shore.
				if (DistFromCenterX <= 8)
				{
					Cell.Terrain = EVantorCellTerrain::DeepWater;
					Cell.ElevationDm = -180; // -18 m depth
				}
				else
				{
					Cell.Terrain = EVantorCellTerrain::ShallowWater;
					Cell.ElevationDm = -50; // -5 m depth
				}
			}
			else if (DistFromCenterX <= 14)
			{
				// Amphibious landing & shipyard coast band.
				Cell.Terrain = EVantorCellTerrain::CoastBeach;
				Cell.ElevationDm = 5;
			}
			else
			{
				Cell.Terrain = EVantorCellTerrain::FlatLand;
				Cell.ElevationDm = 20;

				// Defensive northern/southern ridge cliffs creating flanking corridors.
				if ((Y < 10 || Y >= GridHeight - 10) && (X >= 22 && X <= 40 || X >= 80 && X <= 98))
				{
					Cell.Terrain = EVantorCellTerrain::CliffImpassable;
					Cell.ElevationDm = 160;
					Cell.SlopeGrade = 180;
				}
				// Forest belts offering infantry tactical cover.
				else if ((Y >= 26 && Y <= 32 || Y >= 58 && Y <= 64) && (X >= 28 && X <= 38 || X >= 82 && X <= 92))
				{
					Cell.Terrain = EVantorCellTerrain::Forest;
					Cell.ElevationDm = 25;
				}
				// Elevated plateau overlooking base approaches.
				else if ((Y >= 38 && Y <= 52) && (X >= 26 && X <= 34 || X >= 86 && X <= 94))
				{
					Cell.Terrain = EVantorCellTerrain::HighGround;
					Cell.ElevationDm = 65;
				}
			}

			// Twin strategic high-clearance bridges connecting West & East peninsulas.
			const bool bNorthBridge = (Y >= 18 && Y <= 20) && (DistFromCenterX <= 14);
			const bool bSouthBridge = (Y >= 69 && Y <= 71) && (DistFromCenterX <= 14);
			if (bNorthBridge || bSouthBridge)
			{
				Cell.Terrain = EVantorCellTerrain::Bridge;
				Cell.ElevationDm = 80; // +8 m clearance for surface ships underneath
				Cell.Flags |= FVantorWorldCell::FlagHighBridge;
			}

			// Resource ore fields near West & East starting bases.
			if ((X >= 10 && X <= 16 && Y >= 38 && Y <= 46) ||
				(X >= GridWidth - 17 && X <= GridWidth - 11 && Y >= 44 && Y <= 52))
			{
				Cell.Flags |= FVantorWorldCell::FlagHasResourceOre;
			}

			Cells[ToIndex(FIntPoint(X, Y))] = Cell;
		}
	}

	OnGridUpdated.Broadcast();
}

float UVantorTerrainGridSubsystem::GetSurfaceHeightCmAtWorldXY(const FVector2D& WorldXYCm) const
{
	const FIntPoint CellCoord = VantorMinimapMath::WorldCmToCell(WorldXYCm, Bounds);
	FVantorWorldCell Cell;
	if (!GetCell(CellCoord, Cell))
	{
		return static_cast<float>(Bounds.SeaLevelZCm);
	}
	// Elevation is stored in decimeters (1 dm = 10 cm).
	const int32 SurfaceDm = (Cell.Terrain == EVantorCellTerrain::ShallowWater || Cell.Terrain == EVantorCellTerrain::DeepWater)
		? 0
		: Cell.ElevationDm;
	return static_cast<float>(Bounds.SeaLevelZCm + SurfaceDm * 10);
}

bool UVantorTerrainGridSubsystem::CanDomainTraverseCell(EVantorDomain Domain, const FIntPoint& Cell) const
{
	FVantorWorldCell C;
	if (!GetCell(Cell, C))
	{
		return false;
	}

	if (Domain == EVantorDomain::Air)
	{
		return true; // Aircraft ignore terrain obstacles (altitude-layered in Stage 8).
	}

	if (C.IsOccupiedByBuilding())
	{
		return false;
	}

	switch (Domain)
	{
	case EVantorDomain::Infantry:
		return C.Terrain == EVantorCellTerrain::FlatLand
			|| C.Terrain == EVantorCellTerrain::Road
			|| C.Terrain == EVantorCellTerrain::Forest
			|| C.Terrain == EVantorCellTerrain::HighGround
			|| C.Terrain == EVantorCellTerrain::Urban
			|| C.Terrain == EVantorCellTerrain::CoastBeach
			|| C.Terrain == EVantorCellTerrain::Bridge;

	case EVantorDomain::GroundVehicle:
		return C.Terrain == EVantorCellTerrain::FlatLand
			|| C.Terrain == EVantorCellTerrain::Road
			|| C.Terrain == EVantorCellTerrain::Forest
			|| C.Terrain == EVantorCellTerrain::HighGround
			|| C.Terrain == EVantorCellTerrain::CoastBeach
			|| C.Terrain == EVantorCellTerrain::Bridge;

	case EVantorDomain::NavalSurface:
		return C.Terrain == EVantorCellTerrain::ShallowWater
			|| C.Terrain == EVantorCellTerrain::DeepWater
			|| (C.Terrain == EVantorCellTerrain::Bridge && C.IsHighBridge());

	case EVantorDomain::Submarine:
		// Submerged submarines require deep water (surface override handled by Stage 9 component).
		return C.Terrain == EVantorCellTerrain::DeepWater
			|| (C.Terrain == EVantorCellTerrain::Bridge && C.IsHighBridge());

	default:
		return false;
	}
}

bool UVantorTerrainGridSubsystem::CanPlaceCoastalStructure(const FIntPoint& AnchorCell, int32 FootprintWidth, int32 FootprintHeight) const
{
	if (FootprintWidth <= 0 || FootprintHeight <= 0)
	{
		return false;
	}

	bool bTouchesWater = false;
	bool bTouchesCoast = false;

	for (int32 DY = 0; DY < FootprintHeight; ++DY)
	{
		for (int32 DX = 0; DX < FootprintWidth; ++DX)
		{
			const FIntPoint Coord(AnchorCell.X + DX, AnchorCell.Y + DY);
			FVantorWorldCell C;
			if (!GetCell(Coord, C) || C.IsOccupiedByBuilding())
			{
				return false;
			}
			if (C.Terrain == EVantorCellTerrain::ShallowWater || C.Terrain == EVantorCellTerrain::DeepWater)
			{
				bTouchesWater = true;
			}
			else if (C.Terrain == EVantorCellTerrain::CoastBeach)
			{
				bTouchesCoast = true;
			}
			else
			{
				return false;
			}
		}
	}

	return bTouchesWater && bTouchesCoast;
}

int32 UVantorTerrainGridSubsystem::CountCellsByTerrain(EVantorCellTerrain TerrainType) const
{
	int32 Count = 0;
	for (const FVantorWorldCell& C : Cells)
	{
		if (C.Terrain == TerrainType)
		{
			++Count;
		}
	}
	return Count;
}
