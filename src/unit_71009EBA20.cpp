#include "unit_71009CF7B0.h"


// Wwise (Audiokinetic) 2024.1 bank manager code of unit_71009EBA20 (inferred AkBankMgr.cpp; no symbols, no RTTI).

TUnk_9F3320::TUnk_9F3320() : m_uState(1) {}

TUnk_9F3320::~TUnk_9F3320() {}

AKRESULT TUnk_9F3320::fn_71009EBE60() {
    if (!m_bankList.fn_71009F6480()) {
        return AK_InsufficientMemory;
    }
    return m_gameSync.fn_7100A5B1F0(this, g_initSettings.bBankMgrFlag);
}

void TUnk_9F3320::fn_71009EBEC0() {
    fn_71009EBF40();
    m_bankList.fn_71009F6650();
    m_mediaRelease.fn_71009F3E60();
    m_media.Term();
    fn_71009EC140();
    m_reader.fn_71009F8B30();
    m_gameSync.fn_7100A5B1C0();
}

void TUnk_9F3320::fn_71009F0220(AkUInt32 in_uBankID, AkUInt32 in_eBankType) {
    TUnk_9F67C0Key key = {in_uBankID, in_eBankType};
    TUnk_9EB7D0* pSlot = m_bankList.fn_71009F67C0(key, 0);
    if (pSlot) {
        pSlot->fn_71009EBA20(false);
    }
}

void TUnk_9F3320::fn_71009F3320(AkUInt32 in_uSourceId, AkUInt32 in_eType, TUnk_9EB340* io_pHandle, bool in_bFlag4,
                                bool in_bFlag5) {
    if (in_uSourceId == ~0u || in_eType == 2) {
        return;
    }
    AkAutoLock<CAkLock> lock(m_lock);
    TUnk_9F33E0* pEntry = m_media.Exists(in_uSourceId);
    if (pEntry && pEntry->fn_71009F33E0(io_pHandle)) {
        return;
    }
    io_pHandle->fn_71009EB640(0);
}

bool TUnk_9F3320::fn_71009F3540(AkUInt32 in_uSourceId) {
    TUnk_9F33E0* pEntry = m_media.Exists(in_uSourceId);
    if (!pEntry) {
        return false;
    }
    if (pEntry->m_pData) {
        return true;
    }
    return pEntry->m_bFlag30;
}
