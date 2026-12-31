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

1. **`GHCR_PAT` & Epic linkage VERIFIED in run `52869200780` (`24b8e5d`):** Step 2 (`docker login ghcr.io` + `docker manifest inspect dev-slim-5.6`) **SUCCEEDED in 3 seconds**, and Step 3 (`>= 70 GB` disk check) **SUCCEEDED**.
2. **Current Blocker — `docker pull` failed after 2m10s (`job 163674693204`):** Most commonly caused by exhausting disk space during layer extraction (compressed + extracted layers simultaneously) or a mid-transfer registry EOF/timeout. Workflow **`v0.3.3-ci-pull-diag`** expands safe cleanup, moves Docker `data-root` to `/mnt/docker` if `/mnt` is a larger separate disk, and surfaces compressed image size + disk layout + exact `docker pull` error tail inside public GitHub annotations (since raw logs return HTTP `403` without auth).
3. **Critical Unverified Risk (`Engine/Binaries/Android`):** Official `dev-slim-5.6` GHCR images primarily target **Linux x64** editor/server builds and **may NOT ship precompiled Android target binaries** (`Engine/Binaries/Android`). Step 5 & Step 7 probe this explicitly and fail honestly rather than pretending success.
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
