// Wwise (Audiokinetic) 2024.1 sound engine with no symbols: the transition (fader) manager TUnk_A90F00 and its
// transitions TUnk_A90F80 (unit_7100A90F00.h). Lead (inferred, not applied): CAkTransitionManager / CAkTransition. The
// names are not the original's.
#include "unit_7100A90F00.h"

#include <math.h>
#include <string.h>

#include "AK/Tools/Common/AkMath.h"
#include "unit_71009CF7B0.h"  // g_uSampleRate, g_uNumSamplesPerFrame
#include "unit_71009DB180.h"  // g_pAudioMgr

// fn_7100A90F00 (the decay factor) is in wip: the original tests the flag after the frame is set up (shrink-wrapping
// differs, 23 words).

bool TUnk_A90F80::fn_7100A90F80() const {
    return m_eTarget == 0x4000000 || m_eTarget == 0x2000000;
}

bool TUnk_A90F80::fn_7100A90FA0(AkUInt32 in_uBufferTick) {
    AkUInt32 uEndTick = m_uStartTick + m_uDuration;
    AkReal32 fValue;
    if (in_uBufferTick >= uEndTick) {
        fValue = m_fFinalValue;
    } else {
        if (m_bDecay && m_fDecayFactor != 0.0f) {
            fValue = (m_fCurrentValue - m_fFinalValue) * m_fDecayFactor + m_fFinalValue;
        } else {
            AkReal32 fProgress = 0.0f;
            if (in_uBufferTick > m_uStartTick)
                fProgress = (AkReal32)(in_uBufferTick - m_uStartTick) / (AkReal32)m_uDuration;
            m_fProgress = fProgress;
            fValue = fn_7100A910D0(m_eCurve, fProgress, m_fStartValue, m_fTargetValue);
        }
        if (m_bInDecibels)
            fValue = AK::FastLog10(fValue) * 20.0f;
    }
    m_fCurrentValue = fValue;
    bool bDone = in_uBufferTick >= uEndTick;
    fn_7100A91380(fValue, bDone);
    return bDone;
}

void TUnk_A90F80::fn_7100A91380(AkReal32 in_fValue, bool in_bDone) {
    AkUInt32 uNumUsers = m_users.m_length;
    AkUInt32 uSize = uNumUsers * sizeof(TUnk_E5C0D8*);
    TUnk_E5C0D8** pUsers = static_cast<TUnk_E5C0D8**>(__builtin_alloca(uSize));
    memcpy(pUsers, m_users.m_items, uSize);
    for (AkUInt32 i = 0; i < uNumUsers; i++) {
        pUsers[i]->fn_7100A43E80(m_eTarget, in_fValue, in_bDone);
    }
}

// fn_7100A91420 (set up from the parameters) is in wip: the original keeps the curve reversal as a branch and
// duplicates the value stores into each dB path (about 100 words).

// fn_7100A918A0 (term) is in wip: the original loads a list's length before its items (8 words).

// fn_7100A919A0 (start a transition) is in wip: it matches (relocations only) when AkNodeArray::AddLast() is always
// inlined, but that loses four other units' functions, which keep it inlined without GrowArray.

void TUnk_A90F00::fn_7100A91BC0() {
    for (AkNodeArray<TUnk_A90F80*>::Iterator it = m_stateTransitions.BeginIt(); it != m_stateTransitions.EndIt();
         ++it) {
        fn_7100A91F40(*it);
    }
}

void TUnk_A90F00::fn_7100A91C20() {
    for (AkNodeArray<TUnk_A90F80*>::Iterator it = m_stateTransitions.BeginIt(); it != m_stateTransitions.EndIt();
         ++it) {
        fn_7100A91F70(*it);
    }
}

// fn_7100A91CA0 (add a user) is in wip: the original adds the length to the items as a 64-bit shift, ours as uxtw
// (2 words).

AKRESULT TUnk_A90F00::fn_7100A91EC0(TUnk_A90F80* in_pTransition, TUnk_E5C0D8* in_pUser) {
    AkNodeArray<TUnk_E5C0D8*>::Iterator it = in_pTransition->m_users.FindEx(in_pUser);
    if (it != in_pTransition->m_users.EndIt()) {
        in_pTransition->m_users.EraseSwap(it);
        return AK_Success;
    }
    return AK_Fail;
}

void TUnk_A90F00::fn_7100A91F40(TUnk_A90F80* in_pTransition) {
    if (in_pTransition->m_eState == 0) {
        in_pTransition->m_eState = 1;
    } else if (in_pTransition->m_eState == 3) {
        in_pTransition->m_eState = 2;
    }
}

void TUnk_A90F00::fn_7100A91F70(TUnk_A90F80* in_pTransition) {
    if (in_pTransition->m_eState == 2) {
        in_pTransition->m_eState = 3;
    } else if (in_pTransition->m_eState == 1) {
        in_pTransition->m_eState = 0;
    }
}

// fn_7100A92350 and fn_7100A923A0 (advance the lists) are in wip: fn_7100A923A0 differs in register order and a
// duplicated loop test (36 words after zkit sweep); fn_7100A92350 needs it in the file (the call passes no this).
