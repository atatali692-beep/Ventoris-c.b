# VANTORIS — Current Project State

- **Last Updated:** 2026-12-30
- **Active Stage:** **Stage 3 — 3D Battlefield Prototype, Custom Water Shader & Strategic RTS Camera**
- **Stage 3 Status:** **Implemented but NOT fully verified** *(C++ modules `VantorWorld` & `VantorInputCamera`, custom mobile HLSL water reference, Straitline Bay JSON spec, HISM prototype actor, and `validate_stage3.py` BFS/math checks PASS; **UE5 UBT compilation, shader compile, HISM rendering, and Android device touch tests have NOT been executed yet**).*
- **Last Structurally & Mathematically Validated:** **Stages 1, 2, and 3** (`validate_stage1.py`, `validate_stage2.py`, `validate_stage3.py` all PASS).
- **Last Fully Verified Stage:** **Stage 0 — Planning & Engineering Plan**.
- **Engine Baseline:** Unreal Engine **5.6.x** (pinned). **5 UE modules:** `VantorCore`, `VantorPlatform`, `VantorUI`, `VantorWorld`, `VantorInputCamera`.
- **Policy:** Public repo + strict **$0 / free-only** assets & tools (`TD-013`, `ASSET_LICENSES.md`).

## Stage 3 Verified Architecture Metrics
- **Straitline Bay Grid (`120×90` @ 10m = 10,800 cells, ~86 KB RAM):** `FlatLand`: 6,852 · `DeepWater (-18m)`: 1,219 · `ShallowWater (-5m)`: 672 · `CoastBeach`: 392 · `CliffImpassable`: 760 · `HighGround`: 423 · `Forest`: 308 · `Bridge (+8m clearance)`: 174 · `OreCells`: 161.
- **BFS Verified:** Ground West→East crossing across twin bridges, Warship North→South strait, Submarine deep trench North→South, 2×2 coastal shipyard anchor `(47,30)`.
- **Water:** `Single Layer Water` disabled; custom `Shaders/VantorMobileWater.hlsl` wave constants synced exactly with `AVantorWaterSurfaceActor::SampleWaveHeightCm()`.
- **Camera:** Fixed angled default (`-52°` pitch, `0°` yaw), bounds clamped, 1:1 minimap UV jump, optional rotation gated by `UVantorSettingsSubsystem` (`TD-007`).

## Free GitHub-Hosted CI Status (Updated 2026-12-30)
- **Workflow (`v0.3.7-ci-dotnet-x64`):** `.github/workflows/ue5-android-ci.yml` targets **free `ubuntu-latest` ONLY** (zero `self-hosted`, **NO `docker pull` for `dev-5.6`**, **NO `Setup.sh` execution**, **NO engine/APK build**).
- **Latest Verified Run (`52884176373`, job `163720078685`, commit `cfcbca1`, event `push`):**
  - `Validate Project Structure & Math (Python Only)`: **`success`**.
  - **DotNet fix verified:** `arch=x86_64`, `selected=.../DotNet/8.0.300/linux-x64/dotnet`.
  - **`UBT ValidatePlatforms -AllPlatforms` (`rc=0`) — REAL OUTPUT:**
    - **`Android: VALID`** · **`Linux: VALID`** · **`LinuxArm64: VALID`**
    - `Win64: INVALID` · `Mac: INVALID` · `IOS: INVALID` · `TVOS: INVALID` · `VisionOS: INVALID`
  - **Still stopped at our guard (no engine/APK build run):** `Official dev-slim-5.6 lacks precompiled Android target binaries (Engine/Binaries/Android).`
  - **Manifest proof (NO `dev-5.6` pull):** `dev-5.6` (`26.62 GB`, 31 layers) adds only `DebugSymbols` + `TemplatesAndSamples` (`+7.41 GB`) over `dev-slim-5.6` (`19.22 GB`, 29 layers).
  - **`dev-slim-5.6` contents:** `installed_build=yes [UE_5.6]`, `engine_source=yes`, `binaries_android=no`, `platforms_android=yes`, `editor_cmd=yes`, `linux_android_bins=1 [Android,]` (17 host-side `.so`/`.modules` files), `ubt_dll=yes`, `ue_size=46G`, `setup_sh=no`, `gpf_sh=no`, `commit_gitdeps_xml=no`, `setup_android_sh=no`.
  - **Official UE 5.6 `Android_SDK.json`:** `MainVersion=r27c` (`27.2.12479018`), `MinVersion=r25b`, `MaxVersion=r29`, `AutoSDKDirectory=-28`, `platforms=android-34`, `build-tools=35.0.1`, `cmake=3.22.1`.
- **Honest Distinction:** `##PlatformValidate: Android VALID` proves **UE 5.6 UBT accepts our Android SDK/NDK/JDK toolchain** — it does **NOT** yet prove `Engine/Binaries/Android` or `Engine/Intermediate/Build/Android` exists or that packaging succeeds without compiling engine targets.
- **APK Status:** **NO APK generated yet** — awaiting user decision whether to run one fast read-only check on `Engine/Intermediate/Build/Android` + `UnrealBuildTool VANTORIS Android` dry-check/action-count (no full engine build) or move to a local UE 5.6 PC build node.

## Next Approved Stage (DO NOT Start Without User Approval)
- **Stage 4 — RTS Unit Selection, Touch Conflict-Prevention Router & Command Execution Bus**
