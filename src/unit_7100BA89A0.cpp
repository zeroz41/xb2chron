// The decompressor's Huffman literal decoder (zstd 1.4.4's huf_decompress.c, inferred; unit_7100BA89A0.h).
#include "unit_7100BA89A0.h"

#include <string.h>

// zstd's ERR_isError (inferred): the last 120 size_t values are error codes
static inline unsigned isErrorCode(size_t in_code) {
    return in_code > (size_t)-120;
}

// zstd's HUF_getDTableDesc (inferred)
static inline TUnk_ZstdHufDTableDesc getDTableDesc(const TUnk_ZstdHufDTable* in_pDTable) {
    TUnk_ZstdHufDTableDesc dtd;
    memcpy(&dtd, in_pDTable, sizeof(dtd));
    return dtd;
}

// The costs per compression ratio (in sixteenths) of the single-, double- and quad-symbol decoders (zstd 1.4.4's
// algoTime values, lbl_7100C5AC80)
static const TUnk_ZstdHufAlgoTime s_algoTime[16][3] = {
    {{0, 0}, {1, 1}, {2, 2}},
    {{0, 0}, {1, 1}, {2, 2}},
    {{38, 130}, {1313, 74}, {2151, 38}},
    {{448, 128}, {1353, 74}, {2238, 41}},
    {{556, 128}, {1353, 74}, {2238, 47}},
    {{714, 128}, {1418, 74}, {2436, 53}},
    {{883, 128}, {1437, 74}, {2464, 61}},
    {{897, 128}, {1515, 75}, {2622, 68}},
    {{926, 128}, {1613, 75}, {2730, 75}},
    {{947, 128}, {1729, 77}, {3359, 77}},
    {{1107, 128}, {2083, 81}, {4006, 84}},
    {{1177, 128}, {2379, 87}, {4785, 88}},
    {{1242, 128}, {2415, 93}, {5155, 84}},
    {{1349, 128}, {2644, 106}, {5260, 106}},
    {{1455, 128}, {2422, 124}, {4174, 124}},
    {{722, 128}, {1891, 145}, {1936, 146}},
};

// zstd's HUF_selectDecoder (inferred; inline at its only use): 1 when the double-symbol decoder is expected faster
static inline unsigned int selectDecoder(size_t in_dstSize, size_t in_srcSize) {
    unsigned int Q = (in_srcSize >= in_dstSize) ? 15 : (unsigned int)(in_srcSize * 16 / in_dstSize);
    unsigned int D256 = (unsigned int)(in_dstSize >> 8);
    unsigned int DTime0 = s_algoTime[Q][0].m_tableTime + (s_algoTime[Q][0].m_decode256Time * D256);
    unsigned int DTime1 = s_algoTime[Q][1].m_tableTime + (s_algoTime[Q][1].m_decode256Time * D256);
    DTime1 += DTime1 >> 3;
    return DTime1 < DTime0;
}

// zstd's BIT_lookBitsFast (inferred): the next in_nbBits bits, in_nbBits >= 1
static inline size_t lookBitsFast(const TUnk_ZstdBitDStream* in_pBitD, unsigned int in_nbBits) {
    unsigned int const regMask = sizeof(in_pBitD->m_bitContainer) * 8 - 1;
    return (in_pBitD->m_bitContainer << (in_pBitD->m_bitsConsumed & regMask)) >> (((regMask + 1) - in_nbBits) & regMask);
}

// zstd's BIT_skipBits (inferred)
static inline void skipBits(TUnk_ZstdBitDStream* io_pBitD, unsigned int in_nbBits) {
    io_pBitD->m_bitsConsumed += in_nbBits;
}

// zstd's BIT_endOfDStream (inferred): 1 when every bit was read
static inline unsigned int endOfDStream(const TUnk_ZstdBitDStream* in_pBitD) {
    return ((in_pBitD->m_pPtr == in_pBitD->m_pStart) &&
            (in_pBitD->m_bitsConsumed == sizeof(in_pBitD->m_bitContainer) * 8));
}

// zstd's HUF_decodeSymbolX2 (inferred)
static inline __attribute__((always_inline)) unsigned int decodeSymbolX2(void* op, TUnk_ZstdBitDStream* DStream,
                                                                         const TUnk_ZstdHufDEltX2* dt,
                                                                         const unsigned int dtLog) {
    size_t const val = lookBitsFast(DStream, dtLog);  // note : dtLog >= 1
    memcpy(op, dt + val, 2);
    skipBits(DStream, dt[val].m_nbBits);
    return dt[val].m_length;
}

