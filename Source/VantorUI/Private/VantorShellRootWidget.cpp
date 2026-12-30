// Copyright VANTORIS. All Rights Reserved.

#include "VantorShellRootWidget.h"
#include "Blueprint/WidgetTree.h"
#include "Components/Border.h"
#include "Components/Button.h"
#include "Components/EditableTextBox.h"
#include "Components/ProgressBar.h"
#include "Components/SizeBox.h"
#include "Components/Spacer.h"
#include "Components/TextBlock.h"
#include "Components/VerticalBox.h"
#include "Components/WidgetSwitcher.h"
#include "Engine/GameInstance.h"
#include "Kismet/KismetSystemLibrary.h"
#include "VantorLocalIdentitySubsystem.h"
#include "VantorPlatformConfigSubsystem.h"
#include "VantorSettingsSubsystem.h"
#include "VantorUIFlowSubsystem.h"
#include "VantorUITheme.h"

TSharedRef<SWidget> UVantorShellRootWidget::RebuildWidget()
{
	if (WidgetTree && !WidgetTree->RootWidget)
	{
		BuildShellTree();
	}
	return Super::RebuildWidget();
}

void UVantorShellRootWidget::NativeConstruct()
{
	Super::NativeConstruct();

	if (UGameInstance* GI = GetGameInstance())
	{
		FlowSub = GI->GetSubsystem<UVantorUIFlowSubsystem>();
		IdentitySub = GI->GetSubsystem<UVantorLocalIdentitySubsystem>();
		SettingsSub = GI->GetSubsystem<UVantorSettingsSubsystem>();
	}

	if (FlowSub.IsValid())
	{
		ScreenChangedHandle = FlowSub->OnScreenChanged.AddUObject(this, &UVantorShellRootWidget::HandleScreenChanged);
		LoadingProgressHandle = FlowSub->OnLoadingProgress.AddUObject(this, &UVantorShellRootWidget::HandleLoadingProgress);
		StatusNoticeHandle = FlowSub->OnStatusNoticeShown.AddUObject(this, &UVantorShellRootWidget::HandleStatusNotice);
		HandleScreenChanged(FlowSub->GetCurrentScreen());
	}

	RefreshDynamicLabels();
}

void UVantorShellRootWidget::NativeDestruct()
{
	if (FlowSub.IsValid())
	{
		FlowSub->OnScreenChanged.Remove(ScreenChangedHandle);
		FlowSub->OnLoadingProgress.Remove(LoadingProgressHandle);
		FlowSub->OnStatusNoticeShown.Remove(StatusNoticeHandle);
	}
	Super::NativeDestruct();
}

void UVantorShellRootWidget::BuildShellTree()
{
	UBorder* RootBg = WidgetTree->ConstructWidget<UBorder>(UBorder::StaticClass(), TEXT("RootBackdrop"));
	RootBg->SetBrushColor(VantorUITheme::BackgroundDeep);
	RootBg->SetPadding(FMargin(24.0f));
	WidgetTree->RootWidget = RootBg;

	ScreenSwitcher = WidgetTree->ConstructWidget<UWidgetSwitcher>(UWidgetSwitcher::StaticClass(), TEXT("ScreenSwitcher"));
	RootBg->SetContent(ScreenSwitcher);

	// Order MUST match GetPageIndex().
	ScreenSwitcher->AddChild(BuildStartupPage());       // 0
	ScreenSwitcher->AddChild(BuildLoadingPage());       // 1
	ScreenSwitcher->AddChild(BuildEntryProfilePage());  // 2
	ScreenSwitcher->AddChild(BuildMainMenuPage());      // 3
	ScreenSwitcher->AddChild(BuildMatchSetupPage());    // 4
	ScreenSwitcher->AddChild(BuildSettingsPage());      // 5
	ScreenSwitcher->AddChild(BuildProfileStatsPage());  // 6
	ScreenSwitcher->AddChild(BuildCreditsPage());       // 7
	ScreenSwitcher->AddChild(BuildStatusNoticePage());  // 8
}

UBorder* UVantorShellRootWidget::CreateStyledPanel(const FLinearColor& BgColor, const FMargin& Padding)
{
	UBorder* Panel = WidgetTree->ConstructWidget<UBorder>(UBorder::StaticClass());
	Panel->SetBrushColor(BgColor);
	Panel->SetPadding(Padding);
	return Panel;
}

