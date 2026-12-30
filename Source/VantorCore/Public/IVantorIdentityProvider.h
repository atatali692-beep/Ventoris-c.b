// Copyright VANTORIS. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "UObject/Interface.h"
#include "VantorCoreTypes.h"
#include "IVantorIdentityProvider.generated.h"

UINTERFACE(MinimalAPI, NotBlueprintable)
class UVantorIdentityProvider : public UInterface
{
	GENERATED_BODY()
};

/**
 * Abstraction separating player identity/persistence from UI and match logic.
 * Phase 1 uses a local offline implementation. Future online auth can plug in here.
 */
class VANTORCORE_API IVantorIdentityProvider
{
	GENERATED_BODY()

public:
	virtual bool HasActiveProfile() const = 0;
	virtual bool GetActiveProfile(FVantorPlayerProfile& OutProfile) const = 0;
	virtual bool CreateLocalProfile(const FString& Callsign, FName AvatarId, FVantorPlayerProfile& OutProfile) = 0;
	virtual bool SaveActiveProfile() = 0;
};
