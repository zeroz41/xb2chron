// Wwise (Audiokinetic) 2024.1 code with no symbols: the voice tracker objects of unit_7100A6FA10 (see
// unit_7100A6FA10.h; the names are not the original's).
#include "unit_7100A6FA10.h"

#include "unit_71009F6DB0.h"
#include "unit_710096A780.h"
#include "unit_7100A70AE0.h"
#include "unit_71009CF7B0.h"
#include "unit_7100A02D00.h"  // TUnk_E5A980
#include "AK/Tools/Common/AkMath.h"

void TUnk_A6F9E0::fn_7100A6FA10() {
    if (m_media.m_bOwnsData)
        fn_710096C3B0(0, m_pData);
    m_media.m_uSize = 0;
    m_pData = NULL;
    m_media.m_uId = 0;
    m_media.m_uFile = 0xFFFFFFFF;
    m_media.m_bFlag0 = 0;
    m_media.m_bFlag1 = 0;
    m_media.m_eType = 0;
    m_media.m_bSet = 0;
    m_media.m_bByName = 0;
    m_media.m_bFlag9 = 0;
    m_media.m_bOwnsData = 0;
    m_media.m_bFlag11 = 0;
}

AKRESULT TUnk_A6F9E0::fn_7100A6FC70(AkUInt32 in_uKey, const TUnk_A6FDB0& in_media) {
    if (!m_media.m_bSet) {
        fn_7100A6FA10();
        m_uKey = in_uKey;
        m_media = in_media;
        m_media.m_bSet = 1;
        return AK_Success;
    }
    if (!(m_media == in_media) || m_uKey != in_uKey)
        return AK_InvalidFile;
    if (m_media.m_eType == 1 && m_media.m_bOwnsData) {
        fn_710096C3B0(0, m_pData);
        m_pData = NULL;
        m_media.m_bFlag9 = 0;
        m_media.m_bOwnsData = 0;
        return AK_PartialSuccess;
    }
    return AK_Success;
}

void TUnk_A6F9E0::fn_7100A6FDB0(AkUInt32 in_uKey, void* in_pData, const TUnk_A6FDB0& in_media) {
    fn_7100A6FA10();
    m_uKey = in_uKey;
    m_pData = in_pData;
    m_media = in_media;
    m_media.m_bSet = 1;
}

void TUnk_A6F9E0::fn_7100A6FE30(AkUInt32 in_uId) {
    fn_7100A6FA10();
    m_media.m_uId = in_uId;
    m_uKey = 0xFFFFFFFF;
    m_media.m_uFile = 0xFFFFFFFF;
    m_media.m_eType = 2;
}

void TUnk_A6F9E0::fn_7100A6FE90(TUnk_9EB340* io_pHandle) {
    if (!m_media.m_bByName)
        g_pBankManager->fn_71009F3320(m_media.m_uId, m_media.m_eType, io_pHandle, false, false);
    else
        io_pHandle->fn_71009EB5E0(m_pData, m_media.m_uSize);
}

void TUnk_A6F9E0::fn_7100A6FED0(TUnk_9EB340* io_pHandle) {
    if (!m_media.m_bByName)
        io_pHandle->fn_71009EB340();
    else
        io_pHandle->fn_71009EB640(NULL);
}

bool TUnk_A6F9E0::fn_7100A6FEF0() {
    if (m_media.m_eType == 3)
        return g_pBankManager->fn_71009F3540(m_media.m_uId);
    return true;
}

AKRESULT TUnk_A6F9E0::fn_7100A6FF20(TUnk_A6FF20* in_pVisitor) {
    if (m_media.m_eType == 3 && m_media.m_uSize != 0 && m_pData == NULL)
        return (*in_pVisitor)(this);
    if (m_media.m_eType == 2)
        return fn_7100A6FF80(in_pVisitor);
    return AK_Success;
}

