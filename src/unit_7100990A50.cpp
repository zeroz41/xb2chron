#include "unit_7100990A50.h"
#include "unit_71009AF7A0.h"
#include "unit_710096A780.h"
#include "unit_7100993CA0.h"
#include "unit_7100979E10.h"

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


SourceCodecResult TUnk_E56D98::fn_71009911F0() {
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
    m_packet.Release();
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
    m_uCurFrame = uFrame;
    return AK_Success;
}

SourceCodecResult TUnk_E56D98::fn_7100990EE0(TUnk_A867D0* io_pStream, AkUInt16 in_uMaxFrames,
                                             TUnk_A84D60Output* io_pOutput) {
    for (;;) {
        SourceCodecResult result = fn_7100990F30(io_pStream, io_pOutput);
        if (result.m_eResult != AK_DataNeeded) {
            return result;
        }
    }
}

// The float output writer fn_71009952C0 calls for TUnk_E56D98: libopus's opus_copy_channel_out_float form, dropping
// the first *user_data samples of each channel (TUnk_E56D98::m_uSkip), packed at dst_channel * frame_size (inferred).
// Static: the decoder's call takes its address without the GOT.
static void fn_71009914E0(void* dst, int dst_stride, int dst_channel, const opus_val16* src, int src_stride,
                          int frame_size, void* user_data) {
    const AkInt32 iSkip = *static_cast<AkInt32*>(user_data);
    float* pDst = static_cast<float*>(dst);
    if (src) {
        for (AkInt32 i = iSkip; i < frame_size; i++) {
            pDst[(AkUInt32)(frame_size * dst_channel + i - iSkip)] = src[i * src_stride];
        }
    } else {
        for (AkInt32 i = iSkip; i < frame_size; i++) {
            pDst[(AkUInt32)(frame_size * dst_channel + i - iSkip)] = 0;
        }
    }
}

// Not identical (2 words: the failure block sets the answer's two halves in the other order; sweep: no gain). Kept as
// the only caller of the static fn_71009914E0 above (identical), which is emitted only with it.
SourceCodecResult TUnk_E56D98::fn_7100990F30(TUnk_A867D0* io_pStream, TUnk_A84D60Output* io_pOutput) {
    AkUInt8* pPacket = 0;
    AkUInt32 uPacketSize = 0;
    m_packet.m_uSize = m_block.fn_7100A863A0(m_uCurFrame);
    AKRESULT eResult = m_packet.fn_71009912E0(io_pStream, &pPacket, &uPacketSize);
    if (eResult != AK_DataReady) {
        return eResult;
    }
    m_uCurFrame++;
    AkInt32 iSamples = fn_71009952C0(m_pDecoder, pPacket, uPacketSize, m_buffer.pData, fn_71009914E0,
                                     m_uSamplesPerFrame, 0, 0, &m_uSkip);
    if (iSamples < 0) {
        return SourceCodecResult(AK_Fail, 0x42);
    }
    m_packet.Release();
    AkUInt32 uSamples = iSamples;
    AkUInt32 uSkipped = AkMin(uSamples, m_uSkip);
    m_uSkip -= uSkipped;
    if (uSamples <= m_uSkip + uSkipped) {
        return AK_DataNeeded;
    }
    AkUInt32 uFrames = uSamples - uSkipped;
    AkUInt32 uEnd = m_position.m_uBlockCount == 1 ? m_position.m_uTotalSamples : m_position.m_uLoopEnd + 1;
    if (m_position.m_uCurSample + uFrames > uEnd) {
        uFrames = uEnd - m_position.m_uCurSample;
    }
    io_pOutput->SetFrames(m_buffer.pData, uSamples, uFrames);
    bool bLooped;
    m_position.fn_7100A86090(uFrames, bLooped);
    if (bLooped == true) {
        m_uSkip = m_uFrameSkip;
        m_uCurFrame = m_uFrame;
        eResult = fn_71009911F0().m_eResult;
        if (eResult != AK_Success) {
            return eResult;
        }
    }
    return AK_DataReady;
}

SourceCodecResult TUnk_E56D98::fn_7100991170(TUnk_A867D0* io_pStream, TUnk_CodecSeekPos* in_pPos, AkUInt32 in_uLength,
                                             AkUInt16 in_uLoopCount) {
    m_packet.Release();
    m_position.m_uCurSample = in_pPos->m_uSample;
    m_position.m_uBlockCount = in_uLoopCount;
    m_uSkip = in_pPos->m_uSkip;
    return fn_71009911F0();
}

void TUnk_E56D98::fn_7100991E80() {
    m_packet.Release();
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

int TUnk_E56E60::fn_7100992F60(TUnk_E56E60* in_pStream, opus_int64 in_offset, int in_whence) {
    if (in_offset == 0 && in_whence == SEEK_CUR) {
        return in_pStream->m_uReadOffset;
    }
    return in_pStream->fn_71009934D0(in_offset, in_whence);
}

AKRESULT TUnk_E56E60::fn_7100AAE600(bool in_bEnd) {
    if (m_uLoopCount != 1 && !in_bEnd) {
        m_uPendingSeek = m_uLoopStart;
        SeekPending();
    }
    return TUnk_E5F058::fn_7100AAE600(in_bEnd);
}

AKRESULT TUnk_E56E60::fn_7100AAF4C0(AkUInt32 in_uSourceOffset, AkUInt32& out_uOffset) {
    AkUInt32 uOffset = AkMin(m_uTotalSamples, in_uSourceOffset);
    out_uOffset = uOffset;
    if (in_uSourceOffset >= m_uTotalSamples) {
        return AK_NoMoreData;
    }
    m_uPendingSeek = uOffset;
    m_uStreamLoopCount = m_uLoopCount;
    if (m_bNotReady) {
        return AK_Success;
    }
    m_pStream->fn_7100B68600();
    return SeekPending();
}

AkReal32 TUnk_E5FD28::fn_7100993B60() {
    // slot 1 of the voice's parameter values (inferred the pitch: the resampler takes it)
    return m_pCtx->m_params.m_fValues[1];
}
