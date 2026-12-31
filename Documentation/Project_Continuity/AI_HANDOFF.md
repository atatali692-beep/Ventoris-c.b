# VANTORIS — AI Handoff Guide (Mandatory Starting Point)

> **STOP & READ THIS FIRST.** Every new AI assistant, coding agent, or developer resuming VANTORIS MUST execute the 15 steps below before proposing or writing a single line of code.

## Mandatory 15-Step Handoff Protocol

1. **Read `MASTER_PROJECT_VISION.md`** — confirm core identity, Red Alert 2 loop, single rectangular 3D battlefield, offline-first scope, first-class naval/air/ground warfare, and mandatory Landscape/sidebar/UI standards.
2. **Read `MASTER_ARCHITECTURE.md`** — confirm module boundaries, C++/Blueprint split, `FVantorCommand` seam, `IVantorIdentityProvider` seam, and disabled desktop features.
3. **Read `DEVELOPMENT_ROADMAP.md`** — check stage numbering, dependencies, and acceptance criteria.
4. **Read `CURRENT_PROJECT_STATE.md`** — note active stage, status, repo visibility alert, and pending cleanup items.
5. **Read `COMPLETED_STAGES.md` and `PENDING_TASKS.md`** — distinguish verified work from implemented-but-unverified work and outstanding blockers.
6. **Read `TECHNICAL_DECISIONS.md`** — honor all locked decisions (`TD-001` through latest; e.g., **UE 5.6.x pinned**, 2 factions v1, Landscape mandatory, fixed camera + optional rotation, MCV one-way deploy).
7. **Review `KNOWN_ISSUES.md`** — especially repository privacy (`KI-001`), runner availability (`KI-002`), binary `.uasset` limits (`KI-003`), and 16 KB page-size mandate (`KI-005`).
8. **Read `BUILD_AND_TEST_GUIDE.md`** — run `python3 Scripts/validate_stage1.py` (and UE5 build/tests if available on your machine).
9. **Verify the actual current repository state** (`ls`, `git status`, `git log -n 5`, inspect actual source files) before making any assumptions.
10. **Identify the last completed and verified stage** (do NOT treat "implemented" as "verified").
11. **Identify the next approved task** (never auto-advance to a new stage without explicit user approval).
12. **Continue from the exact verified point** without restarting completed work or redesigning approved architecture.
13. **Avoid overwriting or removing existing working systems** or user files without documenting and obtaining explicit approval.
14. **Preserve all approved requirements** (never silently simplify 3D to 2D, drop naval warfare, skip UI/sidebar quality, or add unapproved online dependencies).
15. **Report any conflicts** between documentation and actual repository code/tests honestly and immediately.

## Hard Truths to Remember
- **Never claim a Compile, Cook, APK/AAB, or device test passed unless you actually executed it and saw the output.**
- **Do not upgrade Unreal Engine from `5.6.x` to `5.8+`** without explicit technical review and user approval.
- **Strict $0 / Free-Only Policy:** Never add paid assets, tools, plugins, subscriptions, or paid cloud services without explicit user approval.
- **Public Repo License Rule:** Repository is currently **Public**. Only commit assets permitting public redistribution (CC0, CC-BY, MIT, Apache-2.0, OFL). NEVER commit raw **Fab Standard License** assets (even free ones) to a public repo. Always log every external asset in `ASSET_LICENSES.md` before integration.
- **Update the 8 required continuity docs** (`CURRENT_PROJECT_STATE.md`, `COMPLETED_STAGES.md`, `PENDING_TASKS.md`, `KNOWN_ISSUES.md`, `TECHNICAL_DECISIONS.md` if changed, `CHANGELOG.md`, `DEVELOPMENT_ROADMAP.md` if changed, and `AI_HANDOFF.md`) at the end of every approved stage, using honest statuses from Section 34 of `VANTORIS_MASTER_DEVELOPMENT_PROMPT.md`.
- **Current snapshot (2026-12-30):** Stage 0 **Completed & verified**; Stages 1, 2 & 3 **Implemented & structurally/mathematically validated (`v0.3.0`, 5 UE modules)**; UE **5.6.x** locked. Run **`52887087510`** (`7f96acd`) **conclusively proved** `dev-slim-5.6` (`UE 5.6.1`, `CL 44394996`, `CompatibleCL 43139311`) has **ZERO** Android engine binaries, intermediates, plugin binaries, or receipts (`Engine/Binaries/Android=no`, `Engine/Intermediate/Build/Android=no`, only `[BuildRules, Linux, SourceFileCache.bin]`, `plugins_android_files=0`, `receipts_android=0`, `Engine/Platforms/Android=52K`). `UBT ValidatePlatforms` (`rc=0`, `Android VALID`) and `QueryTargets` (`rc=0`, `targets=10`) passed, proving SDK/NDK/JDK readiness only; `dev-5.6` adds only `DebugSymbols` + `TemplatesAndSamples`. **No APK produced yet; free GitHub-hosted `ubuntu-latest` cannot build UE 5.6 APK without compiling UE5 from source. Stage 4 is NOT started and awaits explicit user approval.**
