#include "unit_7100A02D00.h"
#include "unit_7100A0C9D0.h"

#include <string.h>

#include "AK/SoundEngine/Common/AkBankReadHelpers.h"
#include "AK/SoundEngine/unit_710098CF00.h"
#include "AK/Tools/NX/AkPlatformFuncs.h"
#include "unit_710096A780.h"
#include "unit_71009CF7B0.h"
#include "unit_71009F6DB0.h"  // TUnk_9FA300
#include "unit_7100A85790.h"  // TUnk_E5E2A0
#include "unit_7100A987D0.h"

void fn_7100A0C9D0() {}

bool g_bPluginDLLPathOwned;

void fn_7100A0C9E0() {}

SourceCodec* fn_7100A0C9F0() {
    return AkNew(5, TUnk_E5E2A0());
}

// Registers a codec's descriptor under its class id (inferred SDK CAkEffectsMgr::RegisterCodec): a known id is kept,
// both source factories are required.
AKRESULT fn_7100A0CDC0(AkUInt32 in_ulCompanyID, AkUInt32 in_ulPluginID, const AkCodecDescriptor& in_rDescriptor) {
    AkUInt32 ulPluginID = AkPluginTypeCodec + (in_ulCompanyID << 4) + (in_ulPluginID << 16);
    if (g_registeredCodecs.Exists(ulPluginID)) {
        return AK_Success;
    }
    if (!in_rDescriptor.pFileSrcCreateFunc || !in_rDescriptor.pBankSrcCreateFunc) {
        return AK_InvalidParameter;
    }
    if (!g_registeredCodecs.Set(ulPluginID, in_rDescriptor)) {
        return AK_InsufficientMemory;
    }
    return AK_Success;
}

AKRESULT fn_7100A0CF20(AK::PluginRegistration* in_pList) {
    for (AK::PluginRegistration* pReg = in_pList; pReg; pReg = pReg->pNext) {
        AKRESULT eResult;
        if (pReg->m_eType == AkPluginTypeCodec) {
            eResult = fn_7100A0CDC0(pReg->m_ulCompanyID, pReg->m_ulPluginID, pReg->m_CodecDescriptor);
        } else {
            eResult = fn_7100A0D140(pReg->m_eType, pReg->m_ulCompanyID, pReg->m_ulPluginID, pReg->m_pCreateFunc,
                                    pReg->m_pCreateParamFunc, pReg->m_pGetDeviceListFunc);
        }
        if (eResult == AK_Success && pReg->m_pRegisterCallback) {
            TUnk_E57D28 context;
            pReg->m_pRegisterCallback(&context, AkGlobalCallbackLocation_Register, pReg->m_pRegisterCallbackCookie);
        }
    }
    return AK_Success;
}

// Registers a plug-in's factories under its key (type, company << 4, id << 16); a key already listed keeps its
// record (inferred the SDK's CAkEffectsMgr::RegisterPlugin). The map's Set stays out of line (fn_7100A0D2A0).
AKRESULT fn_7100A0D140(AkPluginType in_eType, AkUInt32 in_ulCompanyID, AkUInt32 in_ulPluginID,
                       AkCreatePluginCallback in_pCreateFunc, AkCreateParamCallback in_pCreateParamFunc,
                       AkGetDeviceListCallback in_pGetDeviceListFunc) {
    AkUInt32 ulPluginID = in_eType + (in_ulCompanyID << 4) + (in_ulPluginID << 16);
    if (g_registeredPlugins.Exists(ulPluginID)) {
        return AK_Success;
    }
    PluginFactoryRecord record;
    record.pCreateFunc = in_pCreateFunc;
    record.pCreateParamFunc = in_pCreateParamFunc;
    record.pGetDeviceListFunc = in_pGetDeviceListFunc;
    return g_registeredPlugins.Set(ulPluginID, record) ? AK_Success : AK_InsufficientMemory;
}