UTextBlock* UVantorShellRootWidget::CreateLabel(const FString& Text, int32 FontSize, const FLinearColor& Color, bool bBold)
{
	UTextBlock* Label = WidgetTree->ConstructWidget<UTextBlock>(UTextBlock::StaticClass());
	Label->SetText(FText::FromString(Text));
	Label->SetColorAndOpacity(FSlateColor(Color));
	FSlateFontInfo FontInfo = Label->GetFont();
	FontInfo.Size = FontSize;
	FontInfo.TypefaceFontName = bBold ? FName(TEXT("Bold")) : FName(TEXT("Regular"));
	Label->SetFont(FontInfo);
	Label->SetAutoWrapText(true);
	return Label;
}

UButton* UVantorShellRootWidget::CreateTacticalButton(const FString& Label, const FLinearColor& AccentColor, float HeightOverride)
{
	(void)HeightOverride;
	UButton* Btn = WidgetTree->ConstructWidget<UButton>(UButton::StaticClass());
	Btn->SetBackgroundColor(VantorUITheme::PanelElevated);

	USizeBox* TouchBox = WidgetTree->ConstructWidget<USizeBox>(USizeBox::StaticClass());
	TouchBox->SetMinDesiredHeight(HeightOverride > 0.0f ? HeightOverride : VantorUITheme::MinTouchTargetHeight);

	UTextBlock* Txt = CreateLabel(Label, 18, AccentColor, true);
	Txt->SetJustification(ETextJustify::Center);
	TouchBox->SetContent(Txt);
	Btn->SetContent(TouchBox);
	return Btn;
}

void UVantorShellRootWidget::AddMenuSpacer(UVerticalBox* Box, float Height)
{
	USpacer* Sp = WidgetTree->ConstructWidget<USpacer>(USpacer::StaticClass());
	Sp->SetSize(FVector2D(1.0f, Height));
	Box->AddChildToVerticalBox(Sp);
}

UWidget* UVantorShellRootWidget::BuildStartupPage()
{
	UBorder* Panel = CreateStyledPanel(VantorUITheme::PanelSurface, FMargin(48.0f));
	UVerticalBox* Col = WidgetTree->ConstructWidget<UVerticalBox>(UVerticalBox::StaticClass());
	Panel->SetContent(Col);

	UTextBlock* Title = CreateLabel(VantorUITheme::BrandTitle, 48, VantorUITheme::TextPrimary, true);
	Title->SetJustification(ETextJustify::Center);
	Col->AddChildToVerticalBox(Title);

	UTextBlock* Tag = CreateLabel(VantorUITheme::BrandTagline, 20, VantorUITheme::AccentAmber, true);
	Tag->SetJustification(ETextJustify::Center);
	Col->AddChildToVerticalBox(Tag);

	AddMenuSpacer(Col, 28.0f);
	UTextBlock* Mode = CreateLabel(TEXT("OFFLINE COMMAND EDITION  |  UE 5.6  |  ANDROID LANDSCAPE"), 14, VantorUITheme::TextMuted, false);
	Mode->SetJustification(ETextJustify::Center);
	Col->AddChildToVerticalBox(Mode);

	AddMenuSpacer(Col, 36.0f);
	UButton* EnterBtn = CreateTacticalButton(TEXT("INITIALIZE COMMAND SYSTEM"), VantorUITheme::AccentCyan);
	EnterBtn->OnClicked.AddDynamic(this, &UVantorShellRootWidget::OnStartupContinueClicked);
	Col->AddChildToVerticalBox(EnterBtn);
	return Panel;
}

UWidget* UVantorShellRootWidget::BuildLoadingPage()
{
	UBorder* Panel = CreateStyledPanel(VantorUITheme::PanelSurface, FMargin(48.0f));
	UVerticalBox* Col = WidgetTree->ConstructWidget<UVerticalBox>(UVerticalBox::StaticClass());
	Panel->SetContent(Col);

	Col->AddChildToVerticalBox(CreateLabel(TEXT("LOADING SYSTEMS"), 28, VantorUITheme::TextPrimary, true));
	AddMenuSpacer(Col, 16.0f);

	LoadingProgressBar = WidgetTree->ConstructWidget<UProgressBar>(UProgressBar::StaticClass(), TEXT("LoadingBar"));
	LoadingProgressBar->SetFillColorAndOpacity(VantorUITheme::AccentCyan);
	LoadingProgressBar->SetPercent(0.0f);
	Col->AddChildToVerticalBox(LoadingProgressBar);

	AddMenuSpacer(Col, 12.0f);
	LoadingStatusText = CreateLabel(TEXT("Preparing local command shell..."), 16, VantorUITheme::TextMuted, false);
	Col->AddChildToVerticalBox(LoadingStatusText);
	return Panel;
}

