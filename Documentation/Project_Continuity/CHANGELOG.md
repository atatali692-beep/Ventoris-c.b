# VANTORIS — Changelog

All notable project changes are recorded chronologically here (newest first).

## [0.3.8-ci-option-a-probe] — 2026-12-30 — Conclusive Proof: Zero Android Target Binaries or Intermediates in `dev-slim-5.6`
**Status:** **Executed & verified** (`run 52887087510` / `job 163729908863`, commit `7f96acd`) — **NO engine/APK build; NO APK produced yet**.
- Read-only `dev-slim-5.6` probe (`UE 5.6.1`, `Changelist 44394996`, `CompatibleChangelist 43139311`, `IsPromotedBuild: 1`):
  - `Engine/Binaries/Android=no`, `Engine/Intermediate/Build/Android=no` (`0` files).
  - `Engine/Intermediate/Build/*` = `[BuildRules, Linux, SourceFileCache.bin]` (Linux host only).
  - `Engine/Plugins/**/Binaries/Android=0`, `Engine/Plugins/**/Intermediate/Build/Android=0`, `plugins_android_files=0`, `Engine/Build/Receipts/*Android*=0`, `Engine/Platforms/Android=52K` (`[Plugins,]`).
- `UBT ValidatePlatforms -AllPlatforms` (`rc=0`) confirmed `Android: VALID`, `Linux: VALID`, `LinuxArm64: VALID`; `UBT QueryTargets` (`rc=0`) reported `targets=10`.
- `BuildMode.cs` scan confirmed `-SkipBuild` and `-WriteOutdatedActions=`; dry-check skipped safely (could not prove return-before-`ExecuteActionsAsync`, zero compile risk). Zero VANTORIS project files modified.

## [0.3.7-ci-dotnet-x64] — 2026-12-30 — Verified `UBT ValidatePlatforms` (`Android VALID`, `rc=0`)
**Status:** **Executed & verified** (`run 52884176373` / `job 163720078685`, commit `cfcbca1`) — **NO engine/APK build; NO APK produced yet**.
- Confirmed `arch=x86_64`, selected `Engine/Binaries/ThirdParty/DotNet/8.0.300/linux-x64/dotnet`.
- `UnrealBuildTool -Mode=ValidatePlatforms -AllPlatforms` exited **`0`**: **`Android VALID`**, **`Linux VALID`**, **`LinuxArm64 VALID`**; `Win64`/`Mac`/`IOS`/`TVOS`/`VisionOS` **`INVALID`**.
- Step 7 stopped at our guard because `Engine/Binaries/Android` does not exist in `dev-slim-5.6` (`Android VALID` validates SDK/NDK/JDK, NOT precompiled Android engine binaries). Zero VANTORIS project files modified.

## [0.3.6-ci-setup-probe] — 2026-12-30 — Read-Only Probe for `Setup.sh` / `Engine/Binaries/Linux/Android`
**Status:** **Executed (`run 52881322846` / `job 163710601943`)** — confirmed `setup_sh=no`, `gpf_sh=no`, `commit_gitdeps_xml=no`, `setup_android_sh=no`, `engine_binaries_dirs=[DotNET,Linux,ThirdParty,]`, 17 host-side files in `Engine/Binaries/Linux/Android/`, and `linux-arm64/dotnet` `Exec format error`. Superseded by `0.3.7-ci-dotnet-x64`.

## [0.3.5-ci-dev-manifest] — 2026-12-30 — Conclusive `dev-5.6` Manifest/OCI Proof & `dev-slim-5.6` Probe
**Status:** **Executed & verified** (`run 52876531786` / `job 163694802166`, commit `26dfa03`) — **`dev-5.6` NOT pulled; NO APK produced yet**.

### Verified Results
- **`dev-5.6` vs `dev-slim-5.6` (manifest & OCI config only — ZERO layers pulled for `dev-5.6`):** `dev-slim-5.6` = `19.22 GB` / 29 layers / 50 history entries; `dev-5.6` = `26.62 GB` / 31 layers / 52 history entries. Shared = 23 layers (`19.22 GB`), `only_in_dev` = 7 layers (`7.41 GB`), `only_in_slim` = 5 layers (`0.00 GB`). Extra 2 steps in `dev-5.6` copy **ONLY** `Components/DebugSymbols` and `Components/TemplatesAndSamples`. Both have `android_env=[]`.
- **`dev-slim-5.6` probe:** `installed_build=yes [UE_5.6]`, `engine_source=yes`, `binaries_android=no`, `platforms_android=yes`, `editor_cmd=yes`, `linux_android_bins=1 [Android,]`, `ubt_dll=yes`, `ue_size=46G`.
- **Official `Android_SDK.json`:** `MainVersion=r27c` (`27.2.12479018`), `MinVersion=r25b`, `MaxVersion=r29`, `AutoSDKDirectory=-28`, `platforms=android-34`, `build-tools=35.0.1`, `cmake=3.22.1`.
- **`UBT ValidatePlatforms (Android)`:** `no-android-line`, followed by honest failure because `Engine/Binaries/Android` is absent.

