#include "overlay_dx11.h"
#include "sort_state.h"
#include "game_api.h"
#include "logger.h"

#include <windows.h>
#include <d3d11.h>
#include <dxgi.h>
#include <cstdio>
#include <cstring>
#include <mutex>
#include <string>
#include <vector>

#include "MinHook.h"
#include "imgui.h"
#include "imgui_internal.h"
#include "imgui_impl_win32.h"
#include "imgui_impl_dx11.h"

extern IMGUI_IMPL_API LRESULT ImGui_ImplWin32_WndProcHandler(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam);

namespace overlay {

using FnPresent       = HRESULT(__stdcall*)(IDXGISwapChain* pSwapChain, UINT SyncInterval, UINT Flags);
using FnResizeBuffers = HRESULT(__stdcall*)(IDXGISwapChain* pSwapChain, UINT BufferCount, UINT Width, UINT Height, DXGI_FORMAT NewFormat, UINT SwapChainFlags);

static FnPresent       g_origPresent       = nullptr;
static FnResizeBuffers g_origResizeBuffers = nullptr;

static ID3D11Device*           g_device     = nullptr;
static ID3D11DeviceContext*    g_context    = nullptr;
static ID3D11RenderTargetView* g_rtv        = nullptr;
static HWND                    g_hwnd       = nullptr;
static WNDPROC                 g_origWndProc = nullptr;
static bool                    g_imguiInit  = false;
static bool                    g_shuttingDown = false;

static std::mutex g_toastMtx;
static std::string g_toastText;
static uint64_t    g_toastExpireMs = 0;

static bool   g_btnPressing    = false;
static bool   g_btnDragging    = false;
static ImVec2 g_dragStartMouse = ImVec2(0.0f, 0.0f);
static ImVec2 g_dragStartPos   = ImVec2(0.0f, 0.0f);
static ImVec2 g_dragCurPos     = ImVec2(0.0f, 0.0f);

void ShowToast(const char* textUtf8) {
    if (!textUtf8) return;
    std::lock_guard<std::mutex> lk(g_toastMtx);
    g_toastText = textUtf8;
    g_toastExpireMs = GetTickCount64() + 2400;
}

static void FormatPower(int64_t power, char* out, size_t cap) {
    if (power >= 1000000) {
        snprintf(out, cap, "%.1fM", static_cast<double>(power) / 1000000.0);
    } else if (power >= 1000) {
        snprintf(out, cap, "%.1fK", static_cast<double>(power) / 1000.0);
    } else {
        snprintf(out, cap, "%lld", static_cast<long long>(power));
    }
}

static void ApplyStellarisTheme() {
    ImGuiStyle& s = ImGui::GetStyle();
    s.WindowRounding    = 4.0f;
    s.FrameRounding     = 3.0f;
    s.GrabRounding      = 3.0f;
    s.ScrollbarRounding = 3.0f;
    s.WindowBorderSize  = 1.0f;
    s.FrameBorderSize   = 1.0f;
    s.WindowPadding     = ImVec2(10.0f, 8.0f);
    s.FramePadding      = ImVec2(7.0f, 4.0f);
    s.ItemSpacing       = ImVec2(6.0f, 5.0f);

    ImVec4* c = s.Colors;
    c[ImGuiCol_Text]                 = ImVec4(0.88f, 0.95f, 0.95f, 1.00f);
    c[ImGuiCol_TextDisabled]         = ImVec4(0.50f, 0.65f, 0.68f, 1.00f);
    c[ImGuiCol_WindowBg]             = ImVec4(0.04f, 0.10f, 0.14f, 0.93f);
    c[ImGuiCol_ChildBg]              = ImVec4(0.03f, 0.08f, 0.11f, 0.85f);
    c[ImGuiCol_PopupBg]              = ImVec4(0.05f, 0.12f, 0.17f, 0.96f);
    c[ImGuiCol_Border]               = ImVec4(0.14f, 0.36f, 0.42f, 0.85f);
    c[ImGuiCol_FrameBg]              = ImVec4(0.07f, 0.17f, 0.22f, 0.90f);
    c[ImGuiCol_FrameBgHovered]       = ImVec4(0.11f, 0.27f, 0.34f, 0.95f);
    c[ImGuiCol_FrameBgActive]        = ImVec4(0.15f, 0.38f, 0.44f, 1.00f);
    c[ImGuiCol_TitleBg]              = ImVec4(0.04f, 0.12f, 0.16f, 0.96f);
    c[ImGuiCol_TitleBgActive]        = ImVec4(0.06f, 0.19f, 0.24f, 0.98f);
    c[ImGuiCol_Button]               = ImVec4(0.09f, 0.23f, 0.29f, 0.92f);
    c[ImGuiCol_ButtonHovered]        = ImVec4(0.14f, 0.36f, 0.42f, 0.98f);
    c[ImGuiCol_ButtonActive]         = ImVec4(0.18f, 0.50f, 0.52f, 1.00f);
    c[ImGuiCol_Header]               = ImVec4(0.11f, 0.30f, 0.35f, 0.78f);
    c[ImGuiCol_HeaderHovered]        = ImVec4(0.15f, 0.42f, 0.46f, 0.88f);
    c[ImGuiCol_HeaderActive]         = ImVec4(0.18f, 0.52f, 0.54f, 0.95f);
    c[ImGuiCol_CheckMark]            = ImVec4(0.24f, 0.84f, 0.76f, 1.00f);
    c[ImGuiCol_Separator]            = ImVec4(0.14f, 0.35f, 0.40f, 0.75f);
    c[ImGuiCol_ScrollbarBg]          = ImVec4(0.03f, 0.08f, 0.11f, 0.70f);
    c[ImGuiCol_ScrollbarGrab]        = ImVec4(0.14f, 0.34f, 0.40f, 0.90f);
    c[ImGuiCol_ScrollbarGrabHovered] = ImVec4(0.19f, 0.48f, 0.52f, 0.95f);
    c[ImGuiCol_ScrollbarGrabActive]  = ImVec4(0.24f, 0.62f, 0.64f, 1.00f);
}

static void LoadChineseFont() {
    ImGuiIO& io = ImGui::GetIO();
    ImFontGlyphRangesBuilder builder;
    builder.AddRanges(io.Fonts->GetGlyphRangesChineseFull());
    builder.AddText("↑↓⇅▲▼≡★✓×→←");
    ImVector<ImWchar> ranges;
    builder.BuildRanges(&ranges);

    const char* candidates[] = {
        "C:\\Windows\\Fonts\\msyh.ttc",
        "C:\\Windows\\Fonts\\msyh.ttf",
        "C:\\Windows\\Fonts\\simhei.ttf",
        "C:\\Windows\\Fonts\\simsun.ttc",
    };

    ImFontConfig cfg;
    cfg.OversampleH = 2;
    cfg.OversampleV = 1;
    cfg.PixelSnapH  = true;

    for (const char* path : candidates) {
        if (GetFileAttributesA(path) != INVALID_FILE_ATTRIBUTES) {
            if (io.Fonts->AddFontFromFileTTF(path, 16.0f, &cfg, ranges.Data)) {
                fslog::Info("Loaded UI font: %s", path);
                return;
            }
        }
    }
    fslog::Info("Falling back to default ImGui font");
    io.Fonts->AddFontDefault();
}

static void CreateRenderTarget(IDXGISwapChain* sc) {
    if (!sc || !g_device) return;
    ID3D11Texture2D* backBuf = nullptr;
    if (SUCCEEDED(sc->GetBuffer(0, __uuidof(ID3D11Texture2D), reinterpret_cast<void**>(&backBuf))) && backBuf) {
        g_device->CreateRenderTargetView(backBuf, nullptr, &g_rtv);
        backBuf->Release();
    }
}

static void ReleaseRenderTarget() {
    if (g_rtv) {
        g_rtv->Release();
        g_rtv = nullptr;
    }
}

static LRESULT CALLBACK Hook_WndProc(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    if (g_imguiInit && !g_shuttingDown) {
        // Handle global hotkeys before game sees them (only when not typing in a text box)
        if (msg == WM_SYSKEYDOWN || msg == WM_KEYDOWN) {
            bool alt   = (GetKeyState(VK_MENU) & 0x8000) != 0;
            bool ctrl  = (GetKeyState(VK_CONTROL) & 0x8000) != 0;
            bool shift = (GetKeyState(VK_SHIFT) & 0x8000) != 0;
            bool repeat = (lParam & (1 << 30)) != 0;

            if (!repeat) {
                bool inGame = false;
                auto snap = sortstate::GetOutlinerSnapshot(&inGame);

                // Alt + F: toggle expanded panel
                if (alt && !ctrl && !shift && wParam == 'F' && inGame) {
                    UiConfig cfg = sortstate::GetUiConfig();
                    cfg.panelExpanded = !cfg.panelExpanded;
                    sortstate::SetUiConfig(cfg);
                    return 0;
                }

                // Ctrl + Shift + S: cycle Outliner sort mode
                if (ctrl && shift && !alt && wParam == 'S' && inGame) {
                    sortstate::CycleOutlinerMode();
                    char buf[128];
                    snprintf(buf, sizeof(buf), "大纲舰队排序：%s (%s)",
                        sortstate::ModeNameZh(sortstate::GetOutlinerMode()),
                        sortstate::GetOutlinerDesc() ? "降序" : "升序");
                    ShowToast(buf);
                    return 0;
                }

                // Alt + Up / Down / Home / End: reorder currently selected military fleet
                if (alt && !ctrl && !shift && inGame) {
                    if (wParam == VK_UP) {
                        if (sortstate::MoveSelectedFleetStep(-1)) ShowToast("选中舰队已上移");
                        return 0;
                    }
                    if (wParam == VK_DOWN) {
                        if (sortstate::MoveSelectedFleetStep(+1)) ShowToast("选中舰队已下移");
                        return 0;
                    }
                    if (wParam == VK_HOME || wParam == VK_END) {
                        uint32_t selId = 0xFFFFFFFFu;
                        for (const auto& f : snap) {
                            if (f.isSelected) { selId = f.id; break; }
                        }
                        if (selId != 0xFFFFFFFFu) {
                            if (sortstate::MoveFleetToEdge(selId, wParam == VK_HOME)) {
                                ShowToast(wParam == VK_HOME ? "选中舰队已置顶" : "选中舰队已置底");
                            }
                        }
                        return 0;
                    }
                }
            }
        }

        bool isKeyMsg =
            (msg == WM_KEYDOWN || msg == WM_KEYUP || msg == WM_CHAR ||
             msg == WM_SYSKEYDOWN || msg == WM_SYSKEYUP || msg == WM_SYSCHAR);
        // Never feed keyboard keys to ImGui (our panel has no text inputs; prevents Ctrl+Tab windowing popup
        // or any ImGui shortcut from interfering with Stellaris hotkeys).
        if (!isKeyMsg) {
            ImGui_ImplWin32_WndProcHandler(hWnd, msg, wParam, lParam);
        }
        ImGuiIO& io = ImGui::GetIO();

        // Block mouse clicks/scroll from bleeding into Stellaris when interacting with our overlay
        bool isMouseMsg =
            (msg >= WM_MOUSEFIRST && msg <= WM_MOUSELAST) ||
            msg == WM_SETCURSOR;
        if (isMouseMsg && io.WantCaptureMouse) {
            return 1;
        }
    }

    return CallWindowProcW(g_origWndProc, hWnd, msg, wParam, lParam);
}

static void RenderOverlayUI() {
    bool inGame = false;
    std::vector<FleetInfo> fleets = sortstate::GetOutlinerSnapshot(&inGame);

    // Also render toast if active (even briefly after mode toggle)
    std::string toast;
    {
        std::lock_guard<std::mutex> lk(g_toastMtx);
        if (!g_toastText.empty() && GetTickCount64() < g_toastExpireMs) {
            toast = g_toastText;
        }
    }

    ImGuiIO& io = ImGui::GetIO();
    float dispW = io.DisplaySize.x;
    float dispH = io.DisplaySize.y;
    if (dispW <= 100.0f || dispH <= 100.0f) return;

    if (!toast.empty()) {
        ImGui::SetNextWindowPos(ImVec2(dispW * 0.5f, 54.0f), ImGuiCond_Always, ImVec2(0.5f, 0.0f));
        ImGui::SetNextWindowBgAlpha(0.88f);
        ImGuiWindowFlags tf =
            ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoMove |
            ImGuiWindowFlags_AlwaysAutoResize | ImGuiWindowFlags_NoSavedSettings |
            ImGuiWindowFlags_NoFocusOnAppearing | ImGuiWindowFlags_NoInputs;
        if (ImGui::Begin("##FleetSortToast", nullptr, tf)) {
            ImGui::TextColored(ImVec4(0.32f, 0.92f, 0.84f, 1.0f), "%s", toast.c_str());
        }
        ImGui::End();
    }

    // Hide main floating button / panel on main menu
    if (!inGame) return;

    UiConfig uiCfg = sortstate::GetUiConfig();
    OutlinerSortMode mode = sortstate::GetOutlinerMode();
    bool desc = sortstate::GetOutlinerDesc();
    OutlinerAnchor anchor = gameapi::QueryOutlinerAnchor();
    float uiScaleX = (anchor.valid && anchor.scaleX > 0.5f && anchor.scaleX < 3.0f) ? anchor.scaleX : 1.0f;
    float uiScaleY = (anchor.valid && anchor.scaleY > 0.5f && anchor.scaleY < 3.0f) ? anchor.scaleY : 1.0f;

    // 1. Native-styled Outliner header toggle button (when collapsed)
    if (!uiCfg.panelExpanded) {
        // When auto-anchored to the Outliner, hide seamlessly whenever the Outliner is closed/sliding out
        if (!uiCfg.btnPosSaved && anchor.valid && !anchor.visible) {
            g_btnPressing = false;
            g_btnDragging = false;
            return;
        }

        char label[64];
        if (mode == OutlinerSortMode::Vanilla) {
            snprintf(label, sizeof(label), "⇅ 原版");
        } else if (mode == OutlinerSortMode::Custom) {
            snprintf(label, sizeof(label), "⇅ 手动");
        } else {
            snprintf(label, sizeof(label), "⇅ %s%s", sortstate::ModeNameZh(mode), desc ? "↓" : "↑");
        }

        float fontScale = uiScaleY * 0.88f;
        if (fontScale < 0.78f) fontScale = 0.78f;
        if (fontScale > 1.45f) fontScale = 1.45f;

        ImVec2 rawTextSz = ImGui::CalcTextSize(label);
        float padX = 6.0f * uiScaleX;
        float btnW = rawTextSz.x * fontScale + padX * 2.0f;
        if (btnW < 58.0f * uiScaleX) btnW = 58.0f * uiScaleX;
        float btnH = 22.0f * uiScaleY;

        ImVec2 pos;
        if (g_btnDragging) {
            pos = g_dragCurPos;
        } else if (uiCfg.btnPosSaved) {
            pos = ImVec2(uiCfg.btnPosX, uiCfg.btnPosY);
        } else if (anchor.valid && anchor.visible) {
            // Sit flush in outliner_tab_window header, 6 logical px left of the native rearrange button (x=-60, y=12, 20x20)
            pos.x = anchor.physX + anchor.physW - 66.0f * uiScaleX - btnW;
            pos.y = anchor.physY + 11.0f * uiScaleY;
            // Never collide with the left header title text ("舰船" occupies ~13..74 logical px)
            float minLeftX = anchor.physX + 74.0f * uiScaleX;
            if (pos.x < minLeftX) pos.x = minLeftX;
        } else {
            // Fallback before first outliner update tick
            pos.x = dispW - 66.0f - btnW;
            pos.y = 197.0f;
        }

        // Clamp into viewport
        if (pos.x < 2.0f) pos.x = 2.0f;
        if (pos.y < 2.0f) pos.y = 2.0f;
        if (pos.x > dispW - btnW - 2.0f) pos.x = dispW - btnW - 2.0f;
        if (pos.y > dispH - btnH - 2.0f) pos.y = dispH - btnH - 2.0f;

        ImGui::SetNextWindowPos(pos, ImGuiCond_Always);
        ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(0.0f, 0.0f));
        ImGui::PushStyleVar(ImGuiStyleVar_WindowBorderSize, 0.0f);
        ImGui::PushStyleVar(ImGuiStyleVar_WindowMinSize, ImVec2(10.0f, 10.0f));
        ImGui::PushStyleVar(ImGuiStyleVar_FrameRounding, 1.0f);
        ImGui::PushStyleVar(ImGuiStyleVar_FrameBorderSize, 1.0f);
        ImGui::PushStyleVar(ImGuiStyleVar_FramePadding, ImVec2(padX, 0.0f));

        ImGui::PushStyleColor(ImGuiCol_Border,        ImVec4(0.24f, 0.65f, 0.60f, 0.88f));
        ImGui::PushStyleColor(ImGuiCol_Button,        ImVec4(0.03f, 0.13f, 0.14f, 0.78f));
        ImGui::PushStyleColor(ImGuiCol_ButtonHovered, ImVec4(0.08f, 0.28f, 0.30f, 0.92f));
        ImGui::PushStyleColor(ImGuiCol_ButtonActive,  ImVec4(0.14f, 0.40f, 0.42f, 0.98f));
        ImGui::PushStyleColor(ImGuiCol_Text,          ImVec4(0.82f, 0.97f, 0.94f, 1.00f));

        ImGuiWindowFlags bf =
            ImGuiWindowFlags_NoDecoration | ImGuiWindowFlags_NoBackground | ImGuiWindowFlags_NoMove |
            ImGuiWindowFlags_AlwaysAutoResize | ImGuiWindowFlags_NoSavedSettings |
            ImGuiWindowFlags_NoFocusOnAppearing;

        if (ImGui::Begin("##FleetSortMiniBtn", nullptr, bf)) {
            ImGui::SetWindowFontScale(fontScale);
            ImGui::Button(label, ImVec2(btnW, btnH));

            // Direct drag on the button itself (>=4px moves freely; click opens panel; right-click cycles mode)
            if (ImGui::IsItemActivated() && ImGui::IsMouseDown(ImGuiMouseButton_Left)) {
                g_btnPressing    = true;
                g_btnDragging    = false;
                g_dragStartMouse = io.MousePos;
                g_dragStartPos   = pos;
                g_dragCurPos     = pos;
            }
            if (g_btnPressing && ImGui::IsMouseDown(ImGuiMouseButton_Left)) {
                float dx = io.MousePos.x - g_dragStartMouse.x;
                float dy = io.MousePos.y - g_dragStartMouse.y;
                if (!g_btnDragging && (dx * dx + dy * dy) >= 16.0f) {
                    g_btnDragging = true;
                }
                if (g_btnDragging) {
                    g_dragCurPos = ImVec2(g_dragStartPos.x + dx, g_dragStartPos.y + dy);
                }
            }
            if (g_btnPressing && !ImGui::IsMouseDown(ImGuiMouseButton_Left)) {
                if (g_btnDragging) {
                    uiCfg.btnPosSaved = true;
                    uiCfg.btnPosX = g_dragCurPos.x;
                    uiCfg.btnPosY = g_dragCurPos.y;
                    sortstate::SetUiConfig(uiCfg);
                } else if (ImGui::IsItemHovered()) {
                    uiCfg.panelExpanded = true;
                    sortstate::SetUiConfig(uiCfg);
                }
                g_btnPressing = false;
                g_btnDragging = false;
            }

            if (ImGui::IsItemClicked(ImGuiMouseButton_Right)) {
                sortstate::CycleOutlinerMode();
                char buf[128];
                snprintf(buf, sizeof(buf), "大纲舰队排序：%s (%s)",
                    sortstate::ModeNameZh(sortstate::GetOutlinerMode()),
                    sortstate::GetOutlinerDesc() ? "降序" : "升序");
                ShowToast(buf);
            }

            if (ImGui::IsItemHovered() && !g_btnDragging) {
                ImGui::SetWindowFontScale(1.0f);
                ImGui::SetTooltip(
                    "左键：展开舰队排序面板 (Alt+F)\n"
                    "右键：快速切换排序模式 (Ctrl+Shift+S)\n"
                    "按住拖动：自由挪动按钮位置");
            }
        }
        ImGui::End();
        ImGui::PopStyleColor(5);
        ImGui::PopStyleVar(6);
        return;
    }

