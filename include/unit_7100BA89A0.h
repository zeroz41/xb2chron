#ifndef UNIT_7100BA89A0_H
#define UNIT_7100BA89A0_H

#include <stddef.h>

// The decompressor's Huffman literal decoder. The code is zstd 1.4.4's huf_decompress.c (inferred: the
// HUF_selectDecoder timing table algoTime in this unit's .rodata matches 1.4.4's values, the dispatchers' shapes, the
// table descriptor's tableType byte, the 1.4.4 error codes -20 / -70 / -72); no symbols survive, so every name below
// is a placeholder or inferred, and an inferred name is not the original's.

// A Huffman decoding table: a descriptor cell, then the cells (zstd's HUF_DTable, inferred)
typedef unsigned int TUnk_ZstdHufDTable;

// The descriptor in a table's first cell (zstd's DTableDesc, inferred; 4 bytes)
typedef struct TUnk_ZstdHufDTableDesc {
    unsigned char m_maxTableLog;  // 0x0
    unsigned char m_tableType;    // 0x1: 0 single-symbol cells, 1 double-symbol cells
    unsigned char m_tableLog;     // 0x2
    unsigned char m_reserved;     // 0x3
} TUnk_ZstdHufDTableDesc;

// A backward bit reader (zstd's BIT_DStream_t, inferred; 0x28 bytes)
typedef struct TUnk_ZstdBitDStream {
    size_t m_bitContainer;    // 0x00
    unsigned int m_bitsConsumed;  // 0x08
    const char* m_pPtr;       // 0x10
    const char* m_pStart;     // 0x18
    const char* m_pLimitPtr;  // 0x20
} TUnk_ZstdBitDStream;

// A single-symbol table cell (zstd's HUF_DEltX1, inferred; 2 bytes)
typedef struct TUnk_ZstdHufDEltX1 {
    unsigned char m_byte;    // 0x0: the decoded symbol
    unsigned char m_nbBits;  // 0x1: the bits it takes
} TUnk_ZstdHufDEltX1;

// A double-symbol table cell (zstd's HUF_DEltX2, inferred; 4 bytes)
typedef struct TUnk_ZstdHufDEltX2 {
    unsigned short m_sequence;  // 0x0: one or two decoded symbols, little-endian
    unsigned char m_nbBits;     // 0x2: the bits they take
    unsigned char m_length;     // 0x3: 1 or 2 symbols
} TUnk_ZstdHufDEltX2;

// A symbol and its weight, sorted by weight while a double-symbol table is built (zstd's sortedSymbol_t, inferred)
typedef struct TUnk_ZstdHufSortedSymbol {
    unsigned char m_symbol;
    unsigned char m_weight;
} TUnk_ZstdHufSortedSymbol;

// The first table index of each weight for one bit count (zstd's rankValCol_t, inferred; HUF_TABLELOG_MAX 12 + 1)
typedef unsigned int TUnk_ZstdHufRankValCol[13];

// zstd's HUF_readStats (inferred; entropy_common.c, at 0x7100BACBE0 in the unit after this one): reads the weights of
// a Huffman tree description; the description's size
size_t fn_7100BACBE0(unsigned char* out_pHuffWeight, size_t in_hwSize, unsigned int* out_pRankStats,
                     unsigned int* out_pNbSymbols, unsigned int* out_pTableLog, const void* in_pSrc,
                     size_t in_srcSize);

// zstd's HUF_readDTableX1_wksp (inferred): reads a single-symbol table's header into in_pDTable; the header's size
size_t fn_7100BA8DC0(TUnk_ZstdHufDTable* io_pDTable, const void* in_pSrc, size_t in_srcSize, void* io_pWorkSpace,
                     size_t in_wkspSize);
// zstd's HUF_readDTableX2_wksp (inferred): the same for a double-symbol table
size_t fn_7100BAA4C0(TUnk_ZstdHufDTable* io_pDTable, const void* in_pSrc, size_t in_srcSize, void* io_pWorkSpace,
                     size_t in_wkspSize);
// zstd's static HUF_decompress1X1 / 4X1 / 1X2 / 4X2_usingDTable_internal (inferred): one stream or four, single- or
// double-symbol cells. In the source they take a trailing bmi2 flag they ignore; the optimizer dropped it from these
// file-local functions, so the placeholders are declared as the binary calls them.
size_t fn_7100BA90A0(void* out_pDst, size_t in_dstSize, const void* in_pSrc, size_t in_srcSize,
                     const TUnk_ZstdHufDTable* in_pDTable);
size_t fn_7100BA93F0(void* out_pDst, size_t in_dstSize, const void* in_pSrc, size_t in_srcSize,
                     const TUnk_ZstdHufDTable* in_pDTable);
size_t fn_7100BAAE60(void* out_pDst, size_t in_dstSize, const void* in_pSrc, size_t in_srcSize,
                     const TUnk_ZstdHufDTable* in_pDTable);
size_t fn_7100BAB1A0(void* out_pDst, size_t in_dstSize, const void* in_pSrc, size_t in_srcSize,
                     const TUnk_ZstdHufDTable* in_pDTable);

// zstd's HUF_decompress1X_usingDTable_bmi2 (inferred): one stream with the table's own cell kind
size_t fn_7100BAC4A0(void* out_pDst, size_t in_maxDstSize, const void* in_pSrc, size_t in_srcSize,
                     const TUnk_ZstdHufDTable* in_pDTable, int in_useBmi2);
// zstd's HUF_decompress1X1_DCtx_wksp_bmi2 (inferred): reads a single-symbol table, then decodes one stream
size_t fn_7100BAC4B0(TUnk_ZstdHufDTable* io_pDCtx, void* out_pDst, size_t in_dstSize, const void* in_pSrc,
                     size_t in_srcSize, void* io_pWorkSpace, size_t in_wkspSize, int in_useBmi2);
// zstd's HUF_decompress4X_usingDTable_bmi2 (inferred): four streams with the table's own cell kind
size_t fn_7100BAC540(void* out_pDst, size_t in_maxDstSize, const void* in_pSrc, size_t in_srcSize,
                     const TUnk_ZstdHufDTable* in_pDTable, int in_useBmi2);
// zstd's HUF_decompress4X_hufOnly_wksp_bmi2 (inferred): picks the cell kind by the timing table, reads the table and
// decodes four streams
size_t fn_7100BAC550(TUnk_ZstdHufDTable* io_pDCtx, void* out_pDst, size_t in_dstSize, const void* in_pSrc,
                     size_t in_srcSize, void* io_pWorkSpace, size_t in_wkspSize, int in_useBmi2);

// One decoder's cost: a fixed table-building time and a time per 256 output bytes (zstd's algo_time_t, inferred)
struct TUnk_ZstdHufAlgoTime {
    unsigned int m_tableTime;
    unsigned int m_decode256Time;
};

// zstd's BIT_initDStream / BIT_reloadDStream (inferred): the bitstream header's static inline functions, emitted out
// of line at the end of this unit for the decoders that do not inline them
size_t fn_7100BAC6A0(TUnk_ZstdBitDStream* io_pBitD, const void* in_pSrc, size_t in_srcSize);
unsigned int fn_7100BAC7D0(TUnk_ZstdBitDStream* io_pBitD);

#endif