// The original calls this from TUnk_E5A620's bank read and fn_7100A0F400 (another SDK source file there): kept out
// of line here, where one translation unit holds them.
AKRESULT fn_7100A0D560(AkUInt32 in_pluginKey, AK::IAkPlugin*& out_pPlugin, AkPluginInfo& out_info) {
    out_pPlugin = 0;
    PluginFactoryRecord* pRecord = g_registeredPlugins.Exists(in_pluginKey);
    if (!pRecord) {
        return static_cast<AKRESULT>(88);  // as fn_7100A0D640 (inferred AK_PluginNotRegistered)
    }
    out_pPlugin = pRecord->pCreateFunc(&g_pool6PluginAlloc);
    if (!out_pPlugin) {
        return AK_Fail;
    }
    out_pPlugin->GetPluginInfo(out_info);
    return AK_Success;
}

__attribute__((noinline)) AKRESULT fn_7100A0D640(AK::IAkPluginMemAlloc* in_pAllocator, AkUInt32 in_pluginKey, AK::IAkPluginParam*& out_pParam) {
    out_pParam = 0;
    PluginFactoryRecord* pRecord = g_registeredPlugins.Exists(in_pluginKey);
    if (!pRecord) {
        return static_cast<AKRESULT>(88);  // no SDK enumerator is declared for it yet (inferred AK_PluginNotRegistered)
    }
    if (pRecord->pCreateParamFunc) {
        out_pParam = pRecord->pCreateParamFunc(in_pAllocator);
        return out_pParam ? AK_Success : AK_Fail;
    }
    return AK_Success;
}

IAkSoftwareCodec* fn_7100A0D700(TUnk_E5BE80* in_pCtx, AkUInt32 in_uSrcType, AkUInt32 in_codecKey) {
    AkCodecDescriptor* pDesc = g_registeredCodecs.Exists(in_codecKey);
    if (pDesc) {
        return (in_uSrcType == 1 ? pDesc->pFileSrcCreateFunc : pDesc->pBankSrcCreateFunc)(in_pCtx);
    }
    return 0;
}

IAkFileCodec* fn_7100A0D780(AkUInt32 in_codecKey) {
    AkCodecDescriptor* pDesc = g_registeredCodecs.Exists(in_codecKey);
    if (pDesc && pDesc->pFileCodecCreateFunc) {
        return pDesc->pFileCodecCreateFunc();
    }
    return 0;
}

IAkGrainCodec* fn_7100A0D840(AkUInt32 in_codecKey) {
    AkCodecDescriptor* pDesc = g_registeredCodecs.Exists(in_codecKey);
    if (pDesc && pDesc->pGrainCodecCreateFunc) {
        return pDesc->pGrainCodecCreateFunc();
    }
    return 0;
}

void fn_7100A0D7F0(AkUInt32 in_codecKey, IAkFileCodec* in_pCodec) {
    if (in_pCodec) {
        AkDelete(5, in_pCodec);
    }
}

void fn_7100A0D8B0(IAkGrainCodec* in_pCodec) {
    if (in_pCodec) {
        AkDelete(5, in_pCodec);
    }
}

PluginFactoryRecord* fn_7100A0D900(AkUInt32 in_pluginKey) {
    return g_registeredPlugins.Exists(in_pluginKey);
}

AkUInt32 fn_7100A0D950(AkUInt32 in_pluginKey, AkPluginType in_eType, const AkPluginInfo& in_info) {
    if (in_info.uBuildVersion < ((2022 << 8) | 1) || in_info.uBuildVersion > AK_WWISESDK_VERSION_COMBINED) {
        return 41;
    }
    return in_info.eType == in_eType ? 0 : 10;
}

void* TUnk_E5A5D8::Malloc(size_t in_uSize, const char* in_pszFile, AkUInt32 in_uLine) {
    return fn_710096C380(m_poolId, in_uSize, 16);
}

void* TUnk_E5A5D8::Malign(size_t in_uSize, size_t in_uAlignment, const char* in_pszFile, AkUInt32 in_uLine) {
    return fn_710096C380(m_poolId, in_uSize, in_uAlignment);
}

void* TUnk_E5A5D8::Realloc(void* in_pMemAddress, size_t in_uSize, const char* in_pszFile, AkUInt32 in_uLine) {
    return fn_710096C3A0(m_poolId, in_pMemAddress, in_uSize, 16);
}

