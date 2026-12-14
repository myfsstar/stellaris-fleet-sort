#include <windows.h>
#include <atomic>
#include "winmm_proxy.h"
#include "logger.h"
#include "game_api.h"
#include "sort_state.h"
#include "game_hooks.h"
#include "overlay_dx11.h"
#include "MinHook.h"

static HMODULE g_selfMod = nullptr;
static wchar_t g_dllDir[MAX_PATH] = {};
static bool g_isStellaris = false;
static std::atomic<int> g_initState{0}; // 0 = idle, 1 = triggered
static std::atomic<bool> g_logInitialized{false};
static std::atomic<bool> g_initialized{false};

static DWORD WINAPI InitThread(LPVOID) {
    fslog::Init(g_dllDir);
    g_logInitialized.store(true, std::memory_order_release);
    fslog::Info("=== Stellaris Fleet Sort v1.0.3 (Independent winmm.dll proxy, lazy-init) ===");

    uintptr_t exeBase = reinterpret_cast<uintptr_t>(GetModuleHandleW(nullptr));
    gameapi::Init(exeBase);

    if (!gameapi::VerifyBinaryVersion()) {
        fslog::Error("Unsupported stellaris.exe build (expected v4.6.2 9281); running as zero-hook pass-through proxy.");
        return 0;
    }

    sortstate::Init(g_dllDir);

    MH_STATUS mh = MH_Initialize();
    if (mh != MH_OK) {
        fslog::Error("MH_Initialize failed (status=%d)", mh);
        return 0;
    }

    bool hooksOk = gamehooks::Install();
    fslog::Info("Core game hooks installed: %s", hooksOk ? "ALL OK" : "PARTIAL FAILURE");

    bool overlayOk = overlay::Install();
    fslog::Info("DX11 ImGui overlay hook: %s", overlayOk ? "OK" : "SKIPPED/FAILED");

    g_initialized.store(true, std::memory_order_release);
    return 0;
}

extern "C" void FleetSort_OnWinmmCall() {
    if (g_initState.load(std::memory_order_acquire) != 0) {
        return;
    }
    if (!g_isStellaris) {
        g_initState.store(1, std::memory_order_release);
        return;
    }
    if (g_initState.exchange(1, std::memory_order_acq_rel) == 0) {
        HANDLE th = CreateThread(nullptr, 0, InitThread, nullptr, 0, nullptr);
        if (th) {
            CloseHandle(th);
        }
    }
}

BOOL APIENTRY DllMain(HMODULE hModule, DWORD reason, LPVOID lpvReserved) {
    if (reason == DLL_PROCESS_ATTACH) {
        g_selfMod = hModule;
        DisableThreadLibraryCalls(hModule);

        if (!InitWinmmProxy()) {
            return FALSE;
        }

        GetModuleFileNameW(hModule, g_dllDir, MAX_PATH);
        wchar_t* slash = wcsrchr(g_dllDir, L'\\');
        if (slash) *slash = L'\0';

        wchar_t exePath[MAX_PATH] = {};
        if (GetModuleFileNameW(nullptr, exePath, MAX_PATH) > 0) {
            const wchar_t* exeName = wcsrchr(exePath, L'\\');
            exeName = exeName ? (exeName + 1) : exePath;
            g_isStellaris = (_wcsicmp(exeName, L"stellaris.exe") == 0);
        }
    } else if (reason == DLL_PROCESS_DETACH) {
        if (lpvReserved != nullptr) {
            // Process is terminating: only close log handle safely to avoid MinHook/DX11 deadlocks.
            if (g_logInitialized.load(std::memory_order_acquire)) {
                fslog::Shutdown();
            }
        } else {
            // Dynamic FreeLibrary unload: perform full teardown only if initialized.
            if (g_initialized.load(std::memory_order_acquire)) {
                overlay::Shutdown();
                MH_DisableHook(MH_ALL_HOOKS);
                MH_Uninitialize();
            }
            if (g_logInitialized.load(std::memory_order_acquire)) {
                fslog::Shutdown();
            }
            ShutdownWinmmProxy();
        }
    }
    return TRUE;
}
