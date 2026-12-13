#include "AkAudiolib/Common/AkHashTable.h"
#include "AK/Tools/Common/AkMath.h"
#include "AK/Tools/NX/AkPlatformFuncs.h"

#include "unit_7100979E10.h"
#include "unit_71009C9530.h"  // fn_71009CA220
#include "unit_71009CF7B0.h"
#include "unit_7100A02D00.h"
#include "unit_7100A54B80.h"
#include "unit_7100A6DF60.h"  // TUnk_E5DA90::fn_7100A6F8C0
#include "unit_7100A924E0.h"  // TUnk_1CBA30::fn_7100A94700
#include "unit_7100ABA820.h"  // TUnk_E5F870

TUnk_A40B70::TUnk_A40B70() {}

unsigned int TUnk_A40B70::fn_7100A40BA0() {
    fn_7100A2B210(&m_tableA, &g_pool6PluginAlloc, 0, 0xB0, 8);
    fn_7100A2B210(&m_tableB, &g_pool6PluginAlloc, 0, 0xB0, 8);
    fn_7100A2B210(&m_tableC, &g_pool6PluginAlloc, 0, 0xB0, 8);
    return AK_Success;
}

AkUInt32 g_uNextVoiceSerial = 1;

AkUInt32 fn_7100A41EA0() {
    if (++g_uNextVoiceSerial == 0) {
        g_uNextVoiceSerial = 1;
    }
    return g_uNextVoiceSerial;
}

void TUnk_E5BE80::fn_7100A43650() {
    m_uLoopCount = 1;
    fn_7100A21EE0(4, this);
}

void TUnk_E5BE80::fn_7100A44200(AkUInt32 in_eReason, AkInt32 in_iTime) {}

TUnk_A90F80* TUnk_E5BE80::fn_7100A44210() {
    return m_pPlayStopTransition;
}

TUnk_A90F80* TUnk_E5BE80::fn_7100A44220() {
    return m_pPauseResumeTransition;
}

void TUnk_E5BE80::fn_7100A42F80(TUnk_CtxTransition* in_pTrans) {
    fn_71009FAC30();
    ++m_uPauseCount;
    if (in_pTrans->m_iTime != 0 || m_pPauseResumeTransition) {
        fn_7100A43230(false, 0x4000000, *in_pTrans);
    }
    if (!m_pPauseResumeTransition) {
        bool bSourceActive = m_eSourceState != 0;
        fn_71009FAC30();
        fn_7100A434F0(bSourceActive);
    }
}

void TUnk_E5BE80::fn_7100A43020(TUnk_CtxTransition* in_pTrans, bool in_bAll) {
    fn_71009FAC30();
    if (in_bAll || m_uPauseCount <= 1) {
        m_uPauseCount = 0;
        fn_7100A435C0();
        if (in_pTrans->m_iTime != 0 || m_pPauseResumeTransition) {
            fn_7100A43230(false, 0x8000000, *in_pTrans);
        }
        if (!m_pPauseResumeTransition) {
            fn_71009FAC30();
            m_fLevel = 1.0f;
            fn_7100A43C40();
        }
    } else {
        --m_uPauseCount;
    }
}

void TUnk_E5BE80::fn_7100A43E80(AkInt64 in_eTarget, AkReal32 in_fValue, bool in_bTerminated) {
    fn_71009FAC30();
    fn_71009FAC30();
    AkUInt32 eTarget = (AkUInt32)in_eTarget;
    switch (eTarget) {
    case 0x1000000:
    case 0x2000000:
        if (in_bTerminated) {
            m_pPlayStopTransition = NULL;
            if (eTarget == 0x2000000) {
                fn_7100A433C0(0, true);
            }
        }
        m_fPlayStopFade = in_fValue;
        break;
    case 0x4000000:
    case 0x8000000:
        if (in_bTerminated) {
            m_pPauseResumeTransition = NULL;
            if (eTarget == 0x4000000) {
                fn_7100A434F0(true);
            }
        }
        m_fLevel = in_fValue;
        break;
    }
    m_bBit4 = true;
}

void TUnk_E5BE80::fn_7100A45720(AkUInt32 in_eMode) {
    if (!m_bStopModeSet) {
        m_eStopMode = in_eMode;
        m_bStopModeSet = true;
    }
    if (m_bStopAtOnce) {
        fn_7100A433C0(0, false);
        return;
    }
    if (m_pPauseResumeTransition && m_pPauseResumeTransition->fn_7100A90F80()) {
        fn_7100A433C0(0, false);
        return;
    }
    m_bStopFading = true;
    if (m_pPlayStopTransition) {
        TUnk_CtxTransition trans;
        trans.m_iTime = 0;
        trans.m_eCurve = 4;
        fn_7100A43230(true, 0x2000000, trans);
        if (m_pPlayStopTransition) {
            return;
        }
    }
    if (m_eSourceState == 0) {
        fn_7100A433C0(0, true);
        return;
    }
    m_fPlayStopFade = 0.0f;
    m_params.m_fFadeRatio = 0.0f;
    if (!m_bStopModeSet) {
        m_eStopMode = 0;
        m_bStopModeSet = true;
    }
    fn_7100A433C0(0, false);
}