AKRESULT TUnk_A6F9E0::fn_7100A6FF80(TUnk_A6FF20* in_pVisitor) {
    TUnk_E5A980* pFx = g_pIndex->m_items[9].fn_71009E04C0<TUnk_E5A980>(m_media.m_uId);
    if (!pFx) {
        return AK_Success;
    }
    AKRESULT eResult = pFx->fn_7100A0FBC0(in_pVisitor);
    pFx->Release();
    return eResult;
}

TUnk_A6F9E0* TUnk_A6F9E0::fn_7100A70110() {
    TUnk_A6F9E0* pCopy = AkNew(0, TUnk_A6F9E0);
    if (pCopy)
        *pCopy = *this;
    return pCopy;
}

TUnk_E5DE88* TUnk_E5DE88::fn_7100A70160(TUnk_9FA300* in_pOwner) {
    if (!g_bVoiceTrackers)
        return NULL;

    TUnk_E5DE88* pObj = NULL;
    TUnk_A70860* pTracked = in_pOwner->m_rtpcKey.GameObj()->m_pTracked;
    if (pTracked && in_pOwner->fn_71009FAC30() == pTracked->m_uKey)
        pObj = AkNew(0, TUnk_E5DEF8);
    if (!pObj) {
        TUnk_E5E048* pTracker = in_pOwner->m_rtpcKey.GameObj()->m_pTracker;
        if (pTracker && pTracker->fn_7100A74440(in_pOwner->fn_71009FAC30()))
            pObj = AkNew(0, TUnk_E5DF68);
    }
    if (!pObj) {
        if (!in_pOwner->m_bTrackable || in_pOwner->m_positioning.m_eKind == 2)
            return NULL;
        pObj = AkNew(0, TUnk_E5DFD8);
        if (!pObj)
            return NULL;
    }
    if (pObj->fn_7100A702A0(in_pOwner) != AK_Success) {
        AkDelete(0, pObj);
        return NULL;
    }
    return pObj;
}

AKRESULT TUnk_E5DE88::fn_7100A702A0(TUnk_9FA300* in_pOwner) {
    m_pOwner = in_pOwner;
    return AK_Success;
}

void TUnk_E5DE88::fn_7100A702B0() {
    m_pOwner = NULL;
}

void TUnk_E5DE88::fn_7100A702C0() {}

void TUnk_E5DE88::fn_7100A702D0(TUnk_A72000* in_pArg) {}

bool TUnk_E5DE88::fn_7100A702E0() {
    return false;
}

bool TUnk_E5DE88::fn_7100A702F0() {
    return false;
}

bool TUnk_E5DE88::fn_7100A70300() {
    return false;
}

bool TUnk_E5DE88::fn_7100A70310() {
    return false;
}

void TUnk_E5DE88::fn_7100A70320(AkUInt8* io_pFlags, AkUInt8* io_pFlags2, AkReal32* out_pValue) {
    bool bSlot8 = fn_7100A70300();
    bool bSlot7 = fn_7100A702F0();
    *io_pFlags |= 1;
    *out_pValue = 0.0f;
    if (bSlot7) {
        *io_pFlags |= 4;
        if (!bSlot8 && (*io_pFlags & 2))
            *io_pFlags2 |= 2;
    }
    if (bSlot8) {
        *io_pFlags |= 2;
        *out_pValue = 1.0f;
    }
    if (!m_pOwner->m_params.m_bAlwaysTracked)
        *io_pFlags2 |= 8;
}

AKRESULT TUnk_E5DFD8::fn_7100A702A0(TUnk_9FA300* in_pOwner) {
    TUnk_A70410* pGameObj = in_pOwner->m_rtpcKey.GameObj();
    TUnk_E5E048* pTracker = pGameObj->m_pTracker;
    if (!pTracker) {
        pTracker = AkNew(4, TUnk_E5E048);
        if (!pTracker)
            return AK_Fail;
        pGameObj->m_pTracker = pTracker;
        pTracker->m_pGameObj = pGameObj;
        if (pTracker->fn_71009DA480(pGameObj->m_id) != AK_Success) {
            AkDelete(4, pTracker);
            pGameObj->m_pTracker = NULL;
            return AK_Fail;
        }
    }
    m_pOwner = in_pOwner;
    pTracker->fn_7100A71580(this);
    return AK_Success;
}

