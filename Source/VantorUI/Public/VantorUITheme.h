// Copyright VANTORIS. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"

/**
 * Unified military command-center UI design tokens for VANTORIS.
 * Centralizes colors, typography hints (SIL OFL fonts — planned/unbundled),
 * spacing, and mobile-first minimum touch targets.
 */
namespace VantorUITheme
{
	// Core palette — Gunmetal slate + high-contrast tactical accents
	inline const FLinearColor BackgroundDeep(0.031f, 0.047f, 0.067f, 0.96f);   // #080C11
	inline const FLinearColor PanelSurface(0.055f, 0.082f, 0.114f, 0.92f);     // #0E151D
	inline const FLinearColor PanelElevated(0.086f, 0.125f, 0.169f, 0.95f);    // #16202B
	inline const FLinearColor BorderHairline(0.220f, 0.302f, 0.388f, 0.65f);   // #384D63
	inline const FLinearColor TextPrimary(0.929f, 0.949f, 0.969f, 1.0f);       // #EDF2F7
	inline const FLinearColor TextMuted(0.580f, 0.639f, 0.722f, 1.0f);         // #94A3B8

	inline const FLinearColor AccentCyan(0.220f, 0.741f, 0.973f, 1.0f);        // #38BDF8 (Friendly / Naval / Selection)
	inline const FLinearColor AccentAmber(0.961f, 0.620f, 0.043f, 1.0f);       // #F59E0B (Credits / Power / Offline)
	inline const FLinearColor AccentCrimson(0.937f, 0.267f, 0.267f, 1.0f);     // #EF4444 (Enemy / Alert / Locked)
	inline const FLinearColor AccentEmerald(0.063f, 0.725f, 0.506f, 1.0f);     // #10B981 (Ready / Online-safe)

	// Mobile-first minimum touch ergonomics (scaled dp equivalent)
	constexpr float MinTouchTargetHeight = 56.0f;
	constexpr float PrimaryButtonHeight = 62.0f;
	constexpr float SidebarWidthPercentMin = 0.16f;
	constexpr float SidebarWidthPercentMax = 0.22f;
	constexpr float SidebarScrollCancelThreshold = 10.0f;

	// Planned SIL OFL font families (no binary TTFs bundled yet; logged in ASSET_LICENSES.md)
	inline const TCHAR* DisplayFontFamily = TEXT("Barlow Condensed");
	inline const TCHAR* BodyFontFamily = TEXT("Rajdhani");
	inline const TCHAR* MonoFontFamily = TEXT("JetBrains Mono");

	// Brand identity copy
	inline const TCHAR* BrandTitle = TEXT("VANTORIS");
	inline const TCHAR* BrandTagline = TEXT("COMMAND. BUILD. CONQUER.");
}
