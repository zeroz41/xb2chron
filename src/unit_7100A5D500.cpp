// Wwise (Audiokinetic) 2024.1 code with no symbols: the sorted entry tables and play-list states of unit_7100A5D500
// (see unit_7100A5D500.h; the names are not the original's).
#include "unit_7100A5D500.h"

#include "unit_71009CF7B0.h"

#include <string.h>

TUnk_E5CD48::TUnk_E5CD48(TUnk_A5B150* in_pOwner, TUnk_A5B640Item* in_pRoot, void* in_pCookie)
    : m_pOwner(in_pOwner), m_pRoot(in_pRoot), m_pOtherRoot(0), m_pEntry(0), m_pChild(0), m_pCookie(in_pCookie),
      m_uKey(0), m_uFlags(0) {}

TUnk_E5CD48::TUnk_E5CD48(TUnk_A5B150* in_pOwner, TUnk_A5C360Root* in_pRoot, void* in_pCookie)
    : m_pOwner(in_pOwner), m_pRoot(0), m_pOtherRoot(in_pRoot), m_pEntry(0), m_pChild(0), m_pCookie(in_pCookie),
      m_uKey(0), m_uFlags(0) {}

TUnk_E5CD48::TUnk_E5CD48(TUnk_A5B150* in_pOwner, TUnk_E5CDE0* in_pEntry, void* in_pCookie)
    : m_pOwner(in_pOwner), m_pRoot(0), m_pOtherRoot(0), m_pEntry(in_pEntry), m_pChild(0), m_pCookie(in_pCookie),
      m_uKey(0), m_uFlags(0) {}

TUnk_E5CD48::~TUnk_E5CD48() {
    m_list48.term();
    m_list38.term();
    m_path.term();
}

AKRESULT TUnk_E5CD48::fn_7100A5ECE0(AkUInt32 in_uArg) {
    if (!m_pEntry || !m_pChild) {
        return AK_Fail;
    }
    TUnk_A5ECE0Item* pItem = m_path.AddLast();
    if (!pItem) {
        return AK_InsufficientMemory;
    }
    pItem->m_uArg = in_uArg;
    pItem->m_uKey = m_uKey;
    pItem->m_pEntry = m_pEntry;
    pItem->m_pChild = m_pChild;
    return AK_Success;
}

AKRESULT TUnk_E5CD48::fn_7100A5DD10(TUnk_A4BE10* in_pNode) {
    AkUInt32 uFlags = m_uFlags;
    AkUInt32 uKey = m_uKey;
    m_uKey = in_pNode->m_key;
    AKRESULT eResult = in_pNode->fn_7100A4CE60(this);
    if (eResult == AK_Success) {
        if (in_pNode->fn_7100975EB0() && (uFlags & 1)) {
            m_uFlags = uFlags & ~2;
            eResult = fn_7100A5DD10(in_pNode->fn_7100975EB0());
        }
        if (eResult == AK_Success && (uFlags & 2)) {
            m_uFlags = uFlags & ~1;
            eResult = in_pNode->fn_7100A4CE70(this);
        }
    }
    m_uKey = uKey;
    m_uFlags = uFlags;
    return eResult;
}

AKRESULT TUnk_E5CD48::fn_7100A5DE00(AkUInt32 in_uKey, AkUInt32 in_id) {
    m_uFlags = 14;
    m_uKey = m_pEntry->m_uValue;
    if (!m_uKey) {
        return AK_Fail;
    }
    {
        bool bFound = false;
        TUnk_E5CDA0 key(in_uKey);
        m_pChild = m_pEntry->m_children.fn_7100A5EDC0(key, &bFound);
    }
    if (!m_pChild) {
        return AK_InsufficientMemory;
    }
    TUnk_A1F540 lock;
    TUnk_A1F340* pItem = g_pIndex->m_items[0].fn_71009E04C0<TUnk_A1F340>(in_id);
    if (!pItem) {
        return AK_IDNotFound;
    }
    AKRESULT eResult = static_cast<TUnk_A4BE10*>(pItem)->fn_7100A4CE80(this, in_uKey);
    pItem->Release();
    return eResult;
}

AKRESULT TUnk_E5CD48::fn_7100A5E250(TUnk_A4BE10* in_pNode) {
    AkUInt32 uFlags = m_uFlags;
    m_uFlags = uFlags & ~1;
    AKRESULT eResult = fn_7100A5DD10(in_pNode);
    m_uFlags = uFlags;
    return eResult;
}

AKRESULT TUnk_E5CD48::fn_7100A5E290(TUnk_A4BE10* in_pNode) {
    AkUInt32 uFlags = m_uFlags;
    if (!(uFlags & 4)) {
        return AK_Success;
    }
    m_uFlags = 3;
    AKRESULT eResult = fn_7100A5DD10(in_pNode);
    m_uFlags = uFlags;
    return eResult;
}

