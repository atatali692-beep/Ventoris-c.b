# VANTORIS — Pending Tasks

## Verification Debt (Requires Free UE 5.6 Environment)
- [ ] Run UBT compile on `VANTORISEditor` and `VANTORIS Android Development` (all 5 modules).
- [ ] Build Android water `M_VantorMobileWater` material graph from `Shaders/VantorMobileWater.hlsl` and assign to `AVantorWaterSurfaceActor`.
- [ ] Author final sculpted **Straitline Bay** `.umap` (replacing HISM prototype blocks) + **3D Command Center** menu showcase `.umap`.
- [ ] Import free **SIL OFL** font TTFs (*Barlow Condensed*, *Rajdhani*, *JetBrains Mono*) in Unreal Editor.
- [ ] Verify exact JDK/NDK/SDK match via `SetupAndroid`, package shell `.aab`, check **16 KB ELF page-size alignment**, and profile FPS on real Android device (Vulkan + ES 3.2).

## Next Stage (Awaiting Explicit User Approval — Do NOT Start Yet)
- [ ] **Stage 4 — RTS Selection, Touch Router & Command Framework**
  - Priority touch router (`Modal > Sidebar > Minimap > Placement > CommandMode > Selection > Camera`)
  - Single tap, double-tap (same type), drag box-select, Control Groups 1–4
  - Command dispatch (`Move`, `AttackMove`, `AttackTarget`, `Stop`, `Guard`, `DeployMCV`, `ToggleSubmerge`) routed solely through `UVantorCommandSubsystem`
  - Visual selection rings & command acknowledgment markers
  - Automated gesture-conflict & command-log replay tests
