#include "overlay_dx11.h"
#include "sort_state.h"
#include "game_api.h"
#include "logger.h"

#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#include <d3d11.h>
#include <dxgi.h>
#include <algorithm>
#include <cmath>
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
static bool                    g_wndUnicode = true;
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

static ImGuiStyle g_baseStyle{};
static float      g_lastAppliedScale       = -1.0f;
static bool       g_needProportionalResize = false;
static ImVec2     g_lastPanelSize          = ImVec2(0.0f, 0.0f);
static float      g_lastPanelScale         = 1.0f;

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

    g_baseStyle = s;
    g_lastAppliedScale = -1.0f;
}

static float ComputeEffectiveScale(float dispH, const OutlinerAnchor& anchor, const UiConfig& uiCfg, float* outAutoScale = nullptr) {
    float autoScale = 1.0f;
    if (anchor.valid && anchor.scaleY > 1.01f) {
        autoScale = std::clamp(anchor.scaleY, 1.0f, 2.0f);
    } else if (dispH >= 2000.0f) {
        autoScale = 1.20f;
    } else if (dispH >= 1400.0f) {
        autoScale = 1.10f;
    } else {
        autoScale = 1.00f;
    }
    if (outAutoScale) *outAutoScale = autoScale;

    float userScale = std::clamp(uiCfg.uiScale, 0.80f, 1.80f);
    return std::clamp(autoScale * userScale, 0.75f, 2.20f);
}

static void ApplyUiScaleIfNeeded(float effectiveScale) {
    if (g_lastAppliedScale < 0.0f || fabsf(effectiveScale - g_lastAppliedScale) > 0.005f) {
        if (g_lastAppliedScale > 0.0f) {
            g_needProportionalResize = true;
        }
        ImGuiStyle& s = ImGui::GetStyle();
        s = g_baseStyle;
        s.ScaleAllSizes(effectiveScale);
        // Keep crisp minimum 1px borders even when scaling below 1.0x
        if (s.WindowBorderSize < 1.0f) s.WindowBorderSize = 1.0f;
        if (s.FrameBorderSize  < 1.0f) s.FrameBorderSize  = 1.0f;
        if (s.ChildBorderSize  < 1.0f) s.ChildBorderSize  = 1.0f;
        s.FontScaleMain = effectiveScale;
        g_lastAppliedScale = effectiveScale;
    }
}

