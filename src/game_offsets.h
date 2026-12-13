#pragma once
#include <cstdint>

// Verified against Stellaris Corona Borealis v4.6.2 (9281)
// PE ImageBase = 0x140000000, TimeDateStamp = 0x6B12A621
namespace offsets {

constexpr uint32_t kExpectedTimestamp = 0x6B12A621u;

// Globals (RVAs)
constexpr uintptr_t kGlobalGameState          = 0x03359B98;
constexpr uintptr_t kGlobalFleetManager       = 0x03357BA0;
constexpr uintptr_t kGlobalNullFleet          = 0x03358130;
constexpr uintptr_t kGlobalFleetTemplateMgr   = 0x0335A290;
constexpr uintptr_t kGlobalNullFleetTemplate  = 0x03358808;
constexpr uintptr_t kGlobalGuiGraphics        = 0x0339B510; // CGuiGraphics*

// Game functions (RVAs)
constexpr uintptr_t kFnGetPlayerCountry       = 0x00303740; // void* (void* gameState)
constexpr uintptr_t kFnCStringFree            = 0x00174470; // void (PdxCString*)
constexpr uintptr_t kFnFleetGetPower          = 0x00D9D8A0; // int64_t* (void* fleet, int64_t* outQ15, int flag1, bool flag0)
constexpr uintptr_t kFnFleetGetCommandLimit   = 0x00D899A0; // int32_t (void* fleet, void* tooltipNull)

// Hook targets (RVAs)
constexpr uintptr_t kFnOutlinerMilUpdate      = 0x01617AA0; // void (void* milCat, uint8_t flag)
constexpr uintptr_t kFnOutlinerCtrlDtor       = 0x01407730; // void* (void* ctrl, uint32_t deleteFlags)
constexpr uintptr_t kFnOutlinerFilterMilFleet = 0x0162ECD0; // int32_t (PdxArrayU32* arr)
constexpr uintptr_t kFnOutlinerVanillaCmp     = 0x01617850; // bool (void* cmpCtx, uint32_t idA, uint32_t idB)
constexpr uintptr_t kFnFmSyncTemplatesGrid    = 0x016024C0; // int32_t (void* helper, PdxArrayU32* templates, void* scroll, void* grid)
constexpr uintptr_t kFnFmPostSyncSelection    = 0x01266940; // void (void* fmView, PdxArrayU32* templates, uint8_t itemsAdded)

// Outliner & CGuiObject offsets
constexpr uintptr_t kCatInGameIdler           = 0x0088;     // CInGameIdler*
constexpr uintptr_t kIdlerOutlinerCtrl        = 0x0C60;     // COutlinerController*
constexpr uintptr_t kOutlinerCtrlMode         = 0x0258;     // int32_t (0=tabbed, 1=observer)
constexpr uintptr_t kOutlinerCtrlObserver     = 0x0260;     // embedded CObserverOutliner
constexpr uintptr_t kOutlinerCtrlTabbed       = 0x0420;     // embedded CTabbedOutliner
constexpr uintptr_t kOutlinerSubWinPtr        = 0x0078;     // CContainerWindow*
constexpr uintptr_t kTabbedActiveId           = 0x00A0;     // int32_t
constexpr uintptr_t kTabbedArrData            = 0x00B0;     // void**
constexpr uintptr_t kTabbedArrCount           = 0x00BC;     // int32_t
constexpr uintptr_t kTabEntryId               = 0x00E4;     // int32_t

constexpr uintptr_t kWinVisible               = 0x0041;     // uint8_t
constexpr uintptr_t kWinNode2D                = 0x0B50;     // C2DNode*
constexpr uintptr_t kWinAnimState             = 0x0BC0;     // int32_t (0=idle, 1=showing, 2=hiding)
constexpr uintptr_t kWinVtableGetSize         = 0x0130;     // Vec2i* (void* win, Vec2i* out)
constexpr uintptr_t kNode2DPosX               = 0x0068;     // float (logical px)
constexpr uintptr_t kNode2DPosY               = 0x006C;     // float (negated logical px!)

constexpr uintptr_t kGuiGfxPhysW              = 0x0028;     // int32_t
constexpr uintptr_t kGuiGfxPhysH              = 0x002C;     // int32_t
constexpr uintptr_t kGuiGfxLogW               = 0x0030;     // int32_t
constexpr uintptr_t kGuiGfxLogH               = 0x0034;     // int32_t
constexpr uintptr_t kGuiGfxScale              = 0x008C;     // float gui_scale

// Struct field offsets
constexpr uintptr_t kCountryId                = 0x20;       // uint32_t
constexpr uintptr_t kIdTableDataPtr           = 0x18;       // uintptr_t (stride 16, object ptr at +8)
constexpr uintptr_t kIdTableCapacity          = 0x20;       // uint32_t

constexpr uintptr_t kFleetValidSubObj         = 0x18;       // vtable[+0x20] -> bool IsValid()
constexpr uintptr_t kFleetIsSelected          = 0x20;       // uint8_t
constexpr uintptr_t kFleetId                  = 0x30;       // uint32_t
constexpr uintptr_t kFleetNameSubObj          = 0x50;       // vtable[+0x30](&outCString) -> PdxCString*
constexpr uintptr_t kFleetOwnerCountryId      = 0x448;      // uint32_t
constexpr uintptr_t kFleetCurSizeFixed        = 0x1288;     // int64_t (scale 100000)

constexpr uintptr_t kTemplateId               = 0x08;       // uint32_t
constexpr uintptr_t kTemplateFlags            = 0x18;       // uint32_t ((flags & 3) == 0 -> visible)
constexpr uintptr_t kTemplateFleetId          = 0x88;       // uint32_t
constexpr uintptr_t kTemplateTargetSizeFixed  = 0x90;       // int64_t (scale 100000)

} // namespace offsets
