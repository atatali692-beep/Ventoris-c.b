# VANTORIS — Build, Test & Runner Guide

## 1. Local Validation (Works Everywhere — No UE5 Needed)

Run the lightweight Stage 1 structural validator using Python 3:
```bash
python3 Scripts/validate_stage1.py
```
This validates:
- `VANTORIS.uproject` JSON syntax, engine association (`5.6`), module declarations
- All 14 mandatory `Documentation/Project_Continuity/` files + `VANTORIS_MASTER_DEVELOPMENT_PROMPT.md`
- Required `Source/` files, Target.cs / Build.cs files, and Android INI keys
- Absence of forbidden secrets or oversized uncompressed placeholder binaries

*Note: This validator does NOT compile C++ or test Unreal Engine APIs.*

## 2. UE 5.6.x Android Toolchain Baseline (To Verify Against Installed Patch)

| Component | Target Version | Notes |
| :--- | :--- | :--- |
| **Unreal Engine** | **5.6.x** (Installed Build) | Run `Engine/Extras/Android/SetupAndroid` first and pin exact patch version here |
| **Android NDK** | **r27c** (`27.2.12479018`) | Verify 16 KB ELF alignment on output `.so` (`llvm-readelf -l`) |
| **Java (JDK)** | **OpenJDK 17 or 21** (Android Studio JBR recommended) | Must match `JAVA_HOME` expected by the exact UE 5.6 patch's Gradle/AGP |
| **Compile SDK / Target SDK** | **API 34 min / API 35 recommended** | API 35 targets Android 15 (Google Play requirement) |
| **Min Install SDK** | **API 26** (Android 8.0) | Covers 64-bit Vulkan / ES 3.2 devices |
| **Build-Tools** | `35.0.1` (or `34.0.0` if required by patch) | Verify via `sdkmanager` |
| **ABI / Graphics / Textures** | `arm64-v8a` only · Vulkan + ES 3.2 · ASTC | Halves native `.so` bloat and shader cook time |
| **Env Vars** | `ANDROID_HOME`, `NDKROOT`, `JAVA_HOME` | Required by `RunUAT BuildCookRun` |

## 3. Build Infrastructure Options, Requirements & Cost Reality

| Option | Specs Needed | Cost Profile | Verdict |
| :--- | :--- | :--- | :--- |
| **Free GitHub-hosted `ubuntu-latest`** | 2–4 vCPU, 8–16 GB RAM, ~14 GB free SSD (max ~45 GB purged) | Free | **CANNOT build UE5.** Used **only** for `validate_stage1.py` config checks. |
| **Self-Hosted Local Windows PC** *(optional)* | 8+ core CPU, 32+ GB RAM, 250–500 GB NVMe | Hardware cost only (zero cloud fee) | Best zero-subscription option if available later. |
| **On-Demand Cloud VM Runner** (e.g., AWS/GCP/Hetzner Windows or Linux) | 8–16 vCPU, 32–64 GB RAM, 250–500 GB NVMe (persistent DDC!) | Billed **only** while VM runs (must auto-stop when idle!) | Recommended remote CI path once budget approved. |
| **Larger GitHub-Hosted / WarpBuild Runners** | 8–16 vCPU, 32–64 GB RAM, 150–300 GB SSD | Pay-per-minute (no persistent disk by default) | Higher cost unless caching strategy is strict. |

## 4. Packaging Commands (For Future UE5 Runner — NOT Yet Executed)

```bash
# Linux/macOS host example (use RunUAT.bat on Windows):
"$UE_ROOT/Engine/Build/BatchFiles/RunUAT.sh" BuildCookRun \
  -project="$PWD/VANTORIS.uproject" \
  -noP4 -platform=Android -cookflavor=ASTC -clientconfig=Development \
  -build -cook -stage -pak -archive -archivedirectory="$PWD/Build/Android" \
  -utf8output
```

Release Play Store `.aab` checklist:
1. Switch `-clientconfig=Shipping` and sign using keystore loaded from CI Secrets (never committed!).
2. Verify base module compressed download ≤ **200 MB** (split content with **Play Asset Delivery**).
3. Verify **16 KB page-size alignment** for every `.so` inside the `.aab`.
4. Confirm zero unauthorized Fab/third-party assets leaked if repo visibility changes.

## 5. CI Workflow Trigger Rules (Zero Waste)
- `.github/workflows/ue5-android-ci.yml`:
  - `validate-config` job runs automatically on push/PR (seconds, near-zero cost).
  - `build-android-ue5` job runs **ONLY** on manual `workflow_dispatch` targeting `[self-hosted, ue5-android]` so no accidental failing/paid UE5 jobs fire on ordinary commits.
