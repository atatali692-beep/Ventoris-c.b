// Copyright VANTORIS. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "VantorBattlefieldProtoActor.generated.h"

class UHierarchicalInstancedStaticMeshComponent;
class UStaticMesh;

/**
 * Low-draw-call HISM prototype visualizer reading directly from UVantorTerrainGridSubsystem.
 * Lets developers validate hills, cliffs, twin bridges, forest cover, coast, island,
 * and ore fields inside UE5 BEFORE final sculpted .umap/Landscape assets are imported.
 */
UCLASS()
class VANTORWORLD_API AVantorBattlefieldProtoActor : public AActor
{
	GENERATED_BODY()

public:
	AVantorBattlefieldProtoActor();

	UFUNCTION(BlueprintCallable, Category = "Vantor|World")
	void RebuildPrototypeGeometry();

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Vantor|World")
	TObjectPtr<UStaticMesh> PrototypeBlockMesh = nullptr;

protected:
	virtual void BeginPlay() override;

private:
	UPROPERTY(VisibleAnywhere, Category = "Vantor|World")
	TObjectPtr<UHierarchicalInstancedStaticMeshComponent> LandInstances = nullptr;

	UPROPERTY(VisibleAnywhere, Category = "Vantor|World")
	TObjectPtr<UHierarchicalInstancedStaticMeshComponent> CliffInstances = nullptr;

	UPROPERTY(VisibleAnywhere, Category = "Vantor|World")
	TObjectPtr<UHierarchicalInstancedStaticMeshComponent> BridgeInstances = nullptr;

	UPROPERTY(VisibleAnywhere, Category = "Vantor|World")
	TObjectPtr<UHierarchicalInstancedStaticMeshComponent> ForestInstances = nullptr;

	UPROPERTY(VisibleAnywhere, Category = "Vantor|World")
	TObjectPtr<UHierarchicalInstancedStaticMeshComponent> OreInstances = nullptr;
};