### Changed
- Added **manifest-only** inspection of `ghcr.io/epicgames/unreal-engine:dev-5.6` in Step 2 of `.github/workflows/ue5-android-ci.yml` (**zero `docker pull` for `dev-5.6`**).
- Kept `dev-slim-5.6` diagnostic probe (`InstalledBuild.txt`, `Android_SDK.json`, `UnrealBuildTool -Mode=ValidatePlatforms -AllPlatforms`).
- Updated `CURRENT_PROJECT_STATE.md`, `KNOWN_ISSUES.md` (`KI-008`), `BUILD_AND_TEST_GUIDE.md`, and `AI_HANDOFF.md`. Zero VANTORIS project files changed; workflow untouched after run.

## [0.3.4-ci-ubt-probe] — 2026-12-30 — Confirmed `dev-slim-5.6` Pull Success & Missing `Engine/Binaries/Android`
**Status:** Root blocker confirmed by real GitHub Actions run (`52872085576`); superseded locally by `0.3.5-ci-dev-manifest`.

### Verified Evidence (`run 52872085576` / `job 163679878503`, commit `01fab1f`)
- **`active_free=122GB`** after cleanup (`root_free=122GB`, `same_dev=yes`, `/var/lib/docker`).
- **`docker pull ghcr.io/epicgames/unreal-engine:dev-slim-5.6` (`19.22 GB` compressed, 29 layers) SUCCEEDED in 7m41s.**
- **OpenJDK 17 + Android SDK 34/35 + Build-Tools `35.0.1` + NDK `r27c` + platform-tools `r37.0.3` SUCCEEDED in 50s (`53 GB` still free of `145G`).**
- **Step 7 failed honestly (0s):** `Official image lacks precompiled Android target binaries (Engine/Binaries/Android).`

### Changed
- Upgraded Steps 5 & 7 in `.github/workflows/ue5-android-ci.yml` to report `installed_build`, `engine_source`, `linux_android_bins`, `ue_size`, `Android_SDK.json`, and `UnrealBuildTool -Mode=ValidatePlatforms -AllPlatforms` via public `::notice::` annotations while still refusing full UE5 engine source builds.
- Updated `CURRENT_PROJECT_STATE.md`, `KNOWN_ISSUES.md` (`KI-008`), `BUILD_AND_TEST_GUIDE.md`, and `AI_HANDOFF.md`.

## [0.3.3-ci-pull-diag] — 2026-12-30 — Verify GHCR Auth Success & Diagnose `docker pull` Failure
**Status:** Executed in run `52872085576` (pull & Android SDK succeeded; confirmed missing `Engine/Binaries/Android` — superseded by `0.3.4-ci-ubt-probe`).

### Verified Evidence (`run 52869200780` / `job 163674693204`, commit `24b8e5d`)
- **`GHCR_PAT`, `docker login ghcr.io`, and `docker manifest inspect dev-slim-5.6` PASSED (3s).**
- Runner disk cleanup (`>= 70 GB`) PASSED (2m00s).
- `docker pull ghcr.io/epicgames/unreal-engine:dev-slim-5.6` **FAILED after 2m10s** (`exit 1`); exact stderr hidden behind HTTP `403` on unauthenticated GitHub log API.

### Changed
- Updated `.github/workflows/ue5-android-ci.yml`: emits compressed manifest size + `/` vs `/mnt` free space via `::notice::`, expands safe runner cleanup, relocates Docker `data-root` to `/mnt/docker` only when `/mnt` is a larger separate filesystem, and forwards exact `docker pull` failure tail + post-failure `df -h` via `::error::` annotation.
- Updated `CURRENT_PROJECT_STATE.md`, `KNOWN_ISSUES.md` (`KI-008`), `BUILD_AND_TEST_GUIDE.md`, and `AI_HANDOFF.md`.

## [0.3.2-ci-push-fix] — 2026-12-30 — Enable Build & Package Job on Push & Harden GHCR Auth Check
**Status:** Executed in run `52869200780` (auth & cleanup succeeded; `docker pull` failed — superseded by `0.3.3-ci-pull-diag`).

### Root Cause Diagnosed
- GitHub Actions run **`52868125378`** (event `push`, commit `ba7e1b4`) succeeded in `validate-foundation` (Python only) but **skipped** `build-android-apk-hosted` because its `if:` condition only matched `workflow_dispatch` (`inputs.attempt_apk_build == true`).
- User confirmed Epic Games linkage and Repository Secret `GHCR_PAT` (`read:packages`, `write:packages`) are already configured.