    // 2. Expanded Fleet Sort Panel (defaults directly to the left of the Outliner so fleets remain visible)
    float defWinX = (anchor.valid && anchor.visible) ? (anchor.physX - 384.0f) : (dispW - 650.0f);
    float defWinY = (anchor.valid && anchor.visible) ? anchor.physY : 148.0f;
    if (defWinX < 20.0f) defWinX = 20.0f;
    ImVec2 winPos = uiCfg.winPosSaved ? ImVec2(uiCfg.winPosX, uiCfg.winPosY) : ImVec2(defWinX, defWinY);
    if (winPos.x < 4.0f) winPos.x = 4.0f;
    if (winPos.y < 4.0f) winPos.y = 4.0f;
    if (winPos.x > dispW - 360.0f) winPos.x = dispW - 360.0f;
    if (winPos.y > dispH - 220.0f) winPos.y = dispH - 220.0f;

    ImGui::SetNextWindowPos(winPos, ImGuiCond_FirstUseEver);
    ImGui::SetNextWindowSize(ImVec2(376.0f, 460.0f), ImGuiCond_FirstUseEver);
    ImGui::SetNextWindowSizeConstraints(ImVec2(340.0f, 260.0f), ImVec2(560.0f, dispH - 40.0f));

    bool open = true;
    ImGuiWindowFlags wf = ImGuiWindowFlags_NoCollapse | ImGuiWindowFlags_NoSavedSettings;
    if (ImGui::Begin("舰队排序控制器  (Alt+F 收起)###FleetSortPanel", &open, wf)) {
        // Section A: Outliner Sort Mode Buttons
        ImGui::TextColored(ImVec4(0.45f, 0.85f, 0.85f, 1.0f), "大纲军事舰队排序");
        ImGui::SameLine();
        ImGui::TextDisabled("(%zu 支)", fleets.size());

        const OutlinerSortMode modes[] = {
            OutlinerSortMode::Custom,
            OutlinerSortMode::Name,
            OutlinerSortMode::Power,
            OutlinerSortMode::Size,
            OutlinerSortMode::CommandLimit,
            OutlinerSortMode::Vanilla,
        };
        for (int i = 0; i < 6; ++i) {
            if (i > 0) ImGui::SameLine();
            bool active = (mode == modes[i]);
            if (active) {
                ImGui::PushStyleColor(ImGuiCol_Button,        ImVec4(0.16f, 0.52f, 0.50f, 1.00f));
                ImGui::PushStyleColor(ImGuiCol_ButtonHovered, ImVec4(0.20f, 0.62f, 0.58f, 1.00f));
            }
            if (ImGui::Button(sortstate::ModeNameZh(modes[i]))) {
                if (active && modes[i] != OutlinerSortMode::Vanilla && modes[i] != OutlinerSortMode::Custom) {
                    sortstate::ToggleOutlinerDesc();
                } else {
                    sortstate::SetOutlinerMode(modes[i], true);
                }
                mode = sortstate::GetOutlinerMode();
                desc = sortstate::GetOutlinerDesc();
            }
            if (active) ImGui::PopStyleColor(2);
        }

        // Direction toggle & Capture-as-Custom
        if (mode != OutlinerSortMode::Vanilla) {
            if (ImGui::Button(desc ? "方向: 降序 ↓" : "方向: 升序 ↑")) {
                sortstate::ToggleOutlinerDesc();
                desc = sortstate::GetOutlinerDesc();
            }
            ImGui::SameLine();
        }
        if (ImGui::Button("固化当前顺序为手动")) {
            sortstate::CaptureCurrentAsCustom();
            ShowToast("已将当前顺序固化为手动排序");
        }
        if (ImGui::IsItemHovered()) {
            ImGui::SetTooltip("以当前大纲显示顺序生成手动列表，之后可自由拖拽或点 ↑↓ 微调");
        }
        if (uiCfg.btnPosSaved) {
            ImGui::SameLine();
            if (ImGui::Button("按钮贴回大纲")) {
                uiCfg.btnPosSaved = false;
                uiCfg.btnPosX = -1.0f;
                uiCfg.btnPosY = -1.0f;
                sortstate::SetUiConfig(uiCfg);
                ShowToast("按钮已恢复自动贴合大纲标题栏");
            }
        }

        ImGui::Separator();

        // Section B: Interactive Fleet List (Buttons + Drag-and-Drop)
        float footerHeight = 68.0f;
        if (ImGui::BeginChild("##FleetListScroll", ImVec2(0.0f, -footerHeight), true)) {
            if (fleets.empty()) {
                ImGui::TextDisabled("当前没有军事舰队");
            } else {
                for (size_t i = 0; i < fleets.size(); ++i) {
                    const auto& f = fleets[i];
                    ImGui::PushID(static_cast<int>(f.id));

                    // Highlight currently selected fleet in game
                    if (f.isSelected) {
                        ImGui::PushStyleColor(ImGuiCol_Header, ImVec4(0.15f, 0.44f, 0.42f, 0.85f));
                    }

                    char powStr[32];
                    FormatPower(f.power, powStr, sizeof(powStr));

                    // Reserve space on right for 3 compact buttons (↑ ↓ 顶)
                    float availW = ImGui::GetContentRegionAvail().x;
                    float btnGroupW = 78.0f;
                    float rowW = availW - btnGroupW;
                    if (rowW < 120.0f) rowW = 120.0f;

                    char rowLabel[256];
                    snprintf(rowLabel, sizeof(rowLabel), "%2zu. %s  [%s | %lld/%d]##row",
                        i + 1,
                        f.nameUtf8.empty() ? "(未命名)" : f.nameUtf8.c_str(),
                        powStr,
                        static_cast<long long>(f.curSize),
                        f.cmdLimit);

                    ImGui::Selectable(rowLabel, f.isSelected, ImGuiSelectableFlags_AllowOverlap, ImVec2(rowW, 0.0f));

                    if (f.isSelected) {
                        ImGui::PopStyleColor();
                    }

                    // Drag source
                    if (ImGui::BeginDragDropSource(ImGuiDragDropFlags_SourceAllowNullID)) {
                        uint32_t payloadId = f.id;
                        ImGui::SetDragDropPayload("FLEET_SORT_ID", &payloadId, sizeof(payloadId));
                        ImGui::Text("拖动排序: %s", f.nameUtf8.c_str());
                        ImGui::EndDragDropSource();
                    }
                    // Drag target
                    if (ImGui::BeginDragDropTarget()) {
                        if (const ImGuiPayload* pl = ImGui::AcceptDragDropPayload("FLEET_SORT_ID")) {
                            if (pl->DataSize == sizeof(uint32_t)) {
                                uint32_t srcId = *static_cast<const uint32_t*>(pl->Data);
                                sortstate::MoveFleetBefore(srcId, f.id);
                            }
                        }
                        ImGui::EndDragDropTarget();
                    }

                    // Inline Up / Down / Top buttons
                    ImGui::SameLine(availW - btnGroupW + 4.0f);
                    ImGui::PushStyleVar(ImGuiStyleVar_FramePadding, ImVec2(4.0f, 1.0f));
                    if (ImGui::SmallButton("↑")) {
                        sortstate::MoveFleetStep(f.id, -1);
                    }
                    ImGui::SameLine(0.0f, 3.0f);
                    if (ImGui::SmallButton("↓")) {
                        sortstate::MoveFleetStep(f.id, +1);
                    }
                    ImGui::SameLine(0.0f, 3.0f);
                    if (ImGui::SmallButton("顶")) {
                        sortstate::MoveFleetToEdge(f.id, true);
                    }
                    ImGui::PopStyleVar();

                    ImGui::PopID();
                }
            }
        }
        ImGui::EndChild();

        ImGui::Separator();

        // Section C: Fleet Manager Left List Toggle
        bool fmEnabled = sortstate::IsFleetManagerSortEnabled();
        if (ImGui::Checkbox("舰队管理器左侧：按指挥上限降序（同上限按名称）", &fmEnabled)) {
            sortstate::SetFleetManagerSortEnabled(fmEnabled);
        }

        ImGui::TextDisabled("拖拽列表或点 ↑↓ 立即生效 | Ctrl+Shift+S 切模式 | Alt+↑↓ 移选中舰队");

        // Save window position if moved
        ImVec2 curPos = ImGui::GetWindowPos();
        if (ImGui::IsWindowFocused() && !ImGui::IsMouseDown(ImGuiMouseButton_Left)) {
            if (!uiCfg.winPosSaved || fabsf(curPos.x - uiCfg.winPosX) > 2.0f || fabsf(curPos.y - uiCfg.winPosY) > 2.0f) {
                uiCfg.winPosSaved = true;
                uiCfg.winPosX = curPos.x;
                uiCfg.winPosY = curPos.y;
                sortstate::SetUiConfig(uiCfg);
            }
        }
    }
    ImGui::End();