AKRESULT TUnk_E5CD48::fn_7100A5E2E0(AkUInt32 in_id) {
    // The indexable is tested and released, the node only made from it for the visit (a node-typed lookup folds the
    // null test into the unlock).
    TUnk_A1F340* pItem = g_pIndex->m_items[0].fn_71009E04C0<TUnk_A1F340>(in_id);
    if (!pItem) {
        return AK_IDNotFound;
    }
    AkUInt32 uFlags = m_uFlags;
    m_uFlags = uFlags & ~1;
    AKRESULT eResult = fn_7100A5DD10(static_cast<TUnk_A4BE10*>(pItem));
    m_uFlags = uFlags;
    pItem->Release();
    return eResult;
}

// Not identical (39 words: the callee-saved registers of the arguments, `this` and the root are assigned in another
// order, and the listed flag is tested with tbz where the original has cmp #1). Kept as the only user of TUnk_E5CDC0:
// it emits that class's inline destructors fn_7100A5EFE0 / fn_7100A5F200 identical.
AKRESULT TUnk_E5CD48::fn_7100A5E780(AkInt32 in_iGroupType, AkUInt32 in_uGroupID) {
    if ((!m_pRoot && !m_pChild) || !m_uKey) {
        return AK_Fail;
    }
    TUnk_E5CDC0 key(in_iGroupType, in_uGroupID, m_uKey);
    bool bFound = false;
    TUnk_A5EDC0Table<TUnk_E5CDE0, TUnk_E5CDC0>& table = m_pChild ? m_pChild->m_children : m_pRoot->m_others;
    TUnk_E5CDE0* pEntry = table.fn_7100A5EDC0(key, &bFound);
    m_pEntry = pEntry;
    if (!pEntry) {
        return AK_InsufficientMemory;
    }
    if (bFound) {
        return AK_Success;
    }
    return m_pOwner->AddGroupEntry(in_iGroupType, in_uGroupID, pEntry, m_pRoot);
}

TUnk_A5D640Item* TUnk_A5D640List::fn_7100A5D640(TUnk_E5CDE0* in_pEntry, bool* out_pbFound) {
    TUnk_A5D640Item* pItem = BinarySearch(in_pEntry, *out_pbFound);
    if (!*out_pbFound) {
        if (pItem) {
            pItem = Insert((AkUInt32)(pItem - m_items));
        } else {
            pItem = AddLast();
        }
        if (pItem) {
            pItem->m_pEntry = in_pEntry;
        }
    }
    return pItem;
}

bool TUnk_E5CD48::fn_7100A5F1E0() {
    return m_pOwner->m_bFlag;
}

TUnk_E5CE20::TUnk_E5CE20(AkUInt16 in_uCount)
    : m_uTotalWeight(in_uCount * 50000), m_uRemainingWeight(in_uCount * 50000), m_uRemainingCount(in_uCount),
      m_uCount(in_uCount), m_pPlayedFlags(0), m_pBlockedFlags(0) {}

TUnk_E5CE20::~TUnk_E5CE20() {
    if (m_pPlayedFlags) {
        fn_710096C3B0(0, m_pPlayedFlags);
    }
}

AKRESULT TUnk_E5CE20::fn_7100A602E0(AkUInt16 in_uAvoidCount) {
    AkUInt32 uFlagBytes = (m_uCount + 7) / 8;  // one bit per item
    // The blocked bits follow the played bits in one block.
    m_pPlayedFlags = static_cast<AkUInt8*>(fn_710096C370(0, uFlagBytes * 2));
    if (!m_pPlayedFlags) {
        return AK_Fail;
    }
    m_pBlockedFlags = &m_pPlayedFlags[uFlagBytes];
    memset(m_pPlayedFlags, 0, uFlagBytes * 2);
    AkUInt16 uAvoid = in_uAvoidCount < 4 ? in_uAvoidCount : 4;
    return m_avoidList.Reserve(uAvoid);
}

void TUnk_E5CE20::fn_7100A60940(AkUInt16 in_uIndex) {
    m_pPlayedFlags[in_uIndex >> 3] |= 1 << (in_uIndex & 7);
}

bool TUnk_E5CE20::fn_7100A60970(AkUInt16 in_uIndex) {
    return (m_pPlayedFlags[in_uIndex >> 3] >> (in_uIndex & 7)) & 1;
}

void TUnk_E5CE20::fn_7100A60990(AkUInt64 in_uCount) {
    AkUInt32 uFlagBytes = (in_uCount + 7) / 8;  // one bit per item
    // The blocked bits follow the played bits in one block: both are cleared.
    memset(m_pPlayedFlags, 0, uFlagBytes * sizeof(*m_pPlayedFlags) * 2);
    m_uRemainingCount = in_uCount;
}

void TUnk_E5CE20::fn_7100A609D0(AkUInt16 in_uIndex) {
    m_pBlockedFlags[in_uIndex >> 3] |= 1 << (in_uIndex & 7);
}

void TUnk_E5CE20::fn_7100A60A00(AkUInt16 in_uIndex) {
    m_pBlockedFlags[in_uIndex >> 3] &= ~(1 << (in_uIndex & 7));
}

