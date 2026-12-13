#include "unit_7100AA8E90.h"
#include "unit_710096A780.h"

TUnk_E5EF18::TUnk_E5EF18(TUnk_E5BE80* in_pCtx)
    : TUnk_E5FD28(in_pCtx), m_uTotalSamples(0), m_uCurSample(0), m_uDataSize(0), m_uDataOffset(0), m_uLoopStart(0),
      m_uLoopEnd(0), m_uLastPoint(0) {
    m_uLoopCount = m_pCtx ? m_pCtx->m_uLoopCount : 1;
}

TUnk_E5EF18::~TUnk_E5EF18() {}

void TUnk_E5EF18::fn_7100AADEB0() {
    m_cues.fn_7100A28BA0();
}

AKRESULT TUnk_E5EF18::fn_7100AADEC0() {
    m_uLoopCount = 1;
    return AK_Success;
}

AkUInt32 TUnk_E5EF18::fn_7100AAE040() {
    return m_pCtx->m_mediaFormat.uSampleRate;
}

AkReal32 TUnk_E5EF18::fn_7100AAE050() {
    AkUInt16 uLoopCount = m_pCtx->m_uLoopCount;
    if (uLoopCount == 0) {
        return 0.0f;
    }
    AkReal32 fLoops = (AkReal32)(uLoopCount - 1);
    return ((AkReal32)m_uTotalSamples + (AkReal32)(m_uLoopEnd - m_uLoopStart + 1) * fLoops) *
           1000.0f / (AkReal32)fn_7100AAE040();
}

AkUInt32 TUnk_E5EF18::fn_7100ACD4A0() {
    return 0;
}

void TUnk_E5EF18::fn_7100AAE550(TUnk_BufferPosInfo& out_info) {
    out_info.m_uStartPos = m_uCurSample;
    out_info.m_uFileEnd = m_uTotalSamples;
    out_info.m_fLastRate = 1.0f;
    out_info.m_uSampleRate = fn_7100AAE040();
}

