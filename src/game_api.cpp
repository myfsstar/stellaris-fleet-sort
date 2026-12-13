#include "game_api.h"
#include "game_offsets.h"
#include "logger.h"

#include <windows.h>
#include <shlwapi.h>
#include <cstring>
#include <mutex>

namespace gameapi {

static uintptr_t g_base = 0;

// Paradox SSO CString (48 bytes = 0x30)
struct alignas(16) PdxCString {
    uint32_t flags;
    uint32_t pad0;
    uint64_t pad1;
    union {
        char  buf[16];
        char* ptr;
    } u;
    uint64_t len;
    uint64_t cap;
    uint64_t extraGuard[2]; // Extra safety margin
};

using FnGetPlayerCountry     = void* (__fastcall*)(void* gameState);
using FnCStringFree          = void  (__fastcall*)(PdxCString* s);
using FnFleetGetPower        = int64_t* (__fastcall*)(void* fleet, int64_t* outQ15, int flag1, uint8_t flag0);
using FnFleetGetCommandLimit = int32_t (__fastcall*)(void* fleet, void* tooltipNull);
using FnIsValid              = uint8_t (__fastcall*)(void* subObj);
using FnGetName              = PdxCString* (__fastcall*)(void* subObj, PdxCString* outStr);

bool Init(uintptr_t exeBase) {
    g_base = exeBase;
    return g_base != 0;
}

uintptr_t Base() {
    return g_base;
}

bool VerifyBinaryVersion() {
    if (!g_base) return false;
    auto* dos = reinterpret_cast<const IMAGE_DOS_HEADER*>(g_base);
    if (dos->e_magic != IMAGE_DOS_SIGNATURE) return false;
    auto* nt = reinterpret_cast<const IMAGE_NT_HEADERS64*>(g_base + dos->e_lfanew);
    if (nt->Signature != IMAGE_NT_SIGNATURE) return false;
    uint32_t ts = nt->FileHeader.TimeDateStamp;
    fslog::Info("PE TimeDateStamp = 0x%08X (expected 0x%08X)", ts, offsets::kExpectedTimestamp);
    return ts == offsets::kExpectedTimestamp;
}

static void* ResolveIdTable_SEH(uintptr_t mgrGlobalRva, uintptr_t nullGlobalRva, uintptr_t idFieldOffset, uint32_t id) {
    __try {
        void* nullObj = *reinterpret_cast<void**>(g_base + nullGlobalRva);
        void* mgr = *reinterpret_cast<void**>(g_base + mgrGlobalRva);
        if (!mgr) return nullObj;

        uint32_t idx = id & 0x00FFFFFFu;
        uint32_t cap = *reinterpret_cast<uint32_t*>(reinterpret_cast<uintptr_t>(mgr) + offsets::kIdTableCapacity);
        if (idx >= cap) return nullObj;

        uintptr_t arr = *reinterpret_cast<uintptr_t*>(reinterpret_cast<uintptr_t>(mgr) + offsets::kIdTableDataPtr);
        if (!arr) return nullObj;

        void* obj = *reinterpret_cast<void**>(arr + static_cast<uintptr_t>(idx) * 16 + 8);
        if (!obj) return nullObj;

        uint32_t storedId = *reinterpret_cast<uint32_t*>(reinterpret_cast<uintptr_t>(obj) + idFieldOffset);
        if (storedId != id) return nullObj;
        return obj;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        return nullptr;
    }
}

void* ResolveFleet(uint32_t fleetId) {
    return ResolveIdTable_SEH(offsets::kGlobalFleetManager, offsets::kGlobalNullFleet, offsets::kFleetId, fleetId);
}

void* ResolveTemplate(uint32_t tplId) {
    return ResolveIdTable_SEH(offsets::kGlobalFleetTemplateMgr, offsets::kGlobalNullFleetTemplate, offsets::kTemplateId, tplId);
}

static bool GetPlayerCountryId_SEH(uint32_t* outId) {
    __try {
        void* gs = *reinterpret_cast<void**>(g_base + offsets::kGlobalGameState);
        if (!gs) return false;
        auto fn = reinterpret_cast<FnGetPlayerCountry>(g_base + offsets::kFnGetPlayerCountry);
        void* country = fn(gs);
        if (!country) return false;
        uint32_t cid = *reinterpret_cast<uint32_t*>(reinterpret_cast<uintptr_t>(country) + offsets::kCountryId);
        if (cid == 0xFFFFFFFFu) return false;
        *outId = cid;
        return true;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        return false;
    }
}

uint32_t GetPlayerCountryId(bool* outInGame) {
    uint32_t cid = 0xFFFFFFFFu;
    bool ok = GetPlayerCountryId_SEH(&cid);
    if (outInGame) *outInGame = ok;
    return cid;
}

static bool ReadFleetRaw_SEH(
    void* fleet,
    char* nameBuf, size_t nameBufSize,
    int64_t* outPower, int64_t* outCurSize, int32_t* outCmdLimit,
    bool* outSelected, bool* outValid)
{
    __try {
        if (!fleet) return false;
        void* nullFleet = *reinterpret_cast<void**>(g_base + offsets::kGlobalNullFleet);
        if (fleet == nullFleet) {
            *outValid = false;
            return true;
        }

        auto baseAddr = reinterpret_cast<uintptr_t>(fleet);

        // IsValid via ((fleet + 0x18)->vtable[+0x20])()
        void* validObj = reinterpret_cast<void*>(baseAddr + offsets::kFleetValidSubObj);
        void** validVt = *reinterpret_cast<void***>(validObj);
        auto fnValid = reinterpret_cast<FnIsValid>(validVt[0x20 / 8]);
        bool valid = (fnValid(validObj) != 0);
        *outValid = valid;

        *outSelected = (*reinterpret_cast<uint8_t*>(baseAddr + offsets::kFleetIsSelected) != 0);
        *outCurSize = *reinterpret_cast<int64_t*>(baseAddr + offsets::kFleetCurSizeFixed) / 100000;

        // Command limit
        auto fnCmdLim = reinterpret_cast<FnFleetGetCommandLimit>(g_base + offsets::kFnFleetGetCommandLimit);
        *outCmdLimit = fnCmdLim(fleet, nullptr);

        // Fleet power (Q15 fixed point)
        auto fnPow = reinterpret_cast<FnFleetGetPower>(g_base + offsets::kFnFleetGetPower);
        int64_t q15 = 0;
        int64_t* pVal = fnPow(fleet, &q15, 1, 0);
        int64_t raw = pVal ? *pVal : q15;
        int64_t adj = (raw <= 0) ? 1 : 0;
        *outPower = (raw - adj + 0x4000) >> 15;

        // Display name via ((fleet + 0x50)->vtable[+0x30])(&cstr)
        nameBuf[0] = '\0';
        if (valid) {
            PdxCString cstr{};
            cstr.cap = 0x0F;
            void* nameObj = reinterpret_cast<void*>(baseAddr + offsets::kFleetNameSubObj);
            void** nameVt = *reinterpret_cast<void***>(nameObj);
            auto fnName = reinterpret_cast<FnGetName>(nameVt[0x30 / 8]);
            PdxCString* res = fnName(nameObj, &cstr);
            if (res) {
                const char* src = (res->cap >= 0x10) ? res->u.ptr : res->u.buf;
                size_t len = static_cast<size_t>(res->len);
                if (src && len > 0) {
                    if (len >= nameBufSize) len = nameBufSize - 1;
                    memcpy(nameBuf, src, len);
                    nameBuf[len] = '\0';
                }
            }
            auto fnFree = reinterpret_cast<FnCStringFree>(g_base + offsets::kFnCStringFree);
            fnFree(&cstr);
        }
        return true;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        return false;
    }
}

static bool ReadTemplateMeta_SEH(void* tpl, uint32_t* outFleetId, uint32_t* outFlags) {
    __try {
        if (!tpl) return false;
        void* nullTpl = *reinterpret_cast<void**>(g_base + offsets::kGlobalNullFleetTemplate);
        if (tpl == nullTpl) return false;
        auto baseAddr = reinterpret_cast<uintptr_t>(tpl);
        *outFlags = *reinterpret_cast<uint32_t*>(baseAddr + offsets::kTemplateFlags);
        *outFleetId = *reinterpret_cast<uint32_t*>(baseAddr + offsets::kTemplateFleetId);
        return true;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        return false;
    }
}

std::string StripPdxColorCodes(const std::string& in) {
    std::string out;
    out.reserve(in.size());
    for (size_t i = 0; i < in.size(); ++i) {
        unsigned char c = static_cast<unsigned char>(in[i]);
        // UTF-8 '§' is 0xC2 0xA7 followed by 1 byte color code (or '!')
        if (c == 0xC2 && i + 1 < in.size() && static_cast<unsigned char>(in[i + 1]) == 0xA7) {
            i += 2; // skip 0xC2, 0xA7, and the code char
            if (i >= in.size()) break;
            continue;
        }
        out.push_back(in[i]);
    }
    return out;
}

std::wstring Utf8ToWide(const std::string& utf8) {
    if (utf8.empty()) return {};
    int needed = MultiByteToWideChar(CP_UTF8, 0, utf8.data(), static_cast<int>(utf8.size()), nullptr, 0);
    if (needed <= 0) return {};
    std::wstring w(needed, L'\0');
    MultiByteToWideChar(CP_UTF8, 0, utf8.data(), static_cast<int>(utf8.size()), w.data(), needed);
    return w;
}

int CompareNaturalWide(const std::wstring& a, const std::wstring& b) {
    return StrCmpLogicalW(a.c_str(), b.c_str());
}

FleetInfo QueryFleetInfo(uint32_t fleetId) {
    FleetInfo info{};
    info.id = fleetId;
    void* fleet = ResolveFleet(fleetId);
    char nameBuf[512] = {};
    if (ReadFleetRaw_SEH(fleet, nameBuf, sizeof(nameBuf), &info.power, &info.curSize, &info.cmdLimit, &info.isSelected, &info.isValid)) {
        info.nameUtf8 = StripPdxColorCodes(nameBuf);
        info.sortNameWide = Utf8ToWide(info.nameUtf8);
    }
    return info;
}

TemplateSortKey QueryTemplateSortKey(uint32_t tplId) {
    TemplateSortKey key{};
    key.tplId = tplId;
    void* tpl = ResolveTemplate(tplId);
    uint32_t flags = 0;
    if (!ReadTemplateMeta_SEH(tpl, &key.fleetId, &flags)) {
        key.visible = false;
        return key;
    }
    key.visible = ((flags & 3u) == 0u);

    void* fleet = ResolveFleet(key.fleetId);
    char nameBuf[512] = {};
    int64_t pow = 0, curSize = 0;
    bool sel = false, valid = false;
    if (ReadFleetRaw_SEH(fleet, nameBuf, sizeof(nameBuf), &pow, &curSize, &key.cmdLimit, &sel, &valid)) {
        key.hasRealFleet = valid;
        if (valid) {
            key.nameUtf8 = StripPdxColorCodes(nameBuf);
            key.sortNameWide = Utf8ToWide(key.nameUtf8);
        }
    }
    return key;
}

// =========================================================================
// Live Outliner Window Anchor Tracking
// =========================================================================

struct Vec2i {
    int32_t x;
    int32_t y;
};
using FnWinGetSize = Vec2i* (__fastcall*)(void* win, Vec2i* out);

static std::mutex g_outlinerMtx;
static void*      g_outlinerCtrl       = nullptr;
static float      g_cachedOutlinerLogW = 260.0f;
static float      g_cachedOutlinerLogH = 400.0f;
static bool       g_loggedAnchorOnce   = false;

static void* ResolveActiveOutlinerWin_SEH(void* ctrl) {
    __try {
        if (!ctrl) return nullptr;
        auto base = reinterpret_cast<uintptr_t>(ctrl);
        int32_t mode = *reinterpret_cast<int32_t*>(base + offsets::kOutlinerCtrlMode);
        if (mode == 1) {
            return *reinterpret_cast<void**>(base + offsets::kOutlinerCtrlObserver + offsets::kOutlinerSubWinPtr);
        }
        uintptr_t tabs = base + offsets::kOutlinerCtrlTabbed;
        int32_t activeId = *reinterpret_cast<int32_t*>(tabs + offsets::kTabbedActiveId);
        void** tabArr = *reinterpret_cast<void***>(tabs + offsets::kTabbedArrData);
        int32_t tabCnt = *reinterpret_cast<int32_t*>(tabs + offsets::kTabbedArrCount);
        if (!tabArr || tabCnt <= 0 || tabCnt > 32) return nullptr;

        for (int32_t i = 0; i < tabCnt; ++i) {
            void* entry = tabArr[i];
            if (!entry) continue;
            int32_t tid = *reinterpret_cast<int32_t*>(reinterpret_cast<uintptr_t>(entry) + offsets::kTabEntryId);
            if (tid == activeId) {
                return *reinterpret_cast<void**>(reinterpret_cast<uintptr_t>(entry) + offsets::kOutlinerSubWinPtr);
            }
        }
        return nullptr;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        return nullptr;
    }
}

static bool CaptureOutlinerCtrlAndSize_SEH(void* milCat, void** outCtrl, float* outLogW, float* outLogH) {
    __try {
        if (!milCat) return false;
        void* idler = *reinterpret_cast<void**>(reinterpret_cast<uintptr_t>(milCat) + offsets::kCatInGameIdler);
        if (!idler) return false;
        void* ctrl = *reinterpret_cast<void**>(reinterpret_cast<uintptr_t>(idler) + offsets::kIdlerOutlinerCtrl);
        if (!ctrl) return false;
        *outCtrl = ctrl;

        void* win = ResolveActiveOutlinerWin_SEH(ctrl);
        if (win) {
            uintptr_t vt = *reinterpret_cast<uintptr_t*>(win);
            if (vt) {
                auto fnGetSize = *reinterpret_cast<FnWinGetSize*>(vt + offsets::kWinVtableGetSize);
                if (fnGetSize) {
                    Vec2i sz{};
                    fnGetSize(win, &sz);
                    if (sz.x >= 160 && sz.x <= 1200) *outLogW = static_cast<float>(sz.x);
                    if (sz.y >= 40 && sz.y <= 4000)  *outLogH = static_cast<float>(sz.y);
                }
            }
        }
        return true;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        return false;
    }
}

static bool ReadOutlinerAnchorPOD_SEH(void* ctrl, float cachedLogW, float cachedLogH, OutlinerAnchor* out) {
    __try {
        if (!ctrl || !g_base) return false;
        void* win = ResolveActiveOutlinerWin_SEH(ctrl);
        if (!win) return false;

        auto wb = reinterpret_cast<uintptr_t>(win);
        bool bVis = (*reinterpret_cast<uint8_t*>(wb + offsets::kWinVisible) != 0);
        int32_t anim = *reinterpret_cast<int32_t*>(wb + offsets::kWinAnimState);

        void* node2d = *reinterpret_cast<void**>(wb + offsets::kWinNode2D);
        if (!node2d) return false;
        float lx = *reinterpret_cast<float*>(reinterpret_cast<uintptr_t>(node2d) + offsets::kNode2DPosX);
        float ly = -(*reinterpret_cast<float*>(reinterpret_cast<uintptr_t>(node2d) + offsets::kNode2DPosY));

        float scaleX = 1.0f;
        float scaleY = 1.0f;
        int32_t physW = 0, physH = 0, logW = 0, logH = 0;
        void* guiGfx = *reinterpret_cast<void**>(g_base + offsets::kGlobalGuiGraphics);
        if (guiGfx) {
            auto gb = reinterpret_cast<uintptr_t>(guiGfx);
            physW = *reinterpret_cast<int32_t*>(gb + offsets::kGuiGfxPhysW);
            physH = *reinterpret_cast<int32_t*>(gb + offsets::kGuiGfxPhysH);
            logW  = *reinterpret_cast<int32_t*>(gb + offsets::kGuiGfxLogW);
            logH  = *reinterpret_cast<int32_t*>(gb + offsets::kGuiGfxLogH);
            float sc = *reinterpret_cast<float*>(gb + offsets::kGuiGfxScale);
            if (physW > 100 && logW > 100) {
                scaleX = static_cast<float>(physW) / static_cast<float>(logW);
            } else if (sc > 0.25f && sc < 5.0f) {
                scaleX = sc;
            }
            if (physH > 100 && logH > 100) {
                scaleY = static_cast<float>(physH) / static_cast<float>(logH);
            } else if (sc > 0.25f && sc < 5.0f) {
                scaleY = sc;
            }
        }

        out->valid   = true;
        out->physX   = lx * scaleX;
        out->physY   = ly * scaleY;
        out->physW   = cachedLogW * scaleX;
        out->physH   = cachedLogH * scaleY;
        out->scaleX  = scaleX;
        out->scaleY  = scaleY;
        bool onScreen = (physW <= 0) || (out->physX < static_cast<float>(physW) - 24.0f);
        out->visible = bVis && (anim != 2) && onScreen;
        return true;
    } __except (EXCEPTION_EXECUTE_HANDLER) {
        return false;
    }
}

void OnOutlinerMilUpdate(void* milCategory) {
    void* ctrl = nullptr;
    float logW = 0.0f, logH = 0.0f;
    if (CaptureOutlinerCtrlAndSize_SEH(milCategory, &ctrl, &logW, &logH) && ctrl) {
        std::lock_guard<std::mutex> lk(g_outlinerMtx);
        g_outlinerCtrl = ctrl;
        if (logW > 0.0f) g_cachedOutlinerLogW = logW;
        if (logH > 0.0f) g_cachedOutlinerLogH = logH;
    }
}

void OnOutlinerControllerDestroy(void* ctrl) {
    std::lock_guard<std::mutex> lk(g_outlinerMtx);
    if (!ctrl || g_outlinerCtrl == ctrl) {
        g_outlinerCtrl = nullptr;
        g_loggedAnchorOnce = false;
    }
}

OutlinerAnchor QueryOutlinerAnchor() {
    OutlinerAnchor anchor{};
    bool shouldLog = false;
    {
        std::lock_guard<std::mutex> lk(g_outlinerMtx);
        if (g_outlinerCtrl) {
            ReadOutlinerAnchorPOD_SEH(g_outlinerCtrl, g_cachedOutlinerLogW, g_cachedOutlinerLogH, &anchor);
            if (anchor.valid && anchor.visible && !g_loggedAnchorOnce) {
                g_loggedAnchorOnce = true;
                shouldLog = true;
            }
        }
    }
    if (shouldLog) {
        fslog::Info("Outliner anchor locked: phys=(%.1f, %.1f, %.1fx%.1f) scale=(%.3f, %.3f)",
            anchor.physX, anchor.physY, anchor.physW, anchor.physH, anchor.scaleX, anchor.scaleY);
    }
    return anchor;
}

} // namespace gameapi
