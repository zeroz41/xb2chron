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
