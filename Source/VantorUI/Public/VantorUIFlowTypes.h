// Copyright VANTORIS. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "VantorUIFlowTypes.generated.h"

/** Complete front-end shell screens defined for Stage 2. */
UENUM(BlueprintType)
enum class EVantorScreenId : uint8
{
	None,
	StartupLogo,
	Loading,
	EntryProfile,
	MainMenu,
	MatchSetup,
	Settings,
	ProfileStats,
	Credits,
	// Honest status modal for systems scheduled for Stages 3–13.
	InDevelopmentNotice
};

/** Honest status payload shown instead of faking unbuilt gameplay screens. */
USTRUCT(BlueprintType)
struct VANTORUI_API FVantorStatusNotice
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Vantor|UI")
	FText Title;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Vantor|UI")
	FText Body;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Vantor|UI")
	FText PlannedStageLabel;
};
