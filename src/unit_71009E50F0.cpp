#include "unit_71009E50F0.h"

#include "AK/SoundEngine/Common/AkBankReadHelpers.h"

void TUnk_E58418::fn_71009E50F0(const TUnk_PlayHistory& in_rHistory) {
    m_playHistory.m_histArray = in_rHistory.m_histArray;
    m_playHistory.m_uArrayIsContinuous = in_rHistory.m_uArrayIsContinuous;
}

void TUnk_E58418::fn_71009E5130(AkUInt32 in_ePlaybackState) {
    m_ePlaybackState = in_ePlaybackState;
}

void TUnk_E58418::fn_71009E5140(TUnk_E54428* in_pInstigator) {
    m_pInstigator = in_pInstigator;
    in_pInstigator->AddRef();
    if (m_pInstigator->fn_7100A083D0() != 13) {
        static_cast<TUnk_A4BE10&>(*m_pInstigator).fn_7100A52050(1);
        m_bInstigatorUncounted = false;
    }
}

void TUnk_E58418::fn_71009E51A0(AkUInt32 in_uSeqID) {
    m_uSeqID = in_uSeqID;
}

void TUnk_E58418::fn_71009E51B0(AkUInt32 in_uKind, TUnk_9CD6A0* in_pNote, const TUnk_PlayMidiEvent& in_rEvent) {
    m_midiEvent = in_rEvent;
    m_pMidiNote = in_pNote;
    if (in_pNote) {
        in_pNote->fn_71009CD910();
        TUnk_9CD6A0PlayAction* pAction = m_pMidiNote->m_actions.AddLast();
        if (pAction) {
            pAction->m_uKind = in_uKind;
            pAction->m_pAction = this;
        }
    }
}

void TUnk_E58418::fn_71009E5280(const TUnk_A38D40& in_rData) {
    m_modData.fn_7100A38D40(in_rData);
}

bool TUnk_E58418::fn_71009E5290(TUnk_A38D40Item* in_pItem) {
    return m_modData.fn_7100A391A0(in_pItem);
}

AkUInt8 TUnk_E58418::fn_71009E52A0() {
    return m_bNeedNotifyDelay;
}

void TUnk_E58418::fn_71009E52B0(bool in_bIsFirstPlay) {
    m_bIsFirstPlay = in_bIsFirstPlay;
}

void TUnk_E58418::fn_71009E52C0(TUnk_ContinueItem* in_pFadeBack, AkUInt32 in_uPauseCount) {
    m_pFadeBack = in_pFadeBack;
    m_uPauseCount = in_uPauseCount;
    m_bNeedNotifyDelay = 0;
}

void TUnk_E58418::fn_71009E52D0(AkUInt32 in_playTargetID) {
    m_playTargetID = in_playTargetID;
}

void TUnk_E58418::fn_71009E52E0(TUnk_ContinueItem* in_pFadeBack) {
    if (m_pFadeBack == in_pFadeBack) {
        m_pFadeBack = 0;
    }
}

void TUnk_E58418::fn_71009E5300() {
    m_ePlaybackState = 1;
}

void TUnk_E58418::fn_71009E5310() {
    if (m_pTransition && m_pTransition->fn_7100A90F80()) {
        if (m_pTransition && m_pTransitionUser) {
            g_pTransitionManager->fn_7100A91EC0(m_pTransition, m_pTransitionUser);
        }
        m_pTransition = 0;
    }
}

// TUnk_E58508's own slots: their one copy sits here, after the play-and-continue code.
AkUInt32 TUnk_E58508::fn_7100A083C0() {
    return 2;
}

AkUInt32 TUnk_E58508::fn_7100A083D0() {
    return 16;
}

void TUnk_E58508::fn_7100A083E0() {
    AkDelete(1, this);
}

void TUnk_E58508::fn_7100A08420() {
    fn_7100A1F340(this, 3);
}

TUnk_E58490::TUnk_E58490(AkUInt16 in_eActionType) : TUnk_E58508(in_eActionType), m_fileID(0), m_bankID(0) {}

TUnk_E58490::~TUnk_E58490() {}

TUnk_E58490* TUnk_E58490::fn_71009E5920(AkUInt16 in_eActionType) {
    return new (1) TUnk_E58490(in_eActionType);
}

void TUnk_E58490::fn_71009E5960(TUnk_HistArray& out_rHistArray) {
    out_rHistArray.m_uArraySize = 0;
}

AKRESULT TUnk_E58490::fn_71009E6520(AkUInt8*& io_rpData, AkUInt32& io_rulDataSize) {
    m_eFadeCurve = AK::ReadBankData<AkUInt8>(io_rpData);
    m_fileID = AK::ReadBankData<AkUInt32>(io_rpData);
    m_bankID = AK::ReadBankData<AkUInt32>(io_rpData);
    m_bPlayParamsRead = true;
    return AK_Success;
}