void TUnk_E5BE80::fn_7100A44230(bool in_bFlag) {}

void TUnk_E5BE80::fn_7100A44240(AkReal32 in_fArg) {}

void TUnk_E5BE80::fn_7100A44250() {}

void TUnk_E5BE80::fn_7100A44260() {}

void TUnk_E5BE80::fn_7100A43E40(bool in_bFlag) {
    m_params.m_uSourceFlag = in_bFlag;
}

void TUnk_E5BE80::fn_7100A43E50(AkUInt32 in_uValue, bool in_bFlag) {
    if (m_pSourceNode) {
        m_pSourceNode->fn_7100AC9320(in_uValue, in_bFlag);
    }
}

void TUnk_E5BE80::fn_7100A43E70() {
    if (m_pSourceNode) {
        m_pSourceNode->fn_7100AC9420();
    }
}

void TUnk_E5BE80::fn_7100A44270(AkUInt32 in_eArg) {
    m_pSourceNode = NULL;
    if (in_eArg != 3) {
        TUnk_1CBA30::fn_7100A94700(this, 4, in_eArg, 0.0f);
    }
}

void TUnk_E5BE80::fn_7100A44290(AkReal32 in_fArg) {
    m_eSourceState = 3;
    TUnk_1CBA30::fn_7100A94700(this, 3, 0, in_fArg);
}

void TUnk_E5BE80::fn_7100A442B0() {
    m_eSourceState = 0;
}

void TUnk_E5BE80::fn_7100A442D0() {
    m_eSourceState = 1;
}

void TUnk_E5BE80::fn_7100A442F0() {
    m_eSourceState = 3;
}

void TUnk_E5BE80::fn_7100A44310() {
    m_eSourceState = 3;
}

void TUnk_A44420::fn_7100A44420(TUnk_9FA500Record* io_pRecord, bool in_bFlag) {
    TUnk_E5BE80* pVoice = GetVoice();
    io_pRecord->m_event = pVoice->m_event;
    io_pRecord->m_pNote = pVoice->m_pNote;
    io_pRecord->m_uTargetKey = m_rtpcKey.Target();
    io_pRecord->m_pGameObj = m_rtpcKey.GameObj();
    io_pRecord->m_uSeekPosition = pVoice->m_uSeekPosition;
    io_pRecord->m_playingID = pVoice->m_playingID;
    io_pRecord->m_pVoice = pVoice;
    io_pRecord->m_eKind = pVoice->m_bKeepsKind ? (in_bFlag ? 1 : 2) : 0;
}

AKRESULT TUnk_E5BE80::fn_7100A45810() {
    return AK_NotImplemented;
}

void TUnk_E5BE80::fn_7100A45830() {
    if (m_pSourceNode) {
        m_pSourceNode->fn_7100AC9B20();
    }
}

void TUnk_E5BE80::fn_7100A45F40() {
    for (TUnk_1CBAC8** ppLimiter = m_limiters.m_pItems; ppLimiter != m_limiters.m_pItems + m_limiters.m_uLength;
         ++ppLimiter) {
        (*ppLimiter)->fn_7100A4B700(this);
        if (m_bCountedInLimiters) {
            (*ppLimiter)->m_uCountedVoices--;
        }
    }
    m_limiters.m_uLength = 0;
}

void TUnk_E5BE80::fn_7100A45FC0(TUnk_A55350* io_pTarget) {
    io_pTarget->fn_7100A55350(m_pNode->m_key);
    io_pTarget->fn_7100A55360(m_playingID);
}

void TUnk_A44420::fn_7100A46000(TUnk_A55350* io_pTarget) {
    io_pTarget->fn_7100A55350(m_pNode->m_key);
    io_pTarget->fn_7100A55360(GetVoice()->m_playingID);
}

TUnk_E5C0B0::~TUnk_E5C0B0() {}

void TUnk_E5BE80::fn_7100A443C0(TUnk_9FA500Record* io_pRecord, bool in_bFlag) {
    io_pRecord->m_event = m_event;
    io_pRecord->m_pNote = m_pNote;
    io_pRecord->m_uTargetKey = m_rtpcKey.Target();
    io_pRecord->m_pGameObj = m_rtpcKey.GameObj();
    io_pRecord->m_uSeekPosition = m_uSeekPosition;
    io_pRecord->m_playingID = m_playingID;
    io_pRecord->m_pVoice = this;
    io_pRecord->m_eKind = m_bKeepsKind ? (in_bFlag ? 1 : 2) : 0;
}

void TUnk_E5BE80::fn_7100A43A30(const TUnk_A43A80Arg* in_pKey, AkReal32 in_fGain, bool in_bFlag) {
    if (fn_71009CA220(&m_gains, in_pKey, in_fGain, in_bFlag)) {
        fn_71009FAC30();
    }
    fn_7100A43C40();
}

