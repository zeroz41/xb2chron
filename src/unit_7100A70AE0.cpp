#include "unit_7100A70AE0.h"

#include "AkAudiolib/Common/AkVBAP.h"
#include "unit_7100979E10.h"
#include "unit_7100A02D00.h"
#include "unit_7100A6FA10.h"
#include "classes/TUnk_1CA628.h"
#include "AK/SoundEngine/unit_7100B66060.h"

#include <math.h>

// The game-object tracker (0x7100A70AE0..).

bool TUnk_A70AE0::fn_7100A70AE0() {
    if (m_uCount) {
        return sqrtf(m_fPower) * m_fGain > g_fVolumeThreshold;
    }
    return false;
}

TUnk_A70AE0* TUnk_A70F60::fn_7100A70F60(AkUInt64 in_uKey) {
    for (TUnk_A70AE0 *it = m_pItems, *end = m_pItems + m_uLength; it != end; ++it) {
        if (it->m_uKey == in_uKey) {
            return it;
        }
    }
    return AddLast();
}

TUnk_E5E048::~TUnk_E5E048() {
    fn_7100A71280(0);
    m_keyRefs.Term();
    m_keyFlags.Term();
    m_pending.Term();
    m_extra.Term();
    m_groups.Term();
    m_ids.Term();
}

void TUnk_E5E048::fn_7100A71400(AkReal32 in_fLevel) {
    if (m_fLevel != in_fLevel) {
        m_fLevel = in_fLevel;
        m_bLevelChanged = true;
    }
}

TUnk_A71420::~TUnk_A71420() { Term(); }

void TUnk_E5E048::fn_7100A71700(TUnk_E5DFD8* in_pObj) {
    if (in_pObj->m_bAnswer6) {
        --m_iCount6;
    }
    in_pObj->m_bAnswer6 = false;
    if (in_pObj->m_bAnswer7) {
        --m_iCount7;
    }
    in_pObj->m_bAnswer7 = false;
    if (in_pObj->m_bAnswer8) {
        --m_iCount8;
    }
    in_pObj->m_bAnswer8 = false;
    if (in_pObj->m_bAnswer9) {
        --m_iCount9;
    }
    in_pObj->m_bAnswer9 = false;
    AkUInt32 uKey = in_pObj->m_uKey;
    if (uKey) {
        TUnk_TrackerKeyRef* pRef = m_keyRefs.Exists(uKey);
        if (pRef && --pRef->m_uRefCount == 0) {
            m_keyRefs.Unset(uKey);
        }
        in_pObj->m_uKey = 0;
    }
    m_objs.Remove(in_pObj);
    m_bFlagC = true;
}

void TUnk_E5E048::fn_7100A71920(TUnk_E5DFD8* in_pObj) {
    bool bAnswer = in_pObj->fn_7100A702E0();
    if (bAnswer) {
        if (!in_pObj->m_bAnswer6) {
            ++m_iCount6;
        }
    } else if (in_pObj->m_bAnswer6) {
        --m_iCount6;
    }
    in_pObj->m_bAnswer6 = bAnswer;
    bAnswer = in_pObj->fn_7100A702F0();
    if (bAnswer) {
        if (!in_pObj->m_bAnswer7) {
            ++m_iCount7;
        }
    } else if (in_pObj->m_bAnswer7) {
        --m_iCount7;
    }
    in_pObj->m_bAnswer7 = bAnswer;
    bAnswer = in_pObj->fn_7100A70300();
    if (bAnswer) {
        if (!in_pObj->m_bAnswer8) {
            ++m_iCount8;
        }
    } else if (in_pObj->m_bAnswer8) {
        --m_iCount8;
    }
    in_pObj->m_bAnswer8 = bAnswer;
    bAnswer = in_pObj->fn_7100A70310();
    if (bAnswer) {
        if (!in_pObj->m_bAnswer9) {
            ++m_iCount9;
        }
    } else if (in_pObj->m_bAnswer9) {
        --m_iCount9;
    }
    in_pObj->m_bAnswer9 = bAnswer;
    if (in_pObj->fn_7100A70840() != in_pObj->m_uKey) {
        AkUInt32 uKey = in_pObj->m_uKey;
        if (uKey) {
            TUnk_TrackerKeyRef* pRef = m_keyRefs.Exists(uKey);
            if (pRef && --pRef->m_uRefCount == 0) {
                m_keyRefs.Unset(uKey);
            }
            in_pObj->m_uKey = 0;
        }
        uKey = in_pObj->fn_7100A70840();
        if (uKey) {
            bool bExists;
            TUnk_TrackerKeyRef* pRef = m_keyRefs.Set(uKey, bExists);
            if (pRef) {
                ++pRef->m_uRefCount;
                pRef->m_bActive = true;
            }
            in_pObj->m_uKey = uKey;
        }
    }
    m_bLevelChanged = true;
    m_bFlagC = true;
}

