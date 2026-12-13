#include "unit_7100A70AE0.h"

#include "unit_7100979E10.h"
#include "unit_7100A02D00.h"

// The game-object tracker (0x7100A70AE0..).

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

AkReal32 TUnk_E5E048::fn_7100A745C0(const void* in_pKey) {
    TUnk_TrackerPending* pEntry = m_pending.Exists(in_pKey);
    if (pEntry) {
        return pEntry->m_fGain;
    }
    return 0.0f;
}

void TUnk_E5E048::fn_7100A74620(const void* in_pKey) { m_pending.Unset(in_pKey); }

bool TUnk_E5E048::fn_7100A746C0() { return m_pending.m_uLength != 0; }

// The tracker's components (0x7100A74700..).

TUnk_E5E070::~TUnk_E5E070() {
    if (m_ppOut) {
        *m_ppOut = 0;
    }
    m_ppOut = 0;
}

// The codec-driven source node (0x7100A840E0..).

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

bool TUnk_E5E160::fn_7100993C30() { return m_bLooping && !m_bLoopEnd && !m_bPendingStart; }
