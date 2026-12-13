#include "unit_7100AA8E90.h"
#include "unit_710096A780.h"
#include "unit_7100A02D00.h"
#include "unit_71009CF7B0.h"
#include <math.h>

// The pitch routines by [mode][format]: modes 0..2 (m_ePitchMode), formats 0..5 (m_uDSPIndex: 16-bit 1/2/N channels,
// float 1/2/N); lbl_71011CBD20. File-local: the original reaches it directly while it loads the routines' addresses
// through the GOT (the name is not the original's).
static TUnk_PitchFunc s_pitchFuncs[3][6];

void TUnk_AA8F70::fn_7100AA8E90() {
    s_pitchFuncs[0][0] = fn_7100AAA3C0;
    s_pitchFuncs[0][1] = fn_7100AAA580;
    s_pitchFuncs[0][2] = fn_7100AAA820;
    s_pitchFuncs[0][3] = fn_7100AA9A80;
    s_pitchFuncs[0][4] = fn_7100AA9A80;
    s_pitchFuncs[0][5] = fn_7100AA9A80;
    s_pitchFuncs[1][0] = fn_7100AAB040;
    s_pitchFuncs[1][1] = fn_7100AAB4C0;
    s_pitchFuncs[1][2] = fn_7100AAB900;
    s_pitchFuncs[1][3] = fn_7100AAC3A0;
    s_pitchFuncs[1][4] = fn_7100AAC6C0;
    s_pitchFuncs[1][5] = fn_7100AACA80;
    s_pitchFuncs[2][0] = fn_7100AAD5A0;
    s_pitchFuncs[2][1] = fn_7100AAD7A0;
    s_pitchFuncs[2][2] = fn_7100AA9CA0;
    s_pitchFuncs[2][3] = fn_7100AADA20;
    s_pitchFuncs[2][4] = fn_7100AADC00;
    s_pitchFuncs[2][5] = fn_7100AAA040;
}

TUnk_AA8F70::TUnk_AA8F70() {
    m_fLastPitch = 0.0f;
    m_bAllocated = false;
    m_pfLastValues = 0;
    m_uInFrameOffset = 0;
    m_uOutFrameOffset = 0;
    m_fSampleRateConvertRatio = 1.0f;
    m_ePitchMode = 0;
    m_bFirstSetPitch = true;
    m_uFloatIndex = 0x10000;
    m_uCurrentFrameSkip = 0;
    m_uTargetFrameSkip = 0;
    m_uInterpolationRampCount = 0;
}

TUnk_AA8F70::~TUnk_AA8F70() {}

AkReal32 TUnk_AA8F70::fn_7100AA8F80() {
    return (AkReal32)m_uCurrentFrameSkip / 65536.0f / m_fSampleRateConvertRatio;
}

void TUnk_AA8F70::fn_7100AA9820(const AkChannelConfig& in_config, TUnk_ChannelIndexFunc in_pfnIndex) {
    for (AkUInt32 i = 0; i < in_config.uNumChannels; i++) {
        m_pChannelMap[i] = in_pfnIndex(in_config, i);
    }
}

AKRESULT TUnk_AA8F70::fn_7100AA98A0(AkAudioBuffer* io_pIn, AkAudioBuffer* io_pOut) {
    if (io_pIn->uValidFrames == 0) {
        return AK_NoMoreData;
    }
    AKRESULT eResult;
    do {
        eResult = s_pitchFuncs[m_ePitchMode][m_uDSPIndex](io_pIn, io_pOut, m_uRequestedFrames, this);
        if (m_ePitchMode == 2 && m_uInterpolationRampCount >= 1024) {
            m_ePitchMode = 1;
            m_uCurrentFrameSkip = m_uTargetFrameSkip;
        }
    } while (io_pIn->uValidFrames != 0 && io_pOut->uValidFrames < m_uRequestedFrames);
    return eResult;
}

void TUnk_AA8F70::fn_7100AA9960() {
    m_uInFrameOffset = 0;
    m_uOutFrameOffset = 0;
}

void TUnk_AA8F70::fn_7100AA9970() {
    if (m_bAllocated) {
        if (m_pfLastValues) {
            fn_710096C3B0(5, m_pfLastValues);
        }
        if (m_pChannelMap) {
            fn_710096C3B0(5, m_pChannelMap);
        }
    }
    fn_7100AA9960();
}

void TUnk_AA8F70::fn_7100AA99C0(AkReal32 in_fPitch) {
    if (!m_bFirstSetPitch && m_fLastPitch == in_fPitch) {
        return;
    }
    AkReal32 fSampleRateConvertRatio = m_fSampleRateConvertRatio;
    AkReal32 fFrameSkip = exp2f(in_fPitch * (1.0f / 1200.0f)) * 65536.0f * fSampleRateConvertRatio + 0.5f;
    m_fLastPitch = in_fPitch;
    m_bFirstSetPitch = false;
    AkUInt32 uFrameSkip = (AkUInt32)fFrameSkip;
    if (uFrameSkip <= 1) {
        uFrameSkip = 1;
    }
    if (fFrameSkip >= 2147483648.0f) {
        uFrameSkip = 0x7FFFFFFF;
    }
    m_uCurrentFrameSkip = uFrameSkip;
    m_uTargetFrameSkip = uFrameSkip;
    m_uInterpolationRampCount = 1024;
}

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