void TUnk_E5E048::fn_7100A71B90(TUnk_E5DF68* in_pObj) {
    AkUInt32 uKey = in_pObj->fn_7100A709E0();
    if (uKey) {
        bool bExists;
        TUnk_TrackerKeyRef* pRef = m_keyRefs.Set(uKey, bExists);
        if (pRef) {
            ++pRef->m_uRefCount;
            ++m_iCount6;
        }
    }
}

void TUnk_E5E048::fn_7100A71C00(TUnk_E5DF68* in_pObj) {
    AkUInt32 uKey = in_pObj->fn_7100A709E0();
    if (uKey) {
        TUnk_TrackerKeyRef* pRef = m_keyRefs.Exists(uKey);
        if (pRef) {
            if (--pRef->m_uRefCount == 0) {
                m_keyRefs.Unset(uKey);
            }
            --m_iCount6;
        }
    }
}

bool TUnk_E5E048::fn_7100A71D30() {
    if (m_fLevel > 0.0f) {
        if (m_iCount6 > 0) {
            return true;
        }
        return m_uExtraActive != 0;
    }
    return false;
}

bool TUnk_E5E048::fn_7100A71D70() { return m_iCount7 > 0; }

bool TUnk_E5E048::fn_7100A71D80() { return m_iCount8 > 0; }

bool TUnk_E5E048::fn_7100A71D90() {
    if (m_iCount9 > 0) {
        return true;
    }
    return fn_7100A71DC0();
}

bool TUnk_E5E048::fn_7100A71DC0() {
    if (m_bFlagC) {
        AkReal32 fMax = 0.0f;
        for (TUnk_E5DFD8* pObj = m_objs.m_pFirst; pObj; pObj = pObj->m_pNext) {
            fMax = fmaxf(pObj->fn_7100A70740(), fMax);
        }
        if (fMax < m_fMaxDistance) {
            m_uShrunk = 1;
            m_fPeakDistance = fmaxf(m_fPeakDistance, m_fMaxDistance);
        }
        m_fMaxDistance = fMax;
        m_bFlagC = false;
    }
    if (m_uShrunk && m_groups.m_uLength) {
        for (TUnk_A70AE0* it = m_groups.m_pItems; it != m_groups.m_pItems + m_groups.m_uLength; ++it) {
            if (it->fn_7100A70AE0()) {
                // -1 (no game object) is looked up as -4 (the reverse of fn_7100AD7A10's mapping)
                TUnk_A70410* pObj =
                    g_pObjectRegistry->fn_7100A67720(it->m_uKey == (AkUInt64)-1 ? (AkUInt64)-4 : it->m_uKey);
                if (pObj && pObj->m_pTracked && (AkInt32)pObj->m_pTracked->m_uRefCount > 0) {
                    return true;
                }
            }
        }
    }
    return false;
}

