// Copyright VANTORIS. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Subsystems/WorldSubsystem.h"
#include "VantorCoreTypes.h"
#include "VantorCommandSubsystem.generated.h"

DECLARE_MULTICAST_DELEGATE_OneParam(FOnVantorCommandAccepted, const FVantorCommand&);

/**
 * World-scoped deterministic command bus seam.
 * Stage 1 scaffold: accepts, validates, and queues FVantorCommand packets.
 * Gameplay executors register in Stages 4–11 without changing caller code.
 */
UCLASS()
class VANTORCORE_API UVantorCommandSubsystem : public UWorldSubsystem
{
	GENERATED_BODY()

public:
	UFUNCTION(BlueprintCallable, Category = "Vantor|Command")
	bool SubmitCommand(const FVantorCommand& Command);

	UFUNCTION(BlueprintPure, Category = "Vantor|Command")
	int32 GetPendingCommandCount() const { return PendingCommands.Num(); }

	void DrainCommandsForTick(int64 SimTick, TArray<FVantorCommand>& OutCommands);

	FOnVantorCommandAccepted OnCommandAccepted;

private:
	UPROPERTY()
	TArray<FVantorCommand> PendingCommands;
};
