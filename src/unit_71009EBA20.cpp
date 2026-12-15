#include "unit_71009CF7B0.h"
#include "unit_71009F3E60.h"
#include "unit_71009F3A30.h"  // TUnk_9F3CF0

#include <string.h>


// Wwise (Audiokinetic) 2024.1 bank manager code of unit_71009EBA20 (inferred AkBankMgr.cpp; no symbols, no RTTI).

TUnk_9F3320::TUnk_9F3320() : m_uState(1) {}

TUnk_9F3320::~TUnk_9F3320() {}

AKRESULT TUnk_9F3320::fn_71009EBE60() {
    if (!m_bankList.fn_71009F6480()) {
        return AK_InsufficientMemory;
    }
    return m_gameSync.fn_7100A5B1F0(this, g_initSettings.bBankMgrFlag);
}

void TUnk_9F3320::fn_71009EBEC0() {
    fn_71009EBF40();
    m_bankList.fn_71009F6650();
    m_mediaRelease.fn_71009F3E60();
    m_media.Term();
    fn_71009EC140();
    m_reader.fn_71009F8B30();
    m_gameSync.fn_7100A5B1C0();
}

void TUnk_9F3320::fn_71009ED520(TUnk_9EFBA0Item* in_pItem) {}

inline void TUnk_9EB340::Take(TUnk_9F33E0* in_pEntry, TUnk_9F3CF0* in_pItem) {
    TUnk_9EB7D0* pSlot = in_pItem->m_eType == 2 ? in_pItem->m_pSlot : 0;
    AkUInt8* pData = in_pItem->m_pData;
    AkUInt32 uSize = in_pItem->m_uSize;
    if (m_pEntry != in_pEntry) {
        fn_71009EB340();
        ++in_pEntry->m_uRefCount;
        m_pEntry = in_pEntry;
    }
    if (m_pSlot != pSlot) {
        if (m_pSlot) {
            m_pSlot->fn_71009EB4A0(false);
        }
        if (pSlot) {
            __atomic_fetch_add(&pSlot->m_iLoadCount, 1, __ATOMIC_SEQ_CST);
        }
        m_pSlot = pSlot;
    }
    m_pData = pData;
    m_uSize = uSize;
    ++in_pItem->m_uRefCount;
}

AKRESULT TUnk_9F33E0::fn_71009EFD60(TUnk_9EB340* io_pHandle) {
    TUnk_9F3CF0* pItem = m_pItems;
    while (pItem && pItem->m_eType != 4 && pItem->m_eType != 1) {
        pItem = pItem->m_pNextItem;
    }
    if (!pItem || m_bFlag30 || !pItem->m_pData) {
        return AK_Fail;
    }
    io_pHandle->Take(this, pItem);
    return AK_Success;
}

AKRESULT TUnk_9F3320::fn_71009EC940(TUnk_9EFBA0Item& in_rItem) {
    AKRESULT eResult = m_gameSync.fn_7100A5B8E0(
        in_rItem.m_uNumItems, in_rItem.m_uNumItems == 1 ? &in_rItem.m_uItemID : in_rItem.m_pItemIDs, &in_rItem.m_callback);
    if (in_rItem.m_uNumItems > 1) {
        fn_710096C3B0(0, in_rItem.m_pItemIDs);
        in_rItem.m_pItemIDs = 0;
    }
    NotifyCompletion(in_rItem, eResult);
    return eResult;
}

AKRESULT TUnk_9F3320::fn_71009ECB40(TUnk_9EFBA0Item& in_rItem) {
    AKRESULT eResult = m_gameSync.fn_7100A5C2A0(
        in_rItem.m_uNumItems, in_rItem.m_uNumItems == 1 ? &in_rItem.m_uItemID : in_rItem.m_pItemIDs, &in_rItem.m_callback);
    if (in_rItem.m_uNumItems > 1) {
        fn_710096C3B0(0, in_rItem.m_pItemIDs);
        in_rItem.m_pItemIDs = 0;
    }
    NotifyCompletion(in_rItem, eResult);
    return eResult;
}

void TUnk_9F3320::fn_71009ECA40(TUnk_9EFBA0Item& in_rItem) {
    m_gameSync.fn_7100A5BFC0(in_rItem.m_uNumItems,
                             in_rItem.m_uNumItems == 1 ? &in_rItem.m_uItemID : in_rItem.m_pItemIDs, &in_rItem.m_callback);
    if (in_rItem.m_uNumItems > 1) {
        fn_710096C3B0(0, in_rItem.m_pItemIDs);
        in_rItem.m_pItemIDs = 0;
    }
    NotifyCompletion(in_rItem, AK_Success);
}

