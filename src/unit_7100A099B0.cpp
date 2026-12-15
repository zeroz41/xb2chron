#include "unit_7100A02D00.h"

#include <string.h>

#include "AK/SoundEngine/Common/AkBankReadHelpers.h"
#include "AK/Tools/NX/AkPlatformFuncs.h"
#include "unit_710096A780.h"
#include "unit_71009CF7B0.h"
#include "unit_7100A987D0.h"
#include "unit_7100979E10.h"  // TUnk_E5A360
#include "unit_7100A06DD0.h"  // TUnk_A06E20
#include "unit_7100A90F00.h"
#include "unit_7100A61E00.h"  // TUnk_E5CEB0

TUnk_E5A360::~TUnk_E5A360() {
    m_pInstigator->Release();
    if (m_pContinuationList) {
        m_pContinuationList->fn_7100A06E20();
        m_pContinuationList = 0;
    }
}

AKRESULT TUnk_E5A360::fn_7100A422C0() {
    AKRESULT eResult = TUnk_E5BE80::fn_7100A422C0();
    if (eResult == AK_Success) {
        if (m_pPlayStopTransition) {
            if (g_pTransitionManager->fn_7100A91CA0(m_pPlayStopTransition, this) == AK_Success) {
                fn_7100A44200(13, -1);
            } else {
                m_pPlayStopTransition = 0;
                m_eInitialState = 2;
            }
        }
        if (m_pPauseResumeTransition) {
            if (g_pTransitionManager->fn_7100A91CA0(m_pPauseResumeTransition, this) == AK_Success) {
                fn_7100A44200(13, -1);
            } else {
                m_pPauseResumeTransition = 0;
            }
        }
        if (m_eInitialState == 0 && m_uPauseCount != 0 && !m_pPauseResumeTransition) {
            m_eInitialState = 1;
        }
    }
    return eResult;
}

void TUnk_E5A360::fn_7100A433C0(AkUInt32 in_eReason, bool in_bFlag) {
    if (m_bWasStopped) {
        return;
    }
    m_uItemValue = 0;
    m_bListReleased = true;
    TUnk_A06E20* pList = m_pContinuationList;
    m_pContinuationList = 0;
    if (pList) {
        pList->fn_7100A06E20();
    }
    TUnk_E5BE80::fn_7100A433C0(in_eReason, in_bFlag);
}

AkUInt32 TUnk_E5BE80::fn_7100A099C0() {
    AkUInt32 uOffset = m_uPendingOffset;
    m_uPendingOffset = (AkUInt32)-1;
    return uOffset;
}

void TUnk_E5A360::fn_7100A436B0(AkInt32 in_iTimeMs, bool in_bFlag) {
    if (fn_7100A0A360()) {
        TUnk_E5BE80::fn_7100A436B0(in_iTimeMs, in_bFlag);
    }
}

void TUnk_E5A360::fn_7100A43720(AkReal32 in_fRatio, bool in_bFlag) {
    if (fn_7100A0A360()) {
        TUnk_E5BE80::fn_7100A43720(in_fRatio, in_bFlag);
    }
}

void TUnk_E5A360::fn_7100A44230(bool in_bFlag) {
    m_bSlot16Flag = in_bFlag;
}

bool TUnk_E5A360::fn_710097BC00() {
    return true;
}

TUnk_A0B2C0::~TUnk_A0B2C0() {
    if (m_pBlock) {
        AkDelete(2, m_pBlock);
        m_pBlock = 0;
    }
}

// The original calls this getter from TUnk_E5A830::fn_7100A103C0 (another SDK source file there): kept out of line.
__attribute__((noinline)) TUnk_A0B8D0Entry* TUnk_A0B8D0::fn_7100A0B8D0(AkUInt32 in_uIndex) {
    return in_uIndex < m_entries.m_length ? m_entries.m_items + in_uIndex : 0;
}

TUnk_A0B8D0Entry* TUnk_A0B8D0::fn_7100A0B760(AkUInt8 in_index) {
    bool bFound;
    TUnk_A0B8D0Entry* pEntry = BinarySearch(in_index, bFound);
    return bFound ? pEntry : 0;
}

// The block's entries from a bank: a count, the block's flag, then per entry its index, id and flag bits (bit 1 a share
// set, bit 0 the entry's m_value); the size is not counted down in this build.
AKRESULT TUnk_A0B2C0::fn_7100A0B320(AkUInt8*& io_pData, AkUInt32& io_ulDataSize) {
    AkUInt8 uNumEntries = AK::ReadBankData<AkUInt8>(io_pData);
    if (!uNumEntries) {
        return AK_Success;
    }
    if (!m_pBlock) {
        m_pBlock = AkNew(2, TUnk_A0B320);
        if (!m_pBlock) {
            return AK_InsufficientMemory;
        }
    }
    AkUInt8 bFlag = AK::ReadBankData<AkUInt8>(io_pData);
    AKRESULT eResult = AK_Success;
    for (AkUInt32 i = 0; i < uNumEntries; ++i) {
        AkUInt8 uIndex = AK::ReadBankData<AkUInt8>(io_pData);
        AkUInt32 id = AK::ReadBankData<AkUInt32>(io_pData);
        AkUInt8 bitsFlags = AK::ReadBankData<AkUInt8>(io_pData);
        if (id) {
            eResult = fn_7100A0B4A0(uIndex, id, (bitsFlags >> 1) & 1, 0);
            if (eResult != AK_Success) {
                break;
            }
        }
        bool bChanged;
        fn_7100A0BFE0(uIndex, bitsFlags & 1, &bChanged);
    }
    bool bChanged;
    fn_7100A0C160(bFlag != 0, &bChanged);
    return eResult;
}