UWidget* UVantorShellRootWidget::BuildEntryProfilePage()
{
	UBorder* Panel = CreateStyledPanel(VantorUITheme::PanelSurface, FMargin(40.0f));
	UVerticalBox* Col = WidgetTree->ConstructWidget<UVerticalBox>(UVerticalBox::StaticClass());
	Panel->SetContent(Col);

	Col->AddChildToVerticalBox(CreateLabel(TEXT("LOCAL COMMANDER PROFILE"), 28, VantorUITheme::TextPrimary, true));
	Col->AddChildToVerticalBox(CreateLabel(TEXT("OFFLINE MODE — Stored locally on device. No account or internet required."), 14, VantorUITheme::AccentAmber, false));
	AddMenuSpacer(Col, 20.0f);

	CallsignInput = WidgetTree->ConstructWidget<UEditableTextBox>(UEditableTextBox::StaticClass(), TEXT("CallsignInput"));
	CallsignInput->SetHintText(FText::FromString(TEXT("Enter Commander Callsign (2–20 chars)")));
	Col->AddChildToVerticalBox(CallsignInput);

	AddMenuSpacer(Col, 14.0f);
	UButton* CreateBtn = CreateTacticalButton(TEXT("CREATE NEW LOCAL PROFILE"), VantorUITheme::AccentCyan);
	CreateBtn->OnClicked.AddDynamic(this, &UVantorShellRootWidget::OnCreateProfileClicked);
	Col->AddChildToVerticalBox(CreateBtn);

	AddMenuSpacer(Col, 10.0f);
	UButton* ContinueBtn = CreateTacticalButton(TEXT("CONTINUE WITH ACTIVE PROFILE"), VantorUITheme::AccentEmerald);
	ContinueBtn->OnClicked.AddDynamic(this, &UVantorShellRootWidget::OnContinueProfileClicked);
	Col->AddChildToVerticalBox(ContinueBtn);

	AddMenuSpacer(Col, 12.0f);
	ProfileFeedbackText = CreateLabel(TEXT(""), 14, VantorUITheme::TextMuted, false);
	Col->AddChildToVerticalBox(ProfileFeedbackText);
	return Panel;
}

UWidget* UVantorShellRootWidget::BuildMainMenuPage()
{
	UBorder* Panel = CreateStyledPanel(VantorUITheme::PanelSurface, FMargin(32.0f));
	UVerticalBox* Col = WidgetTree->ConstructWidget<UVerticalBox>(UVerticalBox::StaticClass());
	Panel->SetContent(Col);

	Col->AddChildToVerticalBox(CreateLabel(VantorUITheme::BrandTitle, 34, VantorUITheme::TextPrimary, true));
	MenuProfileBannerText = CreateLabel(TEXT("COMMANDER: OFFLINE"), 14, VantorUITheme::AccentAmber, true);
	Col->AddChildToVerticalBox(MenuProfileBannerText);
	AddMenuSpacer(Col, 18.0f);

	UButton* SkirmishBtn = CreateTacticalButton(TEXT("SKIRMISH (VS. AI)"), VantorUITheme::AccentCyan);
	SkirmishBtn->OnClicked.AddDynamic(this, &UVantorShellRootWidget::OnMenuSkirmishClicked);
	Col->AddChildToVerticalBox(SkirmishBtn);

	AddMenuSpacer(Col, 8.0f);
	UButton* CampaignBtn = CreateTacticalButton(TEXT("CAMPAIGN (IN DEVELOPMENT)"), VantorUITheme::TextMuted);
	CampaignBtn->OnClicked.AddDynamic(this, &UVantorShellRootWidget::OnMenuCampaignClicked);
	Col->AddChildToVerticalBox(CampaignBtn);

	AddMenuSpacer(Col, 8.0f);
	UButton* ContinueBtn = CreateTacticalButton(TEXT("CONTINUE SAVED MATCH"), VantorUITheme::TextMuted);
	ContinueBtn->OnClicked.AddDynamic(this, &UVantorShellRootWidget::OnMenuContinueSaveClicked);
	Col->AddChildToVerticalBox(ContinueBtn);

	AddMenuSpacer(Col, 8.0f);
	UButton* ProfileBtn = CreateTacticalButton(TEXT("PROFILE & STATISTICS"), VantorUITheme::TextPrimary);
	ProfileBtn->OnClicked.AddDynamic(this, &UVantorShellRootWidget::OnMenuProfileClicked);
	Col->AddChildToVerticalBox(ProfileBtn);

	AddMenuSpacer(Col, 8.0f);
	UButton* SettingsBtn = CreateTacticalButton(TEXT("SETTINGS"), VantorUITheme::TextPrimary);
	SettingsBtn->OnClicked.AddDynamic(this, &UVantorShellRootWidget::OnMenuSettingsClicked);
	Col->AddChildToVerticalBox(SettingsBtn);

	AddMenuSpacer(Col, 8.0f);
	UButton* CreditsBtn = CreateTacticalButton(TEXT("CREDITS & LICENSES"), VantorUITheme::TextPrimary);
	CreditsBtn->OnClicked.AddDynamic(this, &UVantorShellRootWidget::OnMenuCreditsClicked);
	Col->AddChildToVerticalBox(CreditsBtn);

	AddMenuSpacer(Col, 8.0f);
	UButton* ExitBtn = CreateTacticalButton(TEXT("EXIT"), VantorUITheme::AccentCrimson);
	ExitBtn->OnClicked.AddDynamic(this, &UVantorShellRootWidget::OnMenuExitClicked);
	Col->AddChildToVerticalBox(ExitBtn);

	return Panel;
}