void TUnk_9F3320::fn_71009ECC40(TUnk_9EFBA0Item& in_rItem) {
    m_gameSync.fn_7100A5C9A0(in_rItem.m_uNumItems,
                             in_rItem.m_uNumItems == 1 ? &in_rItem.m_uItemID : in_rItem.m_pItemIDs, &in_rItem.m_callback);
    if (in_rItem.m_uNumItems > 1) {
        fn_710096C3B0(0, in_rItem.m_pItemIDs);
        in_rItem.m_pItemIDs = 0;
    }
    NotifyCompletion(in_rItem, AK_Success);
}

AKRESULT TUnk_9F3320::fn_71009ECD40(TUnk_9EFBA0Item& in_rItem) {
    AKRESULT eResult = m_gameSync.fn_7100A5CA00(
        in_rItem.m_eGroupType, in_rItem.m_uGroupID, in_rItem.m_uNumGameSyncs,
        in_rItem.m_uNumGameSyncs == 1 ? &in_rItem.m_uGameSyncID : in_rItem.m_pGameSyncIDs, &in_rItem.m_callback);
    if (in_rItem.m_uNumGameSyncs > 1) {
        fn_710096C3B0(0, in_rItem.m_pGameSyncIDs);
        in_rItem.m_pGameSyncIDs = 0;
    }
    NotifyCompletion(in_rItem, eResult);
    return eResult;
}

void TUnk_9F3320::fn_71009ECE40(TUnk_9EFBA0Item& in_rItem) {
    m_gameSync.fn_7100A5D240(in_rItem.m_eGroupType, in_rItem.m_uGroupID, in_rItem.m_uNumGameSyncs,
                             in_rItem.m_uNumGameSyncs == 1 ? &in_rItem.m_uGameSyncID : in_rItem.m_pGameSyncIDs,
                             &in_rItem.m_callback);
    if (in_rItem.m_uNumGameSyncs > 1) {
        fn_710096C3B0(0, in_rItem.m_pGameSyncIDs);
        in_rItem.m_pGameSyncIDs = 0;
    }
    NotifyCompletion(in_rItem, AK_Success);
}

AKRESULT TUnk_9F3320::fn_71009ED1E0(TUnk_9EFBA0Item& in_rItem) {
    AKRESULT eResult = fn_71009EFBA0(&in_rItem, in_rItem.m_uPrepareKind == 1 ? 1 : 2, true, in_rItem.m_bPrepareFlag);
    NotifyCompletion(in_rItem, eResult);
    return eResult;
}

AKRESULT TUnk_9F3320::fn_71009ED2C0(TUnk_9EFBA0Item& in_rItem) {
    TUnk_9F67C0Key key = {in_rItem.m_uBankID, in_rItem.m_eBankType};
    TUnk_9EB7D0* pSlot = m_bankList.fn_71009F67C0(key, 0);
    if (pSlot) {
        if (pSlot->m_uPrepareCount) {
            --pSlot->m_uPrepareCount;
        }
        pSlot->fn_71009EBA20(false);
    }
    NotifyCompletion(in_rItem, AK_Success);
    return AK_Success;
}

AKRESULT TUnk_9F3320::fn_71009ED3C0(TUnk_9EFBA0Item& in_rItem) {
    AkAutoLock<CAkLock> lock(m_lock);
    AKRESULT eResult = AK_Success;
    TUnk_9F33E0* pEntry = m_media.Exists(in_rItem.m_uMediaID);
    if (pEntry) {
        if (--pEntry->m_uRefCount == 0) {
            TUnk_9F3320* pBankMgr = g_pBankManager;
            AkAutoLock<CAkLock> bankLock(pBankMgr->m_lock);
            pBankMgr->m_mediaRelease.fn_71009F3900(pEntry->m_uMediaID);
        } else {
            eResult = AK_Fail;
        }
    }
    NotifyCompletion(in_rItem, eResult);
    return eResult;
}

