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
- **Workflow (`v0.3.7-ci-dotnet-x64`):** `.github/workflows/ue5-android-ci.yml` targets **free `ubuntu-latest` ONLY** (zero `self-hosted`, **NO `docker pull` for `dev-5.6`**, **NO `Setup.sh` execution**, **NO engine/APK build**). Run **`52881322846`** (`163710601943`) confirmed `Setup.sh=no`, `Commit.gitdeps.xml=no`, `SetupAndroid.sh=no`, `Engine/Binaries/Linux/Android/` holds 17 host-side Linux `.so`/`.modules` files, and `UBT ValidatePlatforms` failed to start due to picking `linux-arm64/dotnet` (`Exec format error`). Fixed locally to select `linux-x64/dotnet` via `uname -m` and emit exit code + all/Android lines (pending push).
- **Latest Verified Run (`52876531786`, job `163694802166`, commit `26dfa03`, event `push`):**
  - `Validate Project Structure & Math (Python Only)`: **`success`**.
  - **Manifest & OCI Config Proof (NO `docker pull` of `dev-5.6`!):**
    - `dev-slim-5.6`: `compressed=19.22 GB`, `layers=29`, `hist_entries=50`, `android_env=[]`, `kw_hits=[]`.
    - `dev-5.6` (NOT pulled): `compressed=26.62 GB`, `layers=31`, `hist_entries=52`, `android_env=[]`.
    - **Layer diff:** `shared=23 (19.22 GB)` (100% of `dev-slim-5.6` bytes), `only_in_dev=7 (7.41 GB)`, `only_in_slim=5 (0.00 GB)`.
    - **Exact 2 extra build steps in `dev-5.6`:** `COPY .../Components/DebugSymbols` and `COPY .../Components/TemplatesAndSamples` — **proves `dev-5.6` adds NO Android target binaries**; pulling it would waste disk/time.
  - **`dev-slim-5.6` Live Probe (Step 5):** `installed_build=yes [UE_5.6]`, `engine_source=yes`, `binaries_android=no`, `platforms_android=yes`, `editor_cmd=yes`, `linux_android_bins=1 [Android,]`, `ubt_dll=yes`, **`ue_size=46G`**.
  - **Official UE 5.6 `Android_SDK.json` (Step 5):** `MainVersion=r27c` (`27.2.12479018`), `MinVersion=r25b`, `MaxVersion=r29`, `AutoSDKDirectory=-28`, `platforms=android-34`, `build-tools=35.0.1`, `cmake=3.22.1`.
  - **Step 7 (`UBT ValidatePlatforms`):** `no-android-line` (1s), then **`failure`**: `Official dev-slim-5.6 lacks precompiled Android target binaries (Engine/Binaries/Android).`
- **Conclusive Engineering Verdict:** Official Epic Games GHCR images (`dev-slim-5.6` AND `dev-5.6`) **do NOT provide precompiled Android target binaries (`Engine/Binaries/Android`)**. Do NOT pull `dev-5.6` and do NOT attempt a full UE5 engine source build on free `4-vCPU / 16 GB RAM` runners.
- **APK Status:** **NO APK generated yet** — awaiting user decision on next UE 5.6 packaging path (zero-cost local PC / self-hosted UE 5.6 PC with `SetupAndroid`, or approved cloud/build-node alternative).

## Next Approved Stage (DO NOT Start Without User Approval)
- **Stage 4 — RTS Unit Selection, Touch Conflict-Prevention Router & Command Execution Bus**
