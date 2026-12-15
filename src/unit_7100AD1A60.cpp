#include "unit_7100AD1A60.h"
#include "unit_71009CF7B0.h"  // g_bOfflineRendering

#include <math.h>
#include <string.h>

// lbl_71011CBFE0 (proposed name).
HwOpusDecoderPool g_hwOpusPool;

void fn_7100AD26C0() {
    g_hwOpusPool.m_codecs.Term();
    if (g_hwOpusPool.IsInitialized()) {
        nn::codec::ExecuteHardwareOpusDecoderDecoding(&g_hwOpusPool.m_managers[0]);
        nn::codec::ExecuteHardwareOpusDecoderDecoding(&g_hwOpusPool.m_managers[1]);
        for (AkUInt32 i = 0; i < 200; ++i) {
            if (nn::codec::GetHardwareOpusDecoderExecutingDecodeRequestCount(&g_hwOpusPool.m_decoders[i]) > 0) {
                while (nn::codec::GetHardwareOpusDecoderExecutingDecodeRequestCount(&g_hwOpusPool.m_decoders[i]) > 0) {
                    nn::os::SleepThread(nn::TimeSpan::FromMicroSeconds(100));
                }
            }
        }
        fn_7100AD1A80();
        for (AkUInt32 i = 0; i < 200; ++i) {
            nn::codec::FinalizeHardwareOpusDecoder(&g_hwOpusPool.m_decoders[i]);
        }
        memset(g_hwOpusPool.m_decoders, 0, sizeof(g_hwOpusPool.m_decoders));
        nn::codec::FinalizeHardwareOpusDecoderManager(&g_hwOpusPool.m_managers[0]);
        nn::codec::FinalizeHardwareOpusDecoderManager(&g_hwOpusPool.m_managers[1]);
        nn::os::DestroySystemEvent(&g_hwOpusPool.m_events[0]);
        nn::os::DestroySystemEvent(&g_hwOpusPool.m_events[1]);
    }
    if (g_hwOpusPool.m_pWorkBuffers[0]) {
        fn_710096C3B0(5, g_hwOpusPool.m_pWorkBuffers[0]);
        g_hwOpusPool.m_pWorkBuffers[0] = 0;
    }
    if (g_hwOpusPool.m_pWorkBuffers[1]) {
        fn_710096C3B0(5, g_hwOpusPool.m_pWorkBuffers[1]);
        g_hwOpusPool.m_pWorkBuffers[1] = 0;
    }
}

void fn_7100AD2810() {
    if (!g_hwOpusPool.IsInitialized()) {
        return;
    }
    AkInt32 iFreeMono = nn::codec::GetHardwareOpusDecoderManagerFreeIoBufferCount(&g_hwOpusPool.m_managers[0]);
    AkInt32 iFreeStereo = nn::codec::GetHardwareOpusDecoderManagerFreeIoBufferCount(&g_hwOpusPool.m_managers[1]);
    AkUInt32 uRequests = g_hwOpusPool.m_uIoRequests;
    AkUInt32 uLastFree = g_hwOpusPool.m_uFreeIoBuffers;
    AkUInt32 uFree = iFreeMono + iFreeStereo * 2;
    g_hwOpusPool.m_uIoRequests = 0;
    g_hwOpusPool.m_uFreeIoBuffers = uFree;
    g_hwOpusPool.m_uIoBudget = uRequests - uLastFree + uFree;
    nn::codec::ExecuteHardwareOpusDecoderDecoding(&g_hwOpusPool.m_managers[0]);
    nn::codec::ExecuteHardwareOpusDecoderDecoding(&g_hwOpusPool.m_managers[1]);
    fn_7100AD1A80();
}

void TUnk_E60378::fn_7100990E60() {
    g_hwOpusPool.m_codecs.Remove(this);
    fn_7100AD2D00();
    m_block.fn_7100A86360();
}

void TUnk_E60378::fn_7100AD2D00() {
    fn_7100AD1FF0(m_decoderIds);
    fn_7100AD1FF0(m_nextDecoderIds);
    for (AkUInt32 i = 0; i < 5; ++i) {
        m_decoderIds[i] = -1;
        m_nextDecoderIds[i] = -1;
    }
    if (m_pPcm) {
        fn_710096C3B0(5, m_pPcm);
        m_pPcm = 0;
    }
    if (m_pNextPcm) {
        fn_710096C3B0(5, m_pNextPcm);
        m_pNextPcm = 0;
    }
    if (m_pSamples) {
        fn_710096C3B0(5, m_pSamples);
        m_pSamples = 0;
    }
    if (m_bOwnsData == true && m_pData) {
        fn_710096C3B0(5, m_pData);
        m_bOwnsData = false;
    }
    m_pData = 0;
    m_pDataCursor = 0;
}

void TUnk_E60378::fn_7100991E80() {
    fn_7100AD2D00();
}

AKRESULT TUnk_E60378::fn_7100991F00() {
    m_pPcm = static_cast<AkInt16*>(
        fn_710096C370(5, m_channelConfig.uNumChannels * g_hwOpusPool.m_iBufferedFrames * sizeof(AkInt16) * 960));
    if (!m_pPcm) {
        return AK_InsufficientMemory;
    }
    m_pSamples = static_cast<AkReal32*>(fn_710096C370(5, m_channelConfig.uNumChannels * 960 * sizeof(AkReal32)));
    if (!m_pSamples) {
        return AK_InsufficientMemory;
    }
    AkInt32 iNumStreams = fn_7100AD1CE0(m_channelConfig, m_decoderIds);
    if (iNumStreams < 1) {
        return AK_Fail;
    }
    m_uDecodeState = 0;
    m_iWriteFrame = 0;
    m_iBufferedFrames = 0;
    m_uNumStreams = iNumStreams;
    m_uNumCoupled = m_channelConfig.uNumChannels - iNumStreams;
    return AK_Success;
}

