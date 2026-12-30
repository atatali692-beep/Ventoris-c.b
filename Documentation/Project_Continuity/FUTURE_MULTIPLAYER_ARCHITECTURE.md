# VANTORIS — Future Multiplayer Architecture (Design Only — NOT Implemented)

> **Status:** **NOT implemented in Phase 1.** Do **not** add online auth, matchmaking, lobbies, backend APIs, Supabase, Cloudflare, payments, or dedicated servers until explicitly approved after Stage 16.

## Architectural Seams Already Built / Planned in Phase 1

1. **`IVantorIdentityProvider` (`VantorCore`):**
   - Phase 1: Returns local offline profile (callsign, avatar, local stats).
   - Future Phase 2: Swappable with online account authentication without rewriting menus or match logic.
2. **`FVantorCommand` & `UVantorCommandSubsystem` (`VantorCore`):**
   - Every player and AI order is encoded as a compact integer/fixed-point struct (`SimTick`, `FactionId`, `CommandType`, `EntityIds`, `GridX/Y`, `TargetId`, `Param`).
   - Phase 1: Executed locally on fixed simulation ticks.
   - Future Phase 2: Serialized directly across the network (tiny bytes/sec bandwidth).
3. **Integer / Fixed-Point Core Simulation:**
   - Economy, costs, cooldowns, HP, and combat ticks avoid floating-point platform drift across Android ARM64 SoCs.
4. **Match Snapshot Format (`FVantorMatchSnapshot`):**
   - Offline mid-match save/load (Stage 13) uses the same snapshot format that future reconnect/resync will use.

## Evaluated Future Synchronization Model (Stage 16 Decision)

- **Rejected Approach:** Replicating every unit's transform/rotation every rendered frame (excessive bandwidth, server CPU, and cloud cost for hundreds of units).
- **Recommended Phase 2 Approach:** **Command-Driven Deterministic Lockstep** (or Hybrid Authoritative Command Relay + Periodic State Hash anti-desync check + Snapshot Reconnect):
  - Players send **commands only** (~0.2–2 commands/sec/player).
  - Server/coordinator validates ownership, economy, cooldowns, timestamps ticks, and relays ordered commands.
  - Periodic compressed state hash detects any cheat or desync and triggers snapshot resync.
- **Disconnect / Reconnect:** Private matches keep command log + latest checkpoint snapshot so disconnected players catch up seamlessly.

## Preconditions Before Any Online Implementation
1. Complete Stages 1–15 offline stability and performance QA.
2. Pass Stage 16 determinism audit (identical command log replay produces identical end-state hash across two different Android devices).
3. Explicit user approval on backend stack, budget, privacy policy, and server hosting.
