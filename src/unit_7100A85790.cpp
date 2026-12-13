#include "unit_7100A85790.h"

#include "AK/SoundEngine/unit_7100B66060.h"  // TUnk_E61678

TUnk_E5E2A0::TUnk_E5E2A0()
    : m_pWork(0), m_pBuffer(0), m_uBufferSize(0), m_uBytesConsumed(0), m_uBlockAlign(0), m_bInt16(false) {}

void TUnk_E5E2A0::fn_7100990E60() { freeBuffers(); }

void TUnk_E5E2A0::fn_7100991E70(TUnk_A867D0* io_pStream) {
    AkUInt32 uConsumed = m_uBytesConsumed;
    io_pStream->m_pReadCursor += uConsumed;
    io_pStream->m_uBytesLeft -= uConsumed;
    io_pStream->m_uReadOffset += uConsumed;
    m_uBytesConsumed = 0;
    if (io_pStream->m_uBytesLeft == 0) {
        if (io_pStream->m_uBufferState == 2) {
            io_pStream->m_uBufferState = 3;
        } else if (io_pStream->m_pStream) {
            io_pStream->m_pStream->fn_7100B68DB0();
        }
    }
}

void TUnk_E5E2A0::fn_7100991E80() { freeBuffers(); }

AKRESULT TUnk_E5E2A0::fn_71009910C0(AkUInt32 in_uSample, TUnk_CodecSeekPos* out_pPos) {
    out_pPos->m_uSample = in_uSample;
    out_pPos->m_uFileOffset = m_uBlockAlign * in_uSample;
    return AK_Success;
}

AKRESULT TUnk_E5E2A0::fn_7100991170() {
    m_uBytesConsumed = 0;
    freeBuffers();
    return AK_Success;
}

bool TUnk_E5E2A0::fn_7100991E50() { return true; }

bool TUnk_E5E2A0::fn_7100991E60() { return true; }

AKRESULT TUnk_E5E2A0::fn_7100991F00() { return AK_Success; }

void TUnk_E5E2A0::fn_71009912D0(TUnk_A86010* io_pPosition) {}

AKRESULT TUnk_E5E2A0::fn_7100991F10(SourceCodec* in_pOther) { return AK_Success; }

TUnk_BufferPosInfo TUnk_A86010::fn_7100A86070(AkReal32 in_fRate) {
    TUnk_BufferPosInfo info;
    info.m_uStartPos = m_uCurSample;
    info.m_fLastRate = in_fRate;
    info.m_uFileEnd = m_uTotalSamples;
    info.m_uSampleRate = m_uSampleRate;
    return info;
}

AKRESULT TUnk_A86010::fn_7100A86090(AkUInt32 in_uFrames, bool& out_bLooped) {
    out_bLooped = false;
    m_uCurSample += in_uFrames;
    AKRESULT eResult = in_uFrames != 0 ? AK_DataReady : AK_NoDataReady;
    if (m_uBlockCount != 1) {
        if (m_uCurSample > m_uLoopEnd) {
            m_uCurSample = m_uLoopStart;
            if (m_uBlockCount != 0) {
                m_uBlockCount--;
            }
            out_bLooped = true;
        }
    } else if (m_uCurSample >= m_uTotalSamples) {
        eResult = AK_NoMoreData;
    }
    return eResult;
}
