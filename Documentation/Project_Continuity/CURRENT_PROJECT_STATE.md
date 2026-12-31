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
- **Workflow (`v0.3.5-ci-dev-manifest`):** `.github/workflows/ue5-android-ci.yml` targets **free `ubuntu-latest` ONLY** (zero `self-hosted`, **NO `docker pull` for `dev-5.6`**, **NO engine source build**).
- **Latest Verified Run (`52872085576`, job `163679878503`, commit `01fab1f`, event `push`):**
  - `Validate Project Structure & Math (Python Only)`: **`success`**.
  - Step 2 (`GHCR_PAT` + `docker login` + `docker manifest inspect dev-slim-5.6`): **`success` (4s)** — `compressed=19.22 GB, layers=29`.
  - Step 3 (`Disk cleanup`): **`success` (3m12s)** — **`active_free=122GB`** (`root_free=122GB`, `same_dev=yes`, `/var/lib/docker`).
  - Step 4 (`docker pull ghcr.io/epicgames/unreal-engine:dev-slim-5.6`): **`success` (7m41s)**.
  - Step 5 (`Image probe`): **`success` (10s)**.
  - Step 6 (`OpenJDK 17 + Android SDK 34/35 + Build-Tools 35.0.1 + NDK r27c + platform-tools r37.0.3`): **`success` (50s)** — **`53 GB` still free** (`145G` total, `92G` used).
  - Step 7 (`RunUAT`): **`failure` (0s)** — **`Official image lacks precompiled Android target binaries (Engine/Binaries/Android).`**
- **Prepared Locally (`v0.3.5-ci-dev-manifest`, Pending Push):**
  - Step 2 adds **manifest-only** inspection of `ghcr.io/epicgames/unreal-engine:dev-5.6` (**NO `docker pull`!**): compressed GB, layer count, layer digest diff vs `dev-slim-5.6`, and tiny OCI config JSON (`env`/`labels`/`history` keywords — zero image layers downloaded).
  - Step 5 keeps `dev-slim-5.6` probe and adds `InstalledBuild.txt` snippet, `Engine/Binaries/Linux/*Android*` sample, and wider `Android_SDK.json`.
  - Step 7 runs `UnrealBuildTool -Mode=ValidatePlatforms -AllPlatforms` and explicitly notes that Android SDK validity does **NOT** prove `Engine/Binaries/Android` exists.
- **APK Status:** **NO APK generated yet** — awaiting push & actual GitHub Actions run results for `v0.3.5-ci-dev-manifest` before any further pull decision.

## Next Approved Stage (DO NOT Start Without User Approval)
- **Stage 4 — RTS Unit Selection, Touch Conflict-Prevention Router & Command Execution Bus**