void* TUnk_E5A5D8::ReallocAligned(void* in_pMemAddress, size_t in_uSize, size_t in_uAlignment, const char* in_pszFile,
                                  AkUInt32 in_uLine) {
    return fn_710096C3A0(m_poolId, in_pMemAddress, in_uSize, in_uAlignment);
}

void TUnk_E5A5D8::Free(void* in_pMemAddress) {
    fn_710096C3B0(m_poolId, in_pMemAddress);
}

TUnk_E5A620::~TUnk_E5A620() {
    m_list50.fn_7100A6ABC0();
    m_entries.term();
    m_mediaIDs.term();
    if (m_pParam) {
        m_pParam->Term(&g_pool2PluginAlloc);
    }
}

TUnk_E5A728::TUnk_E5A728() {}

TUnk_E5A980::TUnk_E5A980() {}

TUnk_E5A728* TUnk_E5A728::fn_7100A10090() {
    return AkNew(2, TUnk_E5A728());
}

TUnk_E5A830::TUnk_E5A830() : m_entryLists(this), m_targets(&m_entryLists) {}

TUnk_E5A830::~TUnk_E5A830() {}

TUnk_E5A830* TUnk_E5A830::fn_7100A102D0() {
    return AkNew(2, TUnk_E5A830());
}

AKRESULT TUnk_E5A830::fn_7100A0ECC0(AkUInt8*& io_pData, AkUInt32& io_ulDataSize) {
    AKRESULT eResult = TUnk_E5A620::fn_7100A0ECC0(io_pData, io_ulDataSize);
    if (eResult == AK_Success) {
        eResult = m_entryLists.fn_7100A0B320(io_pData, io_ulDataSize);
    }
    fn_7100A103C0();
    return eResult;
}

void TUnk_E5A830::fn_7100A10380(AkUInt32 in_index, const TUnk_A70410* in_pGameObj) {
    fn_7100A9A720(m_paramPluginID, m_key, in_index);
}

TUnk_A0B8D0* TUnk_E5A830::fn_7100A10460() {
    return currentList();
}

AkIndexablePtr<TUnk_E5A620> TUnk_E5A830::fn_7100A10490(AkUInt8 in_index) {
    TUnk_A0B8D0Entry* pEntry = m_targets.fn_7100A6D080(in_index, 0);
    if (pEntry) {
        return pEntry->fn_7100A0B060();
    }
    return AkIndexablePtr<TUnk_E5A620>();
}

AkUInt32 TUnk_E5A830::fn_7100A104E0(AkUInt8 in_index) {
    TUnk_A0B8D0Entry* pEntry = m_targets.fn_7100A6D080(in_index, 0);
    return pEntry ? pEntry->m_id : 0;
}

void TUnk_E5A830::fn_7100A10510(AkUInt32 in_index) {
    if (!m_targets.m_pTarget) {
        return;
    }
    TUnk_A0B8D0Entry* pEntry = m_entryLists.m_pBlock ? m_entryLists.m_pBlock->m_list.fn_7100A0B760(in_index) : 0;
    AkUInt32 id = pEntry ? pEntry->m_id : 0;
    bool bFlag = pEntry ? pEntry->m_bFlag : false;
    fn_7100A10620(in_index, id, bFlag);
}

void TUnk_E5A830::fn_7100A10620(AkUInt32 in_index, AkUInt32 in_id, bool in_bFlag) {
    TUnk_A6C680* pTarget = m_targets.fn_7100A6C680(0, 0, true);
    if (!pTarget) {
        return;
    }
    bool bAdded;
    TUnk_A0B8D0Entry* pEntry = pTarget->m_list.fn_7100A0C600(in_index, &bAdded);
    if (!pEntry || (pEntry->m_id == in_id && pEntry->m_bFlag == in_bFlag)) {
        return;
    }
    if (m_targets.fn_7100A6D120(in_index, in_id, in_bFlag)) {
        fn_7100A12F10();
        fn_7100A10380(in_index, 0);
    }
}

TUnk_E5A980* TUnk_E5A980::fn_7100A106F0() {
    return AkNew(2, TUnk_E5A980());
}

AkUInt32 TUnk_E5A830::fn_7100A083C0() {
    return 5;
}

AkUInt32 TUnk_E5A830::fn_7100A083D0() {
    return 19;
}