    if (!open) {
        uiCfg.panelExpanded = false;
        sortstate::SetUiConfig(uiCfg);
    }
}

static HRESULT __stdcall Hook_Present(IDXGISwapChain* pSwapChain, UINT SyncInterval, UINT Flags) {
    if (!g_shuttingDown) {
        if (!g_imguiInit) {
            if (SUCCEEDED(pSwapChain->GetDevice(__uuidof(ID3D11Device), reinterpret_cast<void**>(&g_device))) && g_device) {
                g_device->GetImmediateContext(&g_context);
                DXGI_SWAP_CHAIN_DESC sd{};
                pSwapChain->GetDesc(&sd);
                g_hwnd = sd.OutputWindow;
                CreateRenderTarget(pSwapChain);

                IMGUI_CHECKVERSION();
                ImGui::CreateContext();
                if (ImGuiContext* ctx = ImGui::GetCurrentContext()) {
                    // Completely disable ImGui's built-in Ctrl+Tab / Gamepad window switcher overlay
                    ctx->ConfigNavWindowingWithGamepad = false;
                    ctx->ConfigNavWindowingKeyNext     = ImGuiKey_None;
                    ctx->ConfigNavWindowingKeyPrev     = ImGuiKey_None;
                }
                ImGuiIO& io = ImGui::GetIO();
                io.IniFilename = nullptr; // Managed by our own fleet_sort.ini
                io.ConfigFlags |= ImGuiConfigFlags_NoMouseCursorChange;

                ApplyStellarisTheme();
                LoadChineseFont();

                ImGui_ImplWin32_Init(g_hwnd);
                ImGui_ImplDX11_Init(g_device, g_context);

                g_origWndProc = reinterpret_cast<WNDPROC>(
                    SetWindowLongPtrW(g_hwnd, GWLP_WNDPROC, reinterpret_cast<LONG_PTR>(Hook_WndProc)));

                g_imguiInit = true;
                fslog::Info("DX11 ImGui overlay initialized on HWND 0x%p", g_hwnd);
            }
        }

        if (g_imguiInit) {
            if (!g_rtv) {
                CreateRenderTarget(pSwapChain);
            }
            if (g_rtv) {
                ImGui_ImplDX11_NewFrame();
                ImGui_ImplWin32_NewFrame();
                ImGui::NewFrame();

                RenderOverlayUI();

                ImGui::Render();
                g_context->OMSetRenderTargets(1, &g_rtv, nullptr);
                ImGui_ImplDX11_RenderDrawData(ImGui::GetDrawData());
            }
        }
    }
    return g_origPresent(pSwapChain, SyncInterval, Flags);
}

