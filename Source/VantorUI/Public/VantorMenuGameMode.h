// Copyright VANTORIS. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "VantorMenuGameMode.generated.h"

class UVantorShellRootWidget;

/**
 * Lightweight GameMode for the Startup, Profile Entry, and 3D Main Menu showcase.
 * Spawns the programmatic C++ UI shell root so the flow works even before binary
 * Widget Blueprints (.uasset) are styled in Unreal Editor.
 */
UCLASS()
class VANTORUI_API AVantorMenuGameMode : public AGameModeBase
{
	GENERATED_BODY()

public:
	AVantorMenuGameMode();

protected:
	virtual void BeginPlay() override;

private:
	UPROPERTY()
	TObjectPtr<UVantorShellRootWidget> ShellRootWidget = nullptr;
};
