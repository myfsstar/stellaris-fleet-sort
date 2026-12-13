#include "game_hooks.h"
#include "game_offsets.h"
#include "game_api.h"
#include "sort_state.h"
#include "logger.h"

#include "MinHook.h"
#include <vector>

namespace gamehooks {

using FnOutlinerMilUpd = void    (__fastcall*)(void* milCat, uint8_t flag);
using FnOutlinerDtor   = void*   (__fastcall*)(void* ctrl, uint32_t deleteFlags);
using FnOutlinerFilter = int32_t (__fastcall*)(PdxArrayU32* arr);
using FnOutlinerCmp    = uint8_t (__fastcall*)(void* cmpCtx, uint32_t idA, uint32_t idB);
using FnFmSyncGrid     = int32_t (__fastcall*)(void* helper, PdxArrayU32* templates, void* scroll, void* grid);
using FnFmPostSync     = void    (__fastcall*)(void* fmView, PdxArrayU32* templates, uint8_t itemsAdded);

static FnOutlinerMilUpd g_origOutlinerMilUpd = nullptr;
static FnOutlinerDtor   g_origOutlinerDtor   = nullptr;
static FnOutlinerFilter g_origOutlinerFilter = nullptr;
static FnOutlinerCmp    g_origOutlinerCmp    = nullptr;
static FnFmSyncGrid     g_origFmSyncGrid     = nullptr;
static FnFmPostSync     g_origFmPostSync     = nullptr;

// Thread-local sorted copy of Fleet Manager templates shared between 0x016024C0 and 0x01266940
static thread_local PdxArrayU32*          tl_lastOrigFmArr = nullptr;
static thread_local std::vector<uint32_t> tl_sortedFmIds;
static thread_local PdxArrayU32           tl_tempFmArr{};

static void __fastcall Detour_OutlinerMilUpdate(void* milCat, uint8_t flag) {
    gameapi::OnOutlinerMilUpdate(milCat);
    g_origOutlinerMilUpd(milCat, flag);
}

static void* __fastcall Detour_OutlinerCtrlDtor(void* ctrl, uint32_t deleteFlags) {
    gameapi::OnOutlinerControllerDestroy(ctrl);
    return g_origOutlinerDtor(ctrl, deleteFlags);
}

static int32_t __fastcall Detour_OutlinerFilter(PdxArrayU32* arr) {
    int32_t removed = g_origOutlinerFilter(arr);
    if (arr && arr->data && arr->size >= 0) {
        sortstate::SortOutlinerFleets(arr->data, arr->size);
    }
    return removed;
}

static uint8_t __fastcall Detour_OutlinerVanillaCmp(void* cmpCtx, uint32_t idA, uint32_t idB) {
    if (sortstate::GetOutlinerMode() != OutlinerSortMode::Vanilla) {
        // Returning false turns both inline insertion sort (N<=32) and merge sort (N>32)
        // into guaranteed order-preserving no-ops.
        return 0;
    }
    return g_origOutlinerCmp(cmpCtx, idA, idB);
}

static int32_t __fastcall Detour_FmSyncGrid(void* helper, PdxArrayU32* templates, void* scroll, void* grid) {
    tl_lastOrigFmArr = nullptr;
    if (!templates || !templates->data || templates->size <= 1 || !sortstate::IsFleetManagerSortEnabled()) {
        return g_origFmSyncGrid(helper, templates, scroll, grid);
    }

    tl_sortedFmIds.assign(templates->data, templates->data + templates->size);
    sortstate::SortFleetManagerTemplates(tl_sortedFmIds.data(), static_cast<int32_t>(tl_sortedFmIds.size()));

    tl_tempFmArr.vtable   = templates->vtable;
    tl_tempFmArr.data     = tl_sortedFmIds.data();
    tl_tempFmArr.capacity = static_cast<int32_t>(tl_sortedFmIds.size());
    tl_tempFmArr.size     = static_cast<int32_t>(tl_sortedFmIds.size());
    tl_lastOrigFmArr      = templates;

    return g_origFmSyncGrid(helper, &tl_tempFmArr, scroll, grid);
}

static void __fastcall Detour_FmPostSync(void* fmView, PdxArrayU32* templates, uint8_t itemsAdded) {
    if (templates && templates == tl_lastOrigFmArr) {
        tl_lastOrigFmArr = nullptr;
        g_origFmPostSync(fmView, &tl_tempFmArr, itemsAdded);
        return;
    }
    tl_lastOrigFmArr = nullptr;
    g_origFmPostSync(fmView, templates, itemsAdded);
}

static bool CreateAndEnable(const char* name, uintptr_t rva, void* detour, void** orig) {
    void* target = reinterpret_cast<void*>(gameapi::Base() + rva);
    MH_STATUS st = MH_CreateHook(target, detour, orig);
    if (st != MH_OK) {
        fslog::Error("MH_CreateHook failed for %s @ RVA 0x%llX (status=%d)", name, static_cast<unsigned long long>(rva), st);
        return false;
    }
    st = MH_EnableHook(target);
    if (st != MH_OK) {
        fslog::Error("MH_EnableHook failed for %s @ RVA 0x%llX (status=%d)", name, static_cast<unsigned long long>(rva), st);
        return false;
    }
    fslog::Info("HOOK OK  %-26s @ 0x%p (RVA 0x%08llX)", name, target, static_cast<unsigned long long>(rva));
    return true;
}

bool Install() {
    bool ok = true;
    ok &= CreateAndEnable("OutlinerMilUpdate",      offsets::kFnOutlinerMilUpdate,      &Detour_OutlinerMilUpdate,  reinterpret_cast<void**>(&g_origOutlinerMilUpd));
    ok &= CreateAndEnable("OutlinerCtrlDtor",       offsets::kFnOutlinerCtrlDtor,       &Detour_OutlinerCtrlDtor,   reinterpret_cast<void**>(&g_origOutlinerDtor));
    ok &= CreateAndEnable("OutlinerFilterMilFleet", offsets::kFnOutlinerFilterMilFleet, &Detour_OutlinerFilter,     reinterpret_cast<void**>(&g_origOutlinerFilter));
    ok &= CreateAndEnable("OutlinerVanillaCmp",     offsets::kFnOutlinerVanillaCmp,     &Detour_OutlinerVanillaCmp, reinterpret_cast<void**>(&g_origOutlinerCmp));
    ok &= CreateAndEnable("FmSyncTemplatesGrid",    offsets::kFnFmSyncTemplatesGrid,    &Detour_FmSyncGrid,         reinterpret_cast<void**>(&g_origFmSyncGrid));
    ok &= CreateAndEnable("FmPostSyncSelection",    offsets::kFnFmPostSyncSelection,    &Detour_FmPostSync,         reinterpret_cast<void**>(&g_origFmPostSync));
    return ok;
}

void Uninstall() {
    // Disabled globally via MH_DisableHook(MH_ALL_HOOKS) in dllmain
}

} // namespace gamehooks
