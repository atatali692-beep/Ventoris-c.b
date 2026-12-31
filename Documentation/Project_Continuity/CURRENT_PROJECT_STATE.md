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
- **Workflow (`v0.3.8-ci-option-a-probe`):** `.github/workflows/ue5-android-ci.yml` targets **free `ubuntu-latest` ONLY** (zero `self-hosted`, **NO `docker pull` for `dev-5.6`**, **NO `Setup.sh`**, **NO engine/APK build**).
- **Latest Verified Run (`52887087510`, job `163729908863`, commit `7f96acd`, event `push`):**
  - `Validate Project Structure & Math (Python Only)`: **`success`**.
  - **Conclusive Android Binary/Intermediate Probe (`dev-slim-5.6`, `UE 5.6.1`, `Changelist 44394996`, `CompatibleChangelist 43139311`, `IsPromotedBuild: 1`):**
    - `Engine/Binaries/Android`: **`no`** · `Engine/Intermediate/Build/Android`: **`no`** (`0` files).
    - `Engine/Intermediate/Build/*`: **`[BuildRules, Linux, SourceFileCache.bin]`** (**Linux host ONLY**).
    - `Engine/Plugins/**/Binaries/Android`: **`0`** · `Engine/Plugins/**/Intermediate/Build/Android`: **`0`** · `Engine/Plugins/**/Android/*` files: **`0`**.
    - `Engine/Build/Receipts/*Android*`: **`0`** · `Engine/Platforms/Android`: **`52K`** (`[Plugins,]` metadata only).
    - `Engine/Binaries/Linux/Android`: 17 host-side Linux x64 `.so`/`.modules` files only.
  - **UBT Probes (`8.0.300/linux-x64/dotnet` on `x86_64`):**
    - `UBT ValidatePlatforms -AllPlatforms` (`rc=0`): **`Android: VALID`**, `Linux: VALID`, `LinuxArm64: VALID` (others `INVALID`).
    - `UBT QueryTargets` (`rc=0`): **`targets=10`** (`Written /probe/vantoris_targets.json`).
    - `BuildMode.cs` scan confirmed `-SkipBuild` and `-WriteOutdatedActions=` exist; dry-check skipped safely (could not prove return-before-`ExecuteActionsAsync`, zero compile risk).
  - **Manifest proof (NO `dev-5.6` pull):** `dev-5.6` (`26.62 GB`, 31 layers) adds only `DebugSymbols` + `TemplatesAndSamples` (`+7.41 GB`) over `dev-slim-5.6` (`19.22 GB`, 29 layers).
  - **Official UE 5.6 `Android_SDK.json`:** `MainVersion=r27c` (`27.2.12479018`), `MinVersion=r25b`, `MaxVersion=r29`, `AutoSDKDirectory=-28`, `platforms=android-34`, `build-tools=35.0.1`, `cmake=3.22.1`.
- **Final Verdict:** **Neither `dev-slim-5.6` nor `dev-5.6` contains precompiled Android engine binaries, intermediates, plugin binaries, or receipts.** `ubuntu-latest` free runners cannot produce a real UE 5.6 APK without compiling UE5 from source (exceeds 4 vCPU / 16 GB RAM free runner limits).
- **APK Status:** **NO APK generated yet** — awaiting user approval to switch CI pull to manual-only (`workflow_dispatch`) and resume **Stage 4** (with APK packaging on a free local PC with UE 5.6 + `NDK r27c` + `android-34` + `build-tools 35.0.1` + `cmake 3.22.1`).

## Next Approved Stage (DO NOT Start Without User Approval)
- **Stage 4 — RTS Unit Selection, Touch Conflict-Prevention Router & Command Execution Bus**