AKRESULT TUnk_E60378::fn_71009910C0(AkUInt32 in_uSample, TUnk_CodecSeekPos* out_pPos) {
    AkUInt32 uSample = m_uPreSkip + in_uSample;
    AkUInt32 uFrame = uSample / 960;
    AkUInt32 uSkip = uSample - uFrame * 960;
    // Up to 4 frames (3840 samples) of pre-roll.
    while (uFrame > 0 && uSkip < 3840) {
        --uFrame;
        uSkip += 960;
    }
    out_pPos->m_uSample = in_uSample;
    out_pPos->m_uFileOffset = m_block.fn_7100A863C0(uFrame);
    out_pPos->m_uSkip = uSkip;
    m_uFrame = uFrame;
    return AK_Success;
}

void fn_7100AD3FE0() {
    if (g_hwOpusPool.IsInitialized()) {
        AkUInt32 uCount = g_hwOpusPool.m_codecs.m_uLength;
        for (AkUInt32 i = 0; i < uCount; ++i) {
            g_hwOpusPool.m_codecs.m_pItems[i]->fn_7100AD3360();
        }
    }
}


// Empty (no caller, no reference: the slot the file's first function leaves; the name is not the original's).
void fn_7100AD1A60() {}

// Whether the decoder has no request left once its decoded data is dequeued (fn_7100AD1A80 resets it then).
static inline bool fn_drainIdle(nn::codec::HardwareOpusDecoderType* in_pDecoder) {
    if (nn::codec::GetHardwareOpusDecoderWaitingDecodeRequestCount(in_pDecoder) > 0 ||
        nn::codec::GetHardwareOpusDecoderExecutingDecodeRequestCount(in_pDecoder) > 0) {
        return false;
    }
    while (nn::codec::GetHardwareOpusDecoderCompletedDecodeRequestCount(in_pDecoder) != 0) {
        AkInt16 aPcm[960 * 2];
        int iSamples;
        if (nn::codec::DequeuePcmInterleavedDataFromHardwareOpusDecoder(in_pDecoder, &iSamples, aPcm, sizeof(aPcm))
                .IsFailure() ||
            iSamples != 960) {
            return false;
        }
    }
    return true;
}

void fn_7100AD1A80() {
    AkUInt32 uIndex;
    for (HwOpusDecoderBits::Iterator it(g_hwOpusPool.m_resetMono); it.Next(uIndex);) {
        nn::codec::HardwareOpusDecoderType* pDecoder = &g_hwOpusPool.m_decoders[(AkInt16)uIndex];
        if (fn_drainIdle(pDecoder)) {
            nn::codec::ResetHardwareOpusDecoder(pDecoder);
            g_hwOpusPool.m_freeMono.Set(uIndex);
            g_hwOpusPool.m_resetMono.Unset(uIndex);
        }
    }
    for (HwOpusDecoderBits::Iterator it(g_hwOpusPool.m_resetStereo); it.Next(uIndex);) {
        nn::codec::HardwareOpusDecoderType* pDecoder = &g_hwOpusPool.m_decoders[(AkInt16)(uIndex + 128)];
        if (fn_drainIdle(pDecoder)) {
            nn::codec::ResetHardwareOpusDecoder(pDecoder);
            g_hwOpusPool.m_freeStereo.Set(uIndex);
            g_hwOpusPool.m_resetStereo.Unset(uIndex);
        }
    }
}




// Waits until the decoder has no decode request executing.
static void fn_waitDecoder(AkInt16 in_iId) {
    if (in_iId >= 0) {
        nn::codec::HardwareOpusDecoderType* pDecoder = &g_hwOpusPool.m_decoders[in_iId];
        if (nn::codec::GetHardwareOpusDecoderExecutingDecodeRequestCount(pDecoder) > 0) {
            while (nn::codec::GetHardwareOpusDecoderExecutingDecodeRequestCount(pDecoder) > 0) {
                nn::os::SleepThread(nn::TimeSpan::FromMicroSeconds(100));
            }
        }
    }
}

SourceCodecResult TUnk_E60378::fn_7100AD3360() {
    if (m_decoderIds[0] >= 0) {
        if ((g_hwOpusPool.m_bPostProcess || g_bOfflineRendering == true) && m_uNumStreams) {
            for (AkUInt32 i = 0; i < m_uNumStreams; ++i) {
                fn_waitDecoder(m_decoderIds[i]);
                fn_waitDecoder(m_nextDecoderIds[i]);
            }
        }
        SourceCodecResult result = fn_7100AD3140(m_decoderIds, m_pPcm, &m_iWriteFrame, &m_iBufferedFrames,
                                                 &m_uDecodeFrame, m_uNumFrames, &m_uSkip);
        if (result.m_eResult != AK_Success) {
            return result;
        }
        if (m_nextDecoderIds[0] >= 0) {
            result = fn_7100AD3140(m_nextDecoderIds, m_pNextPcm, &m_iNextWriteFrame, &m_iNextBufferedFrames,
                                   &m_uNextDecodeFrame, m_uNextNumFrames, &m_uNextSkip);
            if (result.m_eResult == AK_Success) {
                return AK_Success;
            }
            return result;
        }
    }
    return AK_Success;
}
