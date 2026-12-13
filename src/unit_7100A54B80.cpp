#include "unit_7100A54B80.h"

bool TUnk_A56450::fn_7100A56960(AkUInt32 in_playingID, AkUInt64 in_gameObjID, AkUInt32 in_eventID) {
    if (!in_playingID)
        return false;
    bool bFound = false;
    m_lock.Lock();
    TUnk_A567A0* pItem = Exists(in_playingID);
    if (pItem && pItem->m_gameObjID == in_gameObjID && pItem->m_eventID == in_eventID) {
        pItem->m_cActive++;
        bFound = true;
    }
    m_lock.Unlock();
    return bFound;
}

void TUnk_A55350::fn_7100A55350(AkUInt32 in_uKey) {
    m_uKey = in_uKey;
}

void TUnk_A55350::fn_7100A55360(AkUInt32 in_playingID) {
    m_playingID = in_playingID;
}

void TUnk_A56450::fn_7100A56DA0(AkUInt32 in_playingID, AkUInt32 in_audioNodeID, void* in_pCustomInfo) {
    m_lock.Lock();
    TUnk_A567A0* pItem = Exists(in_playingID);
    if (pItem && (pItem->m_uRegisteredNotif & 2)) {
        DynamicSequenceInfo info;
        info.gameObjID = pItem->m_gameObjID;
        info.pCookie = pItem->m_pCookie;
        info.playingID = in_playingID;
        info.audioNodeID = in_audioNodeID;
        info.pCustomInfo = in_pCustomInfo;
        CallClient(pItem->m_pfnCallback, 2, &info);
        return;
    }
    m_lock.Unlock();
}

void TUnk_A56450::fn_7100A56A40(AkUInt32 in_playingID) {
    m_lock.Lock();
    TUnk_A567A0* pItem = Exists(in_playingID);
    if (pItem) {
        pItem->m_pfnCallback = nullptr;
        pItem->m_uRegisteredNotif &= 0xFFFF0000;
    }
    if (m_pCallbackThread) {
        bool bOtherThread = nn::os::GetCurrentThread() != m_pCallbackThread;
        m_lock.Unlock();
        if (bOtherThread)
            nn::os::WaitEvent(&m_callbackEvent);
        return;
    }
    m_lock.Unlock();
}

void TUnk_A56450::fn_7100A56EC0(AkUInt32 in_playingID, AkReal32 in_fDuration, AkReal32 in_fEstimatedDuration,
                                AkUInt32 in_audioNodeID, AkUInt32 in_mediaID, bool in_bStreaming) {
    m_lock.Lock();
    TUnk_A567A0* pItem = Exists(in_playingID);
    if (pItem && (pItem->m_uRegisteredNotif & 8)) {
        DurationInfo info;
        info.gameObjID = pItem->m_gameObjID;
        info.pCookie = pItem->m_pCookie;
        info.playingID = in_playingID;
        info.eventID = pItem->m_eventID;
        info.fDuration = in_fDuration;
        info.fEstimatedDuration = in_fEstimatedDuration;
        info.audioNodeID = in_audioNodeID;
        info.mediaID = in_mediaID;
        info.bStreaming = in_bStreaming;
        CallClient(pItem->m_pfnCallback, 8, &info);
        return;
    }
    m_lock.Unlock();
}

void TUnk_A56450::fn_7100A57000(AkUInt32 in_playingID) {
    m_lock.Lock();
    TUnk_A567A0* pItem = Exists(in_playingID);
    if (pItem && (pItem->m_uRegisteredNotif & 0x80) && pItem->m_pfnCallback) {
        EventInfo info;
        info.pCookie = pItem->m_pCookie;
        info.gameObjID = pItem->m_gameObjID;
        info.playingID = in_playingID;
        info.eventID = pItem->m_eventID;
        CallClient(pItem->m_pfnCallback, 0x80, &info);
        return;
    }
    m_lock.Unlock();
}

void TUnk_A56450::fn_7100A57760(AkUInt32 in_playingID) {
    m_lock.Lock();
    TUnk_A567A0* pItem = Exists(in_playingID);
    if (pItem && pItem->m_pfnCallback && (pItem->m_uRegisteredNotif & 0x20)) {
        EventInfo info;
        info.pCookie = pItem->m_pCookie;
        info.gameObjID = pItem->m_gameObjID;
        info.playingID = in_playingID;
        info.eventID = pItem->m_eventID;
        CallClient(pItem->m_pfnCallback, 0x20, &info);
        return;
    }
    m_lock.Unlock();
}

