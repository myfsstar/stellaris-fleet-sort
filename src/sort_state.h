#pragma once
#include "game_api.h"
#include <cstdint>
#include <string>
#include <vector>

enum class OutlinerSortMode : int {
    Vanilla      = 0,
    Name         = 1,
    Power        = 2,
    Size         = 3,
    CommandLimit = 4,
    Custom       = 5,
};

struct UiConfig {
    bool  panelExpanded = false;
    bool  btnPosSaved   = false;
    float btnPosX       = -1.0f;
    float btnPosY       = -1.0f;
    bool  winPosSaved   = false;
    float winPosX       = -1.0f;
    float winPosY       = -1.0f;
    float uiScale       = 1.0f;  // User UI scale multiplier (0.80 ~ 1.80)
};

namespace sortstate {

void Init(const wchar_t* dllDir);
void SaveConfig();
void SaveCustomOrders();

// Mode & settings accessors (thread-safe)
OutlinerSortMode GetOutlinerMode();
bool GetOutlinerDesc();
bool IsFleetManagerSortEnabled();

void SetOutlinerMode(OutlinerSortMode mode, bool resetDefaultDir = true);
void SetOutlinerDesc(bool desc);
void ToggleOutlinerDesc();
void CycleOutlinerMode();
void SetFleetManagerSortEnabled(bool enabled);

UiConfig GetUiConfig();
void SetUiConfig(const UiConfig& cfg);

// Core sorting entrypoints (called on game thread inside hooks)
// Sorts fleetIds in-place and updates the UI snapshot.
void SortOutlinerFleets(uint32_t* fleetIds, int32_t count);

// Sorts Fleet Manager template IDs in-place:
// 1) Command Limit DESC, 2) Fleet Name natural ASC, 3) Preserve original order on ties.
void SortFleetManagerTemplates(uint32_t* tplIds, int32_t count);

// UI snapshot & interactive manual ordering (thread-safe, called from UI / hotkey thread)
std::vector<FleetInfo> GetOutlinerSnapshot(bool* outInGame = nullptr);

void CaptureCurrentAsCustom();
bool MoveFleetStep(uint32_t fleetId, int delta); // -1 up, +1 down
bool MoveFleetToEdge(uint32_t fleetId, bool toTop);
bool MoveFleetBefore(uint32_t srcFleetId, uint32_t dstFleetId);
bool MoveSelectedFleetStep(int delta); // Alt+Up / Alt+Down

const char* ModeNameZh(OutlinerSortMode m);
const char* ModeNameEn(OutlinerSortMode m);

} // namespace sortstate
