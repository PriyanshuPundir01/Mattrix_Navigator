<div align="center">

<h1 style="font-family: 'Cooper Black', 'Arial Black', serif; font-size: 4rem; letter-spacing: 2px; color: #00ff99; margin-bottom: 2px; text-shadow: 0 0 25px rgba(0, 255, 153, 0.45);">
  🧭 MATRIX NAVIGATOR 🧭
</h1>

<h3 style="font-family: 'Bookman Old Style', 'URW Bookman', 'Georgia', serif; font-weight: 500; color: #00d4ff; margin-top: 6px; letter-spacing: 0.8px;">
  ◈ <i>Dehradun Live Traffic &amp; Emergency Pathfinder Console HUD</i> ◈
</h3>

<br/>

[![Language](https://img.shields.io/badge/C-Standard_C99-00ff99?style=for-the-badge&logo=c&logoColor=0a0c10)](#)
[![Platform](https://img.shields.io/badge/Platform-Windows_Win32_API-00d4ff?style=for-the-badge&logo=windows&logoColor=0a0c10)](#)
[![Algorithms](https://img.shields.io/badge/Graph-Dijkstra_%7C_Prim_%7C_FW-ff007f?style=for-the-badge&logo=diagramsdotnet&logoColor=ffffff)](#)
[![Traffic](https://img.shields.io/badge/Traffic-Real--Time_Clock_HUD-00ff66?style=for-the-badge&logo=googlemaps&logoColor=0a0c10)](#)
[![License: MIT](https://img.shields.io/badge/License-MIT-a78bfa?style=for-the-badge&logo=open-source-initiative&logoColor=0a0c10)](LICENSE)

<br/>

<p align="center" style="font-family: 'Bookman Old Style', 'URW Bookman', serif; font-size: 1.05rem;">
  <b>✦ <a href="#01-system-overview">Overview</a> ✦</b> &nbsp;•&nbsp;
  <b>✦ <a href="#02-console-hud-preview">Console HUD</a> ✦</b> &nbsp;•&nbsp;
  <b>✦ <a href="#03-dehradun-road-network">Road Network</a> ✦</b> &nbsp;•&nbsp;
  <b>✦ <a href="#04-live-traffic-engine">Traffic Engine</a> ✦</b> &nbsp;•&nbsp;
  <b>✦ <a href="#05-system-architecture">Architecture</a> ✦</b> &nbsp;•&nbsp;
  <b>✦ <a href="#06-quick-start">Quick Start</a> ✦</b> &nbsp;•&nbsp;
  <b>✦ <a href="#07-navigation-modes">Modes</a> ✦</b>
</p>

---

</div>

<h2 id="01-system-overview" style="font-family: 'Bookman Old Style', 'URW Bookman', 'Georgia', serif; color: #00ff99;">🌌 01. System Overview</h2>

<p style="font-family: 'Bookman Old Style', 'URW Bookman', serif; font-size: 1.05rem; line-height: 1.7;">
<b>Matrix Navigator</b> is a lightweight, zero-dependency <b>C</b> &amp; <b>Win32 Console</b> emergency pathfinder for <b>Dehradun</b>. It models <b>10 key city hubs</b> and <b>13 bidirectional arterial roads</b> with real distances (km), base travel times (min), animated route tracing, live clock-aware traffic congestion, ETA calculation, and automatic jam-avoidance rerouting.
</p>

```
  ┌──────────────────────────┐      ┌──────────────────────────┐      ┌──────────────────────────┐
  │ 🕒 System Clock (time.h) │ ──❯  │ 🚦 applyTraffic() Engine│ ──❯  │ 🖥️  Win32 114x27 HUD     │
  │    Per-Road Congestion   │      │    Dijkstra / Prim / FW  │      │    Animated Route & ETA  │
  └──────────────────────────┘      └──────────────────────────┘      └──────────────────────────┘
```

> [!NOTE]
> **Flicker-Free Win32 Rendering**: Uses `SetConsoleCursorPosition`, `SetConsoleTextAttribute`, and `FillConsoleOutputCharacterA` (no `system("cls")` shell spawning) with cursor-hiding during animations.

---

<h2 id="02-console-hud-preview" style="font-family: 'Bookman Old Style', 'URW Bookman', 'Georgia', serif; color: #00ff99;">🖥️ 02. Console HUD Preview</h2>

```text
╔════════════════════════════════════════════════════════════════════════╦═══════════════════════════════════════╗
║ MATRIX NAVIGATOR - LIVE ROUTE                                          ║ LIVE 20:31 | Peak Rush Hour           ║
╟────────────────────────────────────────────────────────────────────────╫───────────────────────────────────────╢
║        O FRI                                    O Max Hospital         ║ FASTEST: 23 min (8.0 km)              ║
║                 ...                   ....O Rajpur Road                ║ ETA 20:54  (+5 min traffic)           ║
║              O Ballupur Chk   ......             O Pacific Mall        ║ Rerouted: Saves ~1 min vs jam         ║
║                  █████████████  O Clock Tower                          ║                                       ║
║                  █         ...  ...                                    ║ Turn-by-Turn Navigation:              ║
║                  █        O Coronation H    O Railway Stn              ║ [CLR] Chakrata Rd      9m             ║
║                  █      ..                                             ║ [CLR] GMS / Bypass    14m             ║
║                  █  O Doon Uni                                         ║                                       ║
║                  D ISBT                                                ║                                       ║
║ S:Start D:Dest | Clear Mod Jam | █ Fastest Route                       ║ Press Enter for menu...               ║
╚════════════════════════════════════════════════════════════════════════╩═══════════════════════════════════════╝
```

<div align="center">
<sub style="font-family: 'Bookman Old Style', 'URW Bookman', serif;"><b>◈ Figure 1.0:</b> Split-pane CP437 Win32 console layout (<code>70x24</code> live color-coded map + <code>39</code>-column ETA &amp; turn-by-turn navigation panel).</sub>
</div>

---

<h2 id="03-dehradun-road-network" style="font-family: 'Bookman Old Style', 'URW Bookman', 'Georgia', serif; color: #00ff99;">🗺️ 03. Dehradun Road Network</h2>

<p style="font-family: 'Bookman Old Style', 'URW Bookman', serif; font-size: 1.02rem;">
The city graph in <code>buildDehradunMap()</code> connects <b>10 hubs</b> across <b>13 two-way roads</b>:
</p>

| ID | Hub Name | Map `(x, y)` | Connected Roads &amp; Distances |
| :---: | :--- | :---: | :--- |
| **`0`** | **Clock Tower** | `(34, 10)` | Saharanpur Rd (`1.8 km`), Rajpur Rd (`3.2 km`), EC Road (`1.5 km`), Chakrata Rd (`2.8 km`) |
| **`1`** | **ISBT** | `(17, 21)` | GMS / Bypass (`5.2 km`), Haridwar Bypass (`3.4 km`), Saharanpur Rd (`4.8 km`) |
| **`2`** | **Railway Stn** | `(41, 17)` | Saharanpur Rd (`1.8 km` / `4.8 km`), Haridwar Rd (`1.9 km`) |
| **`3`** | **Ballupur Chk** | `(14, 8)` | Chakrata Rd (`2.8 km` / `3.0 km`), GMS / Bypass (`5.2 km`), Kaulagarh Rd (`4.2 km`) |
| **`4`** | **Max Hospital** | `(53, 3)` | Mussoorie Div (`5.5 km`) |
| **`5`** | **Pacific Mall** | `(54, 9)` | Jakhan Rd (`2.0 km`) |
| **`6`** | **Rajpur Road** | `(46, 6)` | Rajpur Rd (`3.2 km`), Kaulagarh Rd (`4.2 km`), Mussoorie Div (`5.5 km`), Jakhan Rd (`2.0 km`) |
| **`7`** | **FRI** | `(7, 3)` | Chakrata Rd (`3.0 km`) |
| **`8`** | **Coronation H** | `(29, 14)` | EC Road (`1.5 km`), Haridwar Rd (`1.9 km`), Kedarpur Rd (`4.6 km`) |
| **`9`** | **Doon Uni** | `(24, 19)` | Haridwar Bypass (`3.4 km`), Kedarpur Rd (`4.6 km`) |

---

<h2 id="04-live-traffic-engine" style="font-family: 'Bookman Old Style', 'URW Bookman', 'Georgia', serif; color: #00ff99;">🚦 04. Live Traffic Engine</h2>

<p style="font-family: 'Bookman Old Style', 'URW Bookman', serif; font-size: 1.02rem;">
<code>applyTraffic(g, mode)</code> reads the local system time via <code>localtime(&amp;now)</code> and computes per-road multipliers clamped between <code>1.0x</code> and <code>2.6x</code>:
</p>

| Mode / Condition | Time Window / Input | Multiplier / Behavior | Map Tag &amp; Color |
| :--- | :--- | :---: | :--- |
| **Mode `0` — Peak Rush Hour** | `08:00–11:59` &amp; `17:00–21:59` | Base `1.65x` × road jitter (`0.78 / 1.0 / 1.42`) | Dynamic `[CLR]` / `[MOD]` / `[JAM]` |
| **Mode `0` — Daytime Flow** | `12:00–16:59` | Base `1.25x` × road jitter (`0.78 / 1.0 / 1.42`) | Dynamic `[CLR]` / `[MOD]` / `[JAM]` |
| **Mode `0` — Free Flow** | `22:00–07:59` | Base `1.00x` × road jitter (`0.78 / 1.0 / 1.42`) | Mostly `[CLR]` / `[MOD]` |
| **Mode `1 / 2 / 3` — Manual** | User input `1`, `2`, or `3` | Uniform `1.0x` (Low), `1.5x` (Med), `2.3x` (High) | `[CLR]` Green / `[MOD]` Yellow / `[JAM]` Red |

> [!TIP]
> **Google Maps-Style Rerouting**: In Dijkstra mode, the navigator runs both a **live-traffic pass** and a **free-flow baseline pass** (`use_traffic = false`) to report exact minutes saved when detouring around a jam.

---

<h2 id="05-system-architecture" style="font-family: 'Bookman Old Style', 'URW Bookman', 'Georgia', serif; color: #00ff99;">🧬 05. System Architecture</h2>

```mermaid
flowchart TD
    A["main() Startup &amp; buildDehradunMap()"] --> B["applyTraffic(map, 0) via System Clock"]
    B --> C{"Main Menu Selection (1-4)"}

    C -->|1: Dijkstra| D["runDijkstraSession()"]
    D --> D1["Live Pass + Free-Flow Baseline"]
    D1 --> D2["animateRoute() + showRouteSummary() (ETA &amp; Saved min)"]

    C -->|2: Prim's MST| E["runPrimsSession()"]
    E --> E1["prims() Min-Cost Emergency Grid"]
    E1 --> E2["Animate 10-Hub MST + Total km/min"]

    C -->|3: Floyd-Warshall| F["runFWSession()"]
    F --> F1["floydWarshall() O(V^3) Precompute"]
    F1 --> F2["Instant (Start, Dest) Query Loop + Route Animation"]

    C -->|4: Exit| G["freeGraph() &amp; Clean Exit"]

    style A fill:#0a0c10,stroke:#00ff99,stroke-width:2px,color:#00ff99
    style C fill:#0a0c10,stroke:#00d4ff,stroke-width:2px,color:#00d4ff
    style D fill:#0a0c10,stroke:#ff007f,stroke-width:2px,color:#ff007f
    style E fill:#0a0c10,stroke:#ff007f,stroke-width:2px,color:#ff007f
    style F fill:#0a0c10,stroke:#ff007f,stroke-width:2px,color:#ff007f
```

---

<h2 id="06-quick-start" style="font-family: 'Bookman Old Style', 'URW Bookman', 'Georgia', serif; color: #00ff99;">🚀 06. Quick Start</h2>

### 📋 Prerequisites
- **Windows OS** (uses `<windows.h>` Console API &amp; CP437 box drawing)
- **MinGW / GCC** (or any Windows C compiler)

```bash
# 1. Compile with strict warnings
gcc -Wall -Wextra Matrix_Navigator.c -o Matrix_Navigator.exe -lm

# 2. Launch the navigator
./Matrix_Navigator.exe
```

---

<h2 id="07-navigation-modes" style="font-family: 'Bookman Old Style', 'URW Bookman', 'Georgia', serif; color: #00ff99;">🎛️ 07. Navigation Modes</h2>

<details open>
<summary><b>⚡ <code>1. Live Fastest Route (Dijkstra)</code> — Single-Source Shortest Time</b></summary>

Prompts for **Start ID (`0–9`)**, **Destination ID (`0–9`)**, and **Traffic Mode (`0–3`)**. Animates node scanning (`*`), traces the fastest route (`█`), and prints total minutes, distance (km), live **ETA (`HH:MM`)**, jam delay, reroute savings, and turn-by-turn road tags.

</details>

<details open>
<summary><b>🛰️ <code>2. Emergency Grid (Prim's MST)</code> — City-Wide Corridor</b></summary>

Computes the minimum-time spanning tree connecting all **10 Dehradun hubs** under selected traffic conditions, animating every corridor edge and reporting total network distance (`km`) and time (`min`).

</details>

<details open>
<summary><b>🧮 <code>3. All-Pairs Matrix (Floyd-Warshall)</code> — Multi-Query Lookup</b></summary>

Precomputes shortest travel times across all pairs once, then lets you query any `(Start, Dest)` pair repeatedly (enter `-1` to return to the main menu) with full animated map rendering and ETA breakdown.

</details>

---

<h2 id="08-license" style="font-family: 'Bookman Old Style', 'URW Bookman', 'Georgia', serif; color: #00ff99;">📜 08. License</h2>

Distributed under the **[MIT License](LICENSE)**.

<div align="center">

---

⭐ **Star this repository if you find Matrix Navigator helpful!** ⭐

</div>
