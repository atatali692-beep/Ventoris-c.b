#!/usr/bin/env python3
"""
VANTORIS Stage 2 structural & data validator.
Runs Stage 1 checks + validates VantorUI module, Stage 2 C++ files,
profile/settings/match schemas, and data-driven faction/map JSON files.
Does NOT compile C++ or validate Unreal Engine APIs.
"""

from __future__ import annotations

import configparser
import json
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent

STAGE2_REQUIRED_FILES = [
    "Source/VantorCore/Public/VantorSaveTypes.h",
    "Source/VantorCore/Public/VantorMatchConfigTypes.h",
    "Source/VantorCore/Public/VantorLocalIdentitySubsystem.h",
    "Source/VantorCore/Private/VantorLocalIdentitySubsystem.cpp",
    "Source/VantorCore/Public/VantorSettingsSubsystem.h",
    "Source/VantorCore/Private/VantorSettingsSubsystem.cpp",
    "Source/VantorUI/VantorUI.Build.cs",
    "Source/VantorUI/Private/VantorUIModule.cpp",
    "Source/VantorUI/Public/VantorUITheme.h",
    "Source/VantorUI/Public/VantorUIFlowTypes.h",
    "Source/VantorUI/Public/VantorUIFlowSubsystem.h",
    "Source/VantorUI/Private/VantorUIFlowSubsystem.cpp",
    "Source/VantorUI/Public/VantorMenuGameMode.h",
    "Source/VantorUI/Private/VantorMenuGameMode.cpp",
    "Source/VantorUI/Public/VantorShellRootWidget.h",
    "Source/VantorUI/Private/VantorShellRootWidget.cpp",
    "Data/Factions/factions_v1.json",
    "Data/Maps/maps_v1.json",
]

FORBIDDEN_LEGACY_PATHS = [
    "package.json",
    "bun.lock",
    "index.html",
    "vite.config.ts",
    "tsconfig.json",
    "metadata.json",
    ".env.example",
    "src",
]


def main() -> int:
    errors: list[str] = []

    for rel in STAGE2_REQUIRED_FILES:
        if not (ROOT / rel).is_file():
            errors.append(f"Missing Stage 2 file: {rel}")

    for legacy in FORBIDDEN_LEGACY_PATHS:
        if (ROOT / legacy).exists():
            errors.append(f"Legacy React/Vite path should not exist: {legacy}")

    # Verify VantorUI registered in .uproject & Target.cs
    uproject = json.loads((ROOT / "VANTORIS.uproject").read_text(encoding="utf-8"))
    modules = {m["Name"] for m in uproject.get("Modules", [])}
    for mod in ("VantorCore", "VantorPlatform", "VantorUI"):
        if mod not in modules:
            errors.append(f"VANTORIS.uproject missing module: {mod}")
    for target in ("Source/VANTORIS.Target.cs", "Source/VANTORISEditor.Target.cs"):
        if "VantorUI" not in (ROOT / target).read_text(encoding="utf-8"):
            errors.append(f"{target} does not reference VantorUI")

    # Verify DefaultEngine.ini binds GlobalDefaultGameMode
    cfg = configparser.ConfigParser(interpolation=None, strict=False)
    cfg.read(ROOT / "Config" / "DefaultEngine.ini", encoding="utf-8")
    gm = cfg.get("/Script/EngineSettings.GameMapsSettings", "GlobalDefaultGameMode", fallback="")
    if gm != "/Script/VantorUI.VantorMenuGameMode":
        errors.append(f"Unexpected GlobalDefaultGameMode: {gm!r}")

    # Verify data-driven factions JSON (2 launch factions)
    factions = json.loads((ROOT / "Data/Factions/factions_v1.json").read_text(encoding="utf-8"))
    if len(factions.get("factions", [])) < 2:
        errors.append("Expected at least 2 launch factions in Data/Factions/factions_v1.json")
    for fac in factions.get("factions", []):
        for key in ("faction_id", "display_name", "primary_color_hex", "starting_mcv_id", "supports_naval_doctrine"):
            if key not in fac:
                errors.append(f"Faction entry missing required field {key!r}: {fac}")

    # Verify data-driven maps JSON (must include navigable sea & submarine depth)
    maps = json.loads((ROOT / "Data/Maps/maps_v1.json").read_text(encoding="utf-8"))
    if len(maps.get("maps", [])) < 1:
        errors.append("Expected at least 1 map in Data/Maps/maps_v1.json")
    if not any(m.get("has_navigable_sea") and m.get("has_submarine_depth") for m in maps.get("maps", [])):
        errors.append("At least one map must support navigable sea and submarine depth")

    # Ensure honest Stage 2 gameplay gate remains locked (do not fake launch!)
    flow_src = (ROOT / "Source/VantorUI/Public/VantorUIFlowSubsystem.h").read_text(encoding="utf-8")
    if "bBattlefieldGameplayImplemented = false;" not in flow_src:
        errors.append("Stage 2 honesty gate missing: bBattlefieldGameplayImplemented must remain false")

    if errors:
        print("STAGE 2 VALIDATION FAILED:")
        for e in errors:
            print(f"  - {e}")
        return 1

    print("STAGE 2 VALIDATION PASSED:")
    print(f"  - {len(STAGE2_REQUIRED_FILES)} Stage 2 source & data files present")
    print("  - VantorUI registered in VANTORIS.uproject and both Target.cs files")
    print("  - GlobalDefaultGameMode wired to AVantorMenuGameMode")
    print(f"  - {len(factions['factions'])} launch factions & {len(maps['maps'])} combined-arms maps validated")
    print("  - Honest gameplay gate verified (bBattlefieldGameplayImplemented = false)")
    print("NOTE: Unreal C++ compilation and Android APK/AAB packaging were NOT executed here.")
    return 0


if __name__ == "__main__":
    sys.exit(main())
