# VANTORIS — Master Technical Architecture

- **Engine:** Unreal Engine **5.6.x** (C++ core + Blueprint/DataAsset content layer)
- **Primary RHI:** Android **Vulkan** (primary) + **OpenGL ES 3.2** (fallback)
- **Disabled Desktop Features on Android:** Nanite, full Lumen GI/Reflections, Virtual Shadow Maps (VSM), heavy runtime Chaos fracture physics, default `Single Layer Water` plugin (replaced by custom lightweight water shader).

## Module Boundaries (Planned vs. Created in Stage 1)

| Module | Status | Responsibility | Dependencies |
| :--- | :--- | :--- | :--- |
| **`VantorCore`** | **Scaffolded (Stage 1)** | Shared types, integer/fixed-point helpers, `IVantorIdentityProvider`, `FVantorCommand` struct, `UVantorCommandSubsystem` interface, `UVantorGameInstance`, `UVantorProfileSubsystem` abstraction | Engine, Core, CoreUObject |
| **`VantorPlatform`** | **Scaffolded (Stage 1)** | Android quality profiles (Low/Mid/High), orientation/safe-area config, thermal guard interface, future networking stub interface | VantorCore, Engine |
| `VantorSimulation` | Planned (Stage 5+) | Match lifecycle, faction registry, 1 Hz integer economy, power grid, tech/upgrades, victory/stats | VantorCore |
| **`VantorWorld`** | **Implemented (Stage 3)** | 8-byte cell grid (`UVantorTerrainGridSubsystem`), `VantorMinimapMath` (1:1 UV/cm), custom mobile water actor (`AVantorWaterSurfaceActor`), HISM prototype builder (`AVantorBattlefieldProtoActor`), Straitline Bay generator | VantorCore, VantorPlatform |
| `VantorEntities` | Planned (Stage 5–9) | Base units/buildings, MCV deploy FSM, Ground/Infantry/Air/Naval/Sub movement components | VantorCore, VantorWorld |
| `VantorCombat` | Planned (Stage 10) | Weapons, armor matrix, pooled projectile sim, progressive damage states, destruction swap | VantorCore, VantorEntities |
| `VantorNavigation` | Planned (Stage 7–9) | Multi-domain Grid A\* / Flow-Field (Infantry, Ground, Shallow/Deep Naval, Sub) + steering | VantorWorld |
| `VantorAI` | Planned (Stage 11) | 3-tier time-sliced AI (Strategic / Tactical / Unit) issuing `FVantorCommand` orders | VantorSimulation, VantorWorld, VantorEntities |
| **`VantorInputCamera`** | **Implemented (Stage 3)** | Elevated angled `AVantorRTSCameraPawn` (clamped bounds, minimap jump, optional rotation gated by Settings), `UVantorTouchCameraComponent` (UI capture lockout & drag slop) | VantorCore, VantorWorld, EnhancedInput |
| `VantorAudioVFX` | Planned (Stage 10/14) | Niagara pooling, audio submixes, concurrency voice caps | VantorCore, VantorPlatform |
| **`VantorUI`** | **Implemented (Stage 2)** | Unified military design system (`VantorUITheme`), `UVantorUIFlowSubsystem`, `AVantorMenuGameMode`, programmatic C++ `UVantorShellRootWidget` (Startup/Loading/Profile/Menu/Setup/Settings/Stats/Credits/Honest Status Modal) | VantorCore, VantorPlatform, UMG, Slate |

## Architectural Seams

1. **Command Bus (`FVantorCommand`):** Both human touch UI and AI opponents submit compact integer/fixed-point commands stamped with `SimTick`. Decouples UI/AI from execution and serves as the future multiplayer synchronization seam.
2. **Identity Abstraction (`IVantorIdentityProvider`):** Local offline profile persistence in v1; swappable for cloud/online authentication later without rewriting UI or save logic.
3. **Simulation vs. Presentation Split:** Economy, combat hits, fog of war, and cooldowns execute strictly in integer/fixed-point simulation state. Visual VFX/explosions never decide hits.
4. **C++ vs. Blueprint Rule:** All core simulation, movement math, navigation, AI, pooling, networking seams, and UI base logic live in **C++**. Blueprints/DataAssets hold mesh/socket/audio/VFX references and balance tables only. Zero god classes.

## Gameplay Defaults (Approved)

- **Orientation:** Landscape only (`SensorLandscape`).
- **Camera:** Elevated angled RTS view, fixed yaw by default, optional yaw rotation toggle stored in local settings.
- **MCV:** One-way deploy (`Mobile → Positioning → Deploying → Complete → CommandCenter`) with `bAllowRepack` architectural flag reserved for future use.
- **Factions:** 2 asymmetric factions for v1, driven entirely by `DataAsset`/`DataTable` definitions (expandable to N factions).
