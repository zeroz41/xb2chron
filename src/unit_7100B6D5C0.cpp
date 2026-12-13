// Wwise (Audiokinetic) 2024.1 Vorbis decoder code with no symbols: the in-memory source and the grain codec (see
// unit_7100B6D5C0.h; the names are not the original's).
#include "unit_7100B6D5C0.h"

TUnk_E618D8::TUnk_E618D8(TUnk_E5BE80* in_pCtx) : TUnk_E5EF18(in_pCtx), m_state(), m_pMedia(0), m_uMediaValue(0) {}

TUnk_E618D8::~TUnk_E618D8() {
    if (m_state.m_pEntry) {
        g_vorbisEntries.fn_7100B6D020(&m_state);
    }
}

void TUnk_E618D8::fn_7100AAE5A0() {
    m_state.m_uPending = 0;
}

bool TUnk_E618D8::fn_7100AAE5D0() {
    return true;
}

AKRESULT TUnk_E618D8::fn_7100AAE5E0(AkUInt8* in_pNewMedia, AkUInt8* in_pOldMedia) {
    m_state.m_pMediaPos += in_pNewMedia - in_pOldMedia;
    m_state.m_pMediaCursor += in_pNewMedia - in_pOldMedia;
    return AK_Success;
}

AKRESULT TUnk_E618D8::fn_7100AADEC0() {
    m_state.m_uLoopCountCopy = m_state.m_uLoopCountInit;
    return TUnk_E5EF18::fn_7100AADEC0();
}

TUnk_E61A18::TUnk_E61A18() : m_source(0) {}

void TUnk_E61A18::fn_7100B6E960() {
    m_source.fn_7100AAE5A0();
}