UWidget* UVantorShellRootWidget::BuildMatchSetupPage()
{
	UBorder* Panel = CreateStyledPanel(VantorUITheme::PanelSurface, FMargin(32.0f));
	UVerticalBox* Col = WidgetTree->ConstructWidget<UVerticalBox>(UVerticalBox::StaticClass());
	Panel->SetContent(Col);

	Col->AddChildToVerticalBox(CreateLabel(TEXT("SKIRMISH CONFIGURATION"), 28, VantorUITheme::TextPrimary, true));
	Col->AddChildToVerticalBox(CreateLabel(TEXT("Map: Straitline Bay (1200x900m · Ground / Air / Naval / Submarines)"), 14, VantorUITheme::TextMuted, false));
	AddMenuSpacer(Col, 16.0f);

	MatchFactionText = CreateLabel(TEXT("Player Faction: Vanguard Directorate"), 18, VantorUITheme::AccentCyan, true);
	Col->AddChildToVerticalBox(MatchFactionText);
	UButton* FactionBtn = CreateTacticalButton(TEXT("SWITCH FACTION (2 LAUNCH FACTIONS)"), VantorUITheme::TextPrimary);
	FactionBtn->OnClicked.AddDynamic(this, &UVantorShellRootWidget::OnToggleFactionClicked);
	Col->AddChildToVerticalBox(FactionBtn);

	AddMenuSpacer(Col, 12.0f);
	MatchDifficultyText = CreateLabel(TEXT("AI Difficulty: Normal (Commander)"), 18, VantorUITheme::AccentAmber, true);
	Col->AddChildToVerticalBox(MatchDifficultyText);
	UButton* DiffBtn = CreateTacticalButton(TEXT("CYCLE AI DIFFICULTY"), VantorUITheme::TextPrimary);
	DiffBtn->OnClicked.AddDynamic(this, &UVantorShellRootWidget::OnCycleDifficultyClicked);
	Col->AddChildToVerticalBox(DiffBtn);

	AddMenuSpacer(Col, 20.0f);
	UButton* LaunchBtn = CreateTacticalButton(TEXT("LAUNCH SKIRMISH"), VantorUITheme::AccentEmerald);
	LaunchBtn->OnClicked.AddDynamic(this, &UVantorShellRootWidget::OnLaunchSkirmishClicked);
	Col->AddChildToVerticalBox(LaunchBtn);

	AddMenuSpacer(Col, 8.0f);
	UButton* BackBtn = CreateTacticalButton(TEXT("BACK"), VantorUITheme::TextMuted);
	BackBtn->OnClicked.AddDynamic(this, &UVantorShellRootWidget::OnBackClicked);
	Col->AddChildToVerticalBox(BackBtn);
	return Panel;
}

