#include "unit_71009F3A30.h"
#include "unit_71009CF7B0.h"
#include "unit_71009DB180.h"
#include "unit_7100A89490.h"
#include "AK/SoundEngine/Common/AkBankReadHelpers.h"

#include <string.h>

// Wwise (Audiokinetic) 2024.1 bank manager code of unit_71009F3A30 (no symbols, no RTTI; inferred the tail of
// AkBankMgr.cpp: fn_71009EFAE0 in unit_71009EBA20 calls fn_71009F3BA0 without setting its object).

void fn_71009F3A30() {
    TUnk_A1F540 lock;
    g_pStateMgr->fn_7100A89680(true);
}

void TUnk_9F3CF0::fn_71009F3CF0() {
    if (m_eType == 4 || m_eType == 1) {
        fn_710096C3B0(m_iPool, m_pData);
    }
}

AKRESULT TUnk_9F3320::fn_71009F3D20(TUnk_9EFBA0Item* in_pItem) {
    if (in_pItem->m_callback.m_pFunc) {
        AKRESULT eResult = m_aux.fn_71009F6DD0(in_pItem->m_callback.m_pCookie);
        if (eResult != AK_Success) {
            return eResult;
        }
    }
    fn_71009EC270(in_pItem);
    if (in_pItem->m_name.m_bOwnsName) {
        fn_710096C3B0(0, const_cast<char*>(in_pItem->m_name.m_pszName));
    }
    in_pItem->m_name.m_pszName = 0;
    in_pItem->m_name.m_bOwnsName = false;
    return AK_Success;
}

AKRESULT TUnk_9F3320::fn_71009F3DA0(TUnk_9D33D0SyncCaller& in_rCaller) {
    return AK_Success;
}

AKRESULT TUnk_9F3320::fn_71009F3DB0(TUnk_9D33D0SyncCaller& in_rCaller, AKRESULT in_eResult) {
    if (in_eResult == AK_Success) {
        return static_cast<AKRESULT>(m_uState);  // the last result (an AKRESULT kept in a 32-bit field)
    }
    return in_eResult;
}

bool TUnk_9F3320::fn_71009F3DC0() {
    return false;
}

void TUnk_9F3320::fn_71009F3DD0() {}

void TUnk_9F3320::fn_71009F3DE0(void* in_pCookie) {}

AKRESULT TUnk_9F3320::fn_71009F3DF0(TUnk_9EB7D0* in_pSlot, TUnk_9F0040NotifyFunc in_pFunc, void* in_pCookie) {
    AkUInt32 uBankID = in_pSlot->m_key.m_uBankID;
    const void* pInMemoryBank = in_pSlot->InMemoryBank();
    AKRESULT eResult = fn_71009EFAE0(in_pSlot);
    if (in_pFunc) {
        m_uState = eResult;
        m_aux.fn_71009F6DF0(in_pFunc, uBankID, pInMemoryBank, eResult, in_pCookie);
    }
    return eResult;
}
