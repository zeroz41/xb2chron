#ifndef UNIT_7100BA87A0_H
#define UNIT_7100BA87A0_H

#include <stddef.h>

// The decompressor's dictionary and allocator helpers. The code is zstd 1.4.4's (inferred: ZSTD_copyDDictParameters,
// ZSTD_freeDDict, ZSTD_getErrorCode's -120 bound, ZSTD_malloc/ZSTD_free shapes, XXH64_reset's primes in
// unit_7100BA8910, ZSTD_freeDCtx's field offsets in the ErrViewer unit's range); no symbols survive, so every name
// below is a placeholder or inferred, and an inferred name is not the original's.

// The allocator triple the library passes by value (zstd's ZSTD_customMem, inferred; 0x18 bytes)
typedef struct TUnk_ZstdCustomMem {
    void* (*m_pAlloc)(void* in_pOpaque, size_t in_size);  // 0x00
    void (*m_pFree)(void* in_pOpaque, void* in_pAddress);  // 0x08
    void* m_pOpaque;                                       // 0x10
} TUnk_ZstdCustomMem;

// One decoding-table cell (zstd's ZSTD_seqSymbol, inferred; 8 bytes)
typedef struct TUnk_ZstdSeqSymbol {
    unsigned short m_nextState;        // 0x00
    unsigned char m_nbAdditionalBits;  // 0x02
    unsigned char m_nbBits;            // 0x03
    unsigned int m_baseValue;          // 0x04
} TUnk_ZstdSeqSymbol;

// The entropy tables a dictionary or a frame carries (zstd's ZSTD_entropyDTables_t, inferred; 0x6828 bytes)
typedef struct TUnk_ZstdEntropyTables {
    TUnk_ZstdSeqSymbol m_LLTable[1 + (1 << 9)];  // 0x0000: literal lengths
    TUnk_ZstdSeqSymbol m_OFTable[1 + (1 << 8)];  // 0x1008: offsets
    TUnk_ZstdSeqSymbol m_MLTable[1 + (1 << 9)];  // 0x1810: match lengths
    unsigned int m_hufTable[1 + (1 << 12)];      // 0x2810: literals' Huffman table
    unsigned int m_rep[3];                       // 0x6814: repeat offsets
} TUnk_ZstdEntropyTables;

// A digested dictionary (zstd's ZSTD_DDict, inferred; 0x6860 bytes)
typedef struct TUnk_ZstdDDict {
    void* m_pDictBuffer;              // 0x00: the copy the dictionary owns, if any
    const void* m_pDictContent;       // 0x08
    size_t m_dictSize;                // 0x10
    TUnk_ZstdEntropyTables m_entropy; // 0x18
    unsigned int m_dictID;            // 0x6840
    unsigned int m_entropyPresent;    // 0x6844
    TUnk_ZstdCustomMem m_cMem;        // 0x6848
} TUnk_ZstdDDict;

// The decompression context (zstd's ZSTD_DCtx, inferred). Only the fields this unit uses are declared
typedef struct TUnk_ZstdDCtx {
    const TUnk_ZstdSeqSymbol* m_pLLTable;  // 0x00
    const TUnk_ZstdSeqSymbol* m_pMLTable;  // 0x08
    const TUnk_ZstdSeqSymbol* m_pOFTable;  // 0x10
    const unsigned int* m_pHufTable;       // 0x18
    TUnk_ZstdEntropyTables m_entropy;      // 0x20
    unsigned char pad_6848[0x800];         // 0x6848: zstd's Huffman workspace (inferred)
    const void* m_pPreviousDstEnd;         // 0x7048
    const void* m_pPrefixStart;            // 0x7050
    const void* m_pVirtualStart;           // 0x7058
    const void* m_pDictEnd;                // 0x7060
    unsigned char pad_7068[0x40];          // 0x7068
    unsigned int m_litEntropy;             // 0x70A8
    unsigned int m_fseEntropy;             // 0x70AC
    unsigned char pad_70B0[0xB8];          // 0x70B0
    unsigned int m_dictID;                 // 0x7168
} TUnk_ZstdDCtx;

// zstd's ZSTD_DDict_dictContent (inferred); called from the ErrViewer unit's range
const void* fn_7100BA87A0(const TUnk_ZstdDDict* in_pDDict);
// zstd's ZSTD_DDict_dictSize (inferred)
size_t fn_7100BA87B0(const TUnk_ZstdDDict* in_pDDict);
// zstd's ZSTD_copyDDictParameters (inferred): points the context at the dictionary's content and tables
void fn_7100BA87C0(TUnk_ZstdDCtx* io_pDCtx, const TUnk_ZstdDDict* in_pDDict);
// zstd's ZSTD_freeDDict (inferred): frees the owned buffer, then the dictionary; returns 0
size_t fn_7100BA8850(TUnk_ZstdDDict* in_pDDict);
// zstd's ZSTD_getErrorCode (inferred): 0 unless the result is one of the last 119 size_t values, then its negation
int fn_7100BA88E0(size_t in_code);
// zstd's ZSTD_malloc (inferred): the custom allocator when one is set, else malloc
void* fn_7100BA88F0(size_t in_size, TUnk_ZstdCustomMem in_customMem);
// zstd's ZSTD_free (inferred, unit_7100BA8910): the custom free when one is set, else free
void fn_7100BA8910(void* in_pAddress, TUnk_ZstdCustomMem in_customMem);

#endif