bool TUnk_E5CE20::fn_7100A60A30(AkUInt16 in_uIndex) {
    return (m_pBlockedFlags[in_uIndex >> 3] >> (in_uIndex & 7)) & 1;
}

AkUInt32 TUnk_E5CE20::fn_7100A60A60() {
    g_akRandomSeed = g_akRandomSeed * 6364136223846793005ULL + 1;
    return (AkUInt32)(g_akRandomSeed >> 33) % m_uRemainingWeight;
}

TUnk_E5CE68::TUnk_E5CE68() : m_bForward(true), m_iLastIndex(-1) {}

TUnk_E5CE68::~TUnk_E5CE68() {}

void TUnk_E5CE68::fn_7100A60260() {
    AkDelete(0, this);
}

AkUInt32 TUnk_E5CE68::fn_7100A60A50() {
    return 1;
}

TUnk_PlaylistInfo* TUnk_E5CE68::fn_7100A610B0(AkUInt16 in_uCount) {
    TUnk_E5CE68* pClone = AkNew(0, TUnk_E5CE68());
    if (pClone) {
        pClone->m_bForward = m_bForward;
        pClone->m_iLastIndex = m_iLastIndex;
    }
    return pClone;
}

AKRESULT TUnk_E5CE68::fn_7100A61100(AK::IWriteBytes* in_pBytes, AkUInt16 in_uCount) {
    if (!in_pBytes->Write<bool>(m_bForward)) {
        return AK_Fail;
    }
    return in_pBytes->Write<AkInt16>(m_iLastIndex) ? AK_Success : AK_Fail;
}

AKRESULT TUnk_E5CE68::fn_7100A61190(AK::IReadBytes* in_pBytes, AkUInt16 in_uCount) {
    if (!in_pBytes->Read<bool>(m_bForward)) {
        return AK_Fail;
    }
    return in_pBytes->Read<AkInt16>(m_iLastIndex) ? AK_Success : AK_Fail;
}

// The two sorted tables' Insert, out of line here (fn_7100A5FB20 for the TUnk_E5CDE0 entries fn_7100A5EDC0 adds,
// fn_7100A5FDC0 for the TUnk_E5CE00 entries fn_7100A5F000 adds; those callers are not written yet).
template TUnk_E5CDE0** AkNodeArray<TUnk_E5CDE0*>::Insert(AkUInt32 in_uIndex);
template TUnk_E5CE00** AkNodeArray<TUnk_E5CE00*>::Insert(AkUInt32 in_uIndex);

// Not identical (fn_7100A5EDC0 117 words, fn_7100A5F000 0x16C bytes for 0x1DC: the insert index and the key compare
// below; see the notes). Kept as the only code that makes the entries: their tables' inline destructors are emitted
// from it identical (TUnk_E5CDE0 D2 fn_7100A5FD20 / D0 fn_7100A5FD70, TUnk_E5CE00 D2 fn_7100A5FFC0 / D0 fn_7100A60060).
template <typename T, typename T_KEY>
T* TUnk_A5EDC0Table<T, T_KEY>::fn_7100A5EDC0(const T_KEY& in_key, bool* out_pbFound) {
    *out_pbFound = false;
    T** ppItem;
    {
        AkUInt32 uNumToSearch = this->m_length;
        AkInt32 iBase = 0;
        AkInt32 iPivot = 0;
        bool bFound = false;
        while (uNumToSearch > 0) {
            iPivot = iBase + (uNumToSearch >> 1);
            const T_KEY& pivotKey = *this->m_items[iPivot];
            if (pivotKey == in_key) {
                bFound = true;
                break;
            }
            if (pivotKey < in_key) {
                iBase = iPivot + 1;
                uNumToSearch--;
            }
            uNumToSearch >>= 1;
        }
        *out_pbFound = bFound;
        ppItem = this->m_items + (bFound ? iPivot : iBase);
    }
    if (ppItem && *out_pbFound) {
        return *ppItem;
    }
    T* pNew = AkNew(0, T());
    if (!pNew) {
        return 0;
    }
    static_cast<T_KEY&>(*pNew) = in_key;
    AkUInt32 uIdx = ppItem ? (AkUInt32)(ppItem - this->m_items) : this->m_length;
    T** ppSlot = this->Insert(uIdx);
    if (!ppSlot) {
        AkDelete(0, pNew);
        return 0;
    }
    *ppSlot = pNew;
    return pNew;
}

template TUnk_E5CDE0* TUnk_A5EDC0Table<TUnk_E5CDE0, TUnk_E5CDC0>::fn_7100A5EDC0(const TUnk_E5CDC0& in_key,
                                                                                    bool* out_pbFound);
template TUnk_E5CE00* TUnk_A5EDC0Table<TUnk_E5CE00, TUnk_E5CDA0>::fn_7100A5EDC0(const TUnk_E5CDA0& in_key,
                                                                                    bool* out_pbFound);