UWidget* UVantorShellRootWidget::BuildSettingsPage()
{
	UBorder* Panel = CreateStyledPanel(VantorUITheme::PanelSurface, FMargin(32.0f));
	UVerticalBox* Col = WidgetTree->ConstructWidget<UVerticalBox>(UVerticalBox::StaticClass());
	Panel->SetContent(Col);

	Col->AddChildToVerticalBox(CreateLabel(TEXT("SETTINGS (SAVED LOCALLY)"), 28, VantorUITheme::TextPrimary, true));
	AddMenuSpacer(Col, 14.0f);

	SettingsQualityText = CreateLabel(TEXT("Graphics Quality: Medium"), 16, VantorUITheme::AccentCyan, true);
	Col->AddChildToVerticalBox(SettingsQualityText);
	UButton* QualBtn = CreateTacticalButton(TEXT("CYCLE QUALITY (LOW / MID / HIGH)"), VantorUITheme::TextPrimary);
	QualBtn->OnClicked.AddDynamic(this, &UVantorShellRootWidget::OnCycleQualityClicked);
	Col->AddChildToVerticalBox(QualBtn);

	AddMenuSpacer(Col, 10.0f);
	SettingsCameraRotText = CreateLabel(TEXT("Optional Camera Rotation: OFF (Fixed Angled Default)"), 16, VantorUITheme::AccentAmber, true);
	Col->AddChildToVerticalBox(SettingsCameraRotText);
	UButton* RotBtn = CreateTacticalButton(TEXT("TOGGLE CAMERA ROTATION"), VantorUITheme::TextPrimary);
	RotBtn->OnClicked.AddDynamic(this, &UVantorShellRootWidget::OnToggleCameraRotationClicked);
	Col->AddChildToVerticalBox(RotBtn);

	AddMenuSpacer(Col, 10.0f);
	SettingsBatteryText = CreateLabel(TEXT("Battery Saver (30 FPS Cap): OFF"), 16, VantorUITheme::TextPrimary, true);
	Col->AddChildToVerticalBox(SettingsBatteryText);
	UButton* BatBtn = CreateTacticalButton(TEXT("TOGGLE BATTERY SAVER"), VantorUITheme::TextPrimary);
	BatBtn->OnClicked.AddDynamic(this, &UVantorShellRootWidget::OnToggleBatterySaverClicked);
	Col->AddChildToVerticalBox(BatBtn);

	AddMenuSpacer(Col, 18.0f);
	UButton* BackBtn = CreateTacticalButton(TEXT("BACK"), VantorUITheme::TextMuted);
	BackBtn->OnClicked.AddDynamic(this, &UVantorShellRootWidget::OnBackClicked);
	Col->AddChildToVerticalBox(BackBtn);
	return Panel;
}

UWidget* UVantorShellRootWidget::BuildProfileStatsPage()
{
	UBorder* Panel = CreateStyledPanel(VantorUITheme::PanelSurface, FMargin(32.0f));
	UVerticalBox* Col = WidgetTree->ConstructWidget<UVerticalBox>(UVerticalBox::StaticClass());
	Panel->SetContent(Col);

	Col->AddChildToVerticalBox(CreateLabel(TEXT("PROFILE & RECORDS"), 28, VantorUITheme::TextPrimary, true));
	AddMenuSpacer(Col, 14.0f);

	ProfileStatsBodyText = CreateLabel(TEXT("No active local profile."), 16, VantorUITheme::TextMuted, false);
	Col->AddChildToVerticalBox(ProfileStatsBodyText);

	AddMenuSpacer(Col, 18.0f);
	UButton* BackBtn = CreateTacticalButton(TEXT("BACK"), VantorUITheme::TextMuted);
	BackBtn->OnClicked.AddDynamic(this, &UVantorShellRootWidget::OnBackClicked);
	Col->AddChildToVerticalBox(BackBtn);
	return Panel;
}

UWidget* UVantorShellRootWidget::BuildCreditsPage()
{
	UBorder* Panel = CreateStyledPanel(VantorUITheme::PanelSurface, FMargin(32.0f));
	UVerticalBox* Col = WidgetTree->ConstructWidget<UVerticalBox>(UVerticalBox::StaticClass());
	Panel->SetContent(Col);

	Col->AddChildToVerticalBox(CreateLabel(TEXT("CREDITS & OPEN LICENSES"), 28, VantorUITheme::TextPrimary, true));
	AddMenuSpacer(Col, 12.0f);
	Col->AddChildToVerticalBox(CreateLabel(TEXT("VANTORIS — COMMAND. BUILD. CONQUER.\nBuilt on Unreal Engine 5.6.x (Offline-First Greenfield Project)\n\nFree & Open-Source Policy ($0 Budget):\nAll third-party CC-BY / OFL attributions are tracked in Documentation/Project_Continuity/ASSET_LICENSES.md."), 15, VantorUITheme::TextMuted, false));

	AddMenuSpacer(Col, 18.0f);
	UButton* BackBtn = CreateTacticalButton(TEXT("BACK"), VantorUITheme::TextMuted);
	BackBtn->OnClicked.AddDynamic(this, &UVantorShellRootWidget::OnBackClicked);
	Col->AddChildToVerticalBox(BackBtn);
	return Panel;
}

