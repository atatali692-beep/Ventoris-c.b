# VANTORIS — Unity 6 Android POC (`Unity6_POC/`)

Self-contained, **non-destructive** Unity 6 (`6000.0.87f1`) Android RTS prototype created to verify whether a high-quality 3D RTS `.apk` can be built cleanly on **free GitHub Actions (`ubuntu-latest`)** via GameCI — without touching or deleting the existing Unreal Engine 5.6 project.

## What Is Included (Zero Binary Asset Dependency)
- **Straitline Bay 3D Coastal Battlefield (`VantorTerrainBuilder.cs`):** Procedural terrain mesh with vertex-color military satellite palette, winding central naval strait, twin steel-deck bridges, animated multi-wave translucent ocean, amber ore crystal clusters, and coastal trees.
- **Selectable & Movable Multi-Domain Units (`VantorUnit.cs`, `VantorUnitFactory.cs`):** Layered 3D Command Yards, Coastal Shipyards, Battle Tanks (`Ground`), Gunboats (`Naval`), and Recon Helicopters (`Air`, spinning rotor) for two factions (Vanguard Blue vs. Dominion Red).
- **Mobile Landscape RTS Camera (`VantorRTSCamera.cs`):** Angled `52°` tactical view, 1-finger drag pan (blocked over UI), 2-finger pinch zoom, bounds clamped, mouse/WASD fallback.
- **Red Alert 2 Inspired Command Sidebar (`VantorRTSController.cs`):** Large touch buttons (`Build Tank`, `Build Boat`, `Select All`, `Stop`, `Reset Cam`), live credits/FPS, selection ring, animated move pulse marker, and quick-jump mini-map zones.
- **Headless Android APK Builder (`Assets/Editor/VantorAndroidBuilder.cs`):** Outputs standalone `arm64-v8a` `IL2CPP` `.apk` (Landscape-locked, API `26–35`).

## Running on Free GitHub Actions
Workflow: `.github/workflows/unity6-android-poc.yml` (manual **`workflow_dispatch`**).
- Uses live-verified image: `unityci/editor:ubuntu-6000.0.87f1-android-4.0.0` (`6.48 GB` compressed).
- **First run (no secrets needed):** Pulls & verifies the Unity 6 Android Docker container cleanly on `ubuntu-latest`.
- **To compile the real `.apk`:** Add 3 free Unity Personal GitHub Secrets (`UNITY_LICENSE` XML from `Unity_lic.ulf`, `UNITY_EMAIL`, `UNITY_PASSWORD`) and run the workflow again with `verify_docker_only: false`.