void TUnk_E5A830::fn_7100A08420() {
    fn_7100A1F340(this, 11);
}

AkUInt32 TUnk_E5A830::fn_7100A12EC0() {
    return 1;
}

void TUnk_E5AB90::fn_7100A08420() {
    fn_7100A1F340(this, 10);
}

AkUInt32 TUnk_E5AA88::fn_7100A126A0() {
    return m_pFx ? m_pFx->m_paramPluginID : 0;
}

void TUnk_E5AA88::fn_7100A126C0() {
    fn_7100A16EE0();
    m_watches.m_length = 0;
    if (m_args.m_length == 0) {
        m_rtpcKey.GameObj() = 0;
        m_rtpcKey.PlayingID() = 0;
        m_rtpcKey.Target() = 0;
        m_rtpcKey.Channel() = 0xFF;
        m_rtpcKey.Note() = 0xFF;
        m_rtpcKey.Voice() = 0;
    }
    if (m_pParam) {
        m_pParam->Term(&g_pool6PluginAlloc);
        m_pParam = 0;
    }
    TUnk_E5A620* pFx = m_pFx;
    if (pFx) {
        pFx->m_lock.Lock();
        TUnk_E5AA88* pPrev = 0;
        TUnk_E5AA88* pUser = pFx->m_pFirstUser;
        while (pUser != 0 && pUser != this) {
            pPrev = pUser;
            pUser = pUser->m_pNextUser;
        }
        if (pUser != 0) {
            TUnk_E5AA88* pNext = pUser->m_pNextUser;
            if (pFx->m_pFirstUser == pUser) {
                pFx->m_pFirstUser = pNext;
            } else {
                pPrev->m_pNextUser = pNext;
            }
            pFx->m_lock.Unlock();
            pFx->Release();
        } else {
            pFx->m_lock.Unlock();
        }
        m_pFx = 0;
    }
    m_params.term();
    m_items.term();
}

AK::IAkPluginParam* TUnk_E5AA88::fn_7100A10860(TUnk_E5A620* in_pFx, TUnk_9FA300* in_pVoice) {
    if (!in_pFx) {
        return 0;
    }
    if (in_pFx->m_pParam) {
        m_pParam = in_pFx->m_pParam->Clone(&g_pool6PluginAlloc);
        m_pFx = in_pFx;
        in_pFx->m_lock.Lock();
        if (in_pFx->m_pFirstUser == 0) {
            in_pFx->m_pFirstUser = this;
            m_pNextUser = 0;
        } else {
            m_pNextUser = in_pFx->m_pFirstUser;
            in_pFx->m_pFirstUser = this;
        }
        in_pFx->m_lock.Unlock();
        in_pFx->AddRef();
        if (!fn_7100A10A20(in_pVoice, in_pVoice->m_rtpcKey, 0)) {
            fn_7100A126C0();
        }
    }
    return m_pParam;
}

AK::IAkPluginParam* TUnk_E5AA88::fn_7100A10920(TUnk_E5A620* in_pFx, const TUnk_SwitchRtpcKey& in_key,
                                               TUnk_A39CA0* in_pArg, bool in_bSubscribe) {
    if (!in_pFx) {
        return 0;
    }
    if (in_pFx->m_pParam) {
        m_pParam = in_pFx->m_pParam->Clone(&g_pool6PluginAlloc);
        m_pFx = in_pFx;
        in_pFx->m_lock.Lock();
        if (in_pFx->m_pFirstUser == 0) {
            in_pFx->m_pFirstUser = this;
            m_pNextUser = 0;
        } else {
            m_pNextUser = in_pFx->m_pFirstUser;
            in_pFx->m_pFirstUser = this;
        }
        in_pFx->m_lock.Unlock();
        in_pFx->AddRef();
        if (in_bSubscribe && !fn_7100A10A20(0, in_key, in_pArg)) {
            fn_7100A126C0();
        }
    }
    return m_pParam;
}

void TUnk_E5AA88::fn_7100A10D40() {
    if (m_pFx) {
        TUnk_SwitchRtpcKey key;
        fn_7100A10A20(0, key, 0);
    }
}

