# VANTORIS — Build, Test & Free GitHub-Hosted CI Assessment

## 1. Local Validation (NOT an Unreal Build)
```bash
python3 Scripts/validate_stage1.py
python3 Scripts/validate_stage2.py
python3 Scripts/validate_stage3.py
```
These verify project structure, JSON schemas, INI flags, module registration, wave-constant sync, and Straitline Bay BFS topology. **They do NOT compile C++ or generate an APK.**

## 2. Free GitHub-Hosted Runner (`ubuntu-latest`) Feasibility Report (Verified 2026-12-30)

- **Workflow file:** `.github/workflows/ue5-android-ci.yml` — switched **100% to `runs-on: ubuntu-latest` (ZERO `self-hosted` runners!)**.
- **Public repo `ubuntu-latest` specs:** 4 vCPU, 16 GB RAM, 6-hour max job timeout; after purging `.NET`, `Haskell`, `Swift`, `CodeQL`, cached Android/Docker blobs, usable SSD space varies (probed live by Step 1 & Step 3; workflow aborts honestly if `< 70 GB`).
- **Official Epic Games UE 5.6 source options (NO unofficial mirrors, NO source compile on free runner):**
  1. **`ghcr.io/epicgames/unreal-engine:dev-slim-5.6`** *(official Epic GHCR)* — ~20–25 GB compressed download, ~45 GB extracted on disk. Requires a **free** Epic Games account linked to GitHub + **`GHCR_PAT` secret** (`read:packages` scope).
  2. **Official `Linux_Unreal_Engine_5.6.0.zip`** — ~25 GB download / ~43 GB extracted; requires interactive Epic browser auth (not suitable for unattended CI download).
  3. **Building UE 5.6 from source** — **rejected on free runner** (100–250 GB+ disk + exceeds timeout / 16 GB RAM OOM risk).
- **Android Toolchain installed cleanly in CI:** OpenJDK 17, Android SDK 34/35, Build-Tools `35.0.1`, NDK `r27c` (`27.2.12479018`).
- **Important Packaging Catch Found in Inspection:** `Config/DefaultEngine.ini` keeps `bEnableBundle=True` and `bPackageDataInsideApk=False` for Play Store `.aab` compliance. The CI workflow overrides both **only inside the ephemeral CI checkout** (no tracked repo edits) so `RunUAT` targets a standalone self-contained `.apk`.
- **Strict Real-APK Verification (Step 8):** Checks file exists, size ≥ 10 MB, `unzip -tq` integrity, `AndroidManifest.xml`, `lib/arm64-v8a/*.so`, prints SHA-256, and **fails honestly (`exit 1`)** if missing/invalid before uploading as Artifact.

## 3. Known Blockers & Honest Status (As of 2026-12-30)

1. **PROVEN FEASIBLE on free `ubuntu-latest` (run `52872085576`, `01fab1f`):** `GHCR_PAT`, `docker login`, cleanup (**`122 GB` free**), **`docker pull ghcr.io/epicgames/unreal-engine:dev-slim-5.6` (`19.22 GB` compressed, 7m41s)**, and **Android SDK 34/35 + NDK `r27c` + OpenJDK 17 (50s)** ALL **SUCCEEDED** with **`53 GB` still free** (`145G` total, `92G` used).
2. **CONFIRMED REAL BLOCKER (`Engine/Binaries/Android` missing):** Step 7 stopped honestly because official `ghcr.io/epicgames/unreal-engine:dev-slim-5.6` **does NOT ship precompiled `Engine/Binaries/Android`** (Epic publishes no Android-ready container image on GHCR). Building the full UE5 Android engine from source exceeds free 4-vCPU / 16 GB RAM runner limits.
3. **Conclusive Proof from Run `52876531786` (`26dfa03`, NO `docker pull` of `dev-5.6`):**
   - `dev-5.6` (`26.62 GB`, 31 layers, 52 history steps) shares **all `19.22 GB` (23 layers)** of `dev-slim-5.6`; its 2 extra steps (`+7.41 GB`, 7 layers) copy **ONLY** `Components/DebugSymbols` and `Components/TemplatesAndSamples` (`android_env=[]` in both). **Do NOT pull `dev-5.6`.**
   - `dev-slim-5.6` is `installed_build=yes [UE_5.6]` (`ue_size=46G`, `engine_source=yes`, `binaries_android=no`, `platforms_android=yes`, `linux_android_bins=1 [Android,]`).
   - Official UE 5.6 `Android_SDK.json`: `MainVersion=r27c` (`27.2.12479018`), `MinVersion=r25b`, `MaxVersion=r29`, `platforms=android-34`, `build-tools=35.0.1`, **`cmake=3.22.1`** (add `cmake;3.22.1` on future build machines).
   - **Run `52884176373` (`v0.3.7-ci-dotnet-x64`, `linux-x64` dotnet fix):** `UBT ValidatePlatforms -AllPlatforms` (`rc=0`) printed **`Android: VALID`**, `Linux: VALID`, `LinuxArm64: VALID` (others `INVALID`). This proves our Android SDK/NDK/JDK toolchain is accepted by UE 5.6 UBT — it does **NOT** prove `Engine/Binaries/Android` or `Engine/Intermediate/Build/Android` exists.
   - **Run `52887087510` (`v0.3.8-ci-option-a-probe`, `7f96acd`, conclusive):** `dev-slim-5.6` (`UE 5.6.1`, `CL 44394996`, `CompatibleCL 43139311`) has **`Engine/Binaries/Android=no`**, **`Engine/Intermediate/Build/Android=no`**, **`Engine/Intermediate/Build=[BuildRules, Linux, SourceFileCache.bin]`**, **`Plugins/**/Android=0` dirs/files**, **`Receipts/*Android*=0`**, and **`Engine/Platforms/Android=52K`** (metadata only). `UBT QueryTargets` passed (`rc=0`, `targets=10`); zero engine compile and zero APK build executed.
4. **Closest 100% Free Fallback (Zero Paid Servers):**
   - If `dev-slim-5.6` **lacks** Android binaries or disk `< 70 GB`, the **only** reliable **$0** ways to produce a genuine UE 5.6 APK are:
     - **Option A:** A free local Windows/Linux PC (friend/university/gaming PC) running free Unreal Engine 5.6 + `SetupAndroid`.
     - **Option B:** Check if an official UE **5.6 Android-capable** Epic GHCR tag exists for your linked account (e.g., `dev-5.6` if disk allows — never unofficial mirrors!).
     - **Option C (strategic honesty):** If building APK **exclusively on free GitHub Actions with zero PC forever** is mandatory, **Godot 4** (tiny ~100 MB Linux export templates) works natively on free `ubuntu-latest` in ~2 minutes — unlike UE5.

## 4. UE 5.6.x Android Baseline Versions
| Component | Version |
| :--- | :--- |
| Unreal Engine | `5.6.x` |
| Android NDK | `r27c` (`27.2.12479018`) |
| JDK | OpenJDK `17` *(verify vs. exact 5.6 patch)* |
| Compile / Target SDK | API `34` / API `35` |
| Min Install SDK | API `26` |
| Build-Tools | `35.0.1` |
| ABI / Texture / RHI | `arm64-v8a` · ASTC · Vulkan + ES 3.2 |