TUnk_A72340::TUnk_A72340(TUnk_E5E048* in_pTracker) : m_pTracker(in_pTracker), m_uFirstKey(-1), m_uOwnerKey(-1) {
    m_uFirstKey = in_pTracker->m_stateBlock.fn_FirstKey();
    m_uOwnerKey = in_pTracker->m_stateBlock.m_state.m_uOwnerKey;
    in_pTracker->m_stateBlock.m_items.RemoveAll();
    in_pTracker->m_stateBlock.m_ids.RemoveAll();
    in_pTracker->m_stateBlock.m_state = TUnk_TrackerState();
}

TUnk_A72340::~TUnk_A72340() {
    TUnk_E5E048* pTracker = m_pTracker;
    TUnk_A71420& block = pTracker->m_stateBlock;
    AkReal32 fTotal = 0;
    for (AkUInt32 i = 0; i < block.m_items.m_uLength; ++i) {
        TUnk_A71420Item& item = block.m_items.m_pItems[i];
        fTotal += item.m_fGain;
        item.m_fRemainder = 1.0f - item.m_values.fn_7100A73140();
    }
    AkReal32 fRest = 1.0f - fTotal;
    block.m_fGainA = fRest > 0 ? fRest : 0;
    block.m_fGainB = 1.0f - block.m_ids.fn_7100A73140();
    AkUInt64 uOwnerKey = m_pTracker->m_stateBlock.m_state.m_uOwnerKey;
    if (m_uOwnerKey != uOwnerKey) {
        m_pTracker->m_bLevelChanged = true;
        m_pTracker->m_bDirty = true;
    }
    AkUInt64 uFirstKey = m_pTracker->m_stateBlock.fn_FirstKey();
    if (m_uFirstKey != uFirstKey) {
        m_pTracker->m_bLevelChanged = true;
    }
}

bool TUnk_A71420::fn_7100A72720(AkUInt64 in_uId, AkReal32* out_pfValue) {
    if (AkReal32* pfGain = FindGain(in_uId)) {
        *out_pfValue = 1.0f - *pfGain;
        return true;
    }
    *out_pfValue = 0;
    return false;
}

bool TUnk_A71420::fn_7100A72520(AkUInt64 in_uId, AkReal32* out_pfValue) {
    if (m_items.m_uLength && m_items.m_pItems[0].m_bFlag && m_state.m_uSecondKey == in_uId) {
        *out_pfValue = m_fGainA;
        return true;
    }
    bool bFound = false;
    AkReal32 fValue = 1.0f;
    for (TUnk_A71420Item *pItem = m_items.m_pItems, *pEnd = m_items.m_pItems + m_items.m_uLength; pItem != pEnd; ++pItem) {
        if (pItem->m_state.m_uSecondKey == in_uId) {
            bFound = true;
            fValue -= pItem->m_fGain;
        }
    }
    *out_pfValue = fValue;
    return bFound;
}

void TUnk_A72340::fn_7100A73480(const TUnk_TrackerState& in_state) { m_pTracker->m_stateBlock.m_state = in_state; }

// Not identical: 4 words (the original saves the gain before the key and the flag around the GrowArray call); kept
// because it is the only emitter of AkPoolArray<TUnk_A71420Item, 9>::GrowArray (fn_7100A750A0, identical).
void TUnk_A72340::fn_7100A734A0(AkReal32 in_fGain, const TUnk_TrackerState& in_state, AkUInt64 in_uKey,
                                bool in_bFlag) {
    AkPoolArrayAutoTerm<TUnk_A71420Item, 9>& items = m_pTracker->m_stateBlock.m_items;
    TUnk_A71420Item* pItem;
    for (pItem = items.m_pItems; pItem != items.m_pItems + items.m_uLength; ++pItem) {
        if (pItem->m_state.m_uOwnerKey == in_state.m_uOwnerKey) {
            if (in_fGain <= pItem->m_fGain) {
                return;
            }
            goto set;
        }
    }
    pItem = items.AddLast();
    if (!pItem) {
        return;
    }
    pItem->m_state = in_state;
set:
    pItem->m_uKey = in_uKey;
    pItem->m_fGain = in_fGain;
    pItem->m_bFlag = in_bFlag;
}

