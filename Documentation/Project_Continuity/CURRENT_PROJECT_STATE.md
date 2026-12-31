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
- **Workflow (`v0.3.2-ci-push-fix`):** `.github/workflows/ue5-android-ci.yml` targets **free `ubuntu-latest` ONLY** (zero `self-hosted`).
- **Previous Run Evidence (`52868125378`, commit `ba7e1b4`, event `push`):**
  - `Validate Project Structure & Math (Python Only)`: **`success`** (all 7 steps passed; NOT an Unreal build).
  - `Attempt Real UE 5.6 APK Build (Free ubuntu-latest)`: **`skipped`** (0 steps executed) due to the old `if: github.event_name == 'workflow_dispatch' && inputs.attempt_apk_build == true` gate.
- **Confirmed User Credentials:** Epic Games account is **already linked** to GitHub; PAT (`read:packages`, `write:packages`) is **already stored** under Repository Secret **`GHCR_PAT`** (cannot be read or tested directly from inside AI Studio).
- **Fix Applied Locally (Pending Push):** Job `build-android-apk-hosted` now triggers on **`push`** (`main`, `stage/**`) AND **`workflow_dispatch`**, depends on `needs: validate-foundation`, adds `concurrency` cancellation, safe `inputs.*` defaults (`dev-slim-5.6`, `Development`), least-privilege step-scoped `GHCR_PAT`, `set +x`, `--password-stdin`, fast `docker login` + `docker manifest inspect` before disk cleanup, and immediate `docker logout`.
- **APK Status:** **NO APK generated yet** — awaiting push of `v0.3.2-ci-push-fix` to `main` to observe real `GHCR_PAT` login, disk space, `Engine/Binaries/Android`, and `RunUAT` results on GitHub Actions.

## Next Approved Stage (DO NOT Start Without User Approval)
- **Stage 4 — RTS Unit Selection, Touch Conflict-Prevention Router & Command Execution Bus**