// zstd's HUF_decodeLastSymbolX2 (inferred)
static inline __attribute__((always_inline)) unsigned int decodeLastSymbolX2(void* op, TUnk_ZstdBitDStream* DStream,
                                                                             const TUnk_ZstdHufDEltX2* dt,
                                                                             const unsigned int dtLog) {
    size_t const val = lookBitsFast(DStream, dtLog);  // note : dtLog >= 1
    memcpy(op, dt + val, 1);
    if (dt[val].m_length == 1)
        skipBits(DStream, dt[val].m_nbBits);
    else {
        if (DStream->m_bitsConsumed < (sizeof(DStream->m_bitContainer) * 8)) {
            skipBits(DStream, dt[val].m_nbBits);
            if (DStream->m_bitsConsumed > (sizeof(DStream->m_bitContainer) * 8))
                // ugly hack; works only because it's the last symbol
                DStream->m_bitsConsumed = (sizeof(DStream->m_bitContainer) * 8);
        }
    }
    return 1;
}

// zstd's HUF_decodeStreamX2 (inferred)
static inline __attribute__((always_inline)) size_t decodeStreamX2(unsigned char* p, TUnk_ZstdBitDStream* bitDPtr,
                                                                   unsigned char* const pEnd,
                                                                   const TUnk_ZstdHufDEltX2* const dt,
                                                                   const unsigned int dtLog) {
    unsigned char* const pStart = p;

    // up to 8 symbols at a time
    while ((fn_7100BAC7D0(bitDPtr) == 0) & (p < pEnd - (sizeof(bitDPtr->m_bitContainer) - 1))) {
        p += decodeSymbolX2(p, bitDPtr, dt, dtLog);
        p += decodeSymbolX2(p, bitDPtr, dt, dtLog);
        p += decodeSymbolX2(p, bitDPtr, dt, dtLog);
        p += decodeSymbolX2(p, bitDPtr, dt, dtLog);
    }

    // closer to end : up to 2 symbols at a time
    while ((fn_7100BAC7D0(bitDPtr) == 0) & (p <= pEnd - 2))
        p += decodeSymbolX2(p, bitDPtr, dt, dtLog);

    while (p <= pEnd - 2)
        p += decodeSymbolX2(p, bitDPtr, dt, dtLog);  // no need to reload : reached the end of DStream

    if (p < pEnd)
        p += decodeLastSymbolX2(p, bitDPtr, dt, dtLog);

    return p - pStart;
}

size_t fn_7100BAAE60(void* out_pDst, size_t in_dstSize, const void* in_pSrc, size_t in_srcSize,
                     const TUnk_ZstdHufDTable* in_pDTable) {
    TUnk_ZstdBitDStream bitD;

    // Init
    {
        size_t const e = fn_7100BAC6A0(&bitD, in_pSrc, in_srcSize);
        if (isErrorCode(e))
            return e;
    }

    // decode
    {
        unsigned char* const ostart = (unsigned char*)out_pDst;
        unsigned char* const oend = ostart + in_dstSize;
        const void* const dtPtr = in_pDTable + 1;  // force compiler to not use strict-aliasing
        const TUnk_ZstdHufDEltX2* const dt = (const TUnk_ZstdHufDEltX2*)dtPtr;
        TUnk_ZstdHufDTableDesc const dtd = getDTableDesc(in_pDTable);
        decodeStreamX2(ostart, &bitD, oend, dt, dtd.m_tableLog);
    }

    // check
    if (!endOfDStream(&bitD))
        return (size_t)-20;  // corruption_detected

    // decoded size
    return in_dstSize;
}

size_t fn_7100BAC4A0(void* out_pDst, size_t in_maxDstSize, const void* in_pSrc, size_t in_srcSize,
                     const TUnk_ZstdHufDTable* in_pDTable, int in_useBmi2) {
    TUnk_ZstdHufDTableDesc dtd = getDTableDesc(in_pDTable);
    return dtd.m_tableType ? fn_7100BAAE60(out_pDst, in_maxDstSize, in_pSrc, in_srcSize, in_pDTable)
                           : fn_7100BA90A0(out_pDst, in_maxDstSize, in_pSrc, in_srcSize, in_pDTable);
}