AKRESULT TUnk_9F3320::fn_71009ED530(AkUInt32 in_uFileID, AkUInt32 in_uCodecID, bool in_bIsLanguageSpecific,
                                    AkInt32 in_iPool, AkUInt32& io_uSize, AkUInt8*& out_pData) {
    m_reader.fn_71009F8B30();
    AKRESULT eResult = m_reader.fn_71009F8C10(0, in_uFileID, 0, in_uCodecID, 0, in_bIsLanguageSpecific);
    if (eResult == AK_Success) {
        if (io_uSize == ~0u) {
            TUnk_StreamInfo info;
            info.m_size = 0;
            m_reader.fn_71009F9380(info);
            io_uSize = static_cast<AkUInt32>(info.m_size);
            if (!info.m_size) {
                eResult = AK_InvalidParameter;
            }
        }
        if (eResult == AK_Success) {
            out_pData = static_cast<AkUInt8*>(fn_710096C380(in_iPool, io_uSize, 16));
            if (!out_pData) {
                eResult = AK_InsufficientMemory;
            } else {
                AkUInt32 uRead = 0;
                AKRESULT eReadResult = m_reader.fn_71009F8EE0(out_pData, io_uSize, uRead, ~0u);
                eResult = io_uSize == uRead ? AK_Success : AK_Fail;
                if (eReadResult != AK_Success) {
                    eResult = eReadResult;
                }
            }
        }
    }
    m_reader.fn_71009F8B30();
    return eResult;
}

AKRESULT TUnk_9F3320::fn_71009EE4B0(AkUInt32 in_uSize, TUnk_9EB7D0* in_pSlot) {
    if (!in_uSize) {
        return AK_Success;
    }
    in_pSlot->m_pData = static_cast<AkUInt8*>(fn_710096C380(0x20000003, in_uSize, in_pSlot->m_uAlignment));
    if (!in_pSlot->m_pData) {
        return AK_InsufficientMemory;
    }
    in_pSlot->m_uDataSize = in_uSize;
    AkUInt32 uRead = 0;
    AKRESULT eResult = m_reader.fn_71009F8EE0(in_pSlot->m_pData, in_uSize, uRead, ~0u);
    if (eResult == AK_Success && uRead != in_uSize) {
        eResult = AK_InvalidFile;
    }
    return eResult;
}

AKRESULT TUnk_9F3320::fn_71009EFA20(AkUInt32 in_uSize) {
    if (!in_uSize) {
        return AK_Success;
    }
    AKRESULT eResult = AK_Success;
    const char* pszName = static_cast<const char*>(m_reader.fn_71009F8DC0(in_uSize));
    AkUInt32 uLength = 0;
    for (const char* pszChar = pszName; *pszChar++;) {
        ++uLength;
    }
    if (uLength) {
        // the copy is strncpy's result (the original keeps no other register for it)
        char* pszCopy = strncpy(static_cast<char*>(__builtin_alloca(uLength + 1)), pszName, uLength);
        pszCopy[uLength] = 0;
        eResult = fn_71009D42C0(pszCopy);
    }
    m_reader.fn_71009F91B0();
    return eResult;
}

AKRESULT TUnk_9F3320::fn_71009EFCE0(TUnk_9EB340* io_pHandle) {
    if (!io_pHandle->m_pEntry) {
        return io_pHandle->m_pData ? AK_Success : AK_Fail;
    }
    if (io_pHandle->m_pData) {
        return AK_Success;
    }
    AkAutoLock<CAkLock> lock(m_lock);
    return io_pHandle->m_pEntry->fn_71009EFD60(io_pHandle);
}

void TUnk_9F3320::fn_71009F0220(AkUInt32 in_uBankID, AkUInt32 in_eBankType) {
    TUnk_9F67C0Key key = {in_uBankID, in_eBankType};
    TUnk_9EB7D0* pSlot = m_bankList.fn_71009F67C0(key, 0);
    if (pSlot) {
        pSlot->fn_71009EBA20(false);
    }
}

void TUnk_9F3320::fn_71009F3320(AkUInt32 in_uSourceId, AkUInt32 in_eType, TUnk_9EB340* io_pHandle, bool in_bFlag4,
                                bool in_bFlag5) {
    if (in_uSourceId == ~0u || in_eType == 2) {
        return;
    }
    AkAutoLock<CAkLock> lock(m_lock);
    TUnk_9F33E0* pEntry = m_media.Exists(in_uSourceId);
    if (pEntry && pEntry->fn_71009F33E0(io_pHandle)) {
        return;
    }
    io_pHandle->fn_71009EB640(0);
}

