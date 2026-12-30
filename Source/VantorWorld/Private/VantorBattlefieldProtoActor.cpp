// Copyright VANTORIS. All Rights Reserved.

#include "VantorBattlefieldProtoActor.h"
#include "Components/HierarchicalInstancedStaticMeshComponent.h"
#include "Engine/World.h"
#include "VantorMinimapMath.h"
#include "VantorTerrainGridSubsystem.h"

AVantorBattlefieldProtoActor::AVantorBattlefieldProtoActor()
{
	PrimaryActorTick.bCanEverTick = false;

	USceneComponent* Root = CreateDefaultSubobject<USceneComponent>(TEXT("Root"));
	RootComponent = Root;

	auto MakeHISM = [this](const TCHAR* Name, bool bCastShadow)
	{
		UHierarchicalInstancedStaticMeshComponent* Comp = CreateDefaultSubobject<UHierarchicalInstancedStaticMeshComponent>(Name);
		Comp->SetupAttachment(RootComponent);
		Comp->SetCollisionEnabled(ECollisionEnabled::NoCollision);
		Comp->SetCastShadow(bCastShadow);
		return Comp;
	};

	LandInstances   = MakeHISM(TEXT("LandInstances"), false);
	CliffInstances  = MakeHISM(TEXT("CliffInstances"), true);
	BridgeInstances = MakeHISM(TEXT("BridgeInstances"), true);
	ForestInstances = MakeHISM(TEXT("ForestInstances"), false);
	OreInstances    = MakeHISM(TEXT("OreInstances"), false);
}

void AVantorBattlefieldProtoActor::BeginPlay()
{
	Super::BeginPlay();
	RebuildPrototypeGeometry();
}

void AVantorBattlefieldProtoActor::RebuildPrototypeGeometry()
{
	LandInstances->ClearInstances();
	CliffInstances->ClearInstances();
	BridgeInstances->ClearInstances();
	ForestInstances->ClearInstances();
	OreInstances->ClearInstances();

	if (!PrototypeBlockMesh || !GetWorld())
	{
		return;
	}

	UVantorTerrainGridSubsystem* Grid = GetWorld()->GetSubsystem<UVantorTerrainGridSubsystem>();
	if (!Grid)
	{
		return;
	}

	for (UHierarchicalInstancedStaticMeshComponent* Comp :
		{ LandInstances.Get(), CliffInstances.Get(), BridgeInstances.Get(), ForestInstances.Get(), OreInstances.Get() })
	{
		Comp->SetStaticMesh(PrototypeBlockMesh);
	}

	const FVantorMapBounds& Bounds = Grid->GetMapBounds();
	const int32 W = Bounds.GetGridWidth();
	const int32 H = Bounds.GetGridHeight();
	const float UnitScale = static_cast<float>(Bounds.CellSizeCm) / 100.0f; // assumes 100cm cube mesh

	for (int32 Y = 0; Y < H; ++Y)
	{
		for (int32 X = 0; X < W; ++X)
		{
			FVantorWorldCell Cell;
			if (!Grid->GetCell(FIntPoint(X, Y), Cell))
			{
				continue;
			}
			if (Cell.Terrain == EVantorCellTerrain::ShallowWater || Cell.Terrain == EVantorCellTerrain::DeepWater)
			{
				continue;
			}

			const FVector2D CenterXY = VantorMinimapMath::CellToWorldCenterCm(FIntPoint(X, Y), Bounds);
			const float TopZ = static_cast<float>(Bounds.SeaLevelZCm + Cell.ElevationDm * 10);
			const float HeightScale = FMath::Max(0.25f, FMath::Abs(TopZ) / 100.0f);
			const FTransform BlockXf(FRotator::ZeroRotator, FVector(CenterXY.X, CenterXY.Y, TopZ * 0.5f), FVector(UnitScale, UnitScale, HeightScale));

			switch (Cell.Terrain)
			{
			case EVantorCellTerrain::CliffImpassable:
				CliffInstances->AddInstance(BlockXf);
				break;
			case EVantorCellTerrain::Bridge:
				BridgeInstances->AddInstance(FTransform(FRotator::ZeroRotator, FVector(CenterXY.X, CenterXY.Y, TopZ), FVector(UnitScale, UnitScale, 0.35f)));
				break;
			case EVantorCellTerrain::Forest:
				LandInstances->AddInstance(BlockXf);
				ForestInstances->AddInstance(FTransform(FRotator::ZeroRotator, FVector(CenterXY.X, CenterXY.Y, TopZ + 120.0f), FVector(UnitScale * 0.55f, UnitScale * 0.55f, 2.4f)));
				break;
			default:
				LandInstances->AddInstance(BlockXf);
				break;
			}

			if (Cell.HasResourceOre())
			{
				OreInstances->AddInstance(FTransform(FRotator::ZeroRotator, FVector(CenterXY.X, CenterXY.Y, TopZ + 35.0f), FVector(UnitScale * 0.45f, UnitScale * 0.45f, 0.7f)));
			}
		}
	}
}