// Not identical: 4 words of argument setup are scheduled in another order (zkit sweep: no variant). Kept as the only
// emitter of m_keyFlags' Set(T) and GrowArray() instances (fn_7100A75400, fn_7100A755E0), both identical.
void TUnk_E5E048::fn_7100A74380(AkUInt32 in_uKey) {
    TUnk_TrackerKeyFlag entry;
    entry.m_uKey = in_uKey;
    bool bExists;
    TUnk_TrackerKeyFlag* pEntry = m_keyFlags.Set(entry, bExists);
    if (pEntry) {
        pEntry->m_bSet = true;
        pEntry->m_uValue = 100;
    }
}

void TUnk_E5E048::fn_7100A743E0(AkUInt32 in_uKey) {
    TUnk_TrackerKeyFlag* pEntry = m_keyFlags.Exists(in_uKey);
    if (pEntry) {
        pEntry->m_bSet = false;
    }
}

bool TUnk_E5E048::fn_7100A74440(AkUInt32 in_uKey) {
    for (TUnk_TrackerKeyFlag *it = m_keyFlags.m_pItems, *end = it + m_keyFlags.m_uLength; it != end; ++it) {
        if (it->m_uKey == in_uKey) {
            return true;
        }
    }
    for (TUnk_TrackerKeyRef *it = m_keyRefs.m_pItems, *end = it + m_keyRefs.m_uLength; it != end; ++it) {
        if (it->m_uKey == in_uKey) {
            return true;
        }
    }
    return false;
}

// Keeps in_fValue for in_shapeID while it is above 0, drops the entry otherwise.
void TUnk_E5E048::fn_7100A744E0(AkUInt64 in_shapeID, AkReal32 in_fValue) {
    if (in_fValue > 0) {
        bool bExists;
        if (TUnk_TrackerPending* pEntry = m_pending.Set(in_shapeID, bExists)) {
            pEntry->m_fGain = in_fValue;
        }
    } else {
        m_pending.Unset(in_shapeID);
    }
}

AkReal32 TUnk_E5E048::fn_7100A745C0(AkUInt64 in_shapeID) {
    TUnk_TrackerPending* pEntry = m_pending.Exists(in_shapeID);
    if (pEntry) {
        return pEntry->m_fGain;
    }
    return 0.0f;
}

void TUnk_E5E048::fn_7100A74620(AkUInt64 in_shapeID) { m_pending.Unset(in_shapeID); }

bool TUnk_E5E048::fn_7100A746C0() { return m_pending.m_uLength != 0; }

bool TUnk_E5E048::fn_7100A746D0() {
    if (!m_pGameObj->isOnlyInRegistry()) {
        return true;
    }
    return fn_7100A71DC0();
}

// The tracker's components (0x7100A74700..).

TUnk_E5E070::~TUnk_E5E070() {
    if (m_ppOut) {
        *m_ppOut = 0;
    }
    m_ppOut = 0;
}

void TUnk_E5E070::fn_7100A74780(TUnk_A70410** in_ppOut) {
    if (m_ppOut && !in_ppOut) {
        *m_ppOut = 0;
    } else if (in_ppOut) {
        *in_ppOut = m_pGameObj;
    }
    m_ppOut = in_ppOut;
}

// The DSP part (0x7100A75E00..).

const AkReal32* fn_7100A769B0(AkInt32 in_iIndex) { return g_aN3DToSN3DTables[in_iIndex]; }

// Float blocks from pool 0 built on demand, one per order, in three tables (lbl_71011CB780, +0x30, +0x60: one
// object, clang's merge of a unit's statics): fn_7100A7A9E0 reads the first, fn_7100A81240 the second, fn_7100A77860
// fills the third with fn_7100A76D80. The names are not the original's (roles unproven).
static AkReal32* s_apOrderTablesA[6];
static AkReal32* s_apOrderTablesB[6];
static AkReal32* s_apOrderTablesC[6];