TUnk_E5AA88& TUnk_E5AA88::operator=(const TUnk_E5AA88& in_rOther) {
    return *this;
}

void TUnk_E5AAE0::fn_7100A126C0() {
    if (m_pPlugin) {
        m_pPlugin->Term(&g_pool6PluginAlloc);
        m_pPlugin = 0;
    }
    TUnk_E5AA88::fn_7100A126C0();
}

void TUnk_E5AAE0::fn_7100A12860(TUnk_E5AAE0* in_pOther) {
    AK::IAkPlugin* pPlugin = in_pOther->m_pPlugin;
    in_pOther->m_pPlugin = 0;
    fn_7100A126C0();
    m_pParam = in_pOther->m_pParam;
    m_pFx = in_pOther->m_pFx;
    if (m_args.m_length == 0) {
        m_rtpcKey = in_pOther->m_rtpcKey;
    }
    TUnk_E5A620* pFx = m_pFx;
    if (pFx) {
        pFx->m_lock.Lock();
        if (pFx->m_pFirstUser == 0) {
            pFx->m_pFirstUser = this;
            m_pNextUser = 0;
        } else {
            m_pNextUser = pFx->m_pFirstUser;
            pFx->m_pFirstUser = this;
        }
        pFx->m_lock.Unlock();
        pFx->AddRef();
    }
    in_pOther->m_pParam = 0;
    in_pOther->fn_7100A126C0();
    m_pPlugin = pPlugin;
}

void TUnk_E5AB38::fn_7100A126C0() {
    if (m_pPlugin) {
        m_pPlugin->Term(&g_pool6PluginAlloc);
        m_pPlugin = 0;
    }
    TUnk_E5AA88::fn_7100A126C0();
}

void TUnk_E5AB38::fn_7100A12980(TUnk_E5AB38* in_pOther) {
    AK::IAkPlugin* pPlugin = in_pOther->m_pPlugin;
    in_pOther->m_pPlugin = 0;
    fn_7100A126C0();
    m_pParam = in_pOther->m_pParam;
    m_pFx = in_pOther->m_pFx;
    if (m_args.m_length == 0) {
        m_rtpcKey = in_pOther->m_rtpcKey;
    }
    TUnk_E5A620* pFx = m_pFx;
    if (pFx) {
        pFx->m_lock.Lock();
        if (pFx->m_pFirstUser == 0) {
            pFx->m_pFirstUser = this;
            m_pNextUser = 0;
        } else {
            m_pNextUser = pFx->m_pFirstUser;
            pFx->m_pFirstUser = this;
        }
        pFx->m_lock.Unlock();
        pFx->AddRef();
    }
    in_pOther->m_pParam = 0;
    in_pOther->fn_7100A126C0();
    m_pPlugin = pPlugin;
}

bool TUnk_E5ABD0::fn_7100A12E00() {
    return true;
}

void TUnk_E5ABD0::fn_7100A12E10() {}

AkNodeArray<TUnk_A13410Entry>* TUnk_E5ABD0::fn_7100A12E20() {
    return m_pBlock ? &m_pBlock->m_entries : 0;
}

AkNodeArray<TUnk_A13410Entry>* TUnk_E5ABD0::fn_7100A12E40() {
    return m_pBlock ? &m_pBlock->m_entries : 0;
}

bool TUnk_E5ABD0::fn_7100A12E60() {
    return m_pBlock != 0;
}

TUnk_A13410* TUnk_E5ABD0::fn_7100A12E70() {
    return m_pBlock;
}

TUnk_A13410* TUnk_E5ABD0::fn_7100A12E80() {
    return m_pBlock;
}

AkUInt32 TUnk_E5A728::fn_7100A083C0() {
    return 5;
}

AkUInt32 TUnk_E5A728::fn_7100A083D0() {
    return 18;
}

void TUnk_E5A728::fn_7100A08420() {
    fn_7100A1F340(this, 10);
}

AkUInt32 TUnk_E5A728::fn_7100A12EC0() {
    return 1;
}

AkUInt32 TUnk_E5A980::fn_7100A083C0() {
    return 5;
}

AkUInt32 TUnk_E5A980::fn_7100A083D0() {
    return 17;
}

void TUnk_E5A980::fn_7100A08420() {
    fn_7100A1F340(this, 9);
}