UWidget* UVantorShellRootWidget::BuildStatusNoticePage()
{
	UBorder* Panel = CreateStyledPanel(VantorUITheme::PanelElevated, FMargin(40.0f));
	UVerticalBox* Col = WidgetTree->ConstructWidget<UVerticalBox>(UVerticalBox::StaticClass());
	Panel->SetContent(Col);

	NoticeTitleText = CreateLabel(TEXT("IN DEVELOPMENT"), 26, VantorUITheme::AccentAmber, true);
	Col->AddChildToVerticalBox(NoticeTitleText);
	AddMenuSpacer(Col, 10.0f);

	NoticeBodyText = CreateLabel(TEXT("This feature is scheduled for a future approved stage."), 16, VantorUITheme::TextPrimary, false);
	Col->AddChildToVerticalBox(NoticeBodyText);
	AddMenuSpacer(Col, 10.0f);

	NoticeStageText = CreateLabel(TEXT(""), 14, VantorUITheme::AccentCyan, true);
	Col->AddChildToVerticalBox(NoticeStageText);

	AddMenuSpacer(Col, 24.0f);
	UButton* BackBtn = CreateTacticalButton(TEXT("UNDERSTOOD — RETURN"), VantorUITheme::AccentCyan);
	BackBtn->OnClicked.AddDynamic(this, &UVantorShellRootWidget::OnBackClicked);
	Col->AddChildToVerticalBox(BackBtn);
	return Panel;
}

int32 UVantorShellRootWidget::GetPageIndex(EVantorScreenId ScreenId) const
{
	switch (ScreenId)
	{
	case EVantorScreenId::StartupLogo:          return 0;
	case EVantorScreenId::Loading:              return 1;
	case EVantorScreenId::EntryProfile:         return 2;
	case EVantorScreenId::MainMenu:             return 3;
	case EVantorScreenId::MatchSetup:           return 4;
	case EVantorScreenId::Settings:             return 5;
	case EVantorScreenId::ProfileStats:         return 6;
	case EVantorScreenId::Credits:              return 7;
	case EVantorScreenId::InDevelopmentNotice:  return 8;
	default:                                    return 0;
	}
}

void UVantorShellRootWidget::HandleScreenChanged(EVantorScreenId NewScreen)
{
	if (ScreenSwitcher)
	{
		ScreenSwitcher->SetActiveWidgetIndex(GetPageIndex(NewScreen));
	}
	RefreshDynamicLabels();
}

void UVantorShellRootWidget::HandleLoadingProgress(float NormalizedProgress, const FText& StatusMessage)
{
	if (LoadingProgressBar)
	{
		LoadingProgressBar->SetPercent(NormalizedProgress);
	}
	if (LoadingStatusText)
	{
		LoadingStatusText->SetText(StatusMessage);
	}
}

void UVantorShellRootWidget::HandleStatusNotice(const FVantorStatusNotice& Notice)
{
	if (NoticeTitleText) { NoticeTitleText->SetText(Notice.Title); }
	if (NoticeBodyText)  { NoticeBodyText->SetText(Notice.Body); }
	if (NoticeStageText) { NoticeStageText->SetText(Notice.PlannedStageLabel); }
}

