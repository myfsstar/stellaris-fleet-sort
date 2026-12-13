#pragma once
#include <cstdint>
#include <string>

struct PdxArrayU32 {
    void*     vtable;
    uint32_t* data;
    int32_t   capacity;
    int32_t   size;
};
static_assert(sizeof(PdxArrayU32) == 24, "PdxArrayU32 must be 24 bytes");

struct FleetInfo {
    uint32_t     id = 0;
    std::string  nameUtf8;       // Raw UTF-8 display name (cleaned of Paradox § color codes)
    std::wstring sortNameWide;   // Pre-converted UTF-16 for fast StrCmpLogicalW
    int64_t      power = 0;      // Rounded integer fleet power
    int64_t      curSize = 0;    // Current fleet naval size
    int32_t      cmdLimit = 0;   // Fleet command limit
    bool         isSelected = false;
    bool         isValid = false;
};

struct TemplateSortKey {
    uint32_t     tplId = 0;
    uint32_t     fleetId = 0;
    int32_t      cmdLimit = 0;
    bool         hasRealFleet = false;
    bool         visible = true;
    std::string  nameUtf8;
    std::wstring sortNameWide;
};

struct OutlinerAnchor {
    bool  valid   = false;
    bool  visible = false;
    float physX   = 0.0f;
    float physY   = 0.0f;
    float physW   = 260.0f;
    float physH   = 300.0f;
    float scaleX  = 1.0f;
    float scaleY  = 1.0f;
};

namespace gameapi {

bool Init(uintptr_t exeBase);
uintptr_t Base();
bool VerifyBinaryVersion();

// Outliner live window anchor tracking (game thread notifies, render thread reads POD safely)
void OnOutlinerMilUpdate(void* milCategory);
void OnOutlinerControllerDestroy(void* ctrl);
OutlinerAnchor QueryOutlinerAnchor();

// Safe lookups (SEH-guarded)
uint32_t GetPlayerCountryId(bool* outInGame = nullptr);
void* ResolveFleet(uint32_t fleetId);
void* ResolveTemplate(uint32_t tplId);

FleetInfo QueryFleetInfo(uint32_t fleetId);
TemplateSortKey QueryTemplateSortKey(uint32_t tplId);

// Natural string comparison (Chinese + numbers via StrCmpLogicalW)
std::string StripPdxColorCodes(const std::string& in);
std::wstring Utf8ToWide(const std::string& utf8);
int CompareNaturalWide(const std::wstring& a, const std::wstring& b);

} // namespace gameapi