AkUInt32 TUnk_E5A980::fn_7100A12EC0() {
    return 0;
}

// The original calls this constructor and destructor from TUnk_E5A620's (another SDK source file there): kept out of
// line here, where one translation unit holds both.
__attribute__((noinline)) TUnk_E5ABD0::TUnk_E5ABD0() : m_pBlock(0) {}

__attribute__((noinline)) TUnk_E5ABD0::~TUnk_E5ABD0() {
    if (m_pBlock) {
        fn_7100A86F80();
        TUnk_A13410* pBlock = m_pBlock;
        if (pBlock) {
            pBlock->m_pTarget = 0;
            pBlock->m_entries.term();
            fn_710096C3B0(2, pBlock);
        }
        m_pBlock = 0;
    }
}

bool TUnk_E5ABD0::fn_7100A13410() {
    if (m_pBlock) {
        return true;
    }
    m_pBlock = AkNew(2, TUnk_A13410());
    return m_pBlock != 0;
}

// Its own slot, also in TUnk_E5A620's table: the users' list it walks is the holder's.
void TUnk_E5ABD0::fn_7100A13520(AkUInt32 in_key, AkUInt32 in_keyHigh, AkUInt32 in_groupID, bool in_bEnded,
                                AkReal32 in_fOld, AkReal32 in_fNew) {
    for (TUnk_E5AA88* pUser = static_cast<TUnk_E5A620*>(this)->m_pFirstUser; pUser; pUser = pUser->m_pNextUser) {
        pUser->fn_7100A116C0(2, in_groupID, in_key & 0xFFFF, in_keyHigh, in_fOld, in_fNew);
    }
}

void TUnk_E5ABD0::fn_7100A13480() {
    AkNodeArray<TUnk_A13410Entry>* pEntries = fn_7100A12E40();
    TUnk_A13410* pBlock = fn_7100A12E80();
    if (pEntries && pEntries->m_length != 0 && pBlock && pBlock->m_pTarget) {
        for (TUnk_A13410Entry* it = pEntries->m_items; it != pEntries->m_items + pEntries->m_length; ++it) {
            static_cast<TUnk_E5A620*>(this)->fn_7100A0FA00(it->m_id, it->m_bOn);
        }
    }
}

AKRESULT TUnk_A0DB30::fn_7100A0DB30() {
    for (AkUInt32 i = 0; i < 4; ++i) {
        for (AkUInt32 j = 0; j < 3; ++j) {
            m_bEnabled[i][j] = false;
        }
    }
    return AK_Success;
}

AKRESULT TUnk_A0DB30::fn_7100A0DD00(AkUInt32 in_uGroup, AkUInt32 in_uCurve, AkUInt32 in_uNumPoints,
                                    TUnk_9DA4A0::Point* in_pPoints, AkUInt8 in_eScaling) {
    TUnk_9DA4A0::Curve& rCurve = m_curves[in_uGroup][in_uCurve];
    AKRESULT eResult = rCurve.fn_7100984B20(in_pPoints, in_uNumPoints, in_eScaling);
    if (in_uCurve == 0 && eResult == AK_Success) {
        if (rCurve.m_eScaling == 0) {
            rCurve.m_eScaling = 4;
        } else if (rCurve.m_eScaling == 2) {
            for (AkUInt32 i = 0; i < rCurve.m_uNumPoints; ++i) {
                rCurve.m_pPoints[i].m_fTo += 1.0f;
            }
            rCurve.m_eScaling = 0;
            rCurve.fn_7100984CE0();
        }
    } else if (eResult == AK_PartialSuccess) {
        return AK_Success;
    }
    return eResult;
}

TUnk_E5A598::TUnk_E5A598() : m_pFirstItem(0) {}

TUnk_E5A598::~TUnk_E5A598() {
    TUnk_E5E3F8::fn_7100A8BA00(this);
    while (m_pFirstItem) {
        TUnk_E58508* pAction = m_pFirstItem;
        m_pFirstItem = pAction->m_pNextEventAction;
        pAction->m_pNextEventAction = 0;
        pAction->Release();
    }
    m_pFirstItem = 0;
}

