// Copyright VANTORIS. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "IVantorIdentityProvider.h"
#include "VantorLocalIdentitySubsystem.generated.h"

DECLARE_MULTICAST_DELEGATE_OneParam(FOnVantorProfileChanged, const FVantorPlayerProfile&);

/**
 * Offline-first local player profile subsystem implementing IVantorIdentityProvider.
 * Uses USaveGame on device disk. Zero network or backend dependencies.
 */
UCLASS()
class VANTORCORE_API UVantorLocalIdentitySubsystem : public UGameInstanceSubsystem, public IVantorIdentityProvider
{
	GENERATED_BODY()

public:
	static constexpr const TCHAR* ProfileSaveSlot = TEXT("VantorLocalProfiles");
	static constexpr int32 ProfileUserIndex = 0;
	static constexpr int32 MinCallsignLength = 2;
	static constexpr int32 MaxCallsignLength = 20;

	virtual void Initialize(FSubsystemCollectionBase& Collection) override;

	// IVantorIdentityProvider interface
	virtual bool HasActiveProfile() const override;
	virtual bool GetActiveProfile(FVantorPlayerProfile& OutProfile) const override;
	virtual bool CreateLocalProfile(const FString& Callsign, FName AvatarId, FVantorPlayerProfile& OutProfile) override;
	virtual bool SaveActiveProfile() override;

	UFUNCTION(BlueprintCallable, Category = "Vantor|Profile")
	bool CreateOrActivateProfile(const FString& Callsign, FName AvatarId);

	UFUNCTION(BlueprintPure, Category = "Vantor|Profile")
	bool IsOfflineMode() const { return true; }

	UFUNCTION(BlueprintPure, Category = "Vantor|Profile")
	TArray<FVantorPlayerProfile> GetAllLocalProfiles() const;

	UFUNCTION(BlueprintCallable, Category = "Vantor|Profile")
	bool RecordOfflineMatchResult(bool bPlayerWon);

	static FString SanitizeCallsign(const FString& RawCallsign);

	FOnVantorProfileChanged OnProfileChanged;

private:
	void LoadFromDisk();
	bool PersistToDisk();

	UPROPERTY()
	FVantorPlayerProfile ActiveProfile;

	UPROPERTY()
	TArray<FVantorPlayerProfile> StoredProfiles;

	bool bHasLoadedProfile = false;
};
