// Wwise (Audiokinetic) 2024.1 Vorbis code with no symbols: the file codec and the table of shared decoder setups
// (see unit_7100B6BF80.h; the names are not the original's).
#include "unit_7100B6BF80.h"

TUnk_E61830::TUnk_E61830()
    : m_state(), m_pPacketBuffer(0), m_uPacketBufferSize(0), m_uTotalFrames(0), m_uLoopsLeft(1),
      m_bOwnsMedia(false) {}

void TUnk_E61830::fn_7100990E60() {
    if (m_state.m_iDecoderStage >= 3) {
        m_state.m_dsp.fn_7100B6F070();
    }
    if (m_state.m_pSeekTable) {
        fn_710096C3B0(5, m_state.m_pSeekTable);
        m_state.m_pSeekTable = 0;
    }
    freeBuffers();
    if (m_state.m_dsp.m_pEntry) {
        g_vorbisEntries.fn_7100B6D020(&m_state);
    }
}

void TUnk_E61830::fn_7100991E70(TUnk_A867D0* io_pStream) {
    m_state.m_uPending = 0;
}

void TUnk_E61830::fn_7100991E80() {
    m_state.m_dsp.fn_7100B6F070();
    freeBuffers();
}

SourceCodecResult TUnk_E61830::fn_7100991170(TUnk_A867D0* io_pStream, TUnk_CodecSeekPos* in_pPos, AkUInt32 in_uLength,
                                             AkUInt16 in_uLoopCount) {
    freeMedia();
    m_uLoopsLeft = in_uLoopCount;
    m_state.m_dsp.fn_7100B6EEA0(in_pPos->m_uSkip,
                                in_uLoopCount == 1 ? m_state.m_uLoopCountInit : m_state.m_uLoopEndExtra);
    m_state.m_iDecoderStage = 3;
    return AK_Success;
}

void TUnk_E61830::fn_71009912D0(TUnk_A86010* io_pPosition) {
    m_uLoopsLeft = io_pPosition->m_uBlockCount;
    if (m_uLoopsLeft == 1) {
        m_state.m_dsp.m_uLoopCountCopy = m_state.m_uLoopCountInit;
    }
}

bool TUnk_E61830::fn_7100991E60() {
    return true;
}

AKRESULT TUnk_E61830::fn_7100991F10(SourceCodec* in_pOther) {
    return AK_Success;
}

TUnk_1CEA20 g_vorbisEntries;
