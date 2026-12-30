// Copyright VANTORIS. All Rights Reserved.

#include "VantorCommandSubsystem.h"
#include "Algo/Reverse.h"

bool UVantorCommandSubsystem::SubmitCommand(const FVantorCommand& Command)
{
	if (!Command.IsValidCommand())
	{
		return false;
	}

	PendingCommands.Add(Command);
	OnCommandAccepted.Broadcast(Command);
	return true;
}

void UVantorCommandSubsystem::DrainCommandsForTick(int64 SimTick, TArray<FVantorCommand>& OutCommands)
{
	OutCommands.Reset();

	for (int32 Index = PendingCommands.Num() - 1; Index >= 0; --Index)
	{
		if (PendingCommands[Index].SimTick <= SimTick)
		{
			OutCommands.Add(PendingCommands[Index]);
			PendingCommands.RemoveAt(Index, 1, EAllowShrinking::No);
		}
	}

	// Preserve submission order for deterministic execution.
	Algo::Reverse(OutCommands);
}