void fn_7100A769C0() {
    for (AkUInt32 i = 0; i < 6; ++i) {
        s_apOrderTablesA[i] = 0;
        s_apOrderTablesB[i] = 0;
        s_apOrderTablesC[i] = 0;
    }
}

void fn_7100A769F0() {
    for (AkUInt32 i = 0; i < 6; ++i) {
        if (s_apOrderTablesA[i]) {
            fn_710096C3B0(0, s_apOrderTablesA[i]);
            s_apOrderTablesA[i] = 0;
        }
        if (s_apOrderTablesB[i]) {
            fn_710096C3B0(0, s_apOrderTablesB[i]);
            s_apOrderTablesB[i] = 0;
        }
        if (s_apOrderTablesC[i]) {
            fn_710096C3B0(0, s_apOrderTablesC[i]);
            s_apOrderTablesC[i] = 0;
        }
    }
}

TUnk_A95170* TUnk_A82990::fn_7100A7A1E0(AkChannelConfig in_config, AkUInt32 in_uPannerKey) {
    AkAutoLock<CAkLock> lock(m_lockA);
    TUnk_A82990PluginKey key;
    key.config = in_config;
    key.uPannerKey = in_uPannerKey;
    TUnk_A95170** ppPlugin = m_plugins.Exists(key);
    if (ppPlugin) {
        return *ppPlugin;
    }
    if (in_config.eConfigType != 0) {
        return fn_7100A83140(in_config);
    }
    return 0;
}

TUnk_A37780Vector<AKSIMD_V4F32>* TUnk_A82990::fn_7100A7AD40(AkUInt32 in_uCount, bool in_bFlag) {
    AkAutoLock<CAkLock> lock(m_lockB);
    TUnk_A82990ListKey key;
    key.uCount = in_uCount;
    key.bFlag = in_bFlag;
    TUnk_A37780Vector<AKSIMD_V4F32>* pItems = m_lists.Exists(key);
    if (pItems) {
        return pItems;
    }
    return fn_7100A83280(key);
}

void fn_7100A7B080(AkChannelConfig in_inputConfig, AkChannelConfig in_outputConfig, AkUInt32 in_uPannerKey,
                   AkReal32* out_pVolumes, AkReal32 in_fCenterPerc) {
    fn_7100A7B0C0(0, in_inputConfig, in_outputConfig, in_uPannerKey, out_pVolumes, 0, 0.0f, 0.0f, 0.0f, in_fCenterPerc);
}

void fn_7100A7DAE0(AkReal32* out_pVolumes, AkUInt32 in_uChannelMask, AkReal32 in_fX, AkReal32 in_fY) {
    AkReal32 fLeft = 1.0f - in_fX;
    AkReal32 fDepth = in_fY * (4.0f / 3.0f);
    AkReal32 fFront = fmaxf(fDepth - 1.0f / 3.0f, 0.0f);
    out_pVolumes[0] = sqrtf(fFront * fLeft);
    out_pVolumes[1] = sqrtf(fFront * in_fX);
    AkUInt32 uCenter = 0;
    if (in_uChannelMask & 0x4) {  // AK_SPEAKER_FRONT_CENTER: silent
        uCenter = 1;
        out_pVolumes[2] = 0.0f;
    }
    AkReal32 fBack = fmaxf(1.0f - fDepth, 0.0f);
    AkReal32 fSide = 1.0f - (fFront + fBack);
    out_pVolumes[uCenter + 2] = sqrtf(fBack * fLeft);
    out_pVolumes[uCenter + 3] = sqrtf(fBack * in_fX);
    out_pVolumes[uCenter + 4] = sqrtf(fSide * fLeft);
    out_pVolumes[uCenter + 5] = sqrtf(fSide * in_fX);
}


void fn_7100A81700(AkUInt32 in_uConfig, AkReal32* out_pAngles, AkReal32* out_pHeightAngle) {
    out_pAngles[0] = 45.0f;
    out_pAngles[1] = 90.0f;
    out_pAngles[2] = 135.0f;
    *out_pHeightAngle = 45.0f;
}

