# VANTORIS — Master Project Vision

- **Title:** VANTORIS
- **Tagline:** COMMAND. BUILD. CONQUER.
- **Genre:** Modern, realistic, fully **3D** Real-Time Strategy (RTS)
- **Gameplay Reference:** *Command & Conquer: Red Alert 2* (classic RTS loop, rectangular persistent battlefield, MCV deploy, vertical production sidebar, minimap matching full battlefield)
- **Engine Target:** Unreal Engine **5.6.x** (pinned baseline; no upgrade to 5.8+ without technical review and explicit approval)
- **Primary Platform:** Android mobile (**Landscape mandatory**), architected for future multi-platform scaling
- **Initial Release Mode:** **100% offline, single-player RTS vs. AI opponents**
- **Future Mode (NOT implemented now):** Online multiplayer, accounts, lobbies, matchmaking, and reconnect readiness via clean interfaces only
- **Source Directive:** `Documentation/Project_Continuity/VANTORIS_MASTER_DEVELOPMENT_PROMPT.md` (restored verbatim from Git commit `3b91ff39e5e137ce90325b17334c902de87942db`)

## Approved Core Pillars

1. **Genuine 3D Modern Military Experience:** No 2D substitute, no generic city-builder reduction, no cartoonish art direction.
2. **Single Persistent Battlefield per Match:** One large rectangular 3D battlefield with land, mountains, cliffs, bridges, beaches, islands, bays, and straits. Minimap displays the exact same battlefield. No global Earth map hierarchy.
3. **Combined-Arms Warfare (First-Class Sea, Land & Air):**
   - **Ground:** Articulated tanks/vehicles (tracks, differential steering, turret rotation, cannon elevation, suspension) + animated skeletal infantry.
   - **Air:** Fixed-wing aircraft, bombers, transports, attack/transport helicopters, carrier aviation, RTB loops.
   - **Naval:** First-class surface warships, carriers, amphibious transports, landing craft, repair docks, coastal defenses, and **submarines** (surface/submerged/dive/sonar stealth/torpedoes).
4. **Classic MCV Base Loop:** Start with Mobile Construction Vehicle (one-way deploy to Command Center in v1; future repack/relocate hook preserved in FSM architecture).
5. **Two Distinct Launch Factions:** Asymmetric units, buildings, visuals, audio, tech, and strengths on a fully data-driven multi-faction schema expandable to N factions.
6. **Premium Complete UX:** Animated startup/logo, real progress loading, offline local profile/entry screen, 3D main menu showcase, match setup, modern Red Alert 2-style vertical mobile production sidebar, tactical HUD, and results screens.
7. **Camera Defaults:** Elevated angled RTS camera fixed by default, with optional rotation toggle in Settings.
8. **Zero-Waste Mobile Engineering & Honest Reporting:** Every system tracks CPU/GPU/RAM/storage/battery cost. No compile, APK, or test is ever reported as passed unless actually executed and verified.

## Non-Negotiable Constraints

- Build completely greenfield from zero (no imports from older projects).
- No online services, cloud auth, backend APIs, or paid subscriptions required for v1.
- Never silently drop, simplify, or fake approved gameplay features.
- Keep GitHub repository **Private** before adding any Fab Standard License assets.
