# VANTORIS — 3D Asset & Content Pipeline Standards

## 1. Coordinate & Scale Standards
- **Scale:** `1 Unreal Unit = 1 cm` (metric).
- **Axes:** Z-up, `+X` forward for every unit, vehicle, ship, aircraft, and soldier.
- **Pivots:**
  - Ground vehicles: Ground contact center `(0, 0, 0)`.
  - Turrets: Yaw rotation ring center.
  - Cannons/barrels: Elevation trunnion hinge.
  - Ships/Submarines: Waterline hull center.
  - Aircraft/Helicopters: Center of mass (with landing gear socket metadata).
  - Buildings: Footprint ground center.

## 2. Naming Conventions
| Prefix | Asset Type | Prefix | Asset Type |
| :--- | :--- | :--- | :--- |
| `SM_` | Static Mesh | `NS_` | Niagara System |
| `SK_` | Skeletal Mesh | `SC_` | Sound Cue / MetaSound |
| `M_` / `MI_` | Master Material / Instance | `WBP_` | Widget Blueprint |
| `T_` | Texture (`_D`, `_N`, `_ORM`, `_E`, `_M`) | `DA_` / `DT_` | Data Asset / Data Table |
| `A_` / `AM_` | Anim Sequence / Montage | `BP_` | Blueprint Visual Prefab |

## 3. Triangle, Texture & LOD Budgets (Android Target)
| Asset Class | LOD0 (Max Tris) | LOD1 | LOD2 | LOD3 | Texture Size (ASTC) |
| :--- | :---: | :---: | :---: | :---: | :---: |
| Main Battle Tank / Heavy Vehicle | 4,000–6,000 | 2,000 | 800 | 300 / icon | 512–1024px ORM |
| Light Vehicle / APC / Artillery | 2,500–4,500 | 1,400 | 600 | 200 | 512–1024px ORM |
| Infantry Soldier | 1,500–2,500 | 800 | 350 | Billboard | 512px atlas |
| Fighter / Helicopter | 2,500–4,500 | 1,200 | 500 | 200 | 512–1024px ORM |
| Warship / Destroyer / Cruiser | 6,000–10,000 | 3,000 | 1,200 | 400 | 1024px ORM |
| Aircraft Carrier / Battleship | 10,000–16,000 | 5,000 | 2,000 | 600 | 1024–2048px atlas |
| Military Building | 2,000–6,000 | 1,000 | 400 | — | 512–1024px atlas |

- **Team Colors:** Use **Custom Primitive Data / tint mask channel** so both factions share master materials with zero material duplication.
- **Tracks:** Use left/right scrolling UV material offsets instead of expensive bone-per-link physics.
- **Source Files:** Store editable `.blend`/`.fbx`/`.png`/`.wav` in `RawAssets/` (excluded from APK cooking, tracked via Git LFS).

## 4. Licensing & Repository Safety Rules ($0 / Free-Only Policy)
- **Strict Free-Only Policy:** Zero paid assets, subscriptions, or paid plugins without explicit user approval.
- **Public GitHub Repo Rule:** Because the repository is currently **Public**, ONLY assets explicitly permitting public redistribution (**CC0**, **CC-BY**, **MIT**, **Apache-2.0**, **OFL**) may be committed directly into Git.
- **Fab Standard License (even $0 free items):** Commercial use allowed inside compiled games (Personal ≤ $100K/12mo rev; Professional > $100K), **but raw asset redistribution in a public repo is forbidden.** Keep Fab raw assets local outside Git or switch the repo to **Private** before committing them.
- **CC-BY:** Commercial use allowed with mandatory in-game Credits attribution.
- Every external asset MUST be verified and recorded in `Documentation/Project_Continuity/ASSET_LICENSES.md` **before** integration.

## 5. Import Validation Checklist (Before Integration)
- Topology clean, zero interior cockpit/engine waste, normals unified.
- Real-world dimensions & `+X` forward verified.
- Pivots separated correctly (hull / turret / barrel / rotors).
- Collision uses simple primitives (boxes/capsules/spheres), never per-poly complex collision.
- Required LODs and packed `_ORM` textures assigned.
- Placeholders clearly prefixed with `_PH_` and logged in `KNOWN_ISSUES.md`.