### Changed
- Updated `.github/workflows/ue5-android-ci.yml` so `build-android-apk-hosted` runs on **`push`** (`main`, `stage/**`) AND **`workflow_dispatch`** (never on untrusted `pull_request`), gated by `needs: validate-foundation`.
- Added `concurrency` (`cancel-in-progress: true`) and safe fallback defaults for all `inputs.*` expressions (`dev-slim-5.6`, `Development`) so `push` events never evaluate empty strings.
- Scoped `GHCR_PAT` strictly to Step 2 (`env:`) with `set +x`, `printf '%s\n' ... | docker login ghcr.io -u "${{ github.repository_owner }}" --password-stdin`, fast `docker manifest inspect` before disk cleanup, and `docker logout ghcr.io` immediately after image pull or failure.
- Updated `CURRENT_PROJECT_STATE.md`, `KNOWN_ISSUES.md` (`KI-008`), `BUILD_AND_TEST_GUIDE.md`, and `AI_HANDOFF.md`.

## [0.3.1-ci-hosted] — 2026-12-30 — Free GitHub-Hosted Ubuntu CI Probe & APK Pipeline
**Status:** Superseded by `0.3.2-ci-push-fix` (run `52868125378` passed Python check and skipped build job).

### Changed
- Rewrote `.github/workflows/ue5-android-ci.yml` to run **exclusively on free `ubuntu-latest`** (removed `self-hosted`).
- Added live CPU/RAM/Disk probe, safe disk cleanup with `>= 70 GB` hard gate, Epic-linked `GHCR_PAT` verification, official `ghcr.io/epicgames/unreal-engine:dev-slim-5.6` pull + Android binary presence check, OpenJDK 17 + SDK 34/35 + NDK `r27c` install, ephemeral `bEnableBundle=False`/`bPackageDataInsideApk=True` override (zero core repo edits), strict APK validation (`>= 10 MB`, `unzip -tq`, `AndroidManifest.xml`, `lib/arm64-v8a/*.so`, SHA-256), and Artifact upload.
- Updated `BUILD_AND_TEST_GUIDE.md` and `KNOWN_ISSUES.md` (`KI-008`) with exact official size/auth findings and free alternatives.

## [0.3.0-stage3] — 2026-12-30 — Stage 3: 3D Battlefield Prototype, Water Shader & RTS Camera
**Status:** Implemented but not fully verified (`validate_stage1.py`, `validate_stage2.py`, and `validate_stage3.py` BFS/math checks PASS; UE5 compile, rendering, and Android device touch tests pending UE5 environment).

### Added
- `VantorWorld`: `VantorWorldTypes.h` (8-byte cell record), `VantorMinimapMath.h` (1:1 World↔Grid↔Minimap UV transforms), `UVantorTerrainGridSubsystem` (Straitline Bay 120×90 generator + multi-domain passability + coastal shipyard validation), `AVantorWaterSurfaceActor` (CPU-synced Gerstner waves, zero `Single Layer Water` dependency), `AVantorBattlefieldProtoActor` (HISM low-draw-call prototype visualizer).
- `VantorInputCamera`: `VantorCameraTypes.h` (`TD-007` fixed yaw default + optional rotation), `AVantorRTSCameraPawn` (clamped bounds, minimap jump, screen-to-ground raycast), `UVantorTouchCameraComponent` (UI capture lockout & drag slop).
- `Shaders/VantorMobileWater.hlsl` & `Data/Maps/straitline_bay_spec.json`.
- `Scripts/validate_stage3.py` (BFS topology, wave sync, UV round-trip & policy checks) integrated into `.github/workflows/ue5-android-ci.yml`.

### Changed
- Registered `VantorWorld` and `VantorInputCamera` in `VANTORIS.uproject`, `VANTORIS.Target.cs`, and `VANTORISEditor.Target.cs`.

## [0.2.0-stage2] — 2026-12-30 — Stage 2: Visual Identity, UI Design System & Game Shell
**Status:** Implemented but not fully verified (`validate_stage1.py` and `validate_stage2.py` pass; UE5 compile, 3D menu `.umap`, OFL font import, and device test pending UE5 environment).

