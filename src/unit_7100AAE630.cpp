// TUnk_E5F058 (streamed source base): its own translation unit after TUnk_E5EF18's (unit_7100AA8E90): its destructor
// and slot 14 call TUnk_E5EF18's out of line (fn_7100AADE80, fn_7100AADEB0), which one file holding both classes
// inlines.
#include "unit_7100AA8E90.h"

#include <string.h>

#include "unit_710096A780.h"
#include "unit_71009CF7B0.h"

TUnk_E5F058::TUnk_E5F058(TUnk_E5BE80* in_pCtx)
    : TUnk_E5EF18(in_pCtx), m_pStream(0), m_pReadCursor(0), m_uBytesLeft(0), m_uReadOffset(0), m_uBlockOffset(0),
      m_uLoopStartOffset(0), m_uLoopEndOffset(0), m_uStreamLoopCount(m_uLoopCount), m_bEndReached(false),
      m_bSkipRelease(false), m_bFlag2(false), m_bPrefetch(false), m_bNotOwned(false), m_bMemoryStream(false),
      m_bLooped(false) {}

TUnk_E5F058::~TUnk_E5F058() {
    if (m_pAnalysis && !m_bNotOwned) {
        fn_710096C3B0(5, m_pAnalysis);
    }
    if (m_pStream) {
        fn_7100AADEB0();
    }
}

bool TUnk_E5F058::fn_7100AAE5D0() {
    return true;
}

bool TUnk_E5F058::fn_7100AAE5F0() {
    return m_pAnalysis && m_bNotOwned;
}

AKRESULT TUnk_E5F058::fn_7100AAEB90(AkUInt64 in_uOffset) {
    if (m_pStream->fn_7100B68860(in_uOffset, TUnk_MoveBegin) == AK_Success) {
        m_uBlockOffset = in_uOffset;
        return AK_Success;
    }
    return AK_Fail;
}

void TUnk_E5F058::fn_7100AADEB0() {
    if (m_pStream) {
        m_pStream->fn_7100B67BE0();
        m_pStream = 0;
    }
    TUnk_E5EF18::fn_7100AADEB0();
}

AKRESULT TUnk_E5F058::fn_7100AAEAD0(AkUInt8* in_pBuffer, AkUInt32 in_uBufferSize) {
    TUnk_AutoStmBufSettings bufSettings;
    bufSettings.m_bufferSize = 0;
    bufSettings.m_minBufferSize = 2048;
    bufSettings.m_blockSize = 0;
    return fn_7100AAE710(bufSettings);
}

AKRESULT TUnk_E5F058::fn_7100AAF170() {
    AkUInt32 uSourceOffset = fn_7100AAE370();
    if (fn_7100AAF4C0(uSourceOffset, m_uCurSample) != AK_Success) {
        return AK_Fail;
    }
    TUnk_E5BE80* pCtx = m_pCtx;
    pCtx->m_uFrameOffset = uSourceOffset - m_uCurSample;
    pCtx->m_eOffsetState = 0;
    pCtx->m_bOffsetsStale = false;
    return AK_Success;
}

AKRESULT TUnk_E5F058::fn_7100AAF6A0() {
    if (fn_7100AAF170() != AK_Success) {
        return AK_Fail;
    }
    if (m_bSkipRelease) {
        m_bSkipRelease = false;
    } else {
        m_pStream->fn_7100B68DB0();
    }
    m_uBytesLeft = 0;
    m_pReadCursor = 0;
    return AK_Success;
}

AKRESULT TUnk_E5F058::fn_7100AADEC0() {
    TUnk_E5EF18::fn_7100AADEC0();
    m_uStreamLoopCount = 1;
    if (m_bLooped) {
        if (m_bMemoryStream && m_pStream) {
            AkUInt64 uOffset = m_uLoopEndOffset;
            if (m_pStream->fn_7100B68860(uOffset, TUnk_MoveBegin) != AK_Success) {
                return AK_Fail;
            }
            m_uBlockOffset = uOffset;
            m_bEndReached = m_uLoopEndOffset == m_uDataOffset + m_uDataSize;
            m_bLooped = false;
        } else {
            m_uLoopCount = 2;
        }
    }
    if (m_pStream) {
        TUnk_AutoStmHeuristics heuristics;
        m_pStream->fn_7100B67FE0(heuristics);
        heuristics.m_loopEnd = 0;
        m_pStream->fn_7100B68040(heuristics);
    }
    return AK_Success;
}

