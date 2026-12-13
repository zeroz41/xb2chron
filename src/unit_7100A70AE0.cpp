#include "unit_7100A70AE0.h"

#include "unit_7100979E10.h"
#include "unit_7100A02D00.h"
#include "unit_7100A6FA10.h"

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

void fn_7100A81700(AkUInt32 in_uConfig, AkReal32* out_pAngles, AkReal32* out_pHeightAngle) {
    out_pAngles[0] = 45.0f;
    out_pAngles[1] = 90.0f;
    out_pAngles[2] = 135.0f;
    *out_pHeightAngle = 45.0f;
}

// The output device's block (0x7100A82990..).

TUnk_A82990::TUnk_A82990() : m_ePanningRule(0), m_uCount(0), m_pBlock(0), m_pNextBlock(0) {}

void TUnk_A82990::fn_7100A82A10() {
    if (m_pBlock) {
        fn_710096C3B0(0, m_pBlock);
        m_pBlock = 0;
    }
    fn_7100A82A60();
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

AkUInt32 TUnk_E5E160::fn_7100993C30() { return m_bLooping && !m_bLoopEnd && !m_bPendingStart; }
