#include "unit_7100A54B80.h"
#include "unit_71009DB180.h"  // g_pAudioMgr
#include "unit_71009F6DB0.h"  // TUnk_A70410::addRef

bool TUnk_A54640::fn_7100A54F10() {
    return m_eState == 0;
}

void TUnk_A54640::fn_7100A55370(bool in_bFlag) {
    m_bFlag = in_bFlag;
}

TUnk_1CA640::TUnk_1CA640() : m_uMaxPaths(0) {}

TUnk_1CA640::~TUnk_1CA640() {}

AKRESULT TUnk_1CA640::fn_7100A55760(AkUInt32 in_uMaxPaths) {
    m_uMaxPaths = in_uMaxPaths ? in_uMaxPaths : 255;
    return m_activePaths.ReserveFixed(m_uMaxPaths);
}

void TUnk_1CA640::fn_7100A55920() {
    for (AkNodeArray<TUnk_A54640*>::Iterator it = m_activePaths.BeginIt(); it != m_activePaths.EndIt(); ++it) {
        TUnk_A54640* pPath = *it;
        pPath->fn_7100A546F0();
        pPath->~TUnk_A54640();
        fn_710096C3B0(0, pPath);
    }
    m_activePaths.term();
}

TUnk_A54640* TUnk_1CA640::fn_7100A559B0() {
    TUnk_A54640* pPath = 0;
    if (m_activePaths.m_length < m_uMaxPaths) {
        pPath = new (0) TUnk_A54640();
        if (pPath && !m_activePaths.AddLastFixed(pPath)) {
            pPath->~TUnk_A54640();
            fn_710096C3B0(0, pPath);
            pPath = 0;
        }
    }
    return pPath;
}

AKRESULT TUnk_1CA640::fn_7100A55A60(TUnk_A54640* in_pPath) {
    AkNodeArray<TUnk_A54640*>::Iterator it = m_activePaths.FindEx(in_pPath);
    if (it != m_activePaths.EndIt()) {
        TUnk_A54640* pPath = *it;
        m_activePaths.EraseSwap(it);
        pPath->fn_7100A546F0();
        pPath->~TUnk_A54640();
        fn_710096C3B0(0, pPath);
        return AK_Success;
    }
    return AK_PathNotFound;
}

AKRESULT TUnk_1CA640::fn_7100A55E00(TUnk_A54640* in_pPath, TUnk_9FA300* in_pCtx) {
    AKRESULT eResult = AK_Success;
    if (m_activePaths.Exists(in_pPath)) {
        AkNodeArray<TUnk_9FA300*>::Iterator it = in_pPath->m_potentialUsers.FindEx(in_pCtx);
        if (it == in_pPath->m_potentialUsers.EndIt()) {
            return AK_PathNodeNotInList;
        }
        in_pPath->m_potentialUsers.EraseSwap(it);
        --in_pPath->m_uNumPotentialUsers;
        if (!in_pPath->m_uNumUsers && !in_pPath->m_uNumPotentialUsers) {
            eResult = fn_7100A55A60(in_pPath);
        }
    }
    return eResult;
}

AKRESULT TUnk_1CA640::fn_7100A55FA0(TUnk_A54640* in_pPath) {
    if (!m_activePaths.Exists(in_pPath)) {
        return AK_Fail;
    }
    if (in_pPath->m_uNumUsers == 0xFFFF) {
        return AK_Fail;
    }
    ++in_pPath->m_uNumUsers;
    return AK_Success;
}

AKRESULT TUnk_1CA640::fn_7100A56040(TUnk_A54640* in_pPath) {
    AKRESULT eResult = AK_Success;
    if (m_activePaths.Exists(in_pPath)) {
        if (in_pPath->m_uNumUsers) {
            --in_pPath->m_uNumUsers;
        }
        if (!in_pPath->m_uNumUsers && !in_pPath->m_uNumPotentialUsers) {
            eResult = fn_7100A55A60(in_pPath);
        }
    }
    return eResult;
}

