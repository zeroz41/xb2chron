// Wwise (Audiokinetic) 2024.1 code with no symbols: switch watchers (see unit_7100A31FE0.h; the names are not the
// original's).
#include "unit_7100A31FE0.h"
#include "unit_7100979E10.h"  // TUnk_E5BE80
#include "unit_71009CCCF0.h"  // TUnk_9CD6A0
#include "unit_71009DB180.h"  // g_pAudioMgr
#include "unit_71009E50F0.h"  // TUnk_E58418
#include "unit_7100A39CA0.h"  // TUnk_A39CA0Shared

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

TUnk_E5B720* fn_7100A322C0(AkUInt32 in_eKind, TUnk_A1F340* in_pNode, AkInt32 in_eState,
                           const TUnk_SwitchRtpcKey& in_key) {
    switch (in_eKind) {
    case 0:
        return AkNew(0, TUnk_E5B780(in_pNode, in_eState, in_key));
    case 1:
        return AkNew(0, TUnk_E5B7E0(in_pNode, in_eState, in_key));
    case 2:
        return AkNew(0, TUnk_E5B840(in_pNode, in_eState, in_key));
    }
    return 0;
}

TUnk_E5B720::TUnk_E5B720(TUnk_A1F340* in_pNode, AkInt32 in_eState, const TUnk_SwitchRtpcKey& in_key)
    : m_pNextItem(0), m_pNode(in_pNode), m_pNote(0), m_pPoint(0), m_uIdle(0), m_uReleaseStart(0x7FFFFFFF),
      m_uElapsed(0), m_iRefCount(0), m_iPointValue(0), m_eState(in_eState), m_fOutput(0.0f), m_fValue(0.0f),
      m_iEnd(0), m_uFrames(0), m_iCurrent(0), m_sCount(0), m_bStopVoice(1) {
    m_pNode->AddRef();
    TUnk_SwitchRtpcKey key = in_key;
    TUnk_E5B5A0::fn_7100A2C8D0(m_eState, key);
    if (m_args.m_length == 0) {
        m_rtpcKey = key;
    }
    TUnk_A6AAE0& rtpcs = GetModulator()->m_rtpcs;
    for (TUnk_A6AAE0Item** it = rtpcs.m_items; it != rtpcs.m_items + rtpcs.m_length; ++it) {
        if (m_entries.fn_7100A6B5C0(*it) == AK_Success) {
            TUnk_SwitchArg arg;
            arg.m_eGroupType = (*it)->m_eGroupType;
            arg.m_groupID = (*it)->m_groupID;
            fn_7100A16B00(arg);
        }
    }
}

void TUnk_E5B720::fn_7100A330E0() {
    if (m_pPoint && !IsFinished()) {
        AkReal32 fOld = m_fValue;
        AkReal32 fNew = m_pPoint->m_value.m_fValue;
        TUnk_SwitchArg arg;
        arg.m_groupID = m_pNode->m_key;
        arg.m_eGroupType = 4;
        TUnk_SwitchRtpcKey* pKey = &m_rtpcKey;
        // Slot 1's value pointers carry the floats here (the modulator's group type 4).
        m_subscribers.Notify([arg, pKey, fOld, fNew](TUnk_SwitchAware* in_pSubscriber) {
            in_pSubscriber->fn_710097F0E0(arg, pKey, reinterpret_cast<const AkUInt32*>(&fOld),
                                          reinterpret_cast<const AkUInt32*>(&fNew));
        });
        GetModulator()->fn_7100A2C380(pKey, fOld, fNew);
        m_fValue = fNew;
    }
}

void TUnk_E5B720::fn_7100A32D80() {
    if (m_nodes.m_length == 0) {
        return;
    }
    if (m_pNote) {
        for (TUnk_9CD6A0Voice* pLink = m_pNote->m_pVoices; pLink; pLink = pLink->m_pNext) {
            TUnk_A39CA0Shared* pShared = pLink->m_pVoice->m_paramSet.m_pShared;
            if (pShared && pShared->fn_7100A39540(this)) {
                TUnk_CtxTransition trans;
                trans.m_iTime = 0;
                trans.m_eCurve = 4;
                pLink->m_pVoice->fn_7100A42E70(trans, true);
            }
        }
        for (AkStatePoolList<TUnk_9CD6A0PlayAction>::ListItem* pItem = m_pNote->m_actions.m_pFirst; pItem;
             pItem = pItem->pNextItem) {
            for (AkNodeGrowArray<TUnk_A4BE10*>::Iterator it = m_nodes.Begin(); it != m_nodes.End(); ++it) {
                if (pItem->Item.m_pAction->fn_71009E5290(this)) {
                    g_pAudioMgr->fn_71009E24C0(pItem->Item.m_pAction, *it, 3);
                }
            }
        }
    } else {
        for (AkNodeGrowArray<TUnk_A4BE10*>::Iterator it = m_nodes.Begin(); it != m_nodes.End(); ++it) {
            TUnk_A4BE10* pNode = *it;
            TUnk_A70410* pGameObj = m_rtpcKey.GameObj();
            AkUInt32 playingID = m_rtpcKey.PlayingID();
            g_pAudioMgr->fn_71009E1280(pNode, pGameObj, playingID);
            pNode->fn_7100A4CC90(pGameObj, playingID, 0, 4);
        }
    }
}
