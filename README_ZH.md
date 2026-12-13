# Stellaris Fleet Sort (`winmm.dll`)

> **简体中文 | [English](README.md)**  
> **当前版本**：`v1.0.2` · **适用游戏版本**：`Stellaris Corona Borealis v4.6.2 (9281)` · **协议**：[MIT](LICENSE)

> **Steam 创意工坊**：[3855588715](https://steamcommunity.com/sharedfiles/filedetails/?id=3855588715)

![cover](assets/cover.jpg)

适用于 **《群星 (Stellaris)》v4.6.2 (`9281`)** 的独立底层代理 DLL 插件，专注解决中后期舰队数量庞大时难以整理的痛点：支持**右侧大纲军事舰队 6 种排序模式 + 手动拖拽/热键持久化排序**，以及**舰队管理器左侧模板列表自动排序**。

采用原生 `winmm.dll` 透明代理注入与 DirectX 11 悬浮渲染，**零 `.gui` 文件修改**，与 **UI Overhaul Dynamic (UIOD)**、**Tiny Outliner**、**TMT (`version.dll`)** 及 **Crash Diag (`wininet.dll`)** 等插件完全兼容共存。

---

## 实机效果预览

![游戏内悬浮排序控制器与大纲效果](assets/screenshot_outliner.jpg)

---

## 核心功能亮点

### 1. 右侧大纲军事舰队自由排序（不影响民用舰船）
- **6 种排序模式 + 升降序自由切换**：
  1. **名称自然序**：原生支持中文数字（如一、二、十、百等）与阿拉伯数字自然排序，自动剥离 Paradox `§` 颜色转义码；
  2. **舰队战力**：按实时军事战力排序；
  3. **舰队规模**：按当前占用海军容量排序；
  4. **指挥上限**：按舰队指挥上限排序；
  5. **手动自定义**：按玩家自定义顺序排列，跨重启与读档持久化保存；
  6. **原版顺序**：随时一键恢复原版逻辑。
- **原生质感 DX11 悬浮按钮与控制面板（Dear ImGui）**：
  - 进入对局后，群星青绿边框风格的排序按钮**自动锚定在大纲「舰船」标题栏「刷新」图标正左侧**，自动适配 2K / 4K 高分屏与游戏 UI 缩放（基于 Dear ImGui 动态矢量字体图集，放大清晰锐利），大纲收起时同步隐藏，不遮挡任何原版文字。
  - **左键单击**按钮或按 **`Alt + F`** 展开/收起悬浮面板（默认贴靠大纲左侧，不遮挡舰队列表）；**右键单击**按钮直接循环切换排序模式；**按住按钮本体拖动**可自由摆放位置（面板内提供「按钮贴回大纲」一键复位）。
  - 面板内支持一键切换排序模式、升降序翻转、**`↑` / `↓` / `顶`** 微调、**鼠标直接拖拽舰队行排序**、一键**「固化当前顺序为手动」**，以及右上角 **`[A-]` / `[100%]` / `[A+]`** 实时调节面板与字体缩放（`80% ~ 180%`，自动持久化记忆）。

### 2. 舰队管理器左侧模板列表自动排序
- 多级稳定排序策略：
  1. 优先按 **指挥上限（`command_limit`）降序** 排列；
  2. 指挥上限相同时，按 **舰队名称自然序升序** 排列（拥有实体舰船/真名的舰队排在新建无名模板之前）；
  3. 名称也相同时（如多个新建空模板），使用 `std::stable_sort` **保持原有相对顺序不变**。
- 仅在 UI 同步渲染视图时对线程局部临时副本排序，**不篡改游戏底层数组**，零闪烁、不破坏联机与存档状态，面板内可随时开关。

### 3. 版本安全保护（自动降级）
- 启动时自动校验 `stellaris.exe` 的 PE 时间戳（v4.6.2 `9281` = `0x6B12A621`）。
- 若游戏未来版本更新导致内存偏移变化，插件会自动退化为**纯透明 `winmm.dll` 转发代理**，不挂载任何 Hook，避免游戏崩溃或闪退。

---

## 快捷键一览

| 快捷键 | 功能说明 |
| :--- | :--- |
| **`Alt + F`** | 展开 / 收起舰队排序悬浮面板 |
| **`Ctrl + Shift + S`** | 循环切换大纲军事舰队排序模式（屏幕顶部弹出提示） |
| **`Alt + ↑` / `Alt + ↓`** | 将当前游戏内选中的军事舰队上移 / 下移一位（自动切为手动顺序） |
| **`Alt + Home` / `Alt + End`** | 将当前游戏内选中的军事舰队一键置顶 / 置底 |

---

## 安装与卸载

> 本插件为独立原生 DLL，**无需**在群星启动器中启用，也**不修改**任何原版游戏文件。

### 方式一：一键脚本安装（推荐）
1. 从 [GitHub Releases](https://github.com/myfsstar/stellaris-fleet-sort/releases) 或 Steam 创意工坊压缩包下载 `Stellaris-Fleet-Sort-v1.0.2-win64.zip` 并**完整解压**。
2. 确保《群星》已关闭，双击运行 `install.bat`。
3. 脚本会自动从 Steam 注册表与 `libraryfolders.vdf` 定位游戏根目录（若未找到可手动拖入或粘贴目录），并将 `winmm.dll` 复制到游戏根目录。

### 方式二：手动安装
1. 将 `winmm.dll` 复制到《群星》游戏根目录（与 `stellaris.exe` 同级）：
   ```text
   <Stellaris游戏根目录>/winmm.dll
   ```
2. 以默认的 **DirectX 11** 模式启动游戏即可生效。

### 卸载方式
- 运行 `uninstall.bat`，脚本会自动安全清理 `winmm.dll` 与 `fleet_sort.log`，并询问是否保留个人排序配置；
- 或手动删除游戏根目录下的 `winmm.dll`（及可选清理下方生成文件），对原版游戏与存档零残留。

### 运行时生成文件（位于游戏根目录）

| 文件 | 用途 |
| :--- | :--- |
| `fleet_sort.ini` | 保存排序模式、升降序、舰队管理器开关、面板缩放倍率（`ui_scale`）、按钮与面板位置 |
| `fleet_sort_orders.ini` | 持久化保存手动自定义舰队 ID 顺序 |
| `fleet_sort.log` | UTF-8 运行日志，用于核对版本校验、6 处 UI Hook 及 DX11/ImGui 状态 |

---

## 技术原理与兼容性

- **全量透明 `winmm.dll` 代理**：通过 `winmm_proxy.def` + x64 汇编跳板转发系统 `winmm.dll` 全部 180 个导出函数，采用惰性初始化线程确保 `DllMain` 零锁冲突。
- **6 处精准 C++ UI Hook（MinHook）**：
  1. `OutlinerMilUpdate` — 捕获大纲军事分类控件与实时锚点坐标；
  2. `OutlinerCtrlDtor` — 跟随大纲控制器生命周期安全清理指针；
  3. `OutlinerFilterMilFleet` — 在大纲过滤完军事舰队后执行自定义规则/手动排序并更新快照；
  4. `OutlinerVanillaCmp` — 非原版模式下接管内联插入排序与归并排序比较器，保序直通；
  5. `FmSyncTemplatesGrid` — 为舰队管理器模板列表生成线程局部排序副本；
  6. `FmPostSyncSelection` — 保持模板高亮选中态与排序后网格严格一致。
- **DX11 渲染 Hook**：挂载 DXGI `IDXGISwapChain::Present` 与 `ResizeBuffers`，内嵌 Dear ImGui 绘制原生风格按钮与悬浮面板，不触碰任何 `.gui` 文件。
- **高兼容性**：
  - 兼容各类界面 Mod（如 **UI Overhaul Dynamic**、**Tiny Outliner** 等）；
  - 与 **TMT (`version.dll`)**、**Crash Diag (`wininet.dll`)** 等占用不同代理 DLL 名称的底层工具无缝共存。

---

## 从源码编译

### 环境要求
- Windows 10 / 11 (x64)
- Visual Studio 2022 / Build Tools（需包含 **MSVC x64 生成工具** 与 `ml64.exe`）

### 编译步骤
在仓库根目录直接执行：

```cmd
build.bat
```

- 若当前终端已处于 MSVC x64 开发者命令提示符（PATH 中已有 `cl.exe` 与 `ml64.exe`），脚本会直接编译；
- 否则脚本会自动调用 `vswhere.exe` 探测本机 Visual Studio / Build Tools 并初始化 `vcvars64.bat`；
- 也可通过环境变量显式指定：`set VCVARS=<你的vcvars64.bat路径>` 后再运行 `build.bat`。
- 编译产物输出至 `build\winmm.dll`。

---

## 目录结构

```text
stellaris-fleet-sort/
├── .github/workflows/build.yml    # GitHub Actions 自动编译与 Release 打包
├── build.bat                      # MSVC x64 一键编译脚本（支持 vswhere 自动探测）
├── LICENSE                        # MIT 开源协议
├── THIRD_PARTY_LICENSES.md        # 第三方库开源协议汇总（MinHook / Dear ImGui）
├── README.md                      # 中文说明文档
├── README_EN.md                   # 英文说明文档
├── scripts/
│   ├── install.bat                # 玩家一键安装脚本（自动探测 Steam 游戏目录）
│   ├── uninstall.bat              # 玩家一键安全卸载脚本
│   └── 安装说明_INSTALL.txt        # 发行包附带简明安装指南
├── src/
│   ├── dllmain.cpp                # 入口、版本校验与安全启停线程
│   ├── winmm_proxy.{def,asm,cpp,h}# 系统 winmm.dll 180 导出全量透明转发
│   ├── game_offsets.h             # Stellaris v4.6.2 (9281) RVA 与结构体偏移
│   ├── game_api.{h,cpp}           # SEH 保护的游戏内存读取与中文自然排序
│   ├── sort_state.{h,cpp}         # 排序引擎、线程安全快照与 INI 持久化
│   ├── game_hooks.{h,cpp}         # 6 处 MinHook C++ UI 挂载点
│   ├── overlay_dx11.{h,cpp}       # DXGI Present/ResizeBuffers Hook + Dear ImGui 面板与热键
│   └── logger.{h,cpp}             # 线程安全 UTF-8 日志
└── third_party/
    ├── imgui/                     # Dear ImGui (MIT) + Win32/DX11 后端
    └── minhook/                   # MinHook x64 (BSD-2-Clause)
```

---

## 开源协议

本项目基于 [MIT License](LICENSE) 开源；内嵌第三方库授权信息详见 [THIRD_PARTY_LICENSES.md](THIRD_PARTY_LICENSES.md)。