void TUnk_E5DFD8::fn_7100A702B0() {
    if (m_pOwner) {
        m_pOwner->m_rtpcKey.GameObj()->m_pTracker->fn_7100A71700(this);
        m_pOwner = NULL;
    }
}

void TUnk_E5DFD8::fn_7100A702C0() {
    if (m_pOwner) {
        TUnk_E5E048* pTracker = m_pOwner->m_rtpcKey.GameObj()->m_pTracker;
        if (pTracker)
            pTracker->fn_7100A71920(this);
    }
}

bool TUnk_E5DFD8::fn_7100A702E0() {
    if (m_pOwner && m_pOwner->m_params.m_uTrackKey != 0)
        return m_pOwner->m_params.VolumeDB() > g_fVolumeThresholdDB;
    return false;
}

bool TUnk_E5DFD8::fn_7100A70310() {
    if (!m_pOwner)
        return false;
    if (m_pOwner->m_params.m_bAlwaysTracked)
        return true;
    return fn_7100A702E0();
}

AkUInt32 TUnk_E5DFD8::fn_7100A70840() {
    if (m_pOwner)
        return m_pOwner->m_params.m_uTrackKey;
    return 0;
}

AKRESULT TUnk_E5DEF8::fn_7100A702A0(TUnk_9FA300* in_pOwner) {
    TUnk_A70860* pTracked = in_pOwner->m_rtpcKey.GameObj()->m_pTracked;
    if (!pTracked)
        return AK_Fail;
    pTracked->m_uRefCount++;
    m_pOwner = in_pOwner;
    return AK_Success;
}

void TUnk_E5DEF8::fn_7100A702B0() {
    if (m_pOwner) {
        TUnk_A70860* pTracked = m_pOwner->m_rtpcKey.GameObj()->m_pTracked;
        if (pTracked)
            pTracked->m_uRefCount--;
        m_pOwner = NULL;
    }
}

AKRESULT TUnk_E5DF68::fn_7100A702A0(TUnk_9FA300* in_pOwner) {
    TUnk_A70410* pGameObj = in_pOwner->m_rtpcKey.GameObj();
    TUnk_E5E048* pTracker = pGameObj->m_pTracker;
    if (!pTracker) {
        pTracker = AkNew(4, TUnk_E5E048);
        if (!pTracker)
            return AK_Fail;
        pGameObj->m_pTracker = pTracker;
        pTracker->m_pGameObj = pGameObj;
        if (pTracker->fn_71009DA480(pGameObj->m_id) != AK_Success) {
            AkDelete(4, pTracker);
            pGameObj->m_pTracker = NULL;
            return AK_Fail;
        }
    }
    m_pOwner = in_pOwner;
    pTracker->fn_7100A71B90(this);
    return AK_Success;
}

void TUnk_E5DF68::fn_7100A702B0() {
    if (m_pOwner) {
        m_pOwner->m_rtpcKey.GameObj()->m_pTracker->fn_7100A71C00(this);
        m_pOwner = NULL;
    }
}

AkUInt32 TUnk_E5DF68::fn_7100A709E0() {
    if (m_pOwner)
        return m_pOwner->fn_71009FAC30();
    return 0;
}

void TUnk_E5DF68::fn_7100A702D0(TUnk_A72000* in_pArg) {
    if (m_pOwner->m_params.m_bAlwaysTracked && m_pOwner->m_rtpcKey.GameObj()->m_pTracker)
        m_pOwner->m_rtpcKey.GameObj()->m_pTracker->fn_7100A72000(in_pArg);
}