void TUnk_E5BE80::fn_7100A44330(AkUInt32 in_eCommand, AkUInt32 in_uArg, AkReal32 in_fArg) {
    switch (in_eCommand) {
    case 3:
        m_bCommand3Seen = 1;
        fn_7100A44250();
        fn_7100A44240(in_fArg);
        break;
    case 4:
        if (in_uArg == 1) {
            m_bCommand3Seen = 0;
            m_bCommand4Seen = 1;
        }
        break;
    }
}

void TUnk_E5BE80::fn_7100A42AC0() {
    // The voice's node is a sound (TUnk_E5DA90 level; the context keeps it as the node root type).
    m_uLoopCount = static_cast<TUnk_E5DA90*>(m_pNode)->fn_7100A6F8C0();
    if (!m_bLoopCountRead) {
        m_bLoopCountRead = 1;
        fn_71009FA480();
    }
}

TUnk_A4BE10* TUnk_E5BE80::fn_7100A44550(AkUInt32 in_uIndex, TUnk_A4AA70Result& out_result) {
    return m_pNode->fn_7100A4AA70(in_uIndex, out_result, m_rtpcKey.GameObj());
}

TUnk_A6D000Item* TUnk_E5BE80::fn_7100A44570() {
    return m_pNode->fn_7100A4A9F0(m_rtpcKey.GameObj());
}

void TUnk_E5BE80::fn_7100A450E0(AkReal32 in_fDistance, TUnk_9DA4A0* in_pAttenuation) {
    AkUInt8 uCurve = in_pAttenuation->m_aCurveToUse[0];
    if (uCurve == 0xFF) {
        return;
    }
    TUnk_9DA4A0::Curve& curve = in_pAttenuation->m_aCurves[uCurve];
    if (!curve.m_pPoints) {
        return;
    }
    AkReal32 fBase = m_fBasePriority;
    AkReal32 fOffset = m_fDistanceOffset;
    AkReal32 fDelta = 0.0f;
    if (fOffset != 0.0f) {
        AkReal32 fMaxDistance = curve.m_pPoints[curve.m_uNumPoints - 2].m_fFrom;
        if (fMaxDistance > in_fDistance && fMaxDistance > 0.0f) {
            fDelta = fOffset * in_fDistance / fMaxDistance;
        } else {
            fDelta = fOffset;
        }
    }
    AkReal32 fPriority = fminf(fmaxf(fDelta + fBase, 0.0f), 100.0f);
    if (m_fPriority != fPriority) {
        for (TUnk_1CBAC8** it = m_limiters.m_pItems;
             it != m_limiters.m_pItems + m_limiters.m_uLength; ++it) {
            (*it)->fn_7100A4B890(fPriority, this);
        }
        // The store keeps a finite value only (its exponent bits are not all set).
        union {
            AkReal32 f;
            AkUInt32 u;
        } newPriority;
        newPriority.f = AkMin(100.0f, fPriority);
        if ((newPriority.u & 0x7F800000) != 0x7F800000) {
            m_fPriority = newPriority.f;
        }
    }
}

void TUnk_A44420::fn_7100A45200(AkReal32 in_fDistance, TUnk_9DA4A0* in_pAttenuation) {
    AkUInt8 uCurve = in_pAttenuation->m_aCurveToUse[0];
    if (uCurve == 0xFF) {
        return;
    }
    TUnk_9DA4A0::Curve& curve = in_pAttenuation->m_aCurves[uCurve];
    if (!curve.m_pPoints) {
        return;
    }
    TUnk_E5BE80* pVoice = GetVoice();
    AkReal32 fBase = pVoice->m_fBasePriority;
    AkReal32 fOffset = pVoice->m_fDistanceOffset;
    AkReal32 fDelta = 0.0f;
    if (fOffset != 0.0f) {
        AkReal32 fMaxDistance = curve.m_pPoints[curve.m_uNumPoints - 2].m_fFrom;
        if (fMaxDistance > in_fDistance && fMaxDistance > 0.0f) {
            fDelta = fOffset * in_fDistance / fMaxDistance;
        } else {
            fDelta = fOffset;
        }
    }
    AkReal32 fPriority = fminf(fmaxf(fDelta + fBase, 0.0f), 100.0f);
    if (pVoice->m_fPriority != fPriority) {
        for (TUnk_1CBAC8** it = pVoice->m_limiters.m_pItems;
             it != pVoice->m_limiters.m_pItems + pVoice->m_limiters.m_uLength; ++it) {
            (*it)->fn_7100A4B890(fPriority, pVoice);
        }
        // The store keeps a finite value only (its exponent bits are not all set).
        union {
            AkReal32 f;
            AkUInt32 u;
        } newPriority;
        newPriority.f = AkMin(100.0f, fPriority);
        if ((newPriority.u & 0x7F800000) != 0x7F800000) {
            pVoice->m_fPriority = newPriority.f;
        }
    }
}