bool TUnk_9F33E0::fn_71009F33E0(TUnk_9EB340* io_pHandle) {
    TUnk_9F3CF0* pBest = 0;
    AkInt32 iBestSize = -1;
    for (TUnk_9F3CF0* pItem = m_pItems; pItem; pItem = pItem->m_pNextItem) {
        if ((pItem->m_eType == 2 && pItem->m_pSlot && pItem->m_pSlot->m_bUnloadQueued) || pItem->m_bFlag17) {
            continue;
        }
        if (iBestSize < (AkInt32)pItem->m_uSize) {
            pBest = pItem;
            iBestSize = pItem->m_uSize;
        }
    }
    if (!pBest) {
        io_pHandle->fn_71009EB640(this);
        return false;
    }
    io_pHandle->Take(this, pBest);
    return true;
}

bool TUnk_9F3320::fn_71009F3540(AkUInt32 in_uSourceId) {
    TUnk_9F33E0* pEntry = m_media.Exists(in_uSourceId);
    if (!pEntry) {
        return false;
    }
    if (pEntry->m_pItems) {
        return true;
    }
    return pEntry->m_bFlag30;
}

void TUnk_9F3320::fn_71009F0260(TUnk_9EB7D0* in_pSlot, TUnk_A1F340* in_pItem) {
    AkNodeArray<TUnk_A1F340*>& rItems = in_pSlot->m_loadedItems;
    if (rItems.m_length < rItems.m_reserved) {
        TUnk_A1F340** pEnd = rItems.m_items + rItems.m_length++;
        if (pEnd) {
            *pEnd = in_pItem;
        }
    }
}

// One copy per kind (fn_71009EE920 calls them; not written yet, so they are instantiated here).
template AKRESULT TUnk_9F3320::fn_71009F0760<TUnk_E5A598>(const TUnk_9EE920Section&, TUnk_9EB7D0*, TUnk_A1F340*&);
template AKRESULT TUnk_9F3320::fn_71009F0760<TUnk_E5A728>(const TUnk_9EE920Section&, TUnk_9EB7D0*, TUnk_A1F340*&);
template AKRESULT TUnk_9F3320::fn_71009F0760<TUnk_E5A830>(const TUnk_9EE920Section&, TUnk_9EB7D0*, TUnk_A1F340*&);
template AKRESULT TUnk_9F3320::fn_71009F0760<TUnk_E5A980>(const TUnk_9EE920Section&, TUnk_9EB7D0*, TUnk_A1F340*&);
template AKRESULT TUnk_9F3320::fn_71009F0760<TUnk_E5CEB0>(const TUnk_9EE920Section&, TUnk_9EB7D0*, TUnk_A1F340*&);
template AKRESULT TUnk_9F3320::fn_71009F0760<TUnk_E5E418>(const TUnk_9EE920Section&, TUnk_9EB7D0*, TUnk_A1F340*&);
template AKRESULT TUnk_9F3320::fn_71009F0760<TUnk_E5ACF8>(const TUnk_9EE920Section&, TUnk_9EB7D0*, TUnk_A1F340*&);
template AKRESULT TUnk_9F3320::fn_71009F0760<TUnk_E58FB0>(const TUnk_9EE920Section&, TUnk_9EB7D0*, TUnk_A1F340*&);
template AKRESULT TUnk_9F3320::fn_71009F0760<TUnk_9DA4A0>(const TUnk_9EE920Section&, TUnk_9EB7D0*, TUnk_A1F340*&);
template AKRESULT TUnk_9F3320::fn_71009F0760<TUnk_E5B600>(const TUnk_9EE920Section&, TUnk_9EB7D0*, TUnk_A1F340*&);
template AKRESULT TUnk_9F3320::fn_71009F0760<TUnk_E5B660>(const TUnk_9EE920Section&, TUnk_9EB7D0*, TUnk_A1F340*&);
template AKRESULT TUnk_9F3320::fn_71009F0760<TUnk_E5B6C0>(const TUnk_9EE920Section&, TUnk_9EB7D0*, TUnk_A1F340*&);
template AKRESULT TUnk_9F3320::fn_71009F0760<TUnk_E5A308>(const TUnk_9EE920Section&, TUnk_9EB7D0*, TUnk_A1F340*&);
template AKRESULT TUnk_9F3320::fn_71009F0760<TUnk_E59408>(const TUnk_9EE920Section&, TUnk_9EB7D0*, TUnk_A1F340*&);

void TUnk_9F3320::fn_71009F3080(AkUInt32 in_uID, AkUInt32 in_uArg, AkUInt32 in_eKind) {
}