size_t fn_7100BAC4B0(TUnk_ZstdHufDTable* io_pDCtx, void* out_pDst, size_t in_dstSize, const void* in_pSrc,
                     size_t in_srcSize, void* io_pWorkSpace, size_t in_wkspSize, int in_useBmi2) {
    const unsigned char* ip = (const unsigned char*)in_pSrc;
    size_t hSize = fn_7100BA8DC0(io_pDCtx, in_pSrc, in_srcSize, io_pWorkSpace, in_wkspSize);
    if (isErrorCode(hSize))
        return hSize;
    if (hSize >= in_srcSize)
        return (size_t)-72;  // srcSize_wrong
    ip += hSize;
    in_srcSize -= hSize;
    return fn_7100BA90A0(out_pDst, in_dstSize, ip, in_srcSize, io_pDCtx);
}

size_t fn_7100BAC540(void* out_pDst, size_t in_maxDstSize, const void* in_pSrc, size_t in_srcSize,
                     const TUnk_ZstdHufDTable* in_pDTable, int in_useBmi2) {
    TUnk_ZstdHufDTableDesc dtd = getDTableDesc(in_pDTable);
    return dtd.m_tableType ? fn_7100BAB1A0(out_pDst, in_maxDstSize, in_pSrc, in_srcSize, in_pDTable)
                           : fn_7100BA93F0(out_pDst, in_maxDstSize, in_pSrc, in_srcSize, in_pDTable);
}

// zstd's static HUF_decompress4X1_DCtx_wksp_bmi2 / HUF_decompress4X2_DCtx_wksp_bmi2 (inferred; inline at their use)
static size_t decompress4X1DCtxWksp(TUnk_ZstdHufDTable* io_pDCtx, void* out_pDst, size_t in_dstSize,
                                    const void* in_pSrc, size_t in_srcSize, void* io_pWorkSpace,
                                    size_t in_wkspSize) {
    const unsigned char* ip = (const unsigned char*)in_pSrc;
    size_t hSize = fn_7100BA8DC0(io_pDCtx, in_pSrc, in_srcSize, io_pWorkSpace, in_wkspSize);
    if (isErrorCode(hSize))
        return hSize;
    if (hSize >= in_srcSize)
        return (size_t)-72;  // srcSize_wrong
    ip += hSize;
    in_srcSize -= hSize;
    return fn_7100BA93F0(out_pDst, in_dstSize, ip, in_srcSize, io_pDCtx);
}

static size_t decompress4X2DCtxWksp(TUnk_ZstdHufDTable* io_pDCtx, void* out_pDst, size_t in_dstSize,
                                    const void* in_pSrc, size_t in_srcSize, void* io_pWorkSpace,
                                    size_t in_wkspSize) {
    const unsigned char* ip = (const unsigned char*)in_pSrc;
    size_t hSize = fn_7100BAA4C0(io_pDCtx, in_pSrc, in_srcSize, io_pWorkSpace, in_wkspSize);
    if (isErrorCode(hSize))
        return hSize;
    if (hSize >= in_srcSize)
        return (size_t)-72;  // srcSize_wrong
    ip += hSize;
    in_srcSize -= hSize;
    return fn_7100BAB1A0(out_pDst, in_dstSize, ip, in_srcSize, io_pDCtx);
}

size_t fn_7100BAC550(TUnk_ZstdHufDTable* io_pDCtx, void* out_pDst, size_t in_dstSize, const void* in_pSrc,
                     size_t in_srcSize, void* io_pWorkSpace, size_t in_wkspSize, int in_useBmi2) {
    if (in_dstSize == 0)
        return (size_t)-70;  // dstSize_tooSmall
    if (in_srcSize == 0)
        return (size_t)-20;  // corruption_detected
    {
        unsigned int algoNb = selectDecoder(in_dstSize, in_srcSize);
        return algoNb ? decompress4X2DCtxWksp(io_pDCtx, out_pDst, in_dstSize, in_pSrc, in_srcSize, io_pWorkSpace,
                                              in_wkspSize)
                      : decompress4X1DCtxWksp(io_pDCtx, out_pDst, in_dstSize, in_pSrc, in_srcSize, io_pWorkSpace,
                                              in_wkspSize);
    }
}

// zstd's BIT_highbit32 (inferred)
static inline unsigned int highbit32(unsigned int in_val) {
    return __builtin_clz(in_val) ^ 31;
}

