// Copyright VANTORIS. All Rights Reserved.

#include "VantorMenuGameMode.h"
#include "Blueprint/UserWidget.h"
#include "Engine/World.h"
#include "GameFramework/PlayerController.h"
#include "VantorShellRootWidget.h"

AVantorMenuGameMode::AVantorMenuGameMode()
{
	DefaultPawnClass = nullptr;
}

void AVantorMenuGameMode::BeginPlay()
{
	Super::BeginPlay();

	APlayerController* PC = GetWorld() ? GetWorld()->GetFirstPlayerController() : nullptr;
	if (!PC)
	{
		return;
	}

	PC->bShowMouseCursor = true;
	FInputModeUIOnly InputMode;
	InputMode.SetLockMouseToViewportBehavior(EMouseLockMode::DoNotLock);
	PC->SetInputMode(InputMode);

	ShellRootWidget = CreateWidget<UVantorShellRootWidget>(PC, UVantorShellRootWidget::StaticClass());
	if (ShellRootWidget)
	{
		ShellRootWidget->AddToViewport(0);
	}
}
