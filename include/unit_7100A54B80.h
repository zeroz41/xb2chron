#ifndef UNIT_7100A54B80_H
#define UNIT_7100A54B80_H

#include "AK/SoundEngine/Common/IAkPlugin.h"
#include "AK/Tools/Common/AkLock.h"
#include "nn/os.h"

// Wwise (Audiokinetic) sound engine code with no symbols, RTTI or strings. From fn_7100A56450 on, the unit is the
// engine's registry of playing ids (inferred SDK role CAkPlayingMgr, AkPlayingMgr.cpp): 0x70-byte entries in a
// hash list keyed by the playing id, each with the game object, event id, client callback, cookie and the mask of
// callback types the client registered; notifications call the client callback outside the lock while a thread
// marker and an event let Stop/unregister wait for it. The type names below are placeholders (no name survives).

// One playing id's entry (0x70 bytes, allocated from pool 0 by fn_7100A567A0, which names it).
struct TUnk_A567A0 {
    // The client callback (inferred AkCallbackFunc): callback type bit, then the type's info structure.
    typedef void (*Callback)(AkUInt32 in_eType, void* in_pInfo);

    void* pad_0[4];
    AkUInt32 m_cActive;    // 0x20: starts at 1; added to and taken from by id (the name is not the original's)
    AkUInt32 m_eventID;    // 0x24 (the name is not the original's)
    AkUInt64 m_gameObjID;  // 0x28 (the name is not the original's)
    void* pad_30[3];
    AkUInt32 pad_48;
    AkUInt32 m_playingID;  // 0x4C: the hash key (the name is not the original's)
    Callback m_pfnCallback;  // 0x50 (the name is not the original's)
    void* m_pCookie;                    // 0x58 (the name is not the original's)
    AkUInt32 m_uRegisteredNotif;        // 0x60: callback type mask (the name is not the original's)
    AkUInt32 pad_64;
    TUnk_A567A0* m_pNextItem;           // 0x68: next entry of the bucket (the name is not the original's)
};

// The playing-id registry (inferred CAkPlayingMgr); named after its set-up fn_7100A56450 (no vtable).
class TUnk_A56450 {
public:
    // Info passed with the plain event callbacks (types 0x20, 0x80; inferred AkEventCallbackInfo).
    struct EventInfo {
        void* pCookie;
        AkUInt64 gameObjID;
        AkUInt32 playingID;
        AkUInt32 eventID;
    };
    // Info passed with the dynamic-sequence-item callback (type 2; inferred AkDynamicSequenceItemCallbackInfo).
    struct DynamicSequenceInfo {
        void* pCookie;
        AkUInt64 gameObjID;
        AkUInt32 playingID;
        AkUInt32 audioNodeID;
        void* pCustomInfo;
    };
    // Info passed with the duration callback (type 8; inferred AkDurationCallbackInfo).
    struct DurationInfo : EventInfo {
        AkReal32 fDuration;
        AkReal32 fEstimatedDuration;
        AkUInt32 audioNodeID;
        AkUInt32 mediaID;
        bool bStreaming;
    };
    // Info passed with the playlist-select callback (type 0x40; inferred AkMusicPlaylistCallbackInfo): the client
    // may change the selection, which goes back to the caller.
    struct PlaylistInfo : EventInfo {
        AkUInt32 playlistID;
        AkUInt32 uNumPlaylistItems;
        AkUInt32 uPlaylistSelection;
        AkUInt32 uPlaylistItemDone;
    };
    // The music segment's timing at a sync point (0x24 bytes; inferred AkSegmentInfo).
    struct SegmentInfo {
        AkInt32 iCurrentPosition;
        AkInt32 iPreEntryDuration;
        AkInt32 iActiveDuration;
        AkInt32 iPostExitDuration;
        AkInt32 iRemainingLookAheadTime;
        AkReal32 fBeatDuration;
        AkReal32 fBarDuration;
        AkReal32 fGridDuration;
        AkReal32 fGridOffset;
    };
    // Info passed with the music sync callbacks (inferred AkMusicSyncCallbackInfo; no event id).
    struct MusicSyncInfo {
        void* pCookie;
        AkUInt64 gameObjID;
        AkUInt32 playingID;
        SegmentInfo segmentInfo;
        AkUInt32 musicSyncType;
        const char* pszUserCueName;
    };
    // A marker of a playing source (inferred AkAudioMarker).
    struct Marker {
        AkUInt32 dwIdentifier;
        AkUInt32 dwPosition;
        const char* strLabel;
        AkUInt32 dwLabelSize;
    };
    // Info passed with the marker callback (type 4; inferred AkMarkerCallbackInfo).
    struct MarkerInfo : EventInfo {
        AkUInt32 uIdentifier;
        AkUInt32 uPosition;
        const char* strLabel;
        AkUInt32 uLabelSize;
    };
    // One element (0x28 bytes) of the marker batches fn_7100A57440 notifies: the marker and its playing id.
    struct MarkerNotification {
        Marker marker;
        AkUInt32 pad_18;
        AkUInt32 playingID;
        void* pad_20;
    };
    // The 12-byte argument of fn_7100A57860, copied into its info after the event fields.
    struct TypeBit15Data {
        AkUInt64 uData;
        AkUInt32 uSize;
    };
    struct TypeBit15Info : EventInfo {
        TypeBit15Data data;
    };

    // The entry of a playing id, or null (inferred AkHashListBare::Exists).
    TUnk_A567A0* Exists(AkUInt32 in_playingID) {
        if (m_uTableSize == 0)
            return nullptr;
        AkUInt32 uiTable = in_playingID % m_uTableSize;
        TUnk_A567A0* pItem = m_pTable[uiTable];
        while (pItem) {
            if (pItem->m_playingID == in_playingID)
                return pItem;
            pItem = pItem->m_pNextItem;
        }
        return nullptr;
    }

