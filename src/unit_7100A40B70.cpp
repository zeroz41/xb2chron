#include "AkAudiolib/Common/AkHashTable.h"
#include "AK/Tools/Common/AkMath.h"
#include "AK/Tools/NX/AkPlatformFuncs.h"

#include "unit_7100979E10.h"
#include "unit_71009C9530.h"  // fn_71009CA220
#include "unit_71009CCCF0.h"  // TUnk_9CD6A0::m_uMidiTargetID
#include "unit_71009CF7B0.h"
#include "unit_71009DB180.h"  // g_pAudioMgr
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

void TUnk_A40B70::fn_7100A40C20() {
    m_tableA.ForEachOccupied([this](AkUInt32 uSlot) { m_tableA.Values<TUnk_ABF600Record>()[uSlot].fn_7100A40A90(); });
    fn_7100A2B310(&m_tableA, &g_pool6PluginAlloc);
    m_tableB.ForEachOccupied([this](AkUInt32 uSlot) { m_tableB.Values<TUnk_ABF600Record>()[uSlot].fn_7100A40A90(); });
    fn_7100A2B310(&m_tableB, &g_pool6PluginAlloc);
    m_tableC.ForEachOccupied([this](AkUInt32 uSlot) { m_tableC.Values<TUnk_ABF600Record>()[uSlot].fn_7100A40A90(); });
    fn_7100A2B310(&m_tableC, &g_pool6PluginAlloc);
}

// One table of fn_7100A40F40: each used value with a buffer of AK_DataReady keeps its slot, its buffer emptied
// (AK_NoMoreData) and its items given back; any other is ended (fn_7100A40A90) and erased, the next entry moving into
// its slot. The occupied flags and the count are read once. Inline helper (role inferred; not the original's name).
static void ResetOrEraseValues(AkHashTableBase<AkUInt64>& io_table) {
    AkUInt32 uRemaining = io_table.m_uNumUsed;
    bool* pbOccupied = io_table.m_pbOccupied;
    AkUInt32 uSlot = 0;
    while (uRemaining) {
        if (pbOccupied[uSlot]) {
            --uRemaining;
            TUnk_ABF600Record& rValue = io_table.Values<TUnk_ABF600Record>()[uSlot];
            if (rValue.m_buffer.eState != AK_DataReady) {
                rValue.fn_7100A40A90();
                fn_7100A2B760(&io_table, uSlot);
                continue;
            }
            rValue.m_buffer.Clear();
            rValue.m_buffer.eState = AK_NoMoreData;
            rValue.TermItems();
        }
        ++uSlot;
    }
}

void TUnk_A40B70::fn_7100A40F40() {
    ResetOrEraseValues(m_tableA);
    ResetOrEraseValues(m_tableB);
    ResetOrEraseValues(m_tableC);
}

AkUInt32 g_uNextVoiceSerial = 1;

AkUInt32 fn_7100A41EA0() {
    if (++g_uNextVoiceSerial == 0) {
        g_uNextVoiceSerial = 1;
    }
    return g_uNextVoiceSerial;
}