AKRESULT TUnk_A82990::fn_7100A81A00(AkChannelConfig in_outputConfig) {
    if (in_outputConfig.eConfigType != 1) {
        return AK_Success;
    }
    AkChannelConfig config = in_outputConfig;
    config.RemoveLFE();
    if (config.uNumChannels < 2) {
        return AK_Success;
    }
    AKRESULT eResult = PreparePanning(config);
    // The front center speaker (bit 2): panning without it is prepared too.
    if ((in_outputConfig.uChannelMask & 0x4) && eResult == AK_Success) {
        config.RemoveCenter();
        eResult = PreparePanning(config);
    }
    return eResult;
}

// The output device's block (0x7100A82990..).

TUnk_A82990::TUnk_A82990() : m_ePanningRule(0), m_fStepScale(0), m_pBlock(0), m_fHeightAngle(0), m_uNumAngles(0) {}

void TUnk_A82990::fn_7100A82A10() {
    if (m_pBlock) {
        fn_710096C3B0(0, m_pBlock);
        m_pBlock = 0;
    }
    fn_7100A82A60();
}

void TUnk_A82990::fn_7100A82A60() {
    for (TUnk_A82990PluginEntry* it = m_plugins.m_pItems; it != m_plugins.m_pItems + m_plugins.m_uLength; ++it) {
        TUnk_A95170* pPlugin = it->pPlugin;
        if (it->key.IsPlanar()) {
            fn_710096C3B0(0, pPlugin);
        } else {
            pPlugin->fn_7100A95E50(&g_pool2PluginAlloc);
            AkPluginDelete(&g_pool2PluginAlloc, pPlugin);
        }
    }
    m_plugins.Term();
    for (TUnk_A82990MemEntry* it = m_blocks.m_pItems; it != m_blocks.m_pItems + m_blocks.m_uLength; ++it) {
        fn_710096C3B0(0, it->m_pVolumes);
    }
    m_blocks.Term();
    for (TUnk_A82990ListEntry* it = m_lists.m_pItems; it != m_lists.m_pItems + m_lists.m_uLength; ++it) {
        it->items.term();
    }
    m_lists.Term();
}

// Radians to degrees: 180 over the float pi (0x42652EE0).
static const AkReal32 kRadToDeg = 180.0f / 3.1415926535897932384626433832795f;

void TUnk_A82990::fn_7100A82C10(AkReal32* io_pfSpeakerAngles, AkUInt32& io_uNumAngles, AkReal32& out_fHeightAngle) {
    if (io_pfSpeakerAngles) {
        AkUInt32 uNumAngles = io_uNumAngles < 3 ? io_uNumAngles : 3;
        io_uNumAngles = uNumAngles;
        const AkReal32* pfAngles = m_pBlock;
        for (AkUInt32 i = 0; i < uNumAngles; ++i) {
            io_pfSpeakerAngles[i] = pfAngles[i] * kRadToDeg;
        }
    } else {
        io_uNumAngles = 3;
    }
    out_fHeightAngle = m_fHeightAngle * kRadToDeg;
}

TUnk_A37780Vector<AKSIMD_V4F32>* TUnk_A82990::fn_7100A83280(TUnk_A82990ListKey in_key) {
    TUnk_A37780Vector<AKSIMD_V4F32>* pItems = m_lists.fn_7100A83A80(in_key);
    if (pItems) {
        if (fn_7100A76500(in_key, pItems, m_fStepScale) == AK_Success) {
            return pItems;
        }
        m_lists.Unset(in_key);
        pItems = 0;
    }
    return pItems;
}

TUnk_A95170** TUnk_A836A0::fn_7100A836A0(TUnk_A82990PluginKey in_key) {
    TUnk_A95170** ppSlot = Exists(in_key);
    if (!ppSlot) {
        TUnk_A82990PluginEntry* pEntry = AddLast();
        if (pEntry) {
            pEntry->key = in_key;
            ppSlot = &pEntry->pPlugin;
        }
    }
    return ppSlot;
}