AKRESULT TUnk_E5F058::fn_7100AAF760(const TUnk_AnalysisDataChunk& in_chunk) {
    if (m_bNotOwned) {
        m_pAnalysis = in_chunk.m_pData;
        return AK_Success;
    }
    m_pAnalysis = static_cast<TUnk_AnalysisData*>(fn_710096C370(5, in_chunk.m_uDataSize));
    if (!m_pAnalysis) {
        return AK_InsufficientMemory;
    }
    memcpy(m_pAnalysis, in_chunk.m_pData, in_chunk.m_uDataSize);
    return AK_Success;
}

AKRESULT TUnk_E5F058::fn_7100AAED30() {
    m_pReadCursor = 0;
    TUnk_AutoStmHeuristics heuristics;
    m_pStream->fn_7100B67FE0(heuristics);
    heuristics.m_priority = m_pCtx->m_fPriority;
    m_pStream->fn_7100B68040(heuristics);
    AkUInt8* pBuffer = 0;
    AkUInt32 uSize = 0;
    // the stream hands back an untyped buffer through void*& (the SDK's GetBuffer); read here as bytes
    AKRESULT eResult = m_pStream->fn_7100B68B70(reinterpret_cast<void*&>(pBuffer), uSize, g_bOfflineRendering);
    if (eResult == AK_DataReady || eResult == AK_NoMoreData) {
        m_bLooped = false;
        if (uSize == 0) {
            return AK_Fail;
        }
        m_uBytesLeft = uSize;
        eResult = fn_7100AAEE20(pBuffer, false);
        if (eResult == AK_Success) {
            eResult = AK_DataReady;
        }
    }
    return eResult;
}

AKRESULT TUnk_E5F058::fn_7100AAEE20(AkUInt8* in_pBuffer, bool in_bPrefetch) {
    m_pReadCursor = in_pBuffer;
    m_uReadOffset = m_uBlockOffset;
    m_uBlockOffset += m_uBytesLeft;
    m_bPrefetch = in_bPrefetch;
    AkUInt64 uEndOffset = m_uStreamLoopCount != 1 ? m_uLoopEndOffset : m_uDataOffset + m_uDataSize;
    if (uEndOffset <= m_uBlockOffset) {
        m_uBytesLeft += uEndOffset - m_uBlockOffset;
        if (m_uStreamLoopCount == 1) {
            m_bEndReached = true;
        } else {
            AkUInt64 uLoopStart = m_uLoopStartOffset;
            if (m_pStream->fn_7100B68860(uLoopStart, TUnk_MoveBegin) != AK_Success) {
                return AK_Fail;
            }
            m_uBlockOffset = uLoopStart;
            // An endless loop (count 0) stays endless.
            m_uStreamLoopCount = m_uStreamLoopCount > 0 ? m_uStreamLoopCount - 1 : 0;
            m_bLooped = true;
            if (m_uStreamLoopCount == 1) {
                TUnk_AutoStmHeuristics heuristics;
                m_pStream->fn_7100B67FE0(heuristics);
                heuristics.m_loopEnd = 0;
                m_pStream->fn_7100B68040(heuristics);
            }
        }
    }
    return AK_Success;
}

void TUnk_E5F058::fn_7100AAF5D0() {
    m_uStreamLoopCount = m_uLoopCount;
    TUnk_AutoStmHeuristics heuristics;
    m_pStream->fn_7100B67FE0(heuristics);
    fn_7100AAF680(m_uLoopCount != 1, heuristics);
    m_pStream->fn_7100B68040(heuristics);
    m_bEndReached = false;
    m_bLooped = false;
    m_bWaitBuffering = m_pCtx->m_bWaitBuffering;
}

