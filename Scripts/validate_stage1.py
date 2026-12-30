#!/usr/bin/env python3
"""
VANTORIS Stage 1 structural validator.
Verifies JSON, UE5 project descriptor, target/module files, Android INI settings,
and all 14 mandatory project continuity documents.
Does NOT compile C++ or validate Unreal Engine APIs.
"""

from __future__ import annotations

import configparser
import json
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent

REQUIRED_DOCS = [
    "MASTER_PROJECT_VISION.md",
    "MASTER_ARCHITECTURE.md",
    "DEVELOPMENT_ROADMAP.md",
    "CURRENT_PROJECT_STATE.md",
    "COMPLETED_STAGES.md",
    "PENDING_TASKS.md",
    "TECHNICAL_DECISIONS.md",
    "KNOWN_ISSUES.md",
    "BUILD_AND_TEST_GUIDE.md",
    "ASSET_PIPELINE.md",
    "PERFORMANCE_BASELINE.md",
    "FUTURE_MULTIPLAYER_ARCHITECTURE.md",
    "CHANGELOG.md",
    "AI_HANDOFF.md",
    "ASSET_LICENSES.md",
    "VANTORIS_MASTER_DEVELOPMENT_PROMPT.md",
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

REQUIRED_FILES = [
    "VANTORIS.uproject",
    "Source/VANTORIS.Target.cs",
    "Source/VANTORISEditor.Target.cs",
    "Source/VantorCore/VantorCore.Build.cs",
    "Source/VantorCore/Private/VantorCoreModule.cpp",
    "Source/VantorCore/Public/VantorCoreTypes.h",
    "Source/VantorCore/Public/IVantorIdentityProvider.h",
    "Source/VantorCore/Public/VantorCommandSubsystem.h",
    "Source/VantorCore/Private/VantorCommandSubsystem.cpp",
    "Source/VantorCore/Public/VantorGameInstance.h",
    "Source/VantorCore/Private/VantorGameInstance.cpp",
    "Source/VantorPlatform/VantorPlatform.Build.cs",
    "Source/VantorPlatform/Private/VantorPlatformModule.cpp",
    "Source/VantorPlatform/Public/VantorPlatformConfigSubsystem.h",
    "Source/VantorPlatform/Private/VantorPlatformConfigSubsystem.cpp",
    "Config/DefaultEngine.ini",
    "Config/DefaultGame.ini",
    "Config/DefaultInput.ini",
    "Config/DefaultScalability.ini",
    ".gitattributes",
    ".gitignore",
    ".github/workflows/ue5-android-ci.yml",
]


def fail(errors: list[str]) -> int:
    print("VALIDATION FAILED:")
    for err in errors:
        print(f"  - {err}")
    return 1


def main() -> int:
    errors: list[str] = []

    # 1. Required files check
    for rel in REQUIRED_FILES:
        if not (ROOT / rel).is_file():
            errors.append(f"Missing required file: {rel}")

    # 2. Continuity docs check
    docs_dir = ROOT / "Documentation" / "Project_Continuity"
    for doc in REQUIRED_DOCS:
        p = docs_dir / doc
        if not p.is_file() or p.stat().st_size == 0:
            errors.append(f"Missing or empty continuity doc: Documentation/Project_Continuity/{doc}")

    # 3. Validate VANTORIS.uproject JSON and UE 5.6 pin
    uproject_path = ROOT / "VANTORIS.uproject"
    if uproject_path.is_file():
        try:
            uproj = json.loads(uproject_path.read_text(encoding="utf-8"))
            if uproj.get("EngineAssociation") != "5.6":
                errors.append(f"EngineAssociation must be '5.6', got {uproj.get('EngineAssociation')!r}")
            module_names = {m.get("Name") for m in uproj.get("Modules", [])}
            for expected_mod in ("VantorCore", "VantorPlatform"):
                if expected_mod not in module_names:
                    errors.append(f"VANTORIS.uproject missing module: {expected_mod}")
            if "Android" not in uproj.get("TargetPlatforms", []):
                errors.append("VANTORIS.uproject TargetPlatforms must include 'Android'")
        except json.JSONDecodeError as exc:
            errors.append(f"Invalid JSON in VANTORIS.uproject: {exc}")

    # 4. Validate critical DefaultEngine.ini Android/mobile flags
    engine_ini_path = ROOT / "Config" / "DefaultEngine.ini"
    if engine_ini_path.is_file():
        cfg = configparser.ConfigParser(interpolation=None, strict=False)
        cfg.read(engine_ini_path, encoding="utf-8")

        checks = [
            ("/Script/Engine.RendererSettings", "r.Nanite", "False"),
            ("/Script/Engine.RendererSettings", "r.DynamicGlobalIlluminationMethod", "0"),
            ("/Script/Engine.RendererSettings", "r.Shadow.Virtual.Enable", "0"),
            ("/Script/AndroidRuntimeSettings.AndroidRuntimeSettings", "Orientation", "SensorLandscape"),
            ("/Script/AndroidRuntimeSettings.AndroidRuntimeSettings", "bSupportsVulkan", "True"),
            ("/Script/AndroidRuntimeSettings.AndroidRuntimeSettings", "bBuildForArm64", "True"),
            ("/Script/AndroidRuntimeSettings.AndroidRuntimeSettings", "bBuildForArmV7", "False"),
            ("/Script/AndroidRuntimeSettings.AndroidRuntimeSettings", "bMultiTargetFormat_ASTC", "True"),
            ("/Script/AndroidRuntimeSettings.AndroidRuntimeSettings", "bEnableBundle", "True"),
            ("/Script/AndroidRuntimeSettings.AndroidRuntimeSettings", "TargetSDKVersion", "35"),
        ]
        for section, key, expected in checks:
            if not cfg.has_section(section):
                errors.append(f"DefaultEngine.ini missing section [{section}]")
                continue
            actual = cfg.get(section, key, fallback=None)
            if actual is None:
                errors.append(f"DefaultEngine.ini missing {key} in [{section}]")
            elif actual.strip() != expected:
                errors.append(f"DefaultEngine.ini [{section}] {key}={actual!r} (expected {expected!r})")

    # 5. Ensure Target.cs pins Unreal5_6 include order
    for target in ("Source/VANTORIS.Target.cs", "Source/VANTORISEditor.Target.cs"):
        tp = ROOT / target
        if tp.is_file() and "EngineIncludeOrderVersion.Unreal5_6" not in tp.read_text(encoding="utf-8"):
            errors.append(f"{target} does not pin EngineIncludeOrderVersion.Unreal5_6")

    # 6. Ensure legacy React/Vite template files were removed
    for legacy in FORBIDDEN_LEGACY_PATHS:
        if (ROOT / legacy).exists():
            errors.append(f"Unexpected legacy web template path remains: {legacy}")

    if errors:
        return fail(errors)

    print("VALIDATION PASSED:")
    print(f"  - {len(REQUIRED_FILES)} required project/CI/config files present")
    print(f"  - {len(REQUIRED_DOCS)} continuity & license documents present and non-empty")
    print("  - VANTORIS.uproject valid (EngineAssociation=5.6, Android target)")
    print("  - DefaultEngine.ini Android/mobile guardrails verified")
    print("  - Target.cs files pinned to Unreal5_6 include order")
    print("  - Zero legacy React/Vite template files present")
    print("NOTE: C++ compilation, Unreal cooking, and APK packaging were NOT executed here.")
    return 0


if __name__ == "__main__":
    sys.exit(main())