TUnk_A37780Vector<AKSIMD_V4F32>* TUnk_A83A80::fn_7100A83A80(TUnk_A82990ListKey in_key) {
    TUnk_A37780Vector<AKSIMD_V4F32>* pItems = Exists(in_key);
    if (!pItems) {
        TUnk_A82990ListEntry* pEntry = AddLast();
        if (pEntry) {
            pEntry->key = in_key;
            pItems = &pEntry->items;
        }
    }
    return pItems;
}

// The codec-driven source node (0x7100A840E0..).

void TUnk_E5E160::fn_7100A84890() {
    if (m_pCtx->m_uRegisteredNotif & 0x400000) {
        AkUInt32 uAvailable;
        TUnk_AutoStmHeuristics heuristics;
        TUnk_1CA660Params params;
        TUnk_E61678* pStream = m_stream.m_pStream;
        if (pStream) {
            AkUInt32 uBytesLeft = m_stream.m_uBytesLeft;
            AKRESULT eRes = pStream->fn_7100B690C0(uAvailable);
            params.m_iPosition = 0;
            if (eRes == AK_Fail) {
                params.m_uKind = 2;
                g_pFrameTicked->fn_7100A5AC40(m_pCtx->GetPlayingID(), this, params);
            } else {
                pStream->fn_7100B67FE0(heuristics);
                AkUInt32 uTotalBytes = uBytesLeft + uAvailable;
                params.m_iPosition = (AkUInt32)(uTotalBytes / heuristics.m_throughput);
                AkUInt32 uKind = AK_NoMoreData;
                if (eRes != AK_NoMoreData && uTotalBytes < pStream->fn_7100B649A0()) {
                    uKind = 1;
                }
                params.m_uKind = uKind;
                g_pFrameTicked->fn_7100A5AC40(m_pCtx->GetPlayingID(), this, params);
            }
        } else {
            params.m_iPosition = 0;
            params.m_uKind = 1;
            g_pFrameTicked->fn_7100A5AC40(m_pCtx->GetPlayingID(), this, params);
        }
    }
}

void TUnk_E5E160::fn_7100AADEB0() {
    if (m_pCodec) {
        m_pCodec->fn_7100990E60();
        if (m_pCodec) {
            AkDelete(5, m_pCodec);
        }
        m_pCodec = 0;
    }
    if (m_pAnalysis && !m_bAnalysisNotOwned) {
        fn_710096C3B0(5, m_pAnalysis);
        m_pAnalysis = 0;
    }
    if (m_pData) {
        fn_710096C3B0(5, m_pData);
        m_pData = 0;
        m_uDataSize = 0;
    }
    m_markers.fn_7100A28BA0();
    m_stream.fn_7100A867D0();
}

void TUnk_E5E160::fn_7100AAE5A0() { m_pCodec->fn_7100991E70(&m_stream); }

AkReal32 TUnk_E5E160::fn_7100AAE050() { return m_position.fn_7100A86010(m_pCtx->m_uLoopCount); }

AKRESULT TUnk_E5E160::fn_7100AADEC0() {
    AKRESULT eResult = m_stream.fn_7100A86BE0();
    if (eResult == AK_Success) {
        m_position.m_uBlockCount = m_stream.m_bTwoBlocks ? 2 : 1;
        m_pCodec->fn_71009912D0(&m_position);
    }
    return eResult;
}

AKRESULT TUnk_E5E160::fn_7100AAF6A0() {
    AkUInt32 uPos;
    AkUInt16 uCount;
    fn_7100A849A0(&uPos, &uCount);
    return fn_7100A84AC0(uPos, uCount);
}

AkReal32 TUnk_E5E160::fn_7100ACD610(AkUInt32 in_uBackFrames) {
    AkUInt32 uSample = 0;
    if (m_position.m_uCurSample >= in_uBackFrames) {
        uSample = m_position.m_uCurSample - in_uBackFrames;
    }
    return m_analysisCursor.fn_7100A86180(m_pAnalysis, uSample);
}

