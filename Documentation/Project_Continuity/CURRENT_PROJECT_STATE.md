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
- **Workflow (`v0.3.3-ci-pull-diag`):** `.github/workflows/ue5-android-ci.yml` targets **free `ubuntu-latest` ONLY** (zero `self-hosted`).
- **Latest Verified Run (`52869200780`, job `163674693204`, commit `24b8e5d`, event `push`):**
  - `Validate Project Structure & Math (Python Only)`: **`success`**.
  - Step 1 (`Probe runner hardware`): **`success`**.
  - Step 2 (`GHCR_PAT` + `docker login ghcr.io` + `docker manifest inspect dev-slim-5.6`): **`success` (3s)** — **CONFIRMED** that `GHCR_PAT`, Epic Games linkage, and access to `ghcr.io/epicgames/unreal-engine:dev-slim-5.6` all work!
  - Step 3 (`Reclaim free disk space >= 70 GB`): **`success` (2m00s)**.
  - Step 4 (`docker pull ghcr.io/epicgames/unreal-engine:dev-slim-5.6`): **`failure` after 2m10s** (`exit code 1`). Raw logs return HTTP `403` without auth, so exact stderr was not yet visible.
  - Steps 5–9 (`Engine/Binaries/Android`, SDK/NDK, `RunUAT`, APK check, upload): **`skipped`**.
- **Fix Applied Locally (`v0.3.3-ci-pull-diag`, Pending Push):** Emit compressed manifest size, `/` vs `/mnt` free space, relocate Docker `data-root` to `/mnt/docker` if `/mnt` is a larger separate mount, expand safe cleanup, and capture `docker pull` stderr + post-failure `df -h` inside a public `::error::` annotation.
- **APK Status:** **NO APK generated yet** — push `v0.3.3-ci-pull-diag` to `main` to either succeed in pulling `dev-slim-5.6` or reveal the exact pull failure line via GitHub annotations.

## Next Approved Stage (DO NOT Start Without User Approval)
- **Stage 4 — RTS Unit Selection, Touch Conflict-Prevention Router & Command Execution Bus**
