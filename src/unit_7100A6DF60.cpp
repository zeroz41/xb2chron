#include "unit_7100A6DF60.h"

// Wwise (Audiokinetic) 2024.1 sound engine node classes. No symbols, RTTI or donor: names are placeholders.

AKRESULT AkJobAllocator::fn_7100A6DFC0(AkUInt32 in_uBlocks, AkUInt32 in_uBlockSize) {
    if (__builtin_popcount(in_uBlockSize) != 1) {  // not a power of two
        return AK_InvalidParameter;
    }
    m_uBlockMask = -(AkUInt64)in_uBlockSize;
    m_uBlockSize = in_uBlockSize;
    m_uHeaderOffset = in_uBlockSize - sizeof(BlockHeader);
    if (fn_7100A90C90(&m_uTlsKey) != 0) {
        return AK_MaxReached;  // all thread-local slots taken
    }
    fn_7100A90E10(m_uTlsKey, 0);
    if (in_uBlocks) {
        char* pBlocks = AllocBlocks(in_uBlocks);
        if (!pBlocks) {
            return AK_InsufficientMemory;
        }
        for (AkInt32 i = in_uBlocks - 1; i >= 0; --i) {
            BlockHeader* pHeader = NewHeader(pBlocks + i * in_uBlockSize);
            m_lock.Lock();
            AddFirst(pHeader);
            m_lock.Unlock();
        }
    }
    m_uBlocks = in_uBlocks;
    m_uExtraBlocks = 0;
    return AK_Success;
}

void AkJobAllocator::fn_7100A6E100() {
    m_lock.Lock();
    for (; m_uExtraBlocks; --m_uExtraBlocks) {
        BlockHeader* pBlock = m_pFirst;
        if (pBlock) {
            m_pFirst = pBlock->pNextItem;
            pBlock->pNextItem = 0;
        }
        // Masked in place, not through BlockStart: with the helper the null-list case is folded into a second call.
        char* pStart = reinterpret_cast<char*>(reinterpret_cast<AkUInt64>(pBlock) & m_uBlockMask);
        fn_710096C3B0(18, pStart);
    }
    if (m_uBlocks) {
        fn_710096C3B0(18, BlockStart(m_pFirst));
        m_uBlocks = 0;
    }
    m_pFirst = 0;
    m_lock.Unlock();
    fn_7100A90D60(m_uTlsKey);
    m_uTlsKey = 0;
}

void AkJobAllocator::fn_7100A6E1A0() {
    BlockHeader* pBlock = static_cast<BlockHeader*>(fn_7100A90D90(m_uTlsKey));
    if (pBlock) {
        __atomic_store_n(&pBlock->uInUse, 0, __ATOMIC_SEQ_CST);
        fn_7100A90E10(m_uTlsKey, 0);
    }
}

void AkJobAllocator::fn_7100A6E430(void* in_pPiece) {
    if (!in_pPiece) {
        return;
    }
    BlockHeader* pBlock = reinterpret_cast<BlockHeader*>(BlockStart(in_pPiece) + m_uHeaderOffset);
    AkInt32 iFrees = __atomic_add_fetch(&pBlock->uFrees, 1, __ATOMIC_SEQ_CST);
    if (iFrees < 0 && (iFrees & 0x7FFFFFFF) == pBlock->uAllocs) {
        __atomic_store_n(&pBlock->uInUse, 0, __ATOMIC_SEQ_CST);
    }
}

TUnk_E5D688::TUnk_E5D688() {}

// m_source's TUnk_E5DA90 destructor runs out of line: TUnk_E5DA90 is defined in its own file
TUnk_E5D688::~TUnk_E5D688() {
    m_source.fn_7100A6FA10();
}

TUnk_E5D688* TUnk_E5D688::fn_7100A6E600() {
    return AkNew(2, TUnk_E5D688());
}

void TUnk_E5D688::fn_7100A4CB70(TUnk_A4BE10* in_pChild) {}

AkUInt32 TUnk_E5D688::fn_7100A083C0() {
    return 0;
}

AkUInt32 TUnk_E5D688::fn_7100A083D0() {
    return 3;
}

bool TUnk_E5D688::fn_7100976490() {
    if (m_source.m_media.m_bByName) {
        return true;
    }
    return m_source.fn_7100A6FEF0();
}

bool TUnk_E5D688::fn_7100977330(AkNodeActionParams& io_params) {
    if (m_pChildData && m_pChildData->m_iActiveCount > 0) {
        return fn_7100A6EF40(io_params);
    }
    return false;
}

void TUnk_E5D688::fn_7100A6E9D0(AkUInt32 in_uId) {
    m_source.fn_7100A6FE30(in_uId);
}