AKRESULT TUnk_E5E160::fn_7100AAE5E0(AkUInt8* in_pNewMedia, AkUInt8* in_pOldMedia) {
    return m_stream.fn_7100A86E70(in_pNewMedia, in_pOldMedia);
}

TUnk_ChannelIndexFunc TUnk_E5E160::fn_7100993B90() {
    switch (m_eChannelMap) {
    case 1:
        return fn_7100A04430;
    case 2:
        return fn_7100A04440;
    case 3:
        return fn_7100A044A0;
    default:
        return nullptr;
    }
}

void TUnk_E5E160::fn_7100AAE550(TUnk_BufferPosInfo& out_info) { out_info = m_position.fn_7100A86070(1.0f); }

bool TUnk_E5E160::fn_7100993BD0() { return m_bRateLocked && m_bPrefetch; }

bool TUnk_E5E160::fn_7100993C10() {
    if (m_bRelocatable) {
        return m_stream.fn_7100A86E50();
    }
    return false;
}

bool TUnk_E5E160::fn_7100AAE5F0() { return m_pAnalysis ? m_bAnalysisNotOwned : false; }

AkUInt32 TUnk_E5E160::fn_7100993C20() {
    if (m_bLooping && m_bLoopEnd) {
        return 2;
    }
    return m_bLooping && !m_bLoopEnd;
}

AkUInt32 TUnk_E5E160::fn_7100993C30() { return m_bLooping && !m_bLoopEnd && !m_bPendingStart; }

AKRESULT TUnk_E5E160::fn_7100ACD470() {
    AKRESULT eResult = TUnk_E5FD28::fn_7100ACD470();
    if (m_pCtx->m_uRegisteredNotif & 0x100000) {
        AkUInt32 uCurSample = m_position.m_uCurSample;
        TUnk_BufferPosInfo info = m_position.fn_7100A86070(0.0f);
        info.m_uStartPos = uCurSample;
        g_pFrameTicked->fn_7100A5A800(m_pCtx->GetPlayingID(), info, this);
    }
    return eResult;
}

AKRESULT TUnk_E5E160::fn_7100ACD4B0(AkUInt32& io_uFrames) {
    AkUInt32 uCurSample = m_position.m_uCurSample;
    TUnk_A864B0Result result = m_resampler.fn_7100A864B0(io_uFrames, &m_position);
    io_uFrames = result.m_uFrames;
    m_markers.fn_7100A292C0(m_pCtx, uCurSample, uCurSample + result.m_uConsumed);
    if (m_pCtx->m_uRegisteredNotif & 0x100000) {
        TUnk_BufferPosInfo info = m_position.fn_7100A86070(1.0f);
        info.m_uStartPos = uCurSample;
        g_pFrameTicked->fn_7100A5A800(m_pCtx->GetPlayingID(), info, this);
    }
    return result.m_eResult;
}

void TUnk_E5E160::fn_7100AAE5B0(AkUInt32 in_eBehavior) {
    m_stream.m_pStream->fn_7100B686F0();
    if (in_eBehavior <= 1) {
        if (m_stream.m_uBytesLeft) {
            if (m_stream.m_uBufferState == 2) {
                m_stream.m_uBufferState = 3;
            } else if (m_stream.m_pStream) {
                m_stream.m_pStream->fn_7100B68DB0();
            }
            m_stream.m_pReadCursor = 0;
            m_stream.m_uBytesLeft = 0;
        }
        m_pCodec->fn_7100991E80();
        m_bSameMedia = true;
        if (!m_stream.m_bMemoryStream) {
            m_stream.fn_7100A867D0();
        }
    }
    m_bRateFree = true;
    m_resampler.fn_7100A86480(&m_position, m_pCtx->m_mediaFormat.uSampleRate);
    fn_7100A84890();
}

// fn_7100A83F40: m_blocks' growth, out of line (fn_7100A805C0 grows the array when it is full).
template bool AkPoolArray<TUnk_A82990MemEntry, 0>::GrowArray();