void UVantorShellRootWidget::RefreshDynamicLabels()
{
	if (IdentitySub.IsValid())
	{
		FVantorPlayerProfile Profile;
		if (IdentitySub->GetActiveProfile(Profile))
		{
			if (MenuProfileBannerText)
			{
				MenuProfileBannerText->SetText(FText::FromString(
					FString::Printf(TEXT("COMMANDER: %s  |  OFFLINE LOCAL"), *Profile.Callsign.ToUpper())));
			}
			if (ProfileStatsBodyText)
			{
				ProfileStatsBodyText->SetText(FText::FromString(
					FString::Printf(TEXT("Callsign: %s\nStatus: Offline Local Profile\nMatches Played: %d\nVictories: %d"),
						*Profile.Callsign, Profile.MatchesPlayed, Profile.MatchesWon)));
			}
		}
	}

	if (FlowSub.IsValid())
	{
		const FVantorMatchSetupConfig Cfg = FlowSub->GetPendingMatchConfig();
		if (MatchFactionText)
		{
			const bool bIsVanguard = (Cfg.PlayerFactionId == FName(TEXT("Faction_Vanguard")));
			MatchFactionText->SetText(FText::FromString(
				bIsVanguard ? TEXT("Player Faction: Vanguard Directorate") : TEXT("Player Faction: Iron Coalition")));
		}
		if (MatchDifficultyText)
		{
			const FString DiffStr = (Cfg.AIDifficulty == EVantorAIDifficulty::Recruit) ? TEXT("Easy (Recruit)") :
				(Cfg.AIDifficulty == EVantorAIDifficulty::Commander ? TEXT("Normal (Commander)") : TEXT("Hard (Marshal)"));
			MatchDifficultyText->SetText(FText::FromString(FString::Printf(TEXT("AI Difficulty: %s"), *DiffStr)));
		}
	}

	if (SettingsSub.IsValid() && SettingsSub->GetSettings())
	{
		const UVantorSettingsSaveGame* S = SettingsSub->GetSettings();
		if (SettingsQualityText)
		{
			const FString QStr = (S->QualityTierIndex == 0) ? TEXT("Low") : (S->QualityTierIndex == 1 ? TEXT("Medium") : TEXT("High"));
			SettingsQualityText->SetText(FText::FromString(FString::Printf(TEXT("Graphics Quality: %s"), *QStr)));
		}
		if (SettingsCameraRotText)
		{
			SettingsCameraRotText->SetText(FText::FromString(
				S->Input.bAllowCameraRotation
					? TEXT("Optional Camera Rotation: ON")
					: TEXT("Optional Camera Rotation: OFF (Fixed Angled Default)")));
		}
		if (SettingsBatteryText)
		{
			SettingsBatteryText->SetText(FText::FromString(
				S->bBatterySaver30FPS
					? TEXT("Battery Saver (30 FPS Cap): ON")
					: TEXT("Battery Saver (30 FPS Cap): OFF")));
		}
	}
}

void UVantorShellRootWidget::OnStartupContinueClicked()
{
	if (FlowSub.IsValid())
	{
		FlowSub->NavigateTo(EVantorScreenId::EntryProfile, false);
	}
}

void UVantorShellRootWidget::OnCreateProfileClicked()
{
	if (!IdentitySub.IsValid() || !CallsignInput)
	{
		return;
	}
	const FString Entered = CallsignInput->GetText().ToString();
	if (IdentitySub->CreateOrActivateProfile(Entered, FName(TEXT("Avatar_Default"))))
	{
		if (ProfileFeedbackText) { ProfileFeedbackText->SetText(FText::FromString(TEXT("Local profile saved."))); }
		if (FlowSub.IsValid()) { FlowSub->NavigateTo(EVantorScreenId::MainMenu, false); }
	}
	else if (ProfileFeedbackText)
	{
		ProfileFeedbackText->SetText(FText::FromString(TEXT("Enter a valid callsign (at least 2 characters).")));
	}
}

void UVantorShellRootWidget::OnContinueProfileClicked()
{
	if (IdentitySub.IsValid() && IdentitySub->HasActiveProfile())
	{
		if (FlowSub.IsValid()) { FlowSub->NavigateTo(EVantorScreenId::MainMenu, false); }
	}
	else if (ProfileFeedbackText)
	{
		ProfileFeedbackText->SetText(FText::FromString(TEXT("No saved local profile yet. Create one above.")));
	}
}

void UVantorShellRootWidget::OnMenuCampaignClicked()
{
	if (FlowSub.IsValid())
	{
		FlowSub->ShowInDevelopmentNotice(
			FText::FromString(TEXT("Campaign Mode")),
			FText::FromString(TEXT("Single-player missions will be authored after core skirmish gameplay, AI, and naval/air systems are verified.")),
			FText::FromString(TEXT("Planned: Post-Stage 13")));
	}
}

void UVantorShellRootWidget::OnMenuSkirmishClicked()
{
	if (FlowSub.IsValid()) { FlowSub->NavigateTo(EVantorScreenId::MatchSetup, true); }
}