void TUnk_A56450::fn_7100A57100(AkUInt32 in_playingID, AkUInt32 in_playlistID, AkUInt32 in_uNumPlaylistItems,
                                AkUInt32& io_uSelection, AkUInt32& io_uItemDone) {
    m_lock.Lock();
    TUnk_A567A0* pItem = Exists(in_playingID);
    if (pItem && (pItem->m_uRegisteredNotif & 0x40) && pItem->m_pfnCallback) {
        PlaylistInfo info;
        info.pCookie = pItem->m_pCookie;
        info.gameObjID = pItem->m_gameObjID;
        info.playingID = in_playingID;
        info.eventID = pItem->m_eventID;
        info.playlistID = in_playlistID;
        info.uNumPlaylistItems = in_uNumPlaylistItems;
        info.uPlaylistSelection = io_uSelection;
        info.uPlaylistItemDone = io_uItemDone;
        CallClient(pItem->m_pfnCallback, 0x40, &info);
        io_uSelection = info.uPlaylistSelection;
        io_uItemDone = info.uPlaylistItemDone;
        return;
    }
    m_lock.Unlock();
}

void TUnk_A56450::fn_7100A57240(AkUInt32 in_playingID, const Marker* in_pMarker) {
    m_lock.Lock();
    TUnk_A567A0* pItem = Exists(in_playingID);
    // The entry is known to be there: the lookup's result is used without a test.
    if ((pItem->m_uRegisteredNotif & 4) && pItem->m_pfnCallback) {
        MarkerInfo info;
        info.pCookie = pItem->m_pCookie;
        info.gameObjID = pItem->m_gameObjID;
        info.playingID = in_playingID;
        info.eventID = pItem->m_eventID;
        info.uIdentifier = in_pMarker->dwIdentifier;
        info.uPosition = in_pMarker->dwPosition;
        info.strLabel = in_pMarker->strLabel;
        info.uLabelSize = in_pMarker->dwLabelSize;
        CallClient(pItem->m_pfnCallback, 4, &info);
        return;
    }
    m_lock.Unlock();
}

void TUnk_A56450::fn_7100A57340(AkUInt32 in_playingID, EventInfo* io_pInfo) {
    m_lock.Lock();
    TUnk_A567A0* pItem = Exists(in_playingID);
    if (pItem && (pItem->m_uRegisteredNotif & 0x10)) {
        io_pInfo->pCookie = pItem->m_pCookie;
        io_pInfo->gameObjID = pItem->m_gameObjID;
        io_pInfo->playingID = in_playingID;
        io_pInfo->eventID = pItem->m_eventID;
        CallClient(pItem->m_pfnCallback, 0x10, io_pInfo);
        return;
    }
    m_lock.Unlock();
}

void TUnk_A56450::fn_7100A57440(const MarkerNotification* in_pMarkers, AkUInt32 in_uNumMarkers) {
    for (AkUInt32 i = 0; i < in_uNumMarkers; ++i)
        fn_7100A57240(in_pMarkers[i].playingID, &in_pMarkers[i].marker);
}

void TUnk_A56450::fn_7100A57860(AkUInt32 in_playingID, const TypeBit15Data* in_pData) {
    m_lock.Lock();
    TUnk_A567A0* pItem = Exists(in_playingID);
    if (pItem && pItem->m_pfnCallback && (pItem->m_uRegisteredNotif & 0x8000)) {
        TypeBit15Info info;
        info.pCookie = pItem->m_pCookie;
        info.gameObjID = pItem->m_gameObjID;
        info.playingID = in_playingID;
        info.eventID = pItem->m_eventID;
        info.data.uData = in_pData->uData;
        info.data.uSize = in_pData->uSize;
        CallClient(pItem->m_pfnCallback, 0x8000, &info);
        return;
    }
    m_lock.Unlock();
}

void TUnk_A56450::fn_7100A57CE0(AkUInt32 in_playingID) {
    if (!in_playingID)
        return;
    AkAutoLock<CAkLock> lock(m_lock);
    TUnk_A567A0* pItem = Exists(in_playingID);
    if (pItem)
        pItem->m_cActive++;
}

void TUnk_A56450::fn_7100A57D80(AkUInt32 in_playingID) {
    m_lock.Lock();
    TUnk_A567A0* pItem = Exists(in_playingID);
    if (pItem) {
        pItem->m_cActive--;
        fn_7100A56B20(in_playingID, pItem);
        return;
    }
    m_lock.Unlock();
}

void* TUnk_A56450::fn_7100A57E20(AkUInt32 in_playingID) {
    AkAutoLock<CAkLock> lock(m_lock);
    TUnk_A567A0* pItem = Exists(in_playingID);
    return pItem ? pItem->m_pCookie : nullptr;
}