AKRESULT TUnk_E5F058::fn_7100AAF4C0(AkUInt32 in_uSourceOffset, AkUInt32& out_uOffset) {
    if (in_uSourceOffset >= m_uTotalSamples) {
        return AK_Fail;
    }
    AkUInt64 uStreamOffset;
    if (fn_7100993200(in_uSourceOffset, out_uOffset, uStreamOffset) != AK_Success) {
        return AK_Fail;
    }
    if (fn_7100AAEB90(uStreamOffset) != AK_Success) {
        return AK_Fail;
    }
    fn_7100AAF5D0();
    return AK_Success;
}

void TUnk_E5F058::fn_7100AAF680(bool in_bLooping, TUnk_AutoStmHeuristics& out_heuristics) {
    if (in_bLooping) {
        out_heuristics.m_loopStart = m_uLoopStartOffset;
        out_heuristics.m_loopEnd = m_uLoopEndOffset;
    } else {
        out_heuristics.m_loopStart = 0;
        out_heuristics.m_loopEnd = 0;
    }
}

TUnk_AAF810::TUnk_AAF810() : m_pFilter(0) {}

TUnk_AAF810::~TUnk_AAF810() {}

AKRESULT TUnk_AAF810::fn_7100AAF820(AkChannelConfig in_config) {
    m_config = in_config;
    m_paramsB.Reset();
    m_paramsA.Reset();
    m_pFilter = TUnk_BiquadPair::Create(in_config.uNumChannels);
    if (!m_pFilter) {
        fn_7100AAF8E0();
        return AK_Fail;
    }
    return AK_Success;
}

void TUnk_AAF810::fn_7100AAF8E0() {
    fn_710096C3B0(6, m_pFilter);
    m_pFilter = 0;
}

void TUnk_AAF810::fn_7100AAF910(TUnk_AAF810& in_other) {
    fn_7100AAF8E0();
    m_pFilter = in_other.m_pFilter;
    in_other.m_pFilter = 0;
    m_paramsA = in_other.m_paramsA;
    m_paramsB = in_other.m_paramsB;
    m_config = in_other.m_config;
}

AKRESULT TUnk_AAF810::fn_7100AAF980(AkChannelConfig in_config) {
    fn_7100AAF8E0();
    return fn_7100AAF820(in_config);
}

TUnk_E5F1C0::TUnk_E5F1C0()
    : m_pBlock(0), m_uBlockFill(0), m_pDecoded(0), m_uDecodedSize(0), m_uBlockAlign(0), m_uBlockSamples(0),
      m_uFormatTag(0), m_uLoopEndPad(0), m_uLoopStartPad(0), m_uTrailSamples(0) {}

void TUnk_E5F1C0::fn_7100990E60() {
    freeBuffer(m_pBlock, m_uBlockFill);
    freeBuffer(m_pDecoded, m_uDecodedSize);
}

void TUnk_E5F1C0::fn_7100991E70(TUnk_A867D0* io_pStream) {}

AKRESULT TUnk_E5F1C0::fn_71009910C0(AkUInt32 in_uSample, TUnk_CodecSeekPos* out_pPos) {
    out_pPos->m_uSample = in_uSample / m_uBlockSamples * m_uBlockSamples;
    out_pPos->m_uFileOffset = in_uSample / m_uBlockSamples * m_uBlockAlign;
    return AK_Success;
}

SourceCodecResult TUnk_E5F1C0::fn_7100991170(TUnk_A867D0* io_pStream, TUnk_CodecSeekPos* in_pPos,
                                             AkUInt32 in_uLength, AkUInt16 in_uLoopCount) {
    freeBuffer(m_pBlock, m_uBlockFill);
    return AK_Success;
}

void TUnk_E5F1C0::fn_7100991E80() {
    freeBuffer(m_pBlock, m_uBlockFill);
    freeBuffer(m_pDecoded, m_uDecodedSize);
}

bool TUnk_E5F1C0::fn_7100991E50() { return true; }

bool TUnk_E5F1C0::fn_7100991E60() { return true; }

AKRESULT TUnk_E5F1C0::fn_7100991F00() { return AK_Success; }

void TUnk_E5F1C0::fn_71009912D0(TUnk_A86010* io_pPosition) {}

AKRESULT TUnk_E5F1C0::fn_7100991F10(SourceCodec* in_pOther) { return AK_Success; }
