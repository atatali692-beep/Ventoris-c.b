# VANTORIS — Performance Targets & Measured Baseline

> **Measurement Status:** **NO runtime device measurements exist yet** (Stage 1 foundation has not been compiled or executed on Android hardware). All figures below are **engineering budgets/targets** to be replaced with real `stat unit` / Unreal Insights / RenderDoc captures starting Stage 3 and finalized in Stage 14–15.

## Target Android Quality Profiles

| Metric | Low-End *(4 GB RAM, Helio G85 / SD 680)* | Mid-Range *(6–8 GB RAM, SD 7 / Dimensity 7000+)* | High-End *(8–12+ GB RAM, SD 8 Gen 2+ / Dimensity 9000+)* |
| :--- | :---: | :---: | :---: |
| **Target FPS** | 30 FPS locked | 30 / 60 FPS toggle | 60 FPS locked |
| **Resolution Scale** | 65–75% | 80–90% | 100% native |
| **Process RAM Ceiling** | ≤ 1.3 GB | ≤ 1.9 GB | ≤ 2.6 GB |
| **Draw Calls / View** | ≤ 250–350 | ≤ 450–650 | ≤ 800–1,000 |
| **Triangles on Screen** | ≤ 150K | ≤ 350K | ≤ 700K |
| **Shadows** | Baked / Blob + min CSM | 1–2 cascade CSM (1024px) | 2–3 cascade CSM (2048px) |
| **Water Shader** | Opaque panned normal + tint | Dual normal + Gerstner + foam | Full foam + wakes + enhanced spec |
| **Texture Cap (ASTC)** | 512px (1024px atlas) | 1024px (2048px atlas) | 1024–2048px |
| **Audio Voice Cap** | 24 | 36 | 48 |
| **Max Active Sim Projectiles (Pooled)** | 150 | 250 | 350+ |
| **APK Base Module Target** | ≤ 180 MB compressed (Google Play max: 200 MB) | Same | Same (+ optional PAD HD pack) |
| **Total Installed Size Target** | ~500 MB – 1.1 GB via Play Asset Delivery | Same | Same |

## Zero-Waste Guardrails Enforced From Stage 1
- **No Nanite, full Lumen, VSM, or runtime Chaos destruction** enabled in `DefaultEngine.ini`.
- **Single ABI (`arm64-v8a`)** and **ASTC only** texture cooking.
- **No per-frame `Tick()`** for economy (1 Hz), fog of war (3–5 Hz), strategic AI (0.05–0.1 Hz), or UI bindings (event-driven delegates).
- **Object pooling** mandatory for projectiles, muzzle flashes, explosions, wakes, and floating indicators.
- **Thermal guard:** dynamic resolution drop trigger if sustained frame time breaches target due to mobile throttling.

## Measured Results Log (Populate Starting Stage 3)
*(No device measurements recorded yet.)*