size_t fn_7100BAC6A0(TUnk_ZstdBitDStream* io_pBitD, const void* in_pSrc, size_t in_srcSize) {
    if (in_srcSize < 1) {
        memset(io_pBitD, 0, sizeof(*io_pBitD));
        return (size_t)-72;  // srcSize_wrong
    }

    io_pBitD->m_pStart = (const char*)in_pSrc;
    io_pBitD->m_pLimitPtr = io_pBitD->m_pStart + sizeof(io_pBitD->m_bitContainer);

    if (in_srcSize >= sizeof(io_pBitD->m_bitContainer)) {
        io_pBitD->m_pPtr = (const char*)in_pSrc + in_srcSize - sizeof(io_pBitD->m_bitContainer);
        memcpy(&io_pBitD->m_bitContainer, io_pBitD->m_pPtr, sizeof(io_pBitD->m_bitContainer));
        {
            unsigned char lastByte = ((const unsigned char*)in_pSrc)[in_srcSize - 1];
            io_pBitD->m_bitsConsumed = lastByte ? 8 - highbit32(lastByte) : 0;
            if (lastByte == 0)
                return (size_t)-1;  // GENERIC
        }
    } else {
        io_pBitD->m_pPtr = io_pBitD->m_pStart;
        io_pBitD->m_bitContainer = *(const unsigned char*)(io_pBitD->m_pStart);
        switch (in_srcSize) {
        case 7:
            io_pBitD->m_bitContainer += (size_t)(((const unsigned char*)(in_pSrc))[6]) << (sizeof(size_t) * 8 - 16);
        case 6:
            io_pBitD->m_bitContainer += (size_t)(((const unsigned char*)(in_pSrc))[5]) << (sizeof(size_t) * 8 - 24);
        case 5:
            io_pBitD->m_bitContainer += (size_t)(((const unsigned char*)(in_pSrc))[4]) << (sizeof(size_t) * 8 - 32);
        case 4:
            io_pBitD->m_bitContainer += (size_t)(((const unsigned char*)(in_pSrc))[3]) << 24;
        case 3:
            io_pBitD->m_bitContainer += (size_t)(((const unsigned char*)(in_pSrc))[2]) << 16;
        case 2:
            io_pBitD->m_bitContainer += (size_t)(((const unsigned char*)(in_pSrc))[1]) << 8;
        default:
            break;
        }
        {
            unsigned char lastByte = ((const unsigned char*)in_pSrc)[in_srcSize - 1];
            io_pBitD->m_bitsConsumed = lastByte ? 8 - highbit32(lastByte) : 0;
            if (lastByte == 0)
                return (size_t)-20;  // corruption_detected
        }
        io_pBitD->m_bitsConsumed += (unsigned int)(sizeof(io_pBitD->m_bitContainer) - in_srcSize) * 8;
    }

    return in_srcSize;
}

unsigned int fn_7100BAC7D0(TUnk_ZstdBitDStream* io_pBitD) {
    if (io_pBitD->m_bitsConsumed > (sizeof(io_pBitD->m_bitContainer) * 8))
        return 3;  // BIT_DStream_overflow

    if (io_pBitD->m_pPtr >= io_pBitD->m_pLimitPtr) {
        io_pBitD->m_pPtr -= io_pBitD->m_bitsConsumed >> 3;
        io_pBitD->m_bitsConsumed &= 7;
        memcpy(&io_pBitD->m_bitContainer, io_pBitD->m_pPtr, sizeof(io_pBitD->m_bitContainer));
        return 0;  // BIT_DStream_unfinished
    }
    if (io_pBitD->m_pPtr == io_pBitD->m_pStart) {
        if (io_pBitD->m_bitsConsumed < sizeof(io_pBitD->m_bitContainer) * 8)
            return 1;  // BIT_DStream_endOfBuffer
        return 2;      // BIT_DStream_completed
    }
    {
        unsigned int nbBytes = io_pBitD->m_bitsConsumed >> 3;
        unsigned int result = 0;  // BIT_DStream_unfinished
        if (io_pBitD->m_pPtr - nbBytes < io_pBitD->m_pStart) {
            nbBytes = (unsigned int)(io_pBitD->m_pPtr - io_pBitD->m_pStart);
            result = 1;  // BIT_DStream_endOfBuffer
        }
        io_pBitD->m_pPtr -= nbBytes;
        io_pBitD->m_bitsConsumed -= nbBytes * 8;
        memcpy(&io_pBitD->m_bitContainer, io_pBitD->m_pPtr, sizeof(io_pBitD->m_bitContainer));
        return result;
    }
}