TUnk_E5A598* TUnk_E5A598::fn_7100A0DEE0() {
    return AkNew(1, TUnk_E5A598());
}

AKRESULT TUnk_E5A598::fn_7100A0E0A0(AkUInt8* in_pData, AkUInt32 in_ulDataSize) {
    AK::ReadBankData<AkUInt32>(in_pData);  // the event's id, not looked at
    AkUInt32 uCount = *in_pData & 0x7F;
    while (*in_pData++ & 0x80) {
        uCount = (uCount << 7) | (*in_pData & 0x7F);
    }
    TUnk_E58508* pLast = 0;
    for (; uCount; --uCount) {
        AKRESULT eResult = fn_7100A0DF20(AK::ReadBankData<AkUInt32>(in_pData), pLast);
        if (eResult != AK_Success) {
            return eResult;
        }
    }
    return AK_Success;
}

AKRESULT TUnk_E5A598::fn_7100A0E140(AkNodeArray<TUnk_A6F9E0*>& io_active, AkNodeArray<TUnk_A6F9E0*>& io_inactive,
                                    AkNodeArray<TUnk_SwitchArg>& io_gameSyncs, TUnk_A70410* in_pGameObj,
                                    AkUInt32 in_uUpdateGameSync, AkUInt32 in_uNewGameSyncValue) {
    for (TUnk_E58508* pAction = m_pFirstItem; pAction; pAction = pAction->m_pNextEventAction) {
        if (pAction->m_eActionType == 0x403) {
            TUnk_A4BE10* pNode = pAction->fn_71009E6540();
            if (pNode) {
                pNode->fn_7100A4B310(io_active, io_inactive, io_gameSyncs, true, in_pGameObj, in_uUpdateGameSync,
                                     in_uNewGameSyncValue);
                pNode->Release();
            }
        }
    }
    return AK_Success;
}

AkUInt32 TUnk_E5A598::fn_7100A083C0() {
    return 0;
}

AkUInt32 TUnk_E5A598::fn_7100A083D0() {
    return 15;
}

void TUnk_E5A598::fn_7100A083E0() {
    AkDelete(1, this);
}

void TUnk_E5A598::fn_7100A08420() {
    fn_7100A1F340(this, 2);
}

// Not identical (2 words: the reloads of m_items / m_length after the store come out in the other order); kept as
// the sole emitter of AkNodeArray<TUnk_E5A620Entry>::GrowArray() (fn_7100A12F80, identical). Out of line: the original
// calls it from TUnk_E5ABD0::fn_7100A13480 (another SDK source file there).
__attribute__((noinline)) void TUnk_E5A620::fn_7100A0FA00(AkUInt16 in_id, AkUInt8 in_bOn) {
    TUnk_E5A620Entry* it = m_entries.Begin();
    for (; it != m_entries.End(); ++it) {
        if (it->m_id == in_id) {
            break;
        }
    }
    if (it != m_entries.End()) {
        it->m_bOn = in_bOn;
    }
    if (it == m_entries.End() && in_bOn) {
        TUnk_E5A620Entry entry;
        entry.m_id = in_id;
        entry.m_bOn = in_bOn;
        entry.m_fValue = in_bOn == 3 ? 1.0f : 0.0f;
        m_entries.AddLast(entry);
    }
}

void TUnk_E5A620::fn_7100A0FB40() {
    for (TUnk_E5AA88* pUser = m_pFirstUser; pUser != 0; pUser = pUser->m_pNextUser) {
        if (pUser->m_pFx) {
            for (TUnk_E5A620Entry* it = pUser->m_pFx->m_entries.Begin(); it != pUser->m_pFx->m_entries.End(); ++it) {
                if (it->m_bOn) {
                    pUser->fn_7100A11A20(it->m_id, it->m_fValue);
                }
            }
        }
    }
}

AKRESULT fn_7100A0D1F0() {
    g_registeredPlugins.Term();
    g_registeredCodecs.Term();
    if (g_bPluginDLLPathOwned) {
        fn_710096C3B0(0, g_initSettings.szPluginDLLPath);
        g_initSettings.szPluginDLLPath = 0;
    }
    g_bPluginDLLPathOwned = false;
    return AK_Success;
}