AKRESULT TUnk_1CA640::fn_7100A56170(TUnk_A54640* in_pPath, TUnk_A54FE0Vertex* in_pVertices,
                                    AkUInt32 in_uNumVertices, AkUInt32 in_uMode, bool in_bFlag,
                                    TUnk_A54FE0State* io_pState) {
    return in_pPath->fn_7100A54FE0(in_pVertices, in_uNumVertices, in_uMode, in_bFlag, io_pState);
}

AKRESULT TUnk_1CA640::fn_7100A56320(TUnk_A54640* in_pPath) {
    if (in_pPath->m_eState == 1) {
        in_pPath->fn_7100A54B40(g_pAudioMgr->GetBufferTick());
        return AK_Success;
    }
    return AK_PathNotRunning;
}

AKRESULT TUnk_1CA640::fn_7100A56370(TUnk_A54640* in_pPath) {
    if (in_pPath->m_eState == 2) {
        in_pPath->fn_7100A54B50(g_pAudioMgr->GetBufferTick());
        return AK_Success;
    }
    return AK_PathNotPaused;
}

void TUnk_1CA640::fn_7100A563C0(AkUInt32 in_uBufferTick) {
    for (AkNodeArray<TUnk_A54640*>::Iterator it = m_activePaths.BeginIt(); it != m_activePaths.EndIt(); ++it) {
        if ((*it)->m_eState == 1) {
            (*it)->fn_7100A54F20(in_uBufferTick);
        }
    }
}

void TUnk_A56450::fn_7100A56680() {
    for (Iterator it = Begin(); it != End(); ++it)
        (*it)->m_voices.term();
    m_table.term();
}

AKRESULT TUnk_A56450::fn_7100A56770(const TUnk_A56770Event& in_event, TUnk_A567A0::Callback in_pfnCallback,
                                    void* in_pCookie, AkUInt32 in_uRegisteredNotif, AkUInt32 in_eventID) {
    return fn_7100A567A0(in_event.playingID, in_event.gameObjID, &in_event.customParams, in_pfnCallback, in_pCookie,
                         in_uRegisteredNotif, in_eventID);
}

AKRESULT TUnk_A56450::fn_7100A56910(AkUInt32 in_playingID, AkUInt64 in_gameObjID,
                                    TUnk_A567A0::Callback in_pfnCallback, void* in_pCookie,
                                    AkUInt32 in_uRegisteredNotif, AkUInt32 in_eventID) {
    TUnk_A567A0Params params;
    params.uCustomParam = 0;
    params.uReserved = 0;
    params.pSources = 0;
    return fn_7100A567A0(in_playingID, in_gameObjID, &params, in_pfnCallback, in_pCookie, in_uRegisteredNotif,
                         in_eventID);
}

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

void TUnk_A56450::fn_7100A57760(AkUInt32 in_playingID, AkUInt32 /*in_nodeID*/) {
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

AKRESULT TUnk_A56450::fn_7100A57980(AkUInt32 in_playingID, TUnk_E5BE80* in_pVoice, TUnk_A70410* in_pGameObj,
                                    AkUInt32* out_uRegisteredNotif) {
    if (!in_pVoice) {
        return AK_Fail;
    }
    AkAutoLock<CAkLock> lock(m_lock);
    TUnk_A567A0* pItem = Exists(in_playingID);
    if (pItem) {
        if (!pItem->m_voices.AddLast(in_pVoice)) {
            return AK_Fail;
        }
        if (in_pGameObj && !pItem->m_pGameObj) {
            pItem->m_pGameObj = in_pGameObj;
            in_pGameObj->addRef();
        }
        *out_uRegisteredNotif = pItem->m_uRegisteredNotif;
    }
    return AK_Success;
}

void TUnk_A56450::fn_7100A57BE0(AkUInt32 in_playingID, TUnk_E5BE80* in_pVoice) {
    m_lock.Lock();
    TUnk_A567A0* pItem = Exists(in_playingID);
    if (pItem) {
        AkNodeArray<TUnk_E5BE80*>::Iterator it = pItem->m_voices.FindEx(in_pVoice);
        if (it != pItem->m_voices.EndIt())
            pItem->m_voices.Erase(it);
        fn_7100A56B20(in_playingID, pItem);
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