void TUnk_E5BE80::fn_7100A43650(TUnk_A4BE10* in_pNode) {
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

void TUnk_E5BE80::fn_7100A42E70(const TUnk_CtxTransition& in_trans, bool in_bFlag) {
    if (m_bPaused || (m_pPauseResumeTransition && m_pPauseResumeTransition->fn_7100A90F80())) {
        fn_7100A433C0(0, false);
        return;
    }
    m_bStopFading = true;
    if (in_trans.m_iTime != 0 || m_pPlayStopTransition) {
        fn_7100A43230(true, 0x2000000, in_trans);
        if (m_pPlayStopTransition) {
            return;
        }
    }
    if (m_eSourceState == 0) {
        fn_7100A433C0(0, true);
        return;
    }
    if (!in_bFlag) {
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
    if (m_bPaused) {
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
    io_pRecord->m_playingID = pVoice->GetPlayingID();
    io_pRecord->m_pVoice = pVoice;
    io_pRecord->m_eKind = pVoice->m_bKeepsKind ? (in_bFlag ? 1 : 2) : 0;
}

AKRESULT TUnk_E5BE80::fn_7100A45810() {
    return AK_NotImplemented;
}

void TUnk_E5BE80::fn_7100A45820(AkUInt32 in_uID) {
    if (m_pSourceNode) {
        m_pSourceNode->fn_7100AC88A0(in_uID);
    }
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
    io_pTarget->fn_7100A55360(GetPlayingID());
}

void TUnk_A44420::fn_7100A46000(TUnk_A55350* io_pTarget) {
    io_pTarget->fn_7100A55350(m_pNode->m_key);
    io_pTarget->fn_7100A55360(GetVoice()->GetPlayingID());
}

TUnk_E5C0B0::~TUnk_E5C0B0() {}

void TUnk_E5BE80::fn_7100A443C0(TUnk_9FA500Record* io_pRecord, bool in_bFlag) {
    io_pRecord->m_event = m_event;
    io_pRecord->m_pNote = m_pNote;
    io_pRecord->m_uTargetKey = m_rtpcKey.Target();
    io_pRecord->m_pGameObj = m_rtpcKey.GameObj();
    io_pRecord->m_uSeekPosition = m_uSeekPosition;
    io_pRecord->m_playingID = GetPlayingID();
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

void TUnk_E5BE80::fn_7100A428A0() {
    if (m_bCountedInLimiters) {
        fn_7100A44040(false);
    }
    if (m_bPlayCountReleased) {
        return;
    }
    m_bPlayCountReleased = true;
    for (TUnk_1CBAC8** ppLimiter = m_limiters.m_pItems; ppLimiter != m_limiters.m_pItems + m_limiters.m_uLength;
         ++ppLimiter) {
        (*ppLimiter)->fn_7100A4B700(this);
    }
    m_limiters.m_uLength = 0;
    TUnk_A4ACF0Params params;
    params.m_pGameObj = m_rtpcKey.GameObj();
    params.m_pVoice = this;
    m_pNode->fn_7100A4AE90(params);
}

void TUnk_E5BE80::fn_7100A42980(bool in_bNewInstance) {
    if (m_limiters.m_uLength != 0) {
        return;
    }
    TUnk_A4ACF0Params params;
    params.m_pGameObj = m_rtpcKey.GameObj();
    params.m_pLimiters = &m_limiters;
    if (in_bNewInstance) {
        params.m_pVoice = this;
    }
    m_pNode->fn_7100A4ACF0(params, in_bNewInstance, false);
    TUnk_1CBAC8** ppNew = m_limiters.AddLast();
    if (ppNew) {
        *ppNew = &TUnk_1CBA30::s_globalLimiter;
    }
    for (TUnk_1CBAC8** ppLimiter = m_limiters.m_pItems; ppLimiter != m_limiters.m_pItems + m_limiters.m_uLength;
         ++ppLimiter) {
        (*ppLimiter)->fn_7100A4B680(this);
        if (m_bCountedInLimiters) {
            (*ppLimiter)->m_uCountedVoices++;
        }
    }
}

// Slot 11 for the voice (inferred the SDK's CAkPBI::Init tail): the context level's slot 11 first; then the voice
// tracker, the global limiter and the voice in each limiter, the playing-id registry (AK_Fail without a playing id) and,
// once registered, the media handle from the source description.
AKRESULT TUnk_E5BE80::fn_7100A422C0() {
    AKRESULT eResult = TUnk_A44420::fn_7100A422C0();
    if (eResult != AK_Success) {
        return eResult;
    }
    fn_71009FA300();
    TUnk_1CBAC8** ppNew = m_limiters.AddLast();
    if (ppNew) {
        *ppNew = &TUnk_1CBA30::s_globalLimiter;
    }
    for (TUnk_1CBAC8** ppLimiter = m_limiters.m_pItems; ppLimiter != m_limiters.m_pItems + m_limiters.m_uLength;
         ++ppLimiter) {
        (*ppLimiter)->fn_7100A4B680(this);
    }
    if (GetPlayingID() == 0) {
        return AK_Fail;
    }
    eResult = g_pPlayingIdRegistry->fn_7100A57980(GetPlayingID(), this, m_rtpcKey.GameObj(), &m_uRegisteredNotif);
    if (eResult == AK_Success) {
        m_pSource->fn_7100A6FE90(&m_media);
    }
    return eResult;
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

TUnk_A0B8D0* TUnk_E5BE80::fn_7100A44570() {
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

void TUnk_E5BE80::fn_7100A434F0(bool in_bFromTransition) {
    if (m_bWasStopped || m_bPaused) {
        return;
    }
    TUnk_A90F80* pTrans = m_pPlayStopTransition;
    if (pTrans && pTrans->fn_7100A90F80() && pTrans->m_uDuration == 0) {
        return;
    }
    m_fLevel = 0.0f;
    m_params.m_fFadeRatio = 0.0f;
    m_bPaused = true;
    if (!in_bFromTransition) {
        fn_7100A21EE0(2, this);
    }
    if (m_pPlayStopTransition) {
        g_pTransitionManager->fn_7100A91F40(m_pPlayStopTransition);
    }
    fn_71009FD4A0(true);
    if (m_paramSet.m_pShared) {
        m_paramSet.m_pShared->fn_7100A395A0();
    }
}

void TUnk_E5BE80::fn_7100A435C0() {
    if (m_bPaused && !m_bWasStopped) {
        fn_71009FD4A0(false);
        if (m_paramSet.m_pShared) {
            m_paramSet.m_pShared->fn_7100A39600();
        }
        m_bPaused = false;
        fn_7100A21EE0(3, this);
        if (m_pPlayStopTransition) {
            g_pTransitionManager->fn_7100A91F70(m_pPlayStopTransition);
        }
    }
}

void TUnk_E5BE80::fn_7100A44F60() {
    TUnk_A44420::fn_7100A45020();
}

void TUnk_A44420::fn_7100A45020() {
    if (m_params.m_bOffsetsDirty) {
        if (g_uParamMode == 1) {
            m_params.m_fValues[2] = 0.0f;
            m_params.m_fValues[3] = 0.0f;
            for (AkUInt32 i = 12; i < 24; ++i) {
                m_params.m_fValues[i] = 0.0f;
            }
        }
        AkNodeArray<TUnk_9FA300ParamOffset>& offsets = m_params.m_offsets.m_items;
        for (TUnk_9FA300ParamOffset* it = offsets.Begin(); it != offsets.End(); ++it) {
            AkUInt32 uSlot = it->m_uID <= 30 ? g_aParamSlotOfId[it->m_uID] : 26;
            m_params.m_fValues[uSlot] = AkMax(m_params.m_fValues[uSlot], it->m_fValue);
        }
        m_params.m_bOffsetsDirty = false;
        TUnk_E5BE80* pVoice = GetVoice();
        m_params.m_fValues[2] += pVoice->m_fPitchOffset;
        m_params.m_fValues[3] += pVoice->m_fLPFOffset;
    }
}

AkUInt32 TUnk_E5BE80::fn_7100A44150(AkUInt32& out_eQueue) {
    if (!m_bVirtualBehaviorKept) {
        m_bVirtualBehaviorKept = true;
        // The voice's node is a parameter node (TUnk_E5C258 owns the behavior lookup).
        AkUInt32 eBehavior = static_cast<TUnk_E5C258*>(m_pNode)->fn_7100A4A820(out_eQueue);
        if (eBehavior == 3) {
            eBehavior = m_pNode->fn_7100A53120(m_pInstigator) ? 2 : 1;
        }
        m_eVirtualQueueBehavior = out_eQueue;
        m_eBelowThresholdBehavior = eBehavior;
        return eBehavior;
    }
    out_eQueue = m_eVirtualQueueBehavior;
    return m_eBelowThresholdBehavior;
}

void TUnk_E5BE80::fn_7100A45B40(AkUInt32 in_eMode) {
    AkUInt32 eQueue;
    AkUInt32 eBehavior = fn_7100A44150(eQueue);
    if (eBehavior == 1) {
        fn_7100A45720(in_eMode);
    } else if (eBehavior == 2) {
        m_bForceVirtual = true;
    }
}

void TUnk_E5BE80::fn_7100A45C20() {
    if (m_bCountedInLimiters) {
        return;
    }
    m_bCountedInLimiters = true;
    for (TUnk_1CBAC8** ppLimiter = m_limiters.m_pItems; ppLimiter != m_limiters.m_pItems + m_limiters.m_uLength;
         ++ppLimiter) {
        (*ppLimiter)->m_uCountedVoices++;
    }
    AkUInt32 eQueue;
    if (fn_7100A44150(eQueue) == 2 && eQueue != 1) {
        TUnk_1CBA30::fn_7100A94000();
    }
    ++TUnk_1CBA30::s_uVirtualCount;
}

void TUnk_E5BE80::fn_7100A44040(bool in_bFlag) {
    if (!m_bCountedInLimiters) {
        return;
    }
    m_bCountedInLimiters = false;
    for (TUnk_1CBAC8** ppLimiter = m_limiters.m_pItems; ppLimiter != m_limiters.m_pItems + m_limiters.m_uLength;
         ++ppLimiter) {
        (*ppLimiter)->m_uCountedVoices--;
    }
    AkUInt32 eQueue;
    if (fn_7100A44150(eQueue) == 2 && eQueue != 1) {
        TUnk_1CBA30::fn_7100A94020();
    }
    TUnk_1CBA30::fn_7100A93FE0();
}

bool TUnk_E5BE80::fn_7100A45840(TUnk_9EB7D0* in_pSlot) {
    if (m_media.m_pSlot == in_pSlot && !fn_7100A458A0()) {
        return true;
    }
    if (m_pSourceNode) {
        return m_pSourceNode->fn_7100ACA400(in_pSlot);
    }
    return false;
}

bool TUnk_E5BE80::fn_7100A459F0(const AkUInt8* in_pData, bool in_bRelocate, bool in_bResetOffset) {
    if (m_media.m_pData != in_pData || (in_bRelocate && fn_7100A458A0())) {
        if (!m_pSourceNode || !m_pSourceNode->fn_7100ACA500(in_pData, in_bRelocate)) {
            return false;
        }
    }
    if (in_bResetOffset) {
        m_uPendingOffset = 0;
    }
    TUnk_CtxTransition trans = {0, 4};
    fn_7100A42E70(trans, !in_bResetOffset);
    g_pAudioMgr->fn_71009E1280(m_pNode, nullptr, 0);
    return true;
}

AkUInt32 TUnk_97A5F0Params::fn_7100A45D40() {
    if (m_midiEvent.m_byType != 0 && m_pNote) {
        return m_pNote->m_uMidiTargetID;
    }
    return 0;
}

void TUnk_E5BE80::fn_7100A43760(const TUnk_A462A0Record* in_pData) {
    if (m_pCopiedData) {
        AkDelete(6, m_pCopiedData);
        m_pCopiedData = nullptr;
    }
    m_pCopiedData = AkNew(6, TUnk_A46230());
    if (m_pCopiedData) {
        if (m_pCopiedData->fn_7100A462A0(in_pData)) {
            return;
        }
        if (m_pCopiedData) {
            AkDelete(6, m_pCopiedData);
        }
    }
    m_pCopiedData = nullptr;
}

// The limiters' block and the copied data go first; then the members (the media handle, the start block's reference,
// the modulator array) and the base.
TUnk_E5BE80::~TUnk_E5BE80() {
    m_limiters.Term();
    if (m_pCopiedData) {
        AkDelete(6, m_pCopiedData);
        m_pCopiedData = nullptr;
    }
}

AKRESULT TUnk_E5BE80::fn_7100A430F0(const TUnk_CtxTransition& in_trans, bool in_bPaused, bool in_bSync) {
    // The target is compared as a 32-bit value (the original loads a word; the SDK's GetTarget() returns the enum).
    if (in_trans.m_iTime != 0 &&
        (!m_pPlayStopTransition || static_cast<AkUInt32>(m_pPlayStopTransition->m_eTarget) == 0x1000000)) {
        m_fPlayStopFade = 0.0f;
        fn_7100A43230(true, 0x1000000, in_trans);
    }
    AKRESULT eResult;
    if (in_bPaused || m_eInitialState == 1) {
        m_bPaused = true;
        m_uPauseCount = AkMax(m_uPauseCount, 1u);
        eResult = fn_7100A21EE0(1, this);
        if (m_pPlayStopTransition) {
            g_pTransitionManager->fn_7100A91F40(m_pPlayStopTransition);
        }
        fn_71009FD4A0(true);
        if (m_paramSet.m_pShared) {
            m_paramSet.m_pShared->fn_7100A395A0();
        }
    } else {
        eResult = fn_7100A21EE0(0, this);
    }
    if (eResult == AK_Success) {
        if (m_eInitialState == 2) {
            fn_7100A433C0(0, false);
        }
        if (in_bSync) {
            ++g_uLEngineSyncCount;
        }
    }
    return eResult;
}

// The reason test is `orr #2; cmp #2` (compiler rule no_setcc_or_and_not_fold).
void TUnk_E5BE80::fn_7100A433C0(AkUInt32 in_eReason, bool in_bFlag) {
    if (m_bWasStopped) {
        return;
    }
    m_bWasStopped = true;
    switch (in_eReason) {
    case 0:
    case 2:
        if (m_pPlayStopTransition) {
            g_pTransitionManager->fn_7100A91EC0(m_pPlayStopTransition, this);
            m_pPlayStopTransition = NULL;
        }
        if (m_pPauseResumeTransition) {
            g_pTransitionManager->fn_7100A91EC0(m_pPauseResumeTransition, this);
            m_pPauseResumeTransition = NULL;
        }
        if (m_pPath) {
            if (m_pPath->m_eMode & 2) {
                TUnk_A1EFB0Ref* pState = m_pNode->fn_7100A537C0();
                if (pState->m_pShared) {
                    pState->m_pShared->Release();
                }
                pState->m_pShared = NULL;
                pState->m_uIndex = 0;
            }
            g_pTickedArray->fn_7100A55E00(m_pPath, this);
            m_pPath = NULL;
            m_uPathOwnerID = 0;
        }
        if (m_bPaused && m_uPendingOffset == 0) {
            m_uPendingOffset = 0xFFFFFFFF;
        }
        m_bCommand3Seen = false;
        m_bNotifyEndPending = true;
        break;
    }
}
