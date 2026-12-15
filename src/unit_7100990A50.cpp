#include "unit_7100990A50.h"
#include "unit_71009AF7A0.h"
#include "unit_710096A780.h"
#include "unit_7100993CA0.h"

TUnk_E56E60::TUnk_E56E60(TUnk_E5BE80* in_pCtx)
    : TUnk_E5F058(in_pCtx), m_pHandle(0), m_uPendingSeek(-1), m_uDataStart(0), m_bNotReady(true), m_pBuffer(0),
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

// The Opus channel mappings for mapping family 1 (lbl_7100E8FFE8, .data; libopus's vorbis_mappings, the name is
// inferred).
static AkUInt8 s_vorbisMappings[8][8] = {
    {0}, {0, 1}, {0, 2, 1}, {0, 1, 2, 3}, {0, 4, 1, 2, 3}, {0, 4, 1, 2, 3, 5}, {0, 6, 1, 2, 3, 4, 5}, {0, 6, 1, 2, 3, 4, 5, 7},
};


AKRESULT TUnk_E56D98::fn_71009911F0() {
    // The mapping shares its stack slot with the configuration's copy (declared first, as in the original frame).
    AkUInt8 mapping[256];
    StreamLayout layout;
    {
        AkChannelConfig config = m_buffer.channelConfig;
        fn_7100993D60(config, &layout.uMappingFamily, &layout.uCoupled);
        layout.iStreams = config.uNumChannels - layout.uCoupled;
    }
    AkUInt32 uNumChannels = m_buffer.channelConfig.uNumChannels;
    fn_7100993E40(uNumChannels, m_uMappingFamily == 1 ? s_vorbisMappings[uNumChannels - 1] : 0, mapping);
    if (fn_7100994F60(m_pDecoder, m_uSampleRate, m_buffer.channelConfig.uNumChannels, layout.iStreams, layout.uCoupled, mapping) == 0) {
        return AK_Success;
    }
    if (m_pDecoder) {
        fn_710096C3B0(5, m_pDecoder);
        m_pDecoder = 0;
    }
    if (m_buffer.pData) {
        m_buffer.fn_7100A04380();
    }
    return AK_Fail;
}

void TUnk_E56D98::fn_7100990E60() {
    if (m_bOwnsData == true && m_pData) {
        fn_710096C3B0(5, m_pData);
        m_bOwnsData = false;
    }
    m_pData = 0;
    m_pDataCursor = 0;
    if (m_pDecoder) {
        fn_710096C3B0(5, m_pDecoder);
        m_pDecoder = 0;
    }
    if (m_buffer.pData) {
        m_buffer.fn_7100A04380();
    }
    m_block.fn_7100A86360();
}

AKRESULT TUnk_E56D98::fn_71009910C0(AkUInt32 in_uSample, TUnk_CodecSeekPos* out_pPos) {
    AkUInt32 uSample = m_uPreSkip + in_uSample;
    AkUInt32 uFrame = uSample / m_uSamplesPerFrame;
    AkUInt32 uSkip = uSample - uFrame * m_uSamplesPerFrame;
    // 80 ms of pre-roll.
    if (uSample >= m_uSamplesPerFrame) {
        AkUInt32 uPreRoll = (AkUInt32)((AkReal32)(m_uSampleRate * 80) * 0.001f);
        while (uSkip < uPreRoll && uFrame > 0) {
            uSkip += m_uSamplesPerFrame;
            --uFrame;
        }
    }
    out_pPos->m_uSample = in_uSample;
    out_pPos->m_uFileOffset = m_block.fn_7100A863C0(uFrame);
    out_pPos->m_uSkip = uSkip;
    m_uSkipDone = uFrame;
    return AK_Success;
}

void TUnk_E56D98::fn_7100991E80() {
    if (m_bOwnsData == true && m_pData) {
        fn_710096C3B0(5, m_pData);
        m_bOwnsData = false;
    }
    m_pData = 0;
    m_pDataCursor = 0;
    if (m_pDecoder) {
        fn_710096C3B0(5, m_pDecoder);
        m_pDecoder = 0;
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

void TUnk_E56E60::fn_7100AAE5B0(AkUInt32 in_eBehavior) {
    TUnk_E5F058::fn_7100AAE5B0(in_eBehavior);
    if (in_eBehavior < 2) {
        fn_71009B3750(m_pHandle);
        fn_7100994350(&m_pHandle->oy);
        if (m_pBuffer) {
            fn_710096C3B0(5, m_pBuffer);
            m_pBuffer = 0;
            m_uBufferSize = 0;
        }
    }
    m_bNotReady = true;
}

AKRESULT TUnk_E56E60::fn_7100AAEE20(AkUInt8* in_pBuffer, bool in_bPrefetch) {
    m_pReadCursor = in_pBuffer;
    m_uReadOffset = m_uBlockOffset;
    m_uBlockOffset += m_uBytesLeft;
    m_bPrefetch = in_bPrefetch;
    if (m_uBlockOffset >= m_uDataOffset + m_uDataSize) {
        m_bEndReached = true;
    }
    return AK_Success;
}
