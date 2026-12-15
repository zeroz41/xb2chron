// Wwise (Audiokinetic) 2024.1 code with no symbols: the bank manager's lock-free list of callback cookies
// (TUnk_9F6DB0, unit_71009CF7B0.h). The names are not the original's.
#include "unit_71009CF7B0.h"

// The link word's flags: a free node, and a node being claimed for a new cookie.
static const AkUInt64 kNodeFree = 1;
static const AkUInt64 kNodeClaimed = 2;
static const AkUInt64 kNodeFlags = kNodeFree | kNodeClaimed;

// The SDK's 64-bit atomics (inferred AkAtomicLoad64 / AkAtomicStore64 / AkAtomicCas64: ldar, stlr and a sequentially
// consistent compare-and-swap that answers whether it stored).
static inline AkUInt64 AtomicLoad(volatile AkUInt64* in_pSrc) {
    return __atomic_load_n(in_pSrc, __ATOMIC_SEQ_CST);
}

static inline void AtomicStore(volatile AkUInt64* in_pDest, AkUInt64 in_uValue) {
    __atomic_store_n(in_pDest, in_uValue, __ATOMIC_SEQ_CST);
}

static inline bool AtomicCas(volatile AkUInt64* in_pDest, AkUInt64 in_uProposed, AkUInt64 in_uExpected) {
    return __atomic_compare_exchange_n(in_pDest, &in_uExpected, in_uProposed, false, __ATOMIC_SEQ_CST,
                                       __ATOMIC_SEQ_CST);
}

static inline TUnk_9F6DB0Node* NodeAt(AkUInt64 in_uLink) {
    return reinterpret_cast<TUnk_9F6DB0Node*>(in_uLink & ~kNodeFlags);
}

// The list's first node (the head holds no flags).
static inline TUnk_9F6DB0Node* FirstNode(volatile AkUInt64* in_pHead) {
    return reinterpret_cast<TUnk_9F6DB0Node*>(AtomicLoad(in_pHead));
}

// The wrappers above the list's own functions call them out of line in the original (the list's functions are likely
// their own file: lead, see NOTES); noinline keeps that in one unit.
AKRESULT TUnk_9F6DB0::fn_71009F6DD0(void* in_pCookie) {
    return fn_71009F6FA0(in_pCookie, 16);
}

void TUnk_9F6DB0::fn_71009F6DE0(void* in_pCookie) {
    fn_71009F70C0(in_pCookie);
}

void TUnk_9F6DB0::fn_71009F6DF0(TUnk_9F0040NotifyFunc in_pFunc, AkUInt32 in_uBankID, const void* in_pInMemoryBank,
                                AKRESULT in_eResult, void* in_pCookie) {
    if (in_pFunc && fn_71009F7120(in_pCookie)) {
        in_pFunc(in_uBankID, in_pInMemoryBank, in_eResult, in_pCookie);
        fn_71009F7060(in_pCookie);
    }
}

AKRESULT TUnk_9F6DB0::fn_71009F6E80(AkInt32 in_iCount, int in_iPool) {
    AtomicStore(&m_uHead, 0);
    for (AkInt32 i = 0; i < in_iCount; i++) {
        TUnk_9F6DB0Node* pNode = static_cast<TUnk_9F6DB0Node*>(fn_710096C370(in_iPool, sizeof(TUnk_9F6DB0Node)));
        if (!pNode)
            return AK_InsufficientMemory;
        pNode->m_pCookie = 0;
        AkUInt64 uHead;
        do {
            uHead = AtomicLoad(&m_uHead);
            AtomicStore(&pNode->m_uNext, uHead | kNodeFree);
        } while (!AtomicCas(&m_uHead, reinterpret_cast<AkUInt64>(pNode), uHead));
    }
    return AK_Success;
}

void TUnk_9F6DB0::fn_71009F6F40(int in_iPool) {
    TUnk_9F6DB0Node* pNode = FirstNode(&m_uHead);
    while (pNode) {
        TUnk_9F6DB0Node* pNext = NodeAt(AtomicLoad(&pNode->m_uNext));
        fn_710096C3B0(in_iPool, pNode);
        pNode = pNext;
    }
    m_uHead = 0;
}

// fn_71009F6FA0 (add a cookie) is in wip: ours lays the free-node walk out before the allocation, the original
// after it (32 words; four forms tried).

__attribute__((noinline)) void TUnk_9F6DB0::fn_71009F7060(void* in_pCookie) {
    for (TUnk_9F6DB0Node* pNode = FirstNode(&m_uHead); pNode; pNode = NodeAt(AtomicLoad(&pNode->m_uNext))) {
        AkUInt64 uLink;
        while (!((uLink = AtomicLoad(&pNode->m_uNext)) & kNodeFlags) && pNode->m_pCookie == in_pCookie) {
            if (AtomicCas(&pNode->m_uNext, uLink | kNodeFree, uLink))
                return;
        }
    }
}

__attribute__((noinline)) void TUnk_9F6DB0::fn_71009F70C0(void* in_pCookie) {
    for (TUnk_9F6DB0Node* pNode = FirstNode(&m_uHead); pNode; pNode = NodeAt(AtomicLoad(&pNode->m_uNext))) {
        AkUInt64 uLink;
        while (!((uLink = AtomicLoad(&pNode->m_uNext)) & kNodeFlags) && pNode->m_pCookie == in_pCookie) {
            if (AtomicCas(&pNode->m_uNext, uLink | kNodeFree, uLink))
                break;
        }
    }
}

__attribute__((noinline)) TUnk_9F6DB0Node* TUnk_9F6DB0::fn_71009F7120(void* in_pCookie) {
    for (TUnk_9F6DB0Node* pNode = FirstNode(&m_uHead); pNode; pNode = NodeAt(AtomicLoad(&pNode->m_uNext))) {
        if (!(AtomicLoad(&pNode->m_uNext) & kNodeFlags) && pNode->m_pCookie == in_pCookie)
            return pNode;
    }
    return 0;
}
