// Copyright VANTORIS. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Engine/GameInstance.h"
#include "VantorGameInstance.generated.h"

/**
 * Root persistent game instance for VANTORIS.
 * Kept intentionally lightweight; domain logic lives in dedicated Subsystems.
 */
UCLASS()
class VANTORCORE_API UVantorGameInstance : public UGameInstance
{
	GENERATED_BODY()

public:
	virtual void Init() override;
};
