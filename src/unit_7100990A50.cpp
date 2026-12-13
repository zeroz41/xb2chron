#include "unit_7100990A50.h"
#include "unit_71009AF7A0.h"
#include "unit_710096A780.h"

TUnk_E56E60::TUnk_E56E60(TUnk_E5BE80* in_pCtx)
    : TUnk_E5F058(in_pCtx), m_pHandle(0), m_uPendingSeek(-1), m_uDataOffset(0), m_bNotReady(true), m_pBuffer(0),
      m_uBufferSize(0) {}

TUnk_E56E60::~TUnk_E56E60() {
    if (m_pHandle) {
        fn_71009B4CC0(m_pHandle);
        m_pHandle = 0;
    }
}

AkUInt64 TUnk_E56E60::fn_7100992030(TUnk_E56E60* in_pStream) {
    return in_pStream->m_uBlockOffset + in_pStream->m_uBytesLeft;
}

int TUnk_E56E60::fn_7100992040(TUnk_E56E60* in_pStream) {
    return 0;
}

void TUnk_E56E60::fn_7100AADEB0() {
    if (m_pHandle) {
        fn_71009B4CC0(m_pHandle);
        m_pHandle = 0;
    }
    if (m_pBuffer) {
        fn_710096C3B0(5, m_pBuffer);
        m_pBuffer = 0;
        m_uBufferSize = 0;
    }
    TUnk_E5F058::fn_7100AADEB0();
}

TUnk_E56D98::~TUnk_E56D98() {
    fn_7100990E60();
}

void TUnk_E56D98::fn_7100990E60() {
    if (m_bOwnsData == true && m_pData) {
        fn_710096C3B0(5, m_pData);
        m_bOwnsData = false;
    }
    m_pData = 0;
    m_pDataCursor = 0;
    if (m_pBlock) {
        fn_710096C3B0(5, m_pBlock);
        m_pBlock = 0;
    }
    if (m_buffer.pData) {
        m_buffer.fn_7100A04380();
    }
    m_block.fn_7100A86360();
}

void TUnk_E56D98::fn_7100991E80() {
    if (m_bOwnsData == true && m_pData) {
        fn_710096C3B0(5, m_pData);
        m_bOwnsData = false;
    }
    m_pData = 0;
    m_pDataCursor = 0;
    if (m_pBlock) {
        fn_710096C3B0(5, m_pBlock);
        m_pBlock = 0;
    }
    if (m_buffer.pData) {
        m_buffer.fn_7100A04380();
    }
}

AKRESULT TUnk_E56E60::fn_7100AAE5C0(AkUInt32 in_eBehavior, bool in_bUseSourceOffset) {
    m_bNotReady = false;
    AKRESULT eResult = TUnk_E5F058::fn_7100AAE5C0(in_eBehavior, in_bUseSourceOffset);
    m_bNotReady = eResult != AK_Success;
    return eResult;
}