static void LoadChineseFont() {
    ImGuiIO& io = ImGui::GetIO();

    const char* candidates[] = {
        "C:\\Windows\\Fonts\\msyh.ttc",
        "C:\\Windows\\Fonts\\msyh.ttf",
        "C:\\Windows\\Fonts\\simhei.ttf",
        "C:\\Windows\\Fonts\\simsun.ttc",
    };

    ImFontConfig cfg;
    cfg.OversampleH = 2;
    cfg.OversampleV = 2;
    cfg.PixelSnapH  = false;

    for (const char* path : candidates) {
        if (GetFileAttributesA(path) != INVALID_FILE_ATTRIBUTES) {
            // Dear ImGui v1.93.2 with DX11 ImGuiBackendFlags_RendererHasTextures
            // rasterizes glyphs dynamically on demand from TTF outlines at any FontScaleMain.
            if (io.Fonts->AddFontFromFileTTF(path, 20.0f, &cfg, nullptr)) {
                fslog::Info("Loaded UI font (20px dynamic atlas): %s", path);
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

static bool IsImGuiForwardedMessage(UINT msg) {
    // Our overlay has no text inputs or keyboard widgets. Forward only mouse, focus,
    // cursor and destroy messages to ImGui so keyboard and IME messages (especially
    // WM_IME_COMPOSITION / WM_IME_CHAR, where ImGui calls DefWindowProcW) always pass
    // straight through to Stellaris untouched (fixes double Chinese IME characters).
    if (msg >= WM_MOUSEFIRST && msg <= WM_MOUSELAST) return true;
    switch (msg) {
        case WM_NCMOUSEMOVE:
        case WM_MOUSELEAVE:
        case WM_NCMOUSELEAVE:
        case WM_SETCURSOR:
        case WM_SETFOCUS:
        case WM_KILLFOCUS:
        case WM_DESTROY:
            return true;
        default:
            return false;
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

        if (IsImGuiForwardedMessage(msg)) {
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

    return g_wndUnicode
        ? CallWindowProcW(g_origWndProc, hWnd, msg, wParam, lParam)
        : CallWindowProcA(g_origWndProc, hWnd, msg, wParam, lParam);
}

static void RenderOverlayUI(const OutlinerAnchor& anchor, UiConfig uiCfg, float autoScale, float effectiveScale) {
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
        ImGui::SetNextWindowPos(ImVec2(dispW * 0.5f, 54.0f * autoScale), ImGuiCond_Always, ImVec2(0.5f, 0.0f));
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

    OutlinerSortMode mode = sortstate::GetOutlinerMode();
    bool desc = sortstate::GetOutlinerDesc();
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

        float btnScaleRef = std::max(uiScaleY, autoScale);
        float btnFontPx = std::clamp(16.5f * btnScaleRef, 15.0f, 34.0f);
        float btnH = std::max(24.0f * uiScaleY, btnFontPx + 6.0f);
        float curFontPx = ImGui::GetFontSize();
        float textRatio = (curFontPx > 1.0f) ? (btnFontPx / curFontPx) : 1.0f;

        ImVec2 rawTextSz = ImGui::CalcTextSize(label);
        float padX = 7.0f * std::max(uiScaleX, autoScale);
        float btnW = rawTextSz.x * textRatio + padX * 2.0f + 2.0f;
        float minBtnW = 66.0f * std::max(uiScaleX, autoScale);
        if (btnW < minBtnW) btnW = minBtnW;

        ImVec2 pos;
        if (g_btnDragging) {
            pos = g_dragCurPos;
        } else if (uiCfg.btnPosSaved) {
            pos = ImVec2(uiCfg.btnPosX, uiCfg.btnPosY);
        } else if (anchor.valid && anchor.visible) {
            // Sit flush in outliner_tab_window header, 6 logical px left of the native rearrange button (x=-60, y=12, 20x20)
            pos.x = anchor.physX + anchor.physW - 66.0f * uiScaleX - btnW;
            pos.y = anchor.physY + 10.0f * uiScaleY;
            // Never collide with the left header title text ("舰船" occupies ~13..74 logical px)
            float minLeftX = anchor.physX + 74.0f * uiScaleX;
            if (pos.x < minLeftX) pos.x = minLeftX;
        } else {
            // Fallback before first outliner update tick
            pos.x = dispW - 66.0f * autoScale - btnW;
            pos.y = 197.0f * autoScale;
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
            float btnFontBase = btnFontPx / (effectiveScale > 0.01f ? effectiveScale : 1.0f);
            ImGui::PushFont(nullptr, btnFontBase);
            ImGui::Button(label, ImVec2(btnW, btnH));
            ImGui::PopFont();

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
    ImVec2 defSize(450.0f * effectiveScale, 540.0f * effectiveScale);
    ImVec2 maxSize(std::min(dispW - 40.0f, 820.0f * effectiveScale), std::max(200.0f, dispH - 40.0f));
    ImVec2 minSize(std::min(380.0f * effectiveScale, maxSize.x), std::min(280.0f * effectiveScale, maxSize.y));
    defSize.x = std::clamp(defSize.x, minSize.x, maxSize.x);
    defSize.y = std::clamp(defSize.y, minSize.y, maxSize.y);

    float defWinX = (anchor.valid && anchor.visible)
        ? (anchor.physX - 460.0f * effectiveScale)
        : (dispW - 460.0f * effectiveScale - 260.0f);
    float defWinY = (anchor.valid && anchor.visible) ? anchor.physY : (148.0f * autoScale);
    if (defWinX < 20.0f) defWinX = 20.0f;

    ImVec2 winPos = uiCfg.winPosSaved ? ImVec2(uiCfg.winPosX, uiCfg.winPosY) : ImVec2(defWinX, defWinY);
    float clampW = std::min(defSize.x, dispW - 20.0f);
    float clampH = std::min(minSize.y, dispH - 20.0f);
    if (winPos.x > dispW - clampW) winPos.x = dispW - clampW;
    if (winPos.y > dispH - clampH) winPos.y = dispH - clampH;
    if (winPos.x < 4.0f) winPos.x = 4.0f;
    if (winPos.y < 4.0f) winPos.y = 4.0f;

    ImGui::SetNextWindowPos(winPos, ImGuiCond_FirstUseEver);
    if (g_needProportionalResize) {
        float ratio = (g_lastPanelScale > 0.01f) ? (effectiveScale / g_lastPanelScale) : 1.0f;
        ImVec2 targetSize = (g_lastPanelSize.x > 10.0f && g_lastPanelSize.y > 10.0f)
            ? ImVec2(g_lastPanelSize.x * ratio, g_lastPanelSize.y * ratio)
            : defSize;
        targetSize.x = std::clamp(targetSize.x, minSize.x, maxSize.x);
        targetSize.y = std::clamp(targetSize.y, minSize.y, maxSize.y);
        ImGui::SetNextWindowSize(targetSize, ImGuiCond_Always);
        g_needProportionalResize = false;
    } else {
        ImGui::SetNextWindowSize(defSize, ImGuiCond_FirstUseEver);
    }
    ImGui::SetNextWindowSizeConstraints(minSize, maxSize);

    bool open = true;
    ImGuiWindowFlags wf = ImGuiWindowFlags_NoCollapse | ImGuiWindowFlags_NoSavedSettings;
    if (ImGui::Begin("舰队排序控制器  (Alt+F 收起)###FleetSortPanel", &open, wf)) {
        g_lastPanelSize = ImGui::GetWindowSize();
        g_lastPanelScale = effectiveScale;

        const ImGuiStyle& st = ImGui::GetStyle();

        // Section A: Outliner Sort Mode Header + Compact Scale Controls [A-] [100%] [A+]
        ImGui::TextColored(ImVec4(0.45f, 0.85f, 0.85f, 1.0f), "大纲军事舰队排序");
        ImGui::SameLine();
        ImGui::TextDisabled("(%zu 支)", fleets.size());

        int pct = static_cast<int>(uiCfg.uiScale * 100.0f + 0.5f);
        char pctLabel[32];
        snprintf(pctLabel, sizeof(pctLabel), "%d%%##ScaleReset", pct);

        float scPadX = std::max(4.0f, st.FramePadding.x * 0.7f);
        float scPadY = std::max(1.0f, st.FramePadding.y * 0.45f);
        float scGap  = std::max(3.0f, st.ItemSpacing.x * 0.5f);
        float wMinus = ImGui::CalcTextSize("A-").x + scPadX * 2.0f;
        float wPct   = ImGui::CalcTextSize("180%").x + scPadX * 2.0f;
        float wPlus  = ImGui::CalcTextSize("A+").x + scPadX * 2.0f;
        float totalScaleW = wMinus + wPct + wPlus + scGap * 2.0f;

        ImGui::SameLine();
        float availAfterHeader = ImGui::GetContentRegionAvail().x;
        if (availAfterHeader > totalScaleW) {
            ImGui::SetCursorPosX(ImGui::GetCursorPosX() + (availAfterHeader - totalScaleW));
        }

        ImGui::PushStyleVar(ImGuiStyleVar_FramePadding, ImVec2(scPadX, scPadY));
        bool scaleChanged = false;
        if (ImGui::Button("A-##ScaleDown", ImVec2(wMinus, 0.0f))) {
            uiCfg.uiScale = std::clamp(floorf((uiCfg.uiScale - 0.10f) * 10.0f + 0.5f) / 10.0f, 0.80f, 1.80f);
            scaleChanged = true;
        }
        if (ImGui::IsItemHovered()) {
            ImGui::SetTooltip("调节面板与字体缩放，点中间复位");
        }
        ImGui::SameLine(0.0f, scGap);
        if (ImGui::Button(pctLabel, ImVec2(wPct, 0.0f))) {
            uiCfg.uiScale = 1.00f;
            scaleChanged = true;
        }
        if (ImGui::IsItemHovered()) {
            ImGui::SetTooltip("调节面板与字体缩放，点中间复位");
        }
        ImGui::SameLine(0.0f, scGap);
        if (ImGui::Button("A+##ScaleUp", ImVec2(wPlus, 0.0f))) {
            uiCfg.uiScale = std::clamp(floorf((uiCfg.uiScale + 0.10f) * 10.0f + 0.5f) / 10.0f, 0.80f, 1.80f);
            scaleChanged = true;
        }
        if (ImGui::IsItemHovered()) {
            ImGui::SetTooltip("调节面板与字体缩放，点中间复位");
        }
        ImGui::PopStyleVar();

        if (scaleChanged) {
            sortstate::SetUiConfig(uiCfg);
        }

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
        float footerHeight = ImGui::GetFrameHeightWithSpacing() * 2.4f + st.ItemSpacing.y * 2.0f;
        if (ImGui::BeginChild("##FleetListScroll", ImVec2(0.0f, -footerHeight), true)) {
            if (fleets.empty()) {
                ImGui::TextDisabled("当前没有军事舰队");
            } else {
                // Dynamically calculate inline action button group width from active font metrics
                float inlinePadX = std::max(4.0f, st.FramePadding.x * 0.65f);
                float inlinePadY = std::max(1.0f, st.FramePadding.y * 0.35f);
                float inlineGap  = std::max(3.0f, st.ItemSpacing.x * 0.5f);
                float wUp   = ImGui::CalcTextSize("↑").x + inlinePadX * 2.0f;
                float wDown = ImGui::CalcTextSize("↓").x + inlinePadX * 2.0f;
                float wTop  = ImGui::CalcTextSize("顶").x + inlinePadX * 2.0f;
                float btnClusterW = wUp + wDown + wTop + inlineGap * 2.0f;
                float btnGroupW = btnClusterW + st.ItemSpacing.x;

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
                    float rowStartX = ImGui::GetCursorPosX();
                    float availW = ImGui::GetContentRegionAvail().x;
                    float rowW = availW - btnGroupW;
                    float minRowW = 100.0f * effectiveScale;
                    if (rowW < minRowW) rowW = minRowW;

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

                    // Inline Up / Down / Top buttons (right-aligned without clipping)
                    ImGui::SameLine(rowStartX + std::max(rowW + st.ItemSpacing.x, availW - btnClusterW));
                    ImGui::PushStyleVar(ImGuiStyleVar_FramePadding, ImVec2(inlinePadX, inlinePadY));
                    if (ImGui::SmallButton("↑")) {
                        sortstate::MoveFleetStep(f.id, -1);
                    }
                    ImGui::SameLine(0.0f, inlineGap);
                    if (ImGui::SmallButton("↓")) {
                        sortstate::MoveFleetStep(f.id, +1);
                    }
                    ImGui::SameLine(0.0f, inlineGap);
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

                g_wndUnicode = (IsWindowUnicode(g_hwnd) != FALSE);
                g_origWndProc = reinterpret_cast<WNDPROC>(
                    g_wndUnicode
                        ? SetWindowLongPtrW(g_hwnd, GWLP_WNDPROC, reinterpret_cast<LONG_PTR>(Hook_WndProc))
                        : SetWindowLongPtrA(g_hwnd, GWLP_WNDPROC, reinterpret_cast<LONG_PTR>(Hook_WndProc)));

                g_imguiInit = true;
                fslog::Info("DX11 ImGui overlay initialized on HWND 0x%p (unicode=%d)", g_hwnd, g_wndUnicode ? 1 : 0);
            }
        }

        if (g_imguiInit) {
            if (!g_rtv) {
                CreateRenderTarget(pSwapChain);
            }
            if (g_rtv) {
                ImGui_ImplDX11_NewFrame();
                ImGui_ImplWin32_NewFrame();

                ImGuiIO& io = ImGui::GetIO();
                OutlinerAnchor frameAnchor = gameapi::QueryOutlinerAnchor();
                UiConfig frameUiCfg = sortstate::GetUiConfig();
                float frameAutoScale = 1.0f;
                float frameEffectiveScale = (io.DisplaySize.y > 100.0f)
                    ? ComputeEffectiveScale(io.DisplaySize.y, frameAnchor, frameUiCfg, &frameAutoScale)
                    : 1.0f;
                ApplyUiScaleIfNeeded(frameEffectiveScale);

                ImGui::NewFrame();

                RenderOverlayUI(frameAnchor, frameUiCfg, frameAutoScale, frameEffectiveScale);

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
        if (g_wndUnicode) {
            SetWindowLongPtrW(g_hwnd, GWLP_WNDPROC, reinterpret_cast<LONG_PTR>(g_origWndProc));
        } else {
            SetWindowLongPtrA(g_hwnd, GWLP_WNDPROC, reinterpret_cast<LONG_PTR>(g_origWndProc));
        }
        g_origWndProc = nullptr;
    }
    if (g_imguiInit) {
        ImGui_ImplDX11_Shutdown();
        ImGui_ImplWin32_Shutdown();
        ImGui::DestroyContext();
        g_imguiInit = false;
    }
    g_lastAppliedScale = -1.0f;
    g_needProportionalResize = false;
    g_lastPanelSize = ImVec2(0.0f, 0.0f);
    g_lastPanelScale = 1.0f;
    ReleaseRenderTarget();
    if (g_context) { g_context->Release(); g_context = nullptr; }
    if (g_device)  { g_device->Release();  g_device = nullptr; }
}

} // namespace overlay