static HRESULT __stdcall Hook_ResizeBuffers(
    IDXGISwapChain* pSwapChain, UINT BufferCount, UINT Width, UINT Height,
    DXGI_FORMAT NewFormat, UINT SwapChainFlags)
{
    if (g_imguiInit) {
        ReleaseRenderTarget();
    }
    return g_origResizeBuffers(pSwapChain, BufferCount, Width, Height, NewFormat, SwapChainFlags);
}

bool Install() {
    // Wait briefly until d3d11.dll is loaded by the game (up to 15 seconds)
    HMODULE hD3D11 = nullptr;
    for (int i = 0; i < 150; ++i) {
        hD3D11 = GetModuleHandleW(L"d3d11.dll");
        if (hD3D11) break;
        Sleep(100);
    }
    if (!hD3D11) {
        fslog::Info("d3d11.dll not loaded; skipping DX11 overlay (non-DX11 backend)");
        return false;
    }

    auto fnCreate = reinterpret_cast<PFN_D3D11_CREATE_DEVICE_AND_SWAP_CHAIN>(
        GetProcAddress(hD3D11, "D3D11CreateDeviceAndSwapChain"));
    if (!fnCreate) {
        fslog::Error("D3D11CreateDeviceAndSwapChain not found");
        return false;
    }

    // Create a temporary dummy window + DX11 swapchain to read IDXGISwapChain vtable addresses
    WNDCLASSEXW wc{};
    wc.cbSize = sizeof(wc);
    wc.lpfnWndProc = DefWindowProcW;
    wc.hInstance = GetModuleHandleW(nullptr);
    wc.lpszClassName = L"StellarisFleetSortDummyDX11";
    RegisterClassExW(&wc);

    HWND dummyHwnd = CreateWindowExW(
        0, wc.lpszClassName, L"", WS_OVERLAPPEDWINDOW,
        0, 0, 100, 100, nullptr, nullptr, wc.hInstance, nullptr);
    if (!dummyHwnd) {
        UnregisterClassW(wc.lpszClassName, wc.hInstance);
        fslog::Error("Failed to create dummy window for DX11 hook");
        return false;
    }

    DXGI_SWAP_CHAIN_DESC sd{};
    sd.BufferCount = 1;
    sd.BufferDesc.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
    sd.BufferUsage = DXGI_USAGE_RENDER_TARGET_OUTPUT;
    sd.OutputWindow = dummyHwnd;
    sd.SampleDesc.Count = 1;
    sd.Windowed = TRUE;
    sd.SwapEffect = DXGI_SWAP_EFFECT_DISCARD;

    IDXGISwapChain* dummySC = nullptr;
    ID3D11Device* dummyDev = nullptr;
    ID3D11DeviceContext* dummyCtx = nullptr;
    D3D_FEATURE_LEVEL fl = D3D_FEATURE_LEVEL_11_0;

    HRESULT hr = fnCreate(
        nullptr, D3D_DRIVER_TYPE_HARDWARE, nullptr, 0,
        &fl, 1, D3D11_SDK_VERSION, &sd, &dummySC, &dummyDev, nullptr, &dummyCtx);
    if (FAILED(hr)) {
        hr = fnCreate(
            nullptr, D3D_DRIVER_TYPE_WARP, nullptr, 0,
            &fl, 1, D3D11_SDK_VERSION, &sd, &dummySC, &dummyDev, nullptr, &dummyCtx);
    }

    if (FAILED(hr) || !dummySC) {
        DestroyWindow(dummyHwnd);
        UnregisterClassW(wc.lpszClassName, wc.hInstance);
        fslog::Error("Dummy D3D11CreateDeviceAndSwapChain failed (hr=0x%08X)", static_cast<unsigned>(hr));
        return false;
    }

    void** vtable = *reinterpret_cast<void***>(dummySC);
    void* pPresent       = vtable[8];
    void* pResizeBuffers = vtable[13];

    dummySC->Release();
    if (dummyCtx) dummyCtx->Release();
    if (dummyDev) dummyDev->Release();
    DestroyWindow(dummyHwnd);
    UnregisterClassW(wc.lpszClassName, wc.hInstance);

    MH_STATUS st1 = MH_CreateHook(pPresent, &Hook_Present, reinterpret_cast<void**>(&g_origPresent));
    MH_STATUS st2 = MH_CreateHook(pResizeBuffers, &Hook_ResizeBuffers, reinterpret_cast<void**>(&g_origResizeBuffers));
    if (st1 != MH_OK || st2 != MH_OK) {
        fslog::Error("MH_CreateHook DX11 failed: Present=%d ResizeBuffers=%d", st1, st2);
        return false;
    }
    MH_EnableHook(pPresent);
    MH_EnableHook(pResizeBuffers);
    fslog::Info("HOOK OK  DX11 Present @ 0x%p, ResizeBuffers @ 0x%p", pPresent, pResizeBuffers);
    return true;
}

void Shutdown() {
    g_shuttingDown = true;
    if (g_hwnd && g_origWndProc) {
        SetWindowLongPtrW(g_hwnd, GWLP_WNDPROC, reinterpret_cast<LONG_PTR>(g_origWndProc));
        g_origWndProc = nullptr;
    }
    if (g_imguiInit) {
        ImGui_ImplDX11_Shutdown();
        ImGui_ImplWin32_Shutdown();
        ImGui::DestroyContext();
        g_imguiInit = false;
    }
    ReleaseRenderTarget();
    if (g_context) { g_context->Release(); g_context = nullptr; }
    if (g_device)  { g_device->Release();  g_device = nullptr; }
}

} // namespace overlay
