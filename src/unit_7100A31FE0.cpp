// Wwise (Audiokinetic) 2024.1 code with no symbols: switch watchers (see unit_7100A31FE0.h; the names are not the
// original's).
#include "unit_7100A31FE0.h"
#include "unit_7100979E10.h"  // TUnk_E5BE80
#include "unit_71009CCCF0.h"  // TUnk_9CD6A0

bool TUnk_E5B840::fn_7100A33230(AkUInt32 in_paramID, AkReal32 in_fValue) {
    switch (in_paramID) {
    case 0x13:
        m_fValue = in_fValue;
        return true;
    case 0x14:
        return true;
    }
    return false;
}

void TUnk_E5B780::fn_7100A33610() {
    if (m_uFrames == 0) {
        bool bFlag;
        m_osc.fn_7100A33660(&m_fOutput, 1, &bFlag, m_fDepth, m_fDepth, m_fPWM);
    }
}

void TUnk_E5B840::fn_7100A33370() {
    m_uFrames = m_sCount > 0 ? (AkUInt16)g_uNumSamplesPerFrame : 0;
}

void TUnk_E5B7E0::fn_7100A33610() {
    if (m_fLevel != 0.0f) {
        m_uIdle = 0;
    }
    if (m_uAttack == 0) {
        m_fLevel = 1.0f;
        if (m_uDecay == 0) {
            m_fLevel = m_fSustain;
        }
    }
}

void TUnk_E5B720::fn_7100A32D40(AkInt32 in_iDelta) {
    if (m_iPointValue == 3 || m_iPointValue == 4) {
        return;
    }
    if (m_uReleaseStart == 0x7FFFFFFF) {
        m_uReleaseStart = m_uElapsed + in_iDelta;
        m_iPointValue = 2;
    }
}

void TUnk_E5B720::fn_7100A330A0() {
    m_iPointValue = 3;
    fn_7100A16EE0();
    m_entries.removeAll();
}

void TUnk_E5B720::fn_7100A32660() {
    if (m_iPointValue != 3 || !GetModulator()->fn_7100A2CC60()) {
        return;
    }
    switch (m_eState) {
    case 0:
        if (m_bStopVoice == 1) {
            TUnk_E5BE80* pVoice = static_cast<TUnk_E5BE80*>(m_rtpcKey.Voice());
            if (pVoice) {
                TUnk_CtxTransition trans;
                trans.m_iTime = 0;
                trans.m_eCurve = 4;
                pVoice->fn_7100A42E70(trans, true);
            }
        }
        break;
    case 1:
        fn_7100A32D80();
        break;
    case 2: {
        // The count is tested before the argument is built (the original stores it once, after this test).
        if (m_voices.m_length == 0) {
            break;
        }
        TUnk_CtxTransition trans;
        trans.m_iTime = 0;
        trans.m_eCurve = 4;
        for (AkNodeGrowArray<TUnk_E5BE80*>::Iterator it = m_voices.Begin(); it != m_voices.End(); ++it) {
            (*it)->fn_7100A42E70(trans, true);
        }
        break;
    }
    }
}

void TUnk_E5B720::fn_7100A32AA0() {
    TUnk_E5B720Target* pTarget = fn_7100A33EA0();
    GetModulator()->fn_7100A2D160(pTarget, this);
    m_uReleaseStart = pTarget->m_uReleaseStart;
    fn_7100A33370();
    fn_7100A33610();
}

inline void TUnk_E5B720::ReleaseNote() {
    if (m_pNote) {
        TUnk_9CD6A0* pNote = m_pNote;
        m_pNote = 0;
        pNote->fn_71009CD930();
    }
}

void TUnk_E5B720::fn_7100A32560() {
    if (m_iRefCount > 0) {
        GetModulator()->fn_7100A2CDE0(this);
    }
    fn_7100A32660();
    ReleaseNodes();
    ReleaseNote();
    m_pPoint = 0;
    fn_7100A16EE0();
    m_entries.removeAll();
    m_nodes.term();
    m_voices.term();
    m_iPointValue = 4;
}

AKRESULT TUnk_E5B720::fn_7100A32740(const TUnk_9FA500Record& in_rec, TUnk_A4BE10* in_pNode) {
    if (m_pNote && m_pNote != in_rec.m_pNote) {
        m_iPointValue = 3;
        fn_7100A32660();
        ReleaseNodes();
        ReleaseNote();
        m_pPoint = 0;
    }
    m_uElapsed = 0;
    m_iPointValue = 1;
    m_uIdle = in_rec.m_uSeekPosition;
    fn_7100A32830(in_rec, in_pNode);
    return AK_Success;
}

void TUnk_E5B720::fn_7100A32830(const TUnk_9FA500Record& in_rec, TUnk_A4BE10* in_pNode) {
    switch (m_eState) {
    case 2:
        if (TUnk_E5BE80* pVoice = in_rec.m_pVoice) {
            if (TUnk_E5BE80** ppVoice = m_voices.addLast()) {
                *ppVoice = pVoice;
            }
        }
        break;
    case 1:
        fn_7100A32B20(in_pNode);
        if (!m_pNote && in_rec.m_pNote) {
            m_pNote = in_rec.m_pNote;
            m_pNote->fn_71009CD910();
        }
        break;
    case 0:
        fn_7100A32B20(in_pNode);
        break;
    default:
        m_voices.term();
        break;
    }
}
