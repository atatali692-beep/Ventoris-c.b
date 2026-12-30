# VANTORIS — Development Roadmap

All stages require verified evidence and updated continuity docs before marking **Completed and verified**. Do **not** auto-advance without explicit user approval.

| Stage | Title | Depends On | Core Deliverables & Acceptance Criteria |
| :---: | :--- | :--- | :--- |
| **0** | Project Definition & Engineering Plan | — | Feasibility report, architecture, engine pin (UE 5.6.x), approved decisions. |
| **1** | **Project Foundation, Docs & CI Pipeline** | 0 | Clean UE 5.6 project scaffold, 14 continuity docs, Android config, CI workflow, repo audit. *(Build/APK marked unverified until run on real UE5 runner.)* |
| **2** | Visual Identity, UI Design System & Game Shell | 1 | Startup/logo, real progress loading, offline local profile/entry, 3D Main Menu, Settings, Match Config, pause/credits/honest "In Development" modals. |
| **3** | 3D Battlefield Prototype, Water & RTS Camera | 1–2 | Rectangular 3D map (hills, bridge, forest, coast, island, bay), custom mobile water shader, Low/Mid/High tiers, angled camera + clamped pan/zoom + minimap foundation. |
| **4** | Selection, Touch Router & Command Bus | 3 | Single/double-tap/box/group 1–4 selection, Move/Attack-Move/Stop/Guard, strict touch conflict prevention (100 test gestures = 0 misclicks). |
| **5** | Base Construction, MCV & Economy | 4 | MCV deploy FSM/animation → HQ, placement grid (land+coast), power grid & brownout, harvester/refinery/storage, repair/sell, 1 Hz integer economy. |
| **6** | Red Alert 2-Style Production Sidebar & Queues | 2, 5 | 8 categories, cards, progress arcs, cancel/refund, factory speedup, dependency locks, mobile inertial scroll (zero accidental purchases). |
| **7** | Ground Vehicles & Infantry | 4–6 | Track UV differential steering, slope pitch/roll, turret/barrel aim+recoil, skeletal infantry FSM/cover/transports, hybrid Grid A\*/Flow nav (100-unit bridge test). |
| **8** | Air Warfare | 7 | Jets, bombers, transports, helicopters, banked flight, takeoff/landing, attack runs, RTB ammo reload, carrier/pad fallback, AA combat. |
| **9** | Naval Warfare & Submarines | 3, 7–8 | Shipyards, sub pens, repair docks, coastal defense, depth-aware nav, destroyers/cruisers/missile/battleship/carrier/amphibious, sub dive/surface/stealth/torpedo, wakes/sinking. |
| **10** | Combat, Pooled Projectiles & Destruction | 7–9 | Weapon/armor matrix, pooled ballistics/homing, 8 damage states, mesh-swap destruction, Niagara/audio caps (300-projectile stress test). |
| **11** | 3-Tier Offline AI Opponents | 5–10 | Time-sliced Strategic/Tactical/Unit AI, non-cheating difficulty levels, combined arms (land/air/sea), soak matches complete with zero idle AIs. |
| **12** | Fog of War, Radar & Advanced Minimap | 9–11 | Unknown/Explored/Visible grid, elevation LOS, radar loss re-shroud, sonar/sub detection, filtered minimap, objectives, additional map. |
| **13** | Full Offline Match Integration & Balance | 11–12 | End-to-end matches, Victory/Defeat, stats/records persistence, mid-match save/load resume, balance pass. |
| **14** | Visual, Audio & Performance Polish | 13 | Asset/animation/lighting/audio pass, PSO cache warm-up, 20-min thermal soak test meeting all 3 Android profiles. |
| **15** | Android Release Packaging & Device QA | 14 | Play Asset Delivery (base AAB ≤ 200 MB), signed `.aab`, 16 KB ELF page-size check, real Low/Mid/High phone QA. |
| **16** | Future Multiplayer Preparation Review | 15 | Determinism audit, replay hash verification, Phase 2 multiplayer technical blueprint (**zero online code without new approval**). |