// fn_7100A0B4A0 (set an entry at a level) is in lane v84's wip: the early returns share one epilogue here.

bool TUnk_A0B2C0::fn_7100A0B7D0() const {
    return m_pBlock ? m_pBlock->m_list.m_bFlag : false;
}

bool TUnk_A0B2C0::fn_7100A0B800(AkUInt8 in_index) {
    if (!m_pBlock) {
        return false;
    }
    TUnk_A0B8D0Entry* pEntry = m_pBlock->m_list.fn_7100A0B760(in_index);
    return pEntry && pEntry->m_id != 0;
}

bool TUnk_A0B2C0::fn_7100A0B880() {
    if (!m_pBlock) {
        return false;
    }
    for (AkUInt32 i = 0; i < m_pBlock->m_list.m_entries.m_length; ++i) {
        if (m_pBlock->m_list.m_entries.m_items[i].m_id != 0) {
            return true;
        }
    }
    return false;
}

TUnk_A0B8D0Entry* TUnk_A0B8D0::fn_7100A0B900(AkUInt8 in_index, bool in_bCreate) {
    if (in_bCreate) {
        bool bAdded;
        return fn_7100A0C600(in_index, &bAdded);
    }
    return fn_7100A0B760(in_index);
}

AkIndexablePtr<TUnk_E5A620> TUnk_A0B8D0Entry::fn_7100A0B060() const {
    AkIndexablePtr<TUnk_E5A620> pFx;
    if (m_id) {
        if (m_bFlag) {
            pFx.Attach(g_pIndex->m_items[10].fn_71009E04C0<TUnk_E5A728>(m_id));
        } else {
            pFx.Attach(g_pIndex->m_items[9].fn_71009E04C0<TUnk_E5A980>(m_id));
        }
    }
    return pFx;
}

TUnk_A0B8D0Entry* TUnk_A0B8D0::fn_7100A0C600(AkUInt8 in_index, bool* out_pbExisted) {
    TUnk_A0B8D0Entry* pEntry = BinarySearch(in_index, *out_pbExisted);
    if (!*out_pbExisted) {
        if (pEntry) {
            pEntry = m_entries.Insert((AkUInt32)(pEntry - m_entries.m_items));
        } else {
            pEntry = m_entries.AddLast();
        }
        if (pEntry) {
            pEntry->m_index = in_index;
        }
    }
    return pEntry;
}

TUnk_A0B8D0Entry* TUnk_A0B8D0::fn_7100A0BD90(AkUInt32 in_uIndex) {
    return in_uIndex < m_entries.m_length ? m_entries.m_items + in_uIndex : 0;
}

TUnk_A0B8D0Entry* TUnk_A0B8D0::fn_7100A0C2F0(AkUInt32 in_uIndex) {
    return m_entries.m_items + in_uIndex;
}

AKRESULT TUnk_A0B2C0::fn_7100A0BDC0(AkUInt8 in_index, bool in_bRendered) {
    if (!m_pBlock) {
        if (!in_bRendered) {
            return AK_Success;
        }
        m_pBlock = AkNew(2, TUnk_A0B320);
        if (!m_pBlock) {
            return AK_InsufficientMemory;
        }
    }
    TUnk_A0B8D0Entry* pEntry = m_pBlock->m_list.fn_7100A0B900(in_index, in_bRendered);
    if (!pEntry) {
        return in_bRendered ? AK_InsufficientMemory : AK_Success;
    }
    pEntry->m_bRendered = in_bRendered;
    if (in_bRendered && pEntry->m_id) {
        pEntry->m_bFlag = false;
        pEntry->m_id = 0;
        m_pOwner->fn_7100A12F10();
        m_pOwner->fn_7100A10380(in_index, 0);
    }
    return AK_Success;
}

AKRESULT TUnk_A0B2C0::fn_7100A0BFE0(AkUInt8 in_index, bool in_bValue, bool* out_pbChanged) {
    if (!m_pBlock) {
        if (!in_bValue) {
            return AK_Success;
        }
        m_pBlock = AkNew(2, TUnk_A0B320);
        if (!m_pBlock) {
            return AK_InsufficientMemory;
        }
    }
    *out_pbChanged = false;
    TUnk_A0B8D0Entry* pEntry = m_pBlock->m_list.fn_7100A0B900(in_index, in_bValue);
    if (!pEntry) {
        return in_bValue ? AK_InsufficientMemory : AK_Success;
    }
    if (pEntry->m_bRendered) {
        return AK_RenderedFX;
    }
    *out_pbChanged = pEntry->m_value != in_bValue;
    pEntry->m_value = in_bValue;
    return AK_Success;
}

AKRESULT TUnk_A0B2C0::fn_7100A0C160(bool in_bFlag, bool* out_pbChanged) {
    if (!m_pBlock) {
        if (!in_bFlag) {
            return AK_Success;
        }
        m_pBlock = AkNew(2, TUnk_A0B320);
        if (!m_pBlock) {
            return AK_InsufficientMemory;
        }
    }
    *out_pbChanged = m_pBlock->m_list.m_bFlag != in_bFlag;
    m_pBlock->m_list.m_bFlag = in_bFlag;
    return AK_Success;
}

bool TUnk_A0B8D0::fn_7100A0C4E0(const TUnk_A0B8D0* in_pOther) {
    m_entries.Copy(in_pOther->m_entries);
    m_bFlag = in_pOther->m_bFlag;
    return m_entries.m_length == in_pOther->m_entries.m_length;
}