    // Calls the client back outside the lock (held on entry, released here): marks the calling thread and clears
    // the event for the call, so fn_7100A56A40 can wait for it from another thread.
    void CallClient(TUnk_A567A0::Callback in_pfnCallback, AkUInt32 in_eType, void* in_pInfo) {
        m_pCallbackThread = nn::os::GetCurrentThread();
        nn::os::ClearEvent(&m_callbackEvent);
        m_lock.Unlock();
        in_pfnCallback(in_eType, in_pInfo);
        m_lock.Lock();
        m_pCallbackThread = nullptr;
        m_lock.Unlock();
        nn::os::SignalEvent(&m_callbackEvent);
    }

    // Adds one to the entry's active count when it was posted with this game object and event (1), else 0.
    bool fn_7100A56960(AkUInt32 in_playingID, AkUInt64 in_gameObjID, AkUInt32 in_eventID);
    // Drops the entry's callback and the low 16 bits of its mask (inferred CancelCallback), then waits for a
    // callback running on another thread.
    void fn_7100A56A40(AkUInt32 in_playingID);
    // Takes the entry off the list and frees it when nothing keeps it (lock held, released here).
    void fn_7100A56B20(AkUInt32 in_playingID, TUnk_A567A0* in_pItem);
    // Calls the client back with type 2 when it asked for it (inferred NotifyEndOfDynamicSequenceItem).
    void fn_7100A56DA0(AkUInt32 in_playingID, AkUInt32 in_audioNodeID, void* in_pCustomInfo);
    // Calls the client back with type 8 when it asked for it (inferred NotifyDuration).
    void fn_7100A56EC0(AkUInt32 in_playingID, AkReal32 in_fDuration, AkReal32 in_fEstimatedDuration,
                       AkUInt32 in_audioNodeID, AkUInt32 in_mediaID, bool in_bStreaming);
    // Calls the client back with type 0x80 when it asked for it and has a callback.
    void fn_7100A57000(AkUInt32 in_playingID);
    // Calls the client back with type 0x20 when it has a callback and asked for it (inferred NotifyStarvation).
    void fn_7100A57760(AkUInt32 in_playingID);
    // Calls the client back with type 0x40 when it asked for it and has a callback; returns the client's choice
    // through io_uSelection and io_uItemDone (inferred NotifyMusicPlaylistSelect).
    void fn_7100A57100(AkUInt32 in_playingID, AkUInt32 in_playlistID, AkUInt32 in_uNumPlaylistItems,
                       AkUInt32& io_uSelection, AkUInt32& io_uItemDone);
    // Fills the event fields of the caller's info and calls the client back with type 0x10 when it asked for it
    // (inferred NotifySpeakerVolumeMatrix).
    void fn_7100A57340(AkUInt32 in_playingID, EventInfo* io_pInfo);
    // fn_7100A574A0 (a music sync type) and fn_7100A57600 (user cue, 0x2000) are near misses kept out of the
    // tree, not declared here.
    // Calls the client back with type 4 for a marker when it asked for it and has a callback (inferred NotifyMarker).
    void fn_7100A57240(AkUInt32 in_playingID, const Marker* in_pMarker);
    // fn_7100A57240 for each marker of a batch.
    void fn_7100A57440(const MarkerNotification* in_pMarkers, AkUInt32 in_uNumMarkers);
    // Calls the client back with type 0x8000 when it has a callback and asked for it.
    void fn_7100A57860(AkUInt32 in_playingID, const TypeBit15Data* in_pData);
    // Adds one to the entry's active count (playing id 0: nothing).
    void fn_7100A57CE0(AkUInt32 in_playingID);
    // Takes one from the entry's active count, then lets fn_7100A56B20 remove it.
    void fn_7100A57D80(AkUInt32 in_playingID);
    // The entry's cookie, or null.
    void* fn_7100A57E20(AkUInt32 in_playingID);

    TUnk_A567A0** m_pTable;     // 0x00 (the name is not the original's)
    AkUInt32 m_uTableSize;      // 0x08: bucket count (the name is not the original's)
    AkUInt32 pad_C;
    AkUInt32 m_uNumItems;       // 0x10 (the name is not the original's)
    AkUInt32 pad_14;
    CAkLock m_lock;             // 0x18 (the name is not the original's)
    nn::os::EventType m_callbackEvent;          // 0x38: cleared while a callback runs (the name is not the original's)
    nn::os::ThreadType* m_pCallbackThread;      // 0x60: the thread in a callback (the name is not the original's)
};

// What the voice context's slot 17 fills (fn_7100A46000: m_pNode's key, then the voice's playing id). Its class is
// unknown; named after its first setter, the name is not the original's.
class TUnk_A55350 {
public:
    void fn_7100A55350(AkUInt32 in_uKey);         // sets m_uKey
    void fn_7100A55360(AkUInt32 in_playingID);    // sets m_playingID

private:
    AkUInt8 pad_0[0x7C];

public:
    AkUInt32 m_uKey;       // +0x7C (role unproven)
    AkUInt32 m_playingID;  // +0x80 (role unproven)
};

// The array behind lbl_71011CA640 (g_pTickedArray; named after its global): fn_7100A563C0 walks its items (+0x0) and
// count (+0x8). Only what the audio manager calls; the name is not the original's.
class TUnk_1CA640 {
public:
    // The ProcessAllCommands job hands it the next buffer tick (role unproven).
    void fn_7100A563C0(AkUInt32 in_uBufferTick);
};

#endif
