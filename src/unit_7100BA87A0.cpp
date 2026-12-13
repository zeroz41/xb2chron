// The decompressor's dictionary accessors and allocator helpers (zstd 1.4.4's ddict and common code, inferred).
#include "unit_7100BA87A0.h"
#include <stdlib.h>

const void* fn_7100BA87A0(const TUnk_ZstdDDict* in_pDDict) {
    return in_pDDict->m_pDictContent;
}

size_t fn_7100BA87B0(const TUnk_ZstdDDict* in_pDDict) {
    return in_pDDict->m_dictSize;
}

void fn_7100BA87C0(TUnk_ZstdDCtx* io_pDCtx, const TUnk_ZstdDDict* in_pDDict) {
    io_pDCtx->m_dictID = in_pDDict->m_dictID;
    io_pDCtx->m_pPrefixStart = in_pDDict->m_pDictContent;
    io_pDCtx->m_pVirtualStart = in_pDDict->m_pDictContent;
    io_pDCtx->m_pDictEnd = static_cast<const unsigned char*>(in_pDDict->m_pDictContent) + in_pDDict->m_dictSize;
    io_pDCtx->m_pPreviousDstEnd = io_pDCtx->m_pDictEnd;
    if (in_pDDict->m_entropyPresent) {
        io_pDCtx->m_litEntropy = 1;
        io_pDCtx->m_fseEntropy = 1;
        io_pDCtx->m_pLLTable = in_pDDict->m_entropy.m_LLTable;
        io_pDCtx->m_pMLTable = in_pDDict->m_entropy.m_MLTable;
        io_pDCtx->m_pOFTable = in_pDDict->m_entropy.m_OFTable;
        io_pDCtx->m_pHufTable = in_pDDict->m_entropy.m_hufTable;
        io_pDCtx->m_entropy.m_rep[0] = in_pDDict->m_entropy.m_rep[0];
        io_pDCtx->m_entropy.m_rep[1] = in_pDDict->m_entropy.m_rep[1];
        io_pDCtx->m_entropy.m_rep[2] = in_pDDict->m_entropy.m_rep[2];
    } else {
        io_pDCtx->m_litEntropy = 0;
        io_pDCtx->m_fseEntropy = 0;
    }
}

// zstd's ERR_isError (inferred): the last 120 size_t values are error codes
static inline unsigned isErrorCode(size_t in_code) {
    return in_code > static_cast<size_t>(-120);
}

int fn_7100BA88E0(size_t in_code) {
    if (!isErrorCode(in_code)) {
        return 0;
    }
    return static_cast<int>(0 - in_code);
}

void* fn_7100BA88F0(size_t in_size, TUnk_ZstdCustomMem in_customMem) {
    if (in_customMem.m_pAlloc) {
        return in_customMem.m_pAlloc(in_customMem.m_pOpaque, in_size);
    }
    return malloc(in_size);
}
