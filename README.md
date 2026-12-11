<div id="top" align="center">

<h1 style="font-family: 'Cooper Black', 'Arial Black', serif; font-size: 4rem; letter-spacing: 2px; color: #00ff99; margin-bottom: 2px; text-shadow: 0 0 25px rgba(0, 255, 153, 0.45);">
  🧭 MATRIX NAVIGATOR 🧭
</h1>

<h3 style="font-family: 'Bookman Old Style', 'URW Bookman', 'Georgia', serif; font-weight: 500; color: #00d4ff; margin-top: 6px; letter-spacing: 0.8px;">
  ◈ <i>Dehradun Real-Time Traffic, Rerouting &amp; Emergency Pathfinder HUD</i> ◈
</h3>

<br/>

[![Language](https://img.shields.io/badge/C-Standard_C99-00ff99?style=for-the-badge&logo=c&logoColor=0a0c10)](#)
[![Platform](https://img.shields.io/badge/Platform-Windows_Win32_API-00d4ff?style=for-the-badge&logo=windows&logoColor=0a0c10)](#)
[![Algorithms](https://img.shields.io/badge/Graph-Dijkstra_%7C_Prim_%7C_FW-ff007f?style=for-the-badge&logo=diagramsdotnet&logoColor=ffffff)](#)
[![Network](https://img.shields.io/badge/Dehradun-10_Hubs_%7C_43.9_km-00ff66?style=for-the-badge&logo=googlemaps&logoColor=0a0c10)](#)
[![License: MIT](https://img.shields.io/badge/License-MIT-a78bfa?style=for-the-badge&logo=open-source-initiative&logoColor=0a0c10)](LICENSE)

<br/>

<p align="center" style="font-family: 'Bookman Old Style', 'URW Bookman', serif; font-size: 1.02rem;">
  <b>✦ <a href="#01-system-overview">Overview</a> ✦</b> &nbsp;•&nbsp;
  <b>✦ <a href="#02-console-hud-gallery">Live HUD</a> ✦</b> &nbsp;•&nbsp;
  <b>✦ <a href="#03-network-graph--telemetry">Network Graph</a> ✦</b> &nbsp;•&nbsp;
  <b>✦ <a href="#04-live-traffic-engine">Traffic Engine</a> ✦</b> &nbsp;•&nbsp;
  <b>✦ <a href="#05-system-architecture">Architecture</a> ✦</b> &nbsp;•&nbsp;
  <b>✦ <a href="#06-quick-start">Quick Start</a> ✦</b> &nbsp;•&nbsp;
  <b>✦ <a href="#07-faq">FAQ</a> ✦</b>
</p>

---

</div>

<h2 id="01-system-overview" style="font-family: 'Bookman Old Style', 'URW Bookman', 'Georgia', serif; color: #00ff99;">🌌 01. System Overview</h2>

<p style="font-family: 'Bookman Old Style', 'URW Bookman', serif; font-size: 1.05rem; line-height: 1.7;">
<b>Matrix Navigator</b> is a zero-dependency <b>C</b> &amp; <b>Win32 Console</b> navigation HUD for <b>Dehradun</b>. It simulates real-time city traffic from your system clock, animates route discovery and path tracing in a split-pane terminal UI, computes exact <b>ETA</b> and congestion delays, and dynamically reroutes around traffic jams across <b>10 hubs</b> and <b>13 bidirectional roads (43.9 km)</b>.
</p>

```
  ┌──────────────────────────┐      ┌──────────────────────────┐      ┌──────────────────────────┐
  │ 🕒 System Clock (time.h) │ ──❯  │ 🚦 applyTraffic() Engine │ ──❯  │ 🖥️  Win32 114x27 HUD     │
  │    Peak / Day / Night    │      │    Dijkstra / Prim / FW  │      │    Animated Route & ETA  │
  └──────────────────────────┘      └──────────────────────────┘      └──────────────────────────┘
```

> [!NOTE]
> **Hardened &amp; Flicker-Free Win32 Rendering**: Clears the screen via native `FillConsoleOutputCharacterA` &amp; `FillConsoleOutputAttribute` (avoiding `system("cls")` shell spawning), hides the blinking cursor during animations, and validates all console inputs safely against `EOF` or malformed entries.

---

<h2 id="02-console-hud-gallery" style="font-family: 'Bookman Old Style', 'URW Bookman', 'Georgia', serif; color: #00ff99;">📸 02. Live Console HUD</h2>

<div align="center">

<kbd>
  <img src="Matrix_Navigator_Preview.png" alt="Matrix Navigator Live Colored Console HUD" width="95%" style="border-radius: 8px; border: 2px solid #00ff99; box-shadow: 0 0 30px rgba(0, 255, 153, 0.25);" />
</kbd>

<br/>
<sub style="font-family: 'Bookman Old Style', 'URW Bookman', serif;"><b>◈ Figure 1.0:</b> Live colored Win32 Console HUD (<code>114x27</code> CP437 map, traffic-colored roads, animated <code>█</code> route, live ETA &amp; turn-by-turn navigation).</sub>

</div>

<div align="right"><sub><a href="#top">↑ Back to Top</a></sub></div>

---

<h2 id="03-network-graph--telemetry" style="font-family: 'Bookman Old Style', 'URW Bookman', 'Georgia', serif; color: #00ff99;">🗺️ 03. Network Graph &amp; Telemetry</h2>

### 🕸️ Interactive Dehradun Road Topology (`10 Hubs` • `13 Roads`)
```mermaid
flowchart LR
    7["7: FRI"] ---|"Chakrata Rd · 3.0 km"| 3["3: Ballupur Chk"]
    3 ---|"Chakrata Rd · 2.8 km"| 0["0: Clock Tower"]
    3 ---|"Kaulagarh Rd · 4.2 km"| 6["6: Rajpur Road"]
    3 ---|"GMS / Bypass · 5.2 km"| 1["1: ISBT"]
    0 ---|"Rajpur Rd · 3.2 km"| 6
    6 ---|"Mussoorie Div · 5.5 km"| 4["4: Max Hospital"]
    6 ---|"Jakhan Rd · 2.0 km"| 5["5: Pacific Mall"]
    0 ---|"EC Road · 1.5 km"| 8["8: Coronation H"]
    0 ---|"Saharanpur Rd · 1.8 km"| 2["2: Railway Stn"]
    2 ---|"Haridwar Rd · 1.9 km"| 8
    2 ---|"Saharanpur Rd · 4.8 km"| 1
    8 ---|"Kedarpur Rd · 4.6 km"| 9["9: Doon Uni"]
    1 ---|"Haridwar Bypass · 3.4 km"| 9

    style 0 fill:#0a0c10,stroke:#00ff99,stroke-width:2px,color:#00ff99
    style 1 fill:#0a0c10,stroke:#ff007f,stroke-width:2px,color:#ff007f
    style 6 fill:#0a0c10,stroke:#00d4ff,stroke-width:2px,color:#00d4ff
```

### 🥧 Road Network Distance Share (`43.9 km` Total)
```mermaid
pie title Dehradun Network Distance Breakdown (km)
    "Arterial & Bypass Corridors (GMS, Haridwar, Saharanpur, Kedarpur)" : 18.0
    "North & Foothill Links (Mussoorie Div, Kaulagarh, FRI, Jakhan)" : 14.7
    "Central City Core (Clock Tower, EC Rd, Rajpur, Haridwar Rd)" : 11.2
```

<details>
<summary><b>📍 Click to Inspect All 10 Hubs, Coordinates &amp; Road Table</b></summary>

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

</details>

<div align="right"><sub><a href="#top">↑ Back to Top</a></sub></div>

---

<h2 id="04-live-traffic-engine" style="font-family: 'Bookman Old Style', 'URW Bookman', 'Georgia', serif; color: #00ff99;">🚦 04. Live Traffic Engine</h2>

<p style="font-family: 'Bookman Old Style', 'URW Bookman', serif; font-size: 1.02rem;">
<code>applyTraffic(g, mode)</code> reads your local system time via <code>localtime(&amp;now)</code> and assigns each road a live congestion multiplier clamped between <code>1.0x</code> and <code>2.6x</code>:
</p>

| Mode / Time Window | Condition | Traffic Multiplier | Map Color &amp; Tag |
| :--- | :--- | :---: | :--- |
| **Mode `0` — Peak Rush Hour** | `08:00–11:59` &amp; `17:00–21:59` | Base `1.65x` × road jitter (`0.78 / 1.0 / 1.42`) | Dynamic 🟢 `[CLR]` / 🟡 `[MOD]` / 🔴 `[JAM]` |
| **Mode `0` — Daytime Flow** | `12:00–16:59` | Base `1.25x` × road jitter (`0.78 / 1.0 / 1.42`) | Dynamic 🟢 `[CLR]` / 🟡 `[MOD]` / 🔴 `[JAM]` |
| **Mode `0` — Free Flow** | `22:00–07:59` | Base `1.00x` × road jitter (`0.78 / 1.0 / 1.42`) | Mostly 🟢 `[CLR]` / 🟡 `[MOD]` |
| **Mode `1 / 2 / 3` — Manual** | User selects `1`, `2`, or `3` | Uniform `1.0x` (Low), `1.5x` (Med), `2.3x` (High) | 🟢 `[CLR]` / 🟡 `[MOD]` / 🔴 `[JAM]` |

> [!TIP]
> **Smart Jam-Avoidance Rerouting**: In Dijkstra mode, Matrix Navigator runs both a **live-traffic pass** and a **free-flow baseline pass** (`use_traffic = false`). Whenever avoiding a jammed road saves at least `~1 min`, the HUD prints `Rerouted: Saves ~X min vs jam`—just like Google Maps.

---

<h2 id="05-system-architecture" style="font-family: 'Bookman Old Style', 'URW Bookman', 'Georgia', serif; color: #00ff99;">🧬 05. System Architecture &amp; Algorithms</h2>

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
    F --> F1["floydWarshall() Precompute Matrix"]
    F1 --> F2["Instant (Start, Dest) Query Loop + Route Animation"]

    C -->|4: Exit| G["freeGraph() &amp; Clean Exit"]

    style A fill:#0a0c10,stroke:#00ff99,stroke-width:2px,color:#00ff99
    style C fill:#0a0c10,stroke:#00d4ff,stroke-width:2px,color:#00d4ff
    style D fill:#0a0c10,stroke:#ff007f,stroke-width:2px,color:#ff007f
    style E fill:#0a0c10,stroke:#ff007f,stroke-width:2px,color:#ff007f
    style F fill:#0a0c10,stroke:#ff007f,stroke-width:2px,color:#ff007f
```

| Algorithm | Purpose | Time Complexity | Key Output |
| :--- | :--- | :---: | :--- |
| **Dijkstra** | Fastest route from Start `S` to Dest `D` | $O(V^2 + E)$ | Animated route, ETA (`HH:MM`), km, delay &amp; reroute savings |
| **Prim's MST** | Minimum-delay emergency network across all hubs | $O(V^2 + E)$ | Full 10-hub spanning corridor, total km &amp; total minutes |
| **Floyd-Warshall** | All-pairs shortest-path lookup matrix | $O(V^3)$ | Instant multi-query routing &amp; turn-by-turn breakdown |

<div align="right"><sub><a href="#top">↑ Back to Top</a></sub></div>

---

<h2 id="06-quick-start" style="font-family: 'Bookman Old Style', 'URW Bookman', 'Georgia', serif; color: #00ff99;">🚀 06. Quick Start</h2>

### 📋 Prerequisites
- **Windows OS** (`<windows.h>` Console API &amp; CP437 box drawing)
- **MinGW / GCC** (or any Windows C compiler)

```bash
# 1. Compile with strict warnings enabled
gcc -Wall -Wextra -Werror -Wformat-security Matrix_Navigator.c -o Matrix_Navigator.exe -lm

# 2. Launch the navigator
./Matrix_Navigator.exe
```

### 🎛️ Interactive Mode Walkthroughs

<details open>
<summary><b>⚡ <code>1. Live Fastest Route (Dijkstra)</code> — Sample Run</b></summary>

1. Enter `1` at the main menu.
2. Enter Start ID (e.g. `0` for **Clock Tower**) and Destination ID (e.g. `1` for **ISBT**).
3. Enter Traffic Mode `0` for **Live System-Clock Traffic** (or `1` / `2` / `3` for manual override).
4. Watch the yellow `*` exploration scan, followed by the cyan `█` route animation and live ETA summary.

</details>

<details>
<summary><b>🛰️ <code>2. Emergency Grid (Prim's MST)</code> — Sample Run</b></summary>

1. Enter `2` at the main menu.
2. Choose Traffic Mode (`0` for Live or `1–3` for manual).
3. Watch the emergency corridor link all **10 Dehradun hubs** with total network km and travel time.

</details>

<details>
<summary><b>🧮 <code>3. All-Pairs Matrix (Floyd-Warshall)</code> — Sample Run</b></summary>

1. Enter `3` at the main menu and pick your Traffic Mode (`0–3`).
2. Enter any `(Start, Dest)` pair repeatedly for instant precomputed lookup and route animation.
3. Enter `-1` as Start ID to return to the main menu.

</details>

---

<h2 id="07-faq" style="font-family: 'Bookman Old Style', 'URW Bookman', 'Georgia', serif; color: #00ff99;">❓ 07. FAQ</h2>

<details>
<summary><b>🌐 Does Matrix Navigator require an internet connection or Google Maps API key?</b></summary>
<br/>
No. It runs <b>100% offline</b> using realistic Dehradun road distances/times and a local clock-driven traffic engine (<code>localtime</code> + per-road variation updated every 2 minutes).
</details>

<details>
<summary><b>🪟 Why is Windows required?</b></summary>
<br/>
The HUD uses native Win32 Console APIs (<code>SetConsoleCursorPosition</code>, <code>SetConsoleTextAttribute</code>, <code>FillConsoleOutputCharacterA</code>, <code>SetConsoleOutputCP(437)</code>) from <code>&lt;windows.h&gt;</code> for flicker-free colored rendering.
</details>

<details>
<summary><b>📦 Should I commit <code>Matrix_Navigator.exe</code> to Git?</b></summary>
<br/>
No—<code>*.exe</code> is ignored in <code>.gitignore</code> so the repository stays clean with only C source code, documentation, and preview assets.
</details>

---

<h2 id="08-license" style="font-family: 'Bookman Old Style', 'URW Bookman', 'Georgia', serif; color: #00ff99;">📜 08. License</h2>

Distributed under the **[MIT License](LICENSE)**.

<div align="center">

---

⭐ **Star this repository if you find Matrix Navigator helpful!** ⭐

<br/>
<sub><a href="#top">↑ Back to Top</a></sub>

</div>