void UVantorShellRootWidget::OnMenuContinueSaveClicked()
{
	if (FlowSub.IsValid())
	{
		FlowSub->ShowInDevelopmentNotice(
			FText::FromString(TEXT("Continue Saved Match")),
			FText::FromString(TEXT("Mid-match battlefield save/load serialization is scheduled once match simulation and entities are implemented.")),
			FText::FromString(TEXT("Planned: Stage 13")));
	}
}

void UVantorShellRootWidget::OnMenuProfileClicked()
{
	if (FlowSub.IsValid()) { FlowSub->NavigateTo(EVantorScreenId::ProfileStats, true); }
}

void UVantorShellRootWidget::OnMenuSettingsClicked()
{
	if (FlowSub.IsValid()) { FlowSub->NavigateTo(EVantorScreenId::Settings, true); }
}

void UVantorShellRootWidget::OnMenuCreditsClicked()
{
	if (FlowSub.IsValid()) { FlowSub->NavigateTo(EVantorScreenId::Credits, true); }
}

void UVantorShellRootWidget::OnMenuExitClicked()
{
	UKismetSystemLibrary::QuitGame(this, GetOwningPlayer(), EQuitPreference::Quit, false);
}

void UVantorShellRootWidget::OnLaunchSkirmishClicked()
{
	if (FlowSub.IsValid()) { FlowSub->RequestLaunchSkirmish(); }
}

void UVantorShellRootWidget::OnToggleFactionClicked()
{
	if (!FlowSub.IsValid()) { return; }
	FVantorMatchSetupConfig Cfg = FlowSub->GetPendingMatchConfig();
	if (Cfg.PlayerFactionId == FName(TEXT("Faction_Vanguard")))
	{
		Cfg.PlayerFactionId = FName(TEXT("Faction_IronCoalition"));
		Cfg.OpponentFactionId = FName(TEXT("Faction_Vanguard"));
	}
	else
	{
		Cfg.PlayerFactionId = FName(TEXT("Faction_Vanguard"));
		Cfg.OpponentFactionId = FName(TEXT("Faction_IronCoalition"));
	}
	FlowSub->SetPendingMatchConfig(Cfg);
	RefreshDynamicLabels();
}

void UVantorShellRootWidget::OnCycleDifficultyClicked()
{
	if (!FlowSub.IsValid()) { return; }
	FVantorMatchSetupConfig Cfg = FlowSub->GetPendingMatchConfig();
	const int32 Next = (static_cast<int32>(Cfg.AIDifficulty) + 1) % 3;
	Cfg.AIDifficulty = static_cast<EVantorAIDifficulty>(Next);
	FlowSub->SetPendingMatchConfig(Cfg);
	RefreshDynamicLabels();
}

void UVantorShellRootWidget::OnCycleQualityClicked()
{
	if (!SettingsSub.IsValid() || !SettingsSub->GetSettings()) { return; }
	const int32 Next = (SettingsSub->GetSettings()->QualityTierIndex + 1) % 3;
	SettingsSub->SetQualityTierIndex(Next);
	if (UGameInstance* GI = GetGameInstance())
	{
		if (UVantorPlatformConfigSubsystem* Plat = GI->GetSubsystem<UVantorPlatformConfigSubsystem>())
		{
			Plat->SetQualityTier(static_cast<EVantorQualityTier>(Next));
		}
	}
	RefreshDynamicLabels();
}

void UVantorShellRootWidget::OnToggleCameraRotationClicked()
{
	if (!SettingsSub.IsValid() || !SettingsSub->GetSettings()) { return; }
	SettingsSub->SetCameraRotationEnabled(!SettingsSub->GetSettings()->Input.bAllowCameraRotation);
	RefreshDynamicLabels();
}

void UVantorShellRootWidget::OnToggleBatterySaverClicked()
{
	if (!SettingsSub.IsValid() || !SettingsSub->GetSettings()) { return; }
	const bool bNext = !SettingsSub->GetSettings()->bBatterySaver30FPS;
	SettingsSub->SetBatterySaver(bNext);
	if (UGameInstance* GI = GetGameInstance())
	{
		if (UVantorPlatformConfigSubsystem* Plat = GI->GetSubsystem<UVantorPlatformConfigSubsystem>())
		{
			Plat->SetBatterySaverEnabled(bNext);
		}
	}
	RefreshDynamicLabels();
}

void UVantorShellRootWidget::OnBackClicked()
{
	if (FlowSub.IsValid()) { FlowSub->NavigateBack(); }
}
