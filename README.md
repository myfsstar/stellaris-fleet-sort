# Stellaris Fleet Sort (`winmm.dll`)

> **[简体中文](README_ZH.md) | English**  
> **Version**: `v1.0.2` · **Target Game Build**: `Stellaris Corona Borealis v4.6.2 (9281)` · **License**: [MIT](LICENSE)

> **Steam Workshop**: [3855588715](https://steamcommunity.com/sharedfiles/filedetails/?id=3855588715)

![cover](assets/cover.jpg)

A standalone native `winmm.dll` proxy plugin for **Stellaris v4.6.2 (`9281`)**, designed to organize late-game empires with dozens of fleets: featuring **6 military fleet sorting modes in the Outliner (with drag-and-drop, hotkeys, and persistent custom ordering)** and **automatic Fleet Manager template list sorting**.

Injected via a transparent `winmm.dll` proxy with a DirectX 11 Dear ImGui overlay and **zero `.gui` file modifications**, it coexists seamlessly with **UI Overhaul Dynamic (UIOD)**, **Tiny Outliner**, **TMT (`version.dll`)**, and **Crash Diag (`wininet.dll`)**.

---

## In-Game Preview

![In-Game Outliner & Floating Sort Controller](assets/screenshot_outliner.jpg)

---

## Key Features

### 1. Outliner Military Fleet Sorting (Excludes Civilian Ships)
- **6 Sort Modes + Ascending / Descending Toggle**:
  1. **Natural Name**: Natural numeric & Chinese numeral sorting with automatic Paradox `§` color-code stripping;
  2. **Fleet Power**: Sort by live military fleet power;
  3. **Fleet Size**: Sort by naval capacity usage;
  4. **Command Limit**: Sort by fleet command limit;
  5. **Custom Manual**: User-defined order persisted across saves and game restarts;
  6. **Vanilla**: Instant fallback to vanilla ordering at any time.
- **Native-Styled DX11 Docked Button & Floating Panel (Dear ImGui)**:
  - Automatically docks beside the Outliner **Ships** header refresh icon in a matching Stellaris teal theme, dynamically adapting to resolution (2K / 4K) and UI scaling with crisp dynamic vector font rasterization, and hides automatically whenever the Outliner collapses.
  - **Left-click** the button or press **`Alt + F`** to toggle the floating panel (docked neatly to the left of the Outliner so it never covers your fleets); **Right-click** the button to cycle sort modes; **drag the button** to move it anywhere (with a one-click snap-back reset inside the panel).
  - Supports mode switching, asc/desc flipping, **`↑` / `↓` / Top** fine-tuning buttons, **mouse drag-and-drop reordering**, one-click **Capture Current Order as Custom**, and live **`[A-]` / `[100%]` / `[A+]`** panel & font zoom controls (`80%`–`180%`, saved automatically).

### 2. Fleet Manager Left-Side Template List Sorting
- Deterministic multi-key sorting:
  1. Primary: **Command Limit descending**;
  2. Secondary: **Fleet Name natural ascending** (fleets with active ships/names appear before unnamed newly created templates);
  3. Tie-breaker: `std::stable_sort` preserves original relative order on equal keys.
- Sorts a thread-local temporary copy during UI grid synchronization **without mutating underlying game arrays**—zero flicker, safe for saves and multiplayer, and toggleable on the fly in the panel.

### 3. Safe Version Guard (Automatic Pass-Through Fallback)
- Verifies the `stellaris.exe` PE `TimeDateStamp` on startup (`v4.6.2 9281` = `0x6B12A621`).
- If a future Stellaris update changes binary offsets, the plugin automatically degrades into a **zero-hook transparent `winmm.dll` proxy** so the game launches safely without crashing.

---

## Hotkeys

| Hotkey | Action |
| :--- | :--- |
| **`Alt + F`** | Toggle the Fleet Sort floating panel |
| **`Ctrl + Shift + S`** | Cycle Outliner military fleet sort mode (with on-screen toast) |
| **`Alt + ↑` / `Alt + ↓`** | Move the currently selected military fleet up / down by one slot (switches to Custom mode) |
| **`Alt + Home` / `Alt + End`** | Move the currently selected military fleet to the top / bottom |

---

## Installation & Uninstallation

> This is a standalone native DLL plugin. It does **not** need to be enabled in the Stellaris launcher and modifies **zero** vanilla game files.

### Option 1: One-Click Installer (Recommended)
1. Download `Stellaris-Fleet-Sort-v1.0.2-win64.zip` from [GitHub Releases](https://github.com/myfsstar/stellaris-fleet-sort/releases) (or the Steam Workshop folder) and **extract all files**.
2. Close Stellaris if it is running, then double-click `install.bat`.
3. The script automatically detects your Stellaris directory via Steam registry keys and `libraryfolders.vdf` (or lets you drag/paste the path manually) and copies `winmm.dll` into the game root directory.

### Option 2: Manual Installation
1. Copy `winmm.dll` into your Stellaris root directory (next to `stellaris.exe`):
   ```text
   <Stellaris Game Root>/winmm.dll
   ```
2. Launch Stellaris using the default **DirectX 11** renderer.

### Uninstallation
- Run `uninstall.bat` to safely remove `winmm.dll` and `fleet_sort.log` (with an optional prompt to keep or remove your saved sort settings);
- Or simply delete `winmm.dll` (and optionally the generated config/log files below) from the Stellaris root directory.

### Generated Runtime Files (in Stellaris Root Directory)

| File | Purpose |
| :--- | :--- |
| `fleet_sort.ini` | Stores sort mode, direction, Fleet Manager toggle, UI scale (`ui_scale`), and button/panel positions |
| `fleet_sort_orders.ini` | Persists custom manual fleet ID ordering |
| `fleet_sort.log` | UTF-8 diagnostic log recording version check, UI hooks, and DX11/ImGui init status |

---

## Technical Architecture & Compatibility

- **Full 180-Export `winmm.dll` Proxy**: Transparently forwards all 180 system `winmm.dll` exports via `winmm_proxy.def` and x64 assembly trampolines, using lazy thread initialization to keep `DllMain` lock-free.
- **6 Targeted C++ UI Hooks (MinHook)**:
  1. `OutlinerMilUpdate` — Tracks the Outliner military category widget and live screen anchor geometry;
  2. `OutlinerCtrlDtor` — Safely invalidates cached controller pointers on Outliner teardown;
  3. `OutlinerFilterMilFleet` — Applies rule-based or custom fleet sorting after military fleet filtering and refreshes the UI snapshot;
  4. `OutlinerVanillaCmp` — Overrides vanilla insertion/merge comparator as an order-preserving no-op when a custom sort mode is active;
  5. `FmSyncTemplatesGrid` — Supplies a thread-local sorted copy of template IDs to the Fleet Manager grid sync;
  6. `FmPostSyncSelection` — Keeps selection highlights synchronized with the sorted template list.
- **DX11 Overlay Hooks**: Hooks DXGI `IDXGISwapChain::Present` and `ResizeBuffers` to render the Dear ImGui button and panel with zero `.gui` file edits.
- **Mod & Loader Compatibility**:
  - Compatible with UI mods such as **UI Overhaul Dynamic (UIOD)** and **Tiny Outliner**;
  - Coexists cleanly alongside **TMT (`version.dll`)** and **Crash Diag (`wininet.dll`)**.

---

## Building from Source

### Prerequisites
- Windows 10 / 11 (x64)
- Visual Studio 2022 or Build Tools with **MSVC x64 C++ build tools** and `ml64.exe`

### Build Steps
Run from the repository root:

```cmd
build.bat
```

- If `cl.exe` and `ml64.exe` are already in `PATH` (e.g., x64 Native Tools Command Prompt or CI), `build.bat` compiles immediately;
- Otherwise, it automatically locates Visual Studio / Build Tools via `vswhere.exe` and invokes `vcvars64.bat`;
- You may also override the path explicitly via `set VCVARS=<path-to-vcvars64.bat>` before running `build.bat`.
- Output binary: `build\winmm.dll`.

---

## Repository Layout

```text
stellaris-fleet-sort/
├── .github/workflows/build.yml    # GitHub Actions CI build & tag-based Release workflow
├── build.bat                      # MSVC x64 build script with vswhere auto-detection
├── LICENSE                        # MIT License
├── THIRD_PARTY_LICENSES.md        # Third-party license notices (MinHook & Dear ImGui)
├── README.md                      # Chinese documentation
├── README_EN.md                   # English documentation
├── scripts/
│   ├── install.bat                # One-click installer with Steam library auto-detection
│   ├── uninstall.bat              # Safe one-click uninstaller
│   └── 安装说明_INSTALL.txt        # Concise bilingual install guide bundled in releases
├── src/
│   ├── dllmain.cpp                # Entry point, PE version check & safe lifecycle thread
│   ├── winmm_proxy.{def,asm,cpp,h}# Full 180-export transparent winmm.dll proxy
│   ├── game_offsets.h             # Verified RVAs & struct offsets for Stellaris v4.6.2 (9281)
│   ├── game_api.{h,cpp}           # SEH-guarded memory readers & natural/Chinese sorting
│   ├── sort_state.{h,cpp}         # Sorting engine, snapshots & INI persistence
│   ├── game_hooks.{h,cpp}         # 6 MinHook C++ UI hook implementations
│   ├── overlay_dx11.{h,cpp}       # DXGI Present/ResizeBuffers hook + Dear ImGui UI & hotkeys
│   └── logger.{h,cpp}             # Thread-safe UTF-8 logger
└── third_party/
    ├── imgui/                     # Dear ImGui (MIT) + Win32/DX11 backends
    └── minhook/                   # MinHook x64 (BSD-2-Clause)
```

---

## License

Released under the [MIT License](LICENSE). See [THIRD_PARTY_LICENSES.md](THIRD_PARTY_LICENSES.md) for embedded third-party libraries.
