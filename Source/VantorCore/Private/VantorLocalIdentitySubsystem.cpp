// Copyright VANTORIS. All Rights Reserved.

#include "VantorLocalIdentitySubsystem.h"
#include "Kismet/GameplayStatics.h"
#include "Misc/Guid.h"
#include "VantorSaveTypes.h"

void UVantorLocalIdentitySubsystem::Initialize(FSubsystemCollectionBase& Collection)
{
	Super::Initialize(Collection);
	LoadFromDisk();
}

bool UVantorLocalIdentitySubsystem::HasActiveProfile() const
{
	return bHasLoadedProfile && !ActiveProfile.ProfileId.IsEmpty();
}

bool UVantorLocalIdentitySubsystem::GetActiveProfile(FVantorPlayerProfile& OutProfile) const
{
	if (!HasActiveProfile())
	{
		return false;
	}
	OutProfile = ActiveProfile;
	return true;
}

FString UVantorLocalIdentitySubsystem::SanitizeCallsign(const FString& RawCallsign)
{
	FString Trimmed = RawCallsign.TrimStartAndEnd();
	Trimmed.ReplaceInline(TEXT("\n"), TEXT(""));
	Trimmed.ReplaceInline(TEXT("\r"), TEXT(""));
	Trimmed.ReplaceInline(TEXT("\t"), TEXT(" "));
	if (Trimmed.Len() > MaxCallsignLength)
	{
		Trimmed = Trimmed.Left(MaxCallsignLength);
	}
	return Trimmed;
}

bool UVantorLocalIdentitySubsystem::CreateLocalProfile(const FString& Callsign, FName AvatarId, FVantorPlayerProfile& OutProfile)
{
	const FString CleanCallsign = SanitizeCallsign(Callsign);
	if (CleanCallsign.Len() < MinCallsignLength)
	{
		return false;
	}

	FVantorPlayerProfile NewProfile;
	NewProfile.ProfileId = FGuid::NewGuid().ToString(EGuidFormats::DigitsWithHyphensLower);
	NewProfile.Callsign = CleanCallsign;
	NewProfile.AvatarId = AvatarId.IsNone() ? FName(TEXT("Avatar_Default")) : AvatarId;
	NewProfile.bIsOfflineLocal = true;
	NewProfile.MatchesPlayed = 0;
	NewProfile.MatchesWon = 0;

	ActiveProfile = NewProfile;
	StoredProfiles.Add(NewProfile);
	bHasLoadedProfile = true;

	PersistToDisk();
	OutProfile = ActiveProfile;
	OnProfileChanged.Broadcast(ActiveProfile);
	return true;
}

bool UVantorLocalIdentitySubsystem::CreateOrActivateProfile(const FString& Callsign, FName AvatarId)
{
	FVantorPlayerProfile Created;
	return CreateLocalProfile(Callsign, AvatarId, Created);
}

bool UVantorLocalIdentitySubsystem::SaveActiveProfile()
{
	if (!HasActiveProfile())
	{
		return false;
	}

	bool bFound = false;
	for (FVantorPlayerProfile& Entry : StoredProfiles)
	{
		if (Entry.ProfileId == ActiveProfile.ProfileId)
		{
			Entry = ActiveProfile;
			bFound = true;
			break;
		}
	}
	if (!bFound)
	{
		StoredProfiles.Add(ActiveProfile);
	}

	return PersistToDisk();
}

TArray<FVantorPlayerProfile> UVantorLocalIdentitySubsystem::GetAllLocalProfiles() const
{
	return StoredProfiles;
}

bool UVantorLocalIdentitySubsystem::RecordOfflineMatchResult(bool bPlayerWon)
{
	if (!HasActiveProfile())
	{
		return false;
	}

	++ActiveProfile.MatchesPlayed;
	if (bPlayerWon)
	{
		++ActiveProfile.MatchesWon;
	}

	const bool bSaved = SaveActiveProfile();
	OnProfileChanged.Broadcast(ActiveProfile);
	return bSaved;
}

void UVantorLocalIdentitySubsystem::LoadFromDisk()
{
	bHasLoadedProfile = false;
	StoredProfiles.Reset();

	if (!UGameplayStatics::DoesSaveGameExist(ProfileSaveSlot, ProfileUserIndex))
	{
		return;
	}

	USaveGame* RawSave = UGameplayStatics::LoadGameFromSlot(ProfileSaveSlot, ProfileUserIndex);
	UVantorProfileSaveGame* ProfileSave = Cast<UVantorProfileSaveGame>(RawSave);
	if (!ProfileSave)
	{
		UE_LOG(LogTemp, Warning, TEXT("VANTORIS profile save slot appears invalid or corrupted; starting clean offline state."));
		return;
	}

	StoredProfiles = ProfileSave->Profiles;
	if (ProfileSave->bHasValidProfile && !ProfileSave->ActiveProfile.ProfileId.IsEmpty())
	{
		ActiveProfile = ProfileSave->ActiveProfile;
		ActiveProfile.bIsOfflineLocal = true;
		bHasLoadedProfile = true;
	}
}

bool UVantorLocalIdentitySubsystem::PersistToDisk()
{
	UVantorProfileSaveGame* SaveObj = Cast<UVantorProfileSaveGame>(
		UGameplayStatics::CreateSaveGameObject(UVantorProfileSaveGame::StaticClass()));
	if (!SaveObj)
	{
		return false;
	}

	SaveObj->SchemaVersion = UVantorProfileSaveGame::CurrentSchemaVersion;
	SaveObj->ActiveProfile = ActiveProfile;
	SaveObj->Profiles = StoredProfiles;
	SaveObj->bHasValidProfile = HasActiveProfile();

	return UGameplayStatics::SaveGameToSlot(SaveObj, ProfileSaveSlot, ProfileUserIndex);
}
