#include "unit_71009CF7B0.h"
#include "unit_71009F3E60.h"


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

bool TUnk_9F3320::fn_71009F3540(AkUInt32 in_uSourceId) {
    TUnk_9F33E0* pEntry = m_media.Exists(in_uSourceId);
    if (!pEntry) {
        return false;
    }
    if (pEntry->m_pData) {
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

template <class T>
AKRESULT TUnk_9F3320::fn_71009F0760(const TUnk_9EE920Section& in_rSection, TUnk_9EB7D0* in_pSlot,
                                    TUnk_A1F340*& out_pObject) {
    AkUInt32 uSize = in_rSection.m_uSectionSize;
    AkUInt8* pData = static_cast<AkUInt8*>(const_cast<void*>(m_reader.fn_71009F8DC0(uSize)));
    if (!pData) {
        return AK_BankReadError;
    }
    AkUInt32 ulID = *reinterpret_cast<AkUInt32*>(pData);
    AkIndexItem& rIndex = g_pIndex->m_items[TUnk_9F3FA0Traits<T>::kIndex];
    AKRESULT eResult = AK_Success;
    TUnk_A1F340* pFound = rIndex.fn_71009E04C0<TUnk_A1F340>(ulID);
    T* pObject = static_cast<T*>(pFound);
    if (!pFound) {
        TUnk_A1F540 lock;
        bool bExisted = false;
        pObject = rIndex.fn_71009F3FA0<T>(ulID, bExisted);
        if (!pObject) {
            // 91: no SDK enumerator is declared for it yet (inferred AK_DuplicateUniqueID)
            eResult = bExisted ? static_cast<AKRESULT>(91) : AK_InsufficientMemory;
        } else if (!bExisted) {
            eResult = TUnk_9F3FA0Traits<T>::SetInitialValues(pObject, pData, uSize);
            if (eResult != AK_Success) {
                pObject->Release();
            }
        }
    }
    if (eResult == AK_Success) {
        fn_71009F0260(in_pSlot, pObject);
        out_pObject = pObject;
    }
    m_reader.fn_71009F91B0();
    if (eResult == static_cast<AKRESULT>(91)) {
        eResult = AK_Success;
    }
    return eResult;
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
