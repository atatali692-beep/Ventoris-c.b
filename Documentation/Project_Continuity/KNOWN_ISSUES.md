# VANTORIS — Known Issues, Risks & Limitations

| ID | Severity | Area | Status | Description & Next Step |
| :--- | :---: | :--- | :--- | :--- |
| **KI-001** | **High** | Licensing / Public Repo | Managed by Policy | Repository `atatali692-beep/Ventoris-c.b` remains **`public`** per user decision. **Only CC0, CC-BY, MIT, Apache-2.0, OFL, and redistributable free assets may be committed.** Raw **Fab Standard License** assets (even free ones) MUST NOT be committed while public (log every external asset in `ASSET_LICENSES.md`). |
| **KI-002** | **High** | Build Verification | Blocked | No free UE 5.6.x installation or runner is attached yet. All C++ code and `.ini` settings are uncompiled/unverified inside UnrealBuildTool. No paid cloud runner authorized. |
| **KI-003** | **High** | Binary Asset Workflow | Structural Limit | Without Unreal Editor / PC access, AI Studio cannot author binary `.uasset`/`.umap` files (Blueprints, AnimBP, Materials, Landscapes, Niagara, Widget visual trees). Requires free local Unreal Editor access or headless Python commandlets. |
| **KI-004** | **Medium** | Repo Hygiene | **Resolved** | All legacy React/Vite starter template files removed on 2026-12-30 after explicit user approval. |
| **KI-005** | **Medium** | Android 16 KB Page Size | Unverified | Google Play requires 16 KB ELF page-size alignment for Android 15+ native `.so` libraries starting **Feb 1, 2027**. UE 5.6 uses NDK r27 as baseline; verify generated `.aab` with `readelf`/`zipalign` during first real build. |
| **KI-006** | **Medium** | Master Prompt on HEAD | Resolved Locally | Commit `0317fa3` removed `VANTORIS_MASTER_DEVELOPMENT_PROMPT (1).md` from `main`. Restored verbatim into `Documentation/Project_Continuity/VANTORIS_MASTER_DEVELOPMENT_PROMPT.md` (must be committed to `main`). |
| **KI-007** | **Low** | JDK/SDK Minor Pin | Unverified | Exact bundled JDK (`17` vs `21`) and AGP version depend on the exact UE 5.6 minor patch installed on the build machine. Confirm via `Engine/Extras/Android/SetupAndroid`. |