### Added
- `VantorCore`: `VantorSaveTypes.h`, `VantorMatchConfigTypes.h`, `UVantorLocalIdentitySubsystem` (offline `IVantorIdentityProvider` via `USaveGame`), `UVantorSettingsSubsystem` (device settings persistence).
- `VantorPlatform`: `SetBatterySaverEnabled(bool)` FPS cap support in `UVantorPlatformConfigSubsystem`.
- `VantorUI`: `VantorUI.Build.cs`, `VantorUIModule.cpp`, `VantorUITheme.h`, `VantorUIFlowTypes.h`, `UVantorUIFlowSubsystem` (navigation stack + honest `bBattlefieldGameplayImplemented = false` launch gate), `AVantorMenuGameMode`, programmatic `UVantorShellRootWidget` (9 screens, 56dp minimum mobile touch targets).
- `Data/Factions/factions_v1.json` (2 distinct launch factions) and `Data/Maps/maps_v1.json` (2 coastal combined-arms maps with submarine depth).
- `Scripts/validate_stage2.py` integrated into `.github/workflows/ue5-android-ci.yml`.
- Planned free **SIL OFL** font entries logged in `ASSET_LICENSES.md`.

### Changed
- Registered `VantorUI` in `VANTORIS.uproject`, `Source/VANTORIS.Target.cs`, and `Source/VANTORISEditor.Target.cs`.
- Bound `GlobalDefaultGameMode=/Script/VantorUI.VantorMenuGameMode` in `Config/DefaultEngine.ini`.

## [0.1.1-stage1] — 2026-12-30 — Stage 1 Closure & Free-Only Policy
**Status:** Closed structurally (Implemented but not fully verified — UE5 compile/APK pending free UE5 environment).

### Removed (Approved Cleanup)
- Deleted all legacy React/Vite starter template files (`package.json`, `bun.lock`, `index.html`, `vite.config.ts`, `tsconfig.json`, `metadata.json`, `.env.example`, `src/`, `node_modules/`). Workspace is now a 100% pure UE 5.6.x project.

### Added / Updated
- Added `Documentation/Project_Continuity/ASSET_LICENSES.md` enforcing strict **$0 / free-only policy** and **public-repo redistribution rules** (only CC0/CC-BY/MIT/Apache-2.0/OFL committed publicly; Fab Standard License raw assets excluded from public repo).
- Updated `.gitignore`, `Scripts/validate_stage1.py` (now enforces `ASSET_LICENSES.md` + verifies zero React/Vite leftovers), and continuity docs to close Stage 1 and prepare Stage 2.

## [0.1.0-stage1] — 2026-12-30 — Stage 1: Foundation, Continuity Docs & CI Pipeline
**Status:** Implemented but not fully verified (no UE 5.6 runner attached yet).

### Added
- Restored `Documentation/Project_Continuity/VANTORIS_MASTER_DEVELOPMENT_PROMPT.md` verbatim from commit `3b91ff39e5e137ce90325b17334c902de87942db` (1,788 lines, SHA-256 verified).
- Created all 14 mandatory project continuity documents under `Documentation/Project_Continuity/`, including `AI_HANDOFF.md`.
- Created greenfield Unreal Engine 5.6.x project descriptor `VANTORIS.uproject` with lean Android-safe plugin configuration.
- Created `Source/VANTORIS.Target.cs` and `Source/VANTORISEditor.Target.cs`.
- Created minimal C++ modules `VantorCore` (`IVantorIdentityProvider`, `FVantorCommand`, `UVantorCommandSubsystem`, `UVantorProfileSubsystem`, `UVantorGameInstance`, core types/faction enum) and `VantorPlatform` (`EVantorQualityTier`, `UVantorPlatformConfigSubsystem`).
- Created Android-first config files: `Config/DefaultEngine.ini`, `Config/DefaultGame.ini`, `Config/DefaultInput.ini`, `Config/DefaultScalability.ini` (Landscape mandatory, Vulkan + ES 3.2, ASTC, `arm64-v8a`, Nanite/Lumen/VSM disabled for Android).
- Created `.gitattributes` (Git LFS rules) and updated `.gitignore` for UE5 + Android artifacts (preserving existing ignores).
- Created `.github/workflows/ue5-android-ci.yml` (automatic free-runner config check + manual `workflow_dispatch` self-hosted UE5 Android build job).
- Created `Scripts/validate_stage1.py` (structural/JSON/INI/docs validator executed locally).

### Notes / Unchanged
- Legacy React/Vite starter template files (`package.json`, `bun.lock`, `index.html`, `vite.config.ts`, `tsconfig.json`, `metadata.json`, `.env.example`, `src/`) intentionally left untouched pending explicit user confirmation to remove.
- GitHub repo `atatali692-beep/Ventoris-c.b` flagged as **public** — must be made **Private** before adding any Fab assets.

## [0.0.1-stage0] — 2026-12-30 — Stage 0: Engineering Plan & Approvals
**Status:** Completed and verified.
- Completed technical feasibility study, architecture, UI/UX plan, 16-stage roadmap, and verified UE 5.6 Android requirements & GitHub repo status.
- Recorded user's 6 explicit approvals for Stage 1.
