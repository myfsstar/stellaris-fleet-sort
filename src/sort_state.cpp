#include "sort_state.h"
#include "logger.h"

#include <windows.h>
#include <algorithm>
#include <cstdio>
#include <cstring>
#include <mutex>
#include <unordered_map>

namespace sortstate {

static std::mutex g_mtx;
static wchar_t g_iniPath[MAX_PATH] = {};
static wchar_t g_ordersPath[MAX_PATH] = {};

static OutlinerSortMode g_mode = OutlinerSortMode::Name;
static bool g_desc = false; // Default for Name is ASC
static bool g_fmSortEnabled = true;
static UiConfig g_uiCfg{};

// Manual custom order: ordered list of fleet IDs (front = top of outliner)
static std::vector<uint32_t> g_customOrder;

// Snapshot of latest military fleets shown in outliner
static std::vector<FleetInfo> g_snapshot;
static uint64_t g_lastOutlinerTickMs = 0;
static uint64_t g_lastPlayerCheckMs  = 0;
static bool     g_cachedHasPlayer    = false;
static uint32_t g_cachedCountryId    = 0xFFFFFFFFu;

static bool DefaultDescForMode(OutlinerSortMode m) {
    switch (m) {
        case OutlinerSortMode::Power:
        case OutlinerSortMode::Size:
        case OutlinerSortMode::CommandLimit:
            return true;
        default:
            return false;
    }
}

const char* ModeNameZh(OutlinerSortMode m) {
    switch (m) {
        case OutlinerSortMode::Vanilla:      return "原版";
        case OutlinerSortMode::Name:         return "名称";
        case OutlinerSortMode::Power:        return "战力";
        case OutlinerSortMode::Size:         return "规模";
        case OutlinerSortMode::CommandLimit: return "上限";
        case OutlinerSortMode::Custom:       return "手动";
        default:                             return "原版";
    }
}

const char* ModeNameEn(OutlinerSortMode m) {
    switch (m) {
        case OutlinerSortMode::Vanilla:      return "vanilla";
        case OutlinerSortMode::Name:         return "name";
        case OutlinerSortMode::Power:        return "power";
        case OutlinerSortMode::Size:         return "size";
        case OutlinerSortMode::CommandLimit: return "command_limit";
        case OutlinerSortMode::Custom:       return "custom";
        default:                             return "vanilla";
    }
}

static OutlinerSortMode ParseMode(const char* s) {
    if (!s) return OutlinerSortMode::Name;
    if (_stricmp(s, "vanilla") == 0) return OutlinerSortMode::Vanilla;
    if (_stricmp(s, "name") == 0) return OutlinerSortMode::Name;
    if (_stricmp(s, "power") == 0) return OutlinerSortMode::Power;
    if (_stricmp(s, "size") == 0) return OutlinerSortMode::Size;
    if (_stricmp(s, "command_limit") == 0 || _stricmp(s, "limit") == 0) return OutlinerSortMode::CommandLimit;
    if (_stricmp(s, "custom") == 0) return OutlinerSortMode::Custom;
    return OutlinerSortMode::Name;
}

static void LoadConfigLocked() {
    FILE* f = _wfopen(g_iniPath, L"rb");
    if (!f) {
        fslog::Info("No existing fleet_sort.ini; using defaults (mode=name, desc=0, fm_sort=1)");
        return;
    }
    char line[512];
    while (fgets(line, sizeof(line), f)) {
        char* p = line;
        while (*p == ' ' || *p == '\t') ++p;
        if (*p == '#' || *p == ';' || *p == '[' || *p == '\r' || *p == '\n' || *p == '\0') continue;
        char* eq = strchr(p, '=');
        if (!eq) continue;
        *eq = '\0';
        char* k = p;
        char* v = eq + 1;
        // trim key
        char* ke = eq - 1;
        while (ke >= k && (*ke == ' ' || *ke == '\t')) *ke-- = '\0';
        // trim val
        while (*v == ' ' || *v == '\t') ++v;
        char* ve = v + strlen(v) - 1;
        while (ve >= v && (*ve == '\r' || *ve == '\n' || *ve == ' ' || *ve == '\t')) *ve-- = '\0';

        if (_stricmp(k, "outliner_mode") == 0) {
            g_mode = ParseMode(v);
        } else if (_stricmp(k, "outliner_desc") == 0) {
            g_desc = (atoi(v) != 0);
        } else if (_stricmp(k, "fleet_manager_sort") == 0) {
            g_fmSortEnabled = (atoi(v) != 0);
        } else if (_stricmp(k, "panel_expanded") == 0) {
            g_uiCfg.panelExpanded = (atoi(v) != 0);
        } else if (_stricmp(k, "btn_x") == 0) {
            g_uiCfg.btnPosX = static_cast<float>(atof(v));
            g_uiCfg.btnPosSaved = (g_uiCfg.btnPosX >= 0.0f);
        } else if (_stricmp(k, "btn_y") == 0) {
            g_uiCfg.btnPosY = static_cast<float>(atof(v));
        } else if (_stricmp(k, "win_x") == 0) {
            g_uiCfg.winPosX = static_cast<float>(atof(v));
            g_uiCfg.winPosSaved = (g_uiCfg.winPosX >= 0.0f);
        } else if (_stricmp(k, "win_y") == 0) {
            g_uiCfg.winPosY = static_cast<float>(atof(v));
        } else if (_stricmp(k, "ui_scale") == 0) {
            float sc = static_cast<float>(atof(v));
            if (sc < 0.80f) sc = 0.80f;
            if (sc > 1.80f) sc = 1.80f;
            g_uiCfg.uiScale = sc;
        }
    }
    fclose(f);
    fslog::Info("Loaded fleet_sort.ini: mode=%s desc=%d fm_sort=%d ui_scale=%.2f",
        ModeNameEn(g_mode), g_desc ? 1 : 0, g_fmSortEnabled ? 1 : 0, g_uiCfg.uiScale);
}

static void SaveConfigLocked() {
    FILE* f = _wfopen(g_iniPath, L"wb");
    if (!f) return;
    fprintf(f, "# Stellaris Fleet Sort (winmm.dll) Config\n");
    fprintf(f, "# outliner_mode: vanilla | name | power | size | command_limit | custom\n");
    fprintf(f, "[settings]\n");
    fprintf(f, "outliner_mode = %s\n", ModeNameEn(g_mode));
    fprintf(f, "outliner_desc = %d\n", g_desc ? 1 : 0);
    fprintf(f, "fleet_manager_sort = %d\n", g_fmSortEnabled ? 1 : 0);
    fprintf(f, "panel_expanded = %d\n", g_uiCfg.panelExpanded ? 1 : 0);
    fprintf(f, "ui_scale = %.2f\n", g_uiCfg.uiScale);
    if (g_uiCfg.btnPosSaved) {
        fprintf(f, "btn_x = %.1f\n", g_uiCfg.btnPosX);
        fprintf(f, "btn_y = %.1f\n", g_uiCfg.btnPosY);
    }
    if (g_uiCfg.winPosSaved) {
        fprintf(f, "win_x = %.1f\n", g_uiCfg.winPosX);
        fprintf(f, "win_y = %.1f\n", g_uiCfg.winPosY);
    }
    fclose(f);
}

static void LoadCustomOrdersLocked() {
    g_customOrder.clear();
    FILE* f = _wfopen(g_ordersPath, L"rb");
    if (!f) return;
    char line[256];
    std::unordered_map<uint32_t, bool> seen;
    while (fgets(line, sizeof(line), f)) {
        char* p = line;
        while (*p == ' ' || *p == '\t') ++p;
        if (*p < '0' || *p > '9') continue;
        uint32_t id = static_cast<uint32_t>(strtoul(p, nullptr, 10));
        if (!seen[id]) {
            seen[id] = true;
            g_customOrder.push_back(id);
        }
    }
    fclose(f);
    fslog::Info("Loaded %zu custom fleet order entries", g_customOrder.size());
}

static void SaveCustomOrdersLocked() {
    FILE* f = _wfopen(g_ordersPath, L"wb");
    if (!f) return;
    fprintf(f, "# Saved custom outliner military fleet order (one fleet_id per line)\n");
    for (uint32_t id : g_customOrder) {
        fprintf(f, "%u\n", id);
    }
    fclose(f);
}

void Init(const wchar_t* dllDir) {
    std::lock_guard<std::mutex> lk(g_mtx);
    lstrcpynW(g_iniPath, dllDir, MAX_PATH);
    lstrcatW(g_iniPath, L"\\fleet_sort.ini");
    lstrcpynW(g_ordersPath, dllDir, MAX_PATH);
    lstrcatW(g_ordersPath, L"\\fleet_sort_orders.ini");
    LoadConfigLocked();
    LoadCustomOrdersLocked();
}

void SaveConfig() {
    std::lock_guard<std::mutex> lk(g_mtx);
    SaveConfigLocked();
}

void SaveCustomOrders() {
    std::lock_guard<std::mutex> lk(g_mtx);
    SaveCustomOrdersLocked();
}

OutlinerSortMode GetOutlinerMode() {
    std::lock_guard<std::mutex> lk(g_mtx);
    return g_mode;
}

bool GetOutlinerDesc() {
    std::lock_guard<std::mutex> lk(g_mtx);
    return g_desc;
}

bool IsFleetManagerSortEnabled() {
    std::lock_guard<std::mutex> lk(g_mtx);
    return g_fmSortEnabled;
}

void SetOutlinerMode(OutlinerSortMode mode, bool resetDefaultDir) {
    std::lock_guard<std::mutex> lk(g_mtx);
    g_mode = mode;
    if (resetDefaultDir) {
        g_desc = DefaultDescForMode(mode);
    }
    SaveConfigLocked();
    fslog::Info("Outliner sort mode -> %s (desc=%d)", ModeNameEn(g_mode), g_desc ? 1 : 0);
}

void SetOutlinerDesc(bool desc) {
    std::lock_guard<std::mutex> lk(g_mtx);
    g_desc = desc;
    SaveConfigLocked();
}

void ToggleOutlinerDesc() {
    std::lock_guard<std::mutex> lk(g_mtx);
    g_desc = !g_desc;
    SaveConfigLocked();
}

void CycleOutlinerMode() {
    std::lock_guard<std::mutex> lk(g_mtx);
    // Cycle: Custom -> Name -> Power -> Size -> CommandLimit -> Vanilla -> Custom
    int next = (static_cast<int>(g_mode) + 1) % 6;
    g_mode = static_cast<OutlinerSortMode>(next);
    g_desc = DefaultDescForMode(g_mode);
    SaveConfigLocked();
    fslog::Info("Hotkey cycled Outliner mode -> %s (desc=%d)", ModeNameEn(g_mode), g_desc ? 1 : 0);
}

void SetFleetManagerSortEnabled(bool enabled) {
    std::lock_guard<std::mutex> lk(g_mtx);
    g_fmSortEnabled = enabled;
    SaveConfigLocked();
    fslog::Info("Fleet Manager sort -> %s", enabled ? "ON" : "OFF");
}

UiConfig GetUiConfig() {
    std::lock_guard<std::mutex> lk(g_mtx);
    return g_uiCfg;
}

void SetUiConfig(const UiConfig& cfg) {
    std::lock_guard<std::mutex> lk(g_mtx);
    g_uiCfg = cfg;
    if (g_uiCfg.uiScale < 0.80f) g_uiCfg.uiScale = 0.80f;
    if (g_uiCfg.uiScale > 1.80f) g_uiCfg.uiScale = 1.80f;
    SaveConfigLocked();
}

void SortOutlinerFleets(uint32_t* fleetIds, int32_t count) {
    if (!fleetIds || count <= 0) {
        std::lock_guard<std::mutex> lk(g_mtx);
        g_snapshot.clear();
        g_lastOutlinerTickMs = GetTickCount64();
        return;
    }

    // 1. Gather fleet info outside the lock (calls game functions)
    std::vector<FleetInfo> items;
    items.reserve(static_cast<size_t>(count));
    for (int32_t i = 0; i < count; ++i) {
        items.push_back(gameapi::QueryFleetInfo(fleetIds[i]));
    }

    // 2. Copy current sort settings & custom rank table under lock
    OutlinerSortMode mode;
    bool desc;
    std::unordered_map<uint32_t, int> customRank;
    {
        std::lock_guard<std::mutex> lk(g_mtx);
        mode = g_mode;
        desc = g_desc;
        if (mode == OutlinerSortMode::Custom) {
            customRank.reserve(g_customOrder.size());
            for (size_t i = 0; i < g_customOrder.size(); ++i) {
                customRank[g_customOrder[i]] = static_cast<int>(i);
            }
        }
    }

    // 3. Stable sort according to active mode
    if (mode != OutlinerSortMode::Vanilla && count > 1) {
        std::stable_sort(items.begin(), items.end(), [&](const FleetInfo& a, const FleetInfo& b) -> bool {
            if (mode == OutlinerSortMode::Custom) {
                auto ita = customRank.find(a.id);
                auto itb = customRank.find(b.id);
                bool hasA = (ita != customRank.end());
                bool hasB = (itb != customRank.end());
                if (hasA && hasB) {
                    return desc ? (ita->second > itb->second) : (ita->second < itb->second);
                }
                if (hasA != hasB) return hasA; // Ranked fleets first
                // Unranked new fleets fallback: natural name ASC
                int cmp = gameapi::CompareNaturalWide(a.sortNameWide, b.sortNameWide);
                if (cmp != 0) return cmp < 0;
                return false;
            }

            if (mode == OutlinerSortMode::Name) {
                int cmp = gameapi::CompareNaturalWide(a.sortNameWide, b.sortNameWide);
                if (cmp != 0) return desc ? (cmp > 0) : (cmp < 0);
                return false;
            }

            if (mode == OutlinerSortMode::Power) {
                if (a.power != b.power) return desc ? (a.power > b.power) : (a.power < b.power);
                int cmp = gameapi::CompareNaturalWide(a.sortNameWide, b.sortNameWide);
                if (cmp != 0) return cmp < 0;
                return false;
            }

            if (mode == OutlinerSortMode::Size) {
                if (a.curSize != b.curSize) return desc ? (a.curSize > b.curSize) : (a.curSize < b.curSize);
                if (a.cmdLimit != b.cmdLimit) return desc ? (a.cmdLimit > b.cmdLimit) : (a.cmdLimit < b.cmdLimit);
                int cmp = gameapi::CompareNaturalWide(a.sortNameWide, b.sortNameWide);
                if (cmp != 0) return cmp < 0;
                return false;
            }

            if (mode == OutlinerSortMode::CommandLimit) {
                if (a.cmdLimit != b.cmdLimit) return desc ? (a.cmdLimit > b.cmdLimit) : (a.cmdLimit < b.cmdLimit);
                int cmp = gameapi::CompareNaturalWide(a.sortNameWide, b.sortNameWide);
                if (cmp != 0) return cmp < 0;
                return false;
            }

            return false;
        });

        for (int32_t i = 0; i < count; ++i) {
            fleetIds[i] = items[static_cast<size_t>(i)].id;
        }
    }

    static bool s_loggedOutlinerSample = false;
    if (!s_loggedOutlinerSample && count > 0) {
        s_loggedOutlinerSample = true;
        fslog::Info("Outliner sort first sample (mode=%s desc=%d count=%d):", ModeNameEn(mode), desc ? 1 : 0, count);
        for (int i = 0; i < count && i < 10; ++i) {
            const auto& f = items[static_cast<size_t>(i)];
            fslog::Info("  [%d] id=%u sel=%d pow=%lld size=%lld/%d name='%s'",
                i, f.id, f.isSelected ? 1 : 0, static_cast<long long>(f.power),
                static_cast<long long>(f.curSize), f.cmdLimit, f.nameUtf8.c_str());
        }
    }

    // 4. Publish snapshot for ImGui panel
    {
        std::lock_guard<std::mutex> lk(g_mtx);
        g_snapshot = std::move(items);
        g_lastOutlinerTickMs = GetTickCount64();
    }
}

void SortFleetManagerTemplates(uint32_t* tplIds, int32_t count) {
    if (!tplIds || count <= 1) return;
    if (!IsFleetManagerSortEnabled()) return;

    std::vector<TemplateSortKey> keys;
    keys.reserve(static_cast<size_t>(count));
    for (int32_t i = 0; i < count; ++i) {
        keys.push_back(gameapi::QueryTemplateSortKey(tplIds[i]));
    }

    static bool s_loggedSample = false;
    if (!s_loggedSample) {
        s_loggedSample = true;
        fslog::Info("FleetManager sort first sample (count=%d):", count);
        for (int i = 0; i < count && i < 10; ++i) {
            const auto& k = keys[static_cast<size_t>(i)];
            fslog::Info("  [%d] tplId=%u fleetId=%u vis=%d real=%d cmdLimit=%d name='%s'",
                i, k.tplId, k.fleetId, k.visible ? 1 : 0, k.hasRealFleet ? 1 : 0, k.cmdLimit, k.nameUtf8.c_str());
        }
    }

    // User-specified Fleet Manager sort rule:
    // 1) Command Limit DESC
    // 2) If Command Limit equal, Fleet Name natural ASC (real-named fleets before unnamed templates; unnamed templates tie -> preserve order)
    // 3) If names equal (including unnamed templates), preserve original order (stable_sort)
    std::stable_sort(keys.begin(), keys.end(), [](const TemplateSortKey& a, const TemplateSortKey& b) -> bool {
        if (a.cmdLimit != b.cmdLimit) {
            return a.cmdLimit > b.cmdLimit;
        }
        if (a.hasRealFleet != b.hasRealFleet) {
            return a.hasRealFleet; // Named fleets ahead of unnamed new templates with same limit
        }
        if (!a.hasRealFleet && !b.hasRealFleet) {
            return false; // Both unnamed -> treat as equal, keep original order
        }
        int cmp = gameapi::CompareNaturalWide(a.sortNameWide, b.sortNameWide);
        if (cmp != 0) {
            return cmp < 0;
        }
        return false; // Identical names -> keep original order
    });

    for (int32_t i = 0; i < count; ++i) {
        tplIds[i] = keys[static_cast<size_t>(i)].tplId;
    }
}

std::vector<FleetInfo> GetOutlinerSnapshot(bool* outInGame) {
    uint64_t now = GetTickCount64();
    bool needCheck = false;
    {
        std::lock_guard<std::mutex> lk(g_mtx);
        needCheck = (g_lastPlayerCheckMs == 0 || (now - g_lastPlayerCheckMs) >= 250);
    }

    if (needCheck) {
        bool hasPlayer = false;
        uint32_t cid = gameapi::GetPlayerCountryId(&hasPlayer);
        std::lock_guard<std::mutex> lk(g_mtx);
        g_lastPlayerCheckMs = now;
        if (!hasPlayer || (g_cachedHasPlayer && cid != g_cachedCountryId)) {
            // Returned to main menu or switched country/save: drop stale snapshot
            if (!hasPlayer && (g_lastOutlinerTickMs == 0 || (now - g_lastOutlinerTickMs) >= 1500)) {
                g_snapshot.clear();
            } else if (hasPlayer && g_cachedHasPlayer && cid != g_cachedCountryId) {
                g_snapshot.clear();
            }
        }
        g_cachedHasPlayer = hasPlayer;
        g_cachedCountryId = hasPlayer ? cid : 0xFFFFFFFFu;
    }

    std::lock_guard<std::mutex> lk(g_mtx);
    if (outInGame) {
        bool recentOutliner = (g_lastOutlinerTickMs != 0 && (now - g_lastOutlinerTickMs) < 1500);
        *outInGame = g_cachedHasPlayer || recentOutliner;
    }
    return g_snapshot;
}

// Helper: ensure all currently visible snapshot fleets are materialized in g_customOrder
// preserving their current displayed order, while retaining offline/other-save IDs at tail.
static void EnsureSnapshotInCustomOrderLocked() {
    // Switch to Custom ASC seamlessly when user manually reorders
    if (g_mode != OutlinerSortMode::Custom || g_desc) {
        // Seed current visual order at front
        std::vector<uint32_t> merged;
        merged.reserve(g_snapshot.size() + g_customOrder.size());
        std::unordered_map<uint32_t, bool> inSnap;
        for (const auto& f : g_snapshot) {
            merged.push_back(f.id);
            inSnap[f.id] = true;
        }
        for (uint32_t oldId : g_customOrder) {
            if (!inSnap[oldId]) merged.push_back(oldId);
        }
        g_customOrder = std::move(merged);
        g_mode = OutlinerSortMode::Custom;
        g_desc = false;
        SaveConfigLocked();
        return;
    }

    // Already in Custom ASC: make sure every snapshot fleet is present in g_customOrder
    std::unordered_map<uint32_t, bool> present;
    for (uint32_t id : g_customOrder) present[id] = true;
    for (const auto& f : g_snapshot) {
        if (!present[f.id]) {
            g_customOrder.push_back(f.id);
            present[f.id] = true;
        }
    }
}

void CaptureCurrentAsCustom() {
    std::lock_guard<std::mutex> lk(g_mtx);
    std::vector<uint32_t> merged;
    std::unordered_map<uint32_t, bool> inSnap;
    for (const auto& f : g_snapshot) {
        merged.push_back(f.id);
        inSnap[f.id] = true;
    }
    for (uint32_t oldId : g_customOrder) {
        if (!inSnap[oldId]) merged.push_back(oldId);
    }
    g_customOrder = std::move(merged);
    g_mode = OutlinerSortMode::Custom;
    g_desc = false;
    SaveConfigLocked();
    SaveCustomOrdersLocked();
    fslog::Info("Captured %zu current fleets as custom order", g_snapshot.size());
}

bool MoveFleetStep(uint32_t fleetId, int delta) {
    std::lock_guard<std::mutex> lk(g_mtx);
    if (g_snapshot.size() < 2 || delta == 0) return false;
    EnsureSnapshotInCustomOrderLocked();

    // Find active fleet positions within snapshot so moving skips non-existent IDs from other saves
    std::vector<uint32_t> activeIds;
    activeIds.reserve(g_snapshot.size());
    std::unordered_map<uint32_t, bool> inSnap;
    for (const auto& f : g_snapshot) inSnap[f.id] = true;
    for (uint32_t id : g_customOrder) {
        if (inSnap[id]) activeIds.push_back(id);
    }

    auto it = std::find(activeIds.begin(), activeIds.end(), fleetId);
    if (it == activeIds.end()) return false;
    int idx = static_cast<int>(it - activeIds.begin());
    int newIdx = idx + delta;
    if (newIdx < 0 || newIdx >= static_cast<int>(activeIds.size())) return false;

    std::swap(activeIds[static_cast<size_t>(idx)], activeIds[static_cast<size_t>(newIdx)]);

    // Rebuild g_customOrder: activeIds first, then remaining stored IDs
    std::vector<uint32_t> rebuilt = activeIds;
    for (uint32_t id : g_customOrder) {
        if (!inSnap[id]) rebuilt.push_back(id);
    }
    g_customOrder = std::move(rebuilt);
    SaveCustomOrdersLocked();
    return true;
}

bool MoveFleetToEdge(uint32_t fleetId, bool toTop) {
    std::lock_guard<std::mutex> lk(g_mtx);
    if (g_snapshot.size() < 2) return false;
    EnsureSnapshotInCustomOrderLocked();

    std::unordered_map<uint32_t, bool> inSnap;
    for (const auto& f : g_snapshot) inSnap[f.id] = true;
    if (!inSnap[fleetId]) return false;

    std::vector<uint32_t> activeIds;
    for (uint32_t id : g_customOrder) {
        if (inSnap[id] && id != fleetId) activeIds.push_back(id);
    }
    if (toTop) {
        activeIds.insert(activeIds.begin(), fleetId);
    } else {
        activeIds.push_back(fleetId);
    }

    std::vector<uint32_t> rebuilt = activeIds;
    for (uint32_t id : g_customOrder) {
        if (!inSnap[id]) rebuilt.push_back(id);
    }
    g_customOrder = std::move(rebuilt);
    SaveCustomOrdersLocked();
    return true;
}

bool MoveFleetBefore(uint32_t srcFleetId, uint32_t dstFleetId) {
    if (srcFleetId == dstFleetId) return false;
    std::lock_guard<std::mutex> lk(g_mtx);
    if (g_snapshot.size() < 2) return false;
    EnsureSnapshotInCustomOrderLocked();

    std::unordered_map<uint32_t, bool> inSnap;
    for (const auto& f : g_snapshot) inSnap[f.id] = true;
    if (!inSnap[srcFleetId] || !inSnap[dstFleetId]) return false;

    std::vector<uint32_t> activeIds;
    for (uint32_t id : g_customOrder) {
        if (inSnap[id]) activeIds.push_back(id);
    }

    auto itSrc = std::find(activeIds.begin(), activeIds.end(), srcFleetId);
    auto itDst = std::find(activeIds.begin(), activeIds.end(), dstFleetId);
    if (itSrc == activeIds.end() || itDst == activeIds.end()) return false;

    int srcIdx = static_cast<int>(itSrc - activeIds.begin());
    int dstIdx = static_cast<int>(itDst - activeIds.begin());
    activeIds.erase(itSrc);
    if (srcIdx < dstIdx) {
        // Dragging downwards: insert after dst (which is now at dstIdx)
        activeIds.insert(activeIds.begin() + dstIdx, srcFleetId);
    } else {
        // Dragging upwards: insert before dst
        activeIds.insert(activeIds.begin() + dstIdx, srcFleetId);
    }

    std::vector<uint32_t> rebuilt = activeIds;
    for (uint32_t id : g_customOrder) {
        if (!inSnap[id]) rebuilt.push_back(id);
    }
    g_customOrder = std::move(rebuilt);
    SaveCustomOrdersLocked();
    return true;
}

bool MoveSelectedFleetStep(int delta) {
    uint32_t selectedId = 0xFFFFFFFFu;
    {
        std::lock_guard<std::mutex> lk(g_mtx);
        for (const auto& f : g_snapshot) {
            if (f.isSelected) {
                selectedId = f.id;
                break;
            }
        }
    }
    if (selectedId == 0xFFFFFFFFu) return false;
    return MoveFleetStep(selectedId, delta);
}

} // namespace sortstate
