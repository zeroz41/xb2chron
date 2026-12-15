// Wwise (Audiokinetic) 2024.1 code with no symbols: the sorted entry tables and play-list states of unit_7100A5D500
// (see unit_7100A5D500.h; the names are not the original's).
#include "unit_7100A5D500.h"

#include "unit_71009CF7B0.h"

#include <string.h>

TUnk_E5CD48::TUnk_E5CD48(TUnk_A5B9A0* in_pOwner, TUnk_A5B9A0Root* in_pRoot, void* in_pCookie)
    : m_pOwner(in_pOwner), m_pRoot(in_pRoot), m_pOtherRoot(0), m_pEntry(0), m_pChild(0), m_pCookie(in_pCookie),
      m_uKey(0), m_uFlags(0) {}

TUnk_E5CD48::TUnk_E5CD48(TUnk_A5B9A0* in_pOwner, TUnk_A5C360Root* in_pRoot, void* in_pCookie)
    : m_pOwner(in_pOwner), m_pRoot(0), m_pOtherRoot(in_pRoot), m_pEntry(0), m_pChild(0), m_pCookie(in_pCookie),
      m_uKey(0), m_uFlags(0) {}

TUnk_E5CD48::TUnk_E5CD48(TUnk_A5B9A0* in_pOwner, TUnk_E5CDE0* in_pEntry, void* in_pCookie)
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

bool TUnk_E5CD48::fn_7100A5F1E0() {
    return m_pOwner->m_bFlag;
}

TUnk_E5CDE0::~TUnk_E5CDE0() {}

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
