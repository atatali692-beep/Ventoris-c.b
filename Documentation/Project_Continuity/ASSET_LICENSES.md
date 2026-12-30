# VANTORIS — Asset & Tool License Registry

> **Strict $0 / Free-Only Policy (Approved 2026-12-30):**  
> VANTORIS uses **free resources and open-source tools exclusively**. No paid assets, models, maps, SFX, plugins, subscriptions, or paid services may be added or purchased without explicit user approval.

## Public GitHub Repository Redistribution Rules

The repository (`atatali692-beep/Ventoris-c.b`) is currently **Public**. Every file committed directly into the repository **MUST** explicitly permit public redistribution.

| License Type | Free Commercial Game Use? | Allowed in **PUBLIC** GitHub Repo? | Required Obligation |
| :--- | :---: | :---: | :--- |
| **CC0 / Public Domain** | **YES** | **YES** | None (log source URL here anyway) |
| **CC-BY (3.0 / 4.0)** | **YES** | **YES** | Mandatory in-game Credits attribution |
| **MIT / Apache-2.0 / BSD / OFL** | **YES** | **YES** | Preserve license notice & attribution |
| **Fab Standard License (even $0 free items)** | **YES** (compiled game only; Personal ≤ $100K/12mo rev) | **NO — FORBIDDEN in Public Repo** | Must NOT commit raw assets publicly. Either switch repo to **Private** first or keep local outside Git. |
| **Legacy UE Marketplace / Epic Sample Content** | **YES** (inside UE projects only) | **NO — FORBIDDEN in Public Repo** | Same restriction as Fab Standard License. |
| **CC-NC / Non-Commercial / Unclear License** | **NO** | **NO** | **Rejected — do not use.** |

## Registered External Assets

*(No external 3D models, textures, fonts, or audio files have been imported yet as of Stage 1 closure. Every external asset must be added below BEFORE integration.)*

| Asset ID | Category | Source Name & URL | License | Public-Repo Safe? | Attribution Required | Used In Stage | Verified Date |
| :--- | :--- | :--- | :--- | :---: | :--- | :---: | :--- |
| `FONT_BarlowCondensed` *(planned)* | UI Font (Display) | Google Fonts — Barlow Condensed | **SIL OFL 1.1** | **YES** | Include OFL notice when TTFs imported | Stage 2+ | Planned (not yet downloaded) |
| `FONT_Rajdhani` *(planned)* | UI Font (Body) | Google Fonts — Rajdhani | **SIL OFL 1.1** | **YES** | Include OFL notice when TTFs imported | Stage 2+ | Planned (not yet downloaded) |
| `FONT_JetBrainsMono` *(planned)* | UI Font (Tabular/Numbers) | Google Fonts / JetBrains Mono | **SIL OFL 1.1** | **YES** | Include OFL notice when TTFs imported | Stage 2+ | Planned (not yet downloaded) |

## Approved Free / Open-Source Tools Baseline
- **Unreal Engine 5.6.x** — Epic EULA (free below $1M game royalty threshold; $10M seat-license threshold as of Dec 2026 EULA).
- **Blender** — GPL (free, open source; outputs are unrestricted).
- **Audacity** — GPL (free, open source; outputs are unrestricted).
- **Python 3** — PSF License (free, open source).
- **GitHub Actions (Free Tier)** — Public repo standard runners used for lightweight validation scripts only (no paid compute).
