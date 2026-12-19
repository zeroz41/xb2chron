#ifndef UNIT_7100A54B80_H
#define UNIT_7100A54B80_H

#include "AK/SoundEngine/Common/IAkPlugin.h"
#include "AK/Tools/Common/AkLock.h"
#include "nn/os.h"
#include "unit_7100A48490.h"  // AkNodeArray

// Wwise (Audiokinetic) sound engine code with no symbols, RTTI or strings. From fn_7100A56450 on, the unit is the
// engine's registry of playing ids (inferred SDK role CAkPlayingMgr, AkPlayingMgr.cpp): 0x70-byte entries in a
// hash list keyed by the playing id, each with the game object, event id, client callback, cookie and the mask of
// callback types the client registered; notifications call the client callback outside the lock while a thread
// marker and an event let Stop/unregister wait for it. The type names below are placeholders (no name survives).

class TUnk_E5BE80;  // the voice (unit_7100979E10.h)
class TUnk_A70410;  // the game object (unit_71009F6DB0.h)

// One playing id's entry (0x70 bytes, allocated from pool 0 by fn_7100A567A0, which names it).
struct TUnk_A567A0 {
    // The client callback (inferred AkCallbackFunc): callback type bit, then the type's info structure.
    typedef void (*Callback)(AkUInt32 in_eType, void* in_pInfo);

    void* pad_0[2];
    // 0x10: the voices playing for the id (fn_7100A57980 adds one, fn_7100A57BE0 takes it out; inferred the SDK's
    // PlayingMgrItem PBI list; the name is not the original's)
    AkNodeArray<TUnk_E5BE80*> m_voices;
    AkUInt32 m_cActive;    // 0x20: starts at 1; added to and taken from by id (the name is not the original's)
    AkUInt32 m_eventID;    // 0x24 (the name is not the original's)
    AkUInt64 m_gameObjID;  // 0x28 (the name is not the original's)
    TUnk_A70410* m_pGameObj;  // 0x30: the first voice's game object, a reference held (the name is not the original's)
    void* pad_38[2];
    AkUInt32 pad_48;
    AkUInt32 m_playingID;  // 0x4C: the hash key (the name is not the original's)
    Callback m_pfnCallback;  // 0x50 (the name is not the original's)
    void* m_pCookie;                    // 0x58 (the name is not the original's)
    AkUInt32 m_uRegisteredNotif;        // 0x60: callback type mask (the name is not the original's)
    AkUInt32 pad_64;
    TUnk_A567A0* m_pNextItem;           // 0x68: next entry of the bucket (the name is not the original's)
};

// The counted object a posted event may carry (counter at +0; inferred external sources): the pending actions the
// event makes take it into their m_source.m_pData (TUnk_1CA618::fn_71009DF1A0) and release it with fn_71009D02E0.
struct TUnk_9D02E0;

// The custom parameters of a posted event (0x18 bytes; fn_7100A567A0 copies them into the entry at +0x38, counting
// the object; inferred AkCustomParamType). The names are not the original's.
struct TUnk_A567A0Params {
    TUnk_9D02E0* pSources;         // +0x00 (role inferred)
    AkUInt64 uCustomParam;         // +0x08 (role inferred)
    AkUInt32 uReserved;            // +0x10 (role unproven)
};

// The posted-event message fn_7100A56770 registers (built on the stack by TUnk_E57D28::fn_71009CFDE0: the game
// object, the new playing id, then the custom parameters). The names are not the original's.
struct TUnk_A56770Event {
    AkUInt64 gameObjID;              // +0x00
    AkUInt32 playingID;              // +0x08
    AkUInt32 uMsgData;               // +0x0C: the caller's second word (role unproven)
    TUnk_A567A0Params customParams;  // +0x10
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
        // +0x20: the label is the notification's own (pool 5): TUnk_E5F870::fn_7100ACA220 frees it once notified
        // (role from that reader; the name is not the original's).
        bool bLabelOwned;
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
        if (m_table.m_length == 0)
            return nullptr;
        AkUInt32 uiTable = in_playingID % m_table.m_length;
        TUnk_A567A0* pItem = m_table.m_items[uiTable];
        while (pItem) {
            if (pItem->m_playingID == in_playingID)
                return pItem;
            pItem = pItem->m_pNextItem;
        }
        return nullptr;
    }

    // Walks the entries bucket by bucket (inferred the SDK's AkHashListBare::Iterator; fn_7100A56680).
    struct Iterator {
        AkNodeArray<TUnk_A567A0*>* pTable;
        AkUInt32 uiTable;
        TUnk_A567A0* pItem;

        // The next entry, the first of the following buckets after the last of one.
        Iterator& operator++() {
            pItem = pItem->m_pNextItem;
            while (pItem == nullptr && ++uiTable < pTable->m_length)
                pItem = pTable->m_items[uiTable];
            return *this;
        }
        TUnk_A567A0* operator*() { return pItem; }
        bool operator!=(const Iterator& in_rOp) const { return pItem != in_rOp.pItem; }
    };
    Iterator Begin() {
        Iterator returnedIt;
        if (m_table.m_length > 0) {
            returnedIt.pTable = &m_table;
            returnedIt.uiTable = 0;
            returnedIt.pItem = m_table.m_items[0];
            while (returnedIt.pItem == nullptr && ++returnedIt.uiTable < m_table.m_length)
                returnedIt.pItem = m_table.m_items[returnedIt.uiTable];
        } else {
            returnedIt.pTable = nullptr;
            returnedIt.uiTable = 0;
            returnedIt.pItem = nullptr;
        }
        return returnedIt;
    }
    Iterator End() {
        Iterator returnedIt;
        returnedIt.pItem = nullptr;
        return returnedIt;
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

    // Empties the table and sizes it to in_uHashSize buckets, all null (false when they cannot be allocated; the set-up
    // fn_7100A56450 passes 11; inferred the SDK's AkHashListBare::Init; near miss in lane w46's wip, as fn_7100A55760).
    bool fn_7100A564C0(AkUInt32 in_uHashSize);
    // Lets go of every entry's voice list, then of the table (inferred Term; the sound engine's term fn_71009D1AC0).
    void fn_7100A56680();
    // Registers a playing id: a new entry with the client's callback, cookie and notification mask (AK_Success; out
    // of memory AK_InsufficientMemory; inferred AddPlayingID). Not written (the entry's constructor fields at +0x0,
    // +0x8 and +0x30 are not identified yet).
    AKRESULT fn_7100A567A0(AkUInt32 in_playingID, AkUInt64 in_gameObjID, const TUnk_A567A0Params* in_pParams,
                           TUnk_A567A0::Callback in_pfnCallback, void* in_pCookie, AkUInt32 in_uRegisteredNotif,
                           AkUInt32 in_eventID);
    // fn_7100A567A0 for a posted-event message (the sound engine's post paths).
    AKRESULT fn_7100A56770(const TUnk_A56770Event& in_event, TUnk_A567A0::Callback in_pfnCallback, void* in_pCookie,
                           AkUInt32 in_uRegisteredNotif, AkUInt32 in_eventID);
    // fn_7100A567A0 with no custom parameters.
    AKRESULT fn_7100A56910(AkUInt32 in_playingID, AkUInt64 in_gameObjID, TUnk_A567A0::Callback in_pfnCallback,
                           void* in_pCookie, AkUInt32 in_uRegisteredNotif, AkUInt32 in_eventID);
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
    // in_nodeID is the voice's node (TUnk_9FA300::fn_71009FAC30; TUnk_E5F870::fn_7100AC55F0 passes it); unused here.
    void fn_7100A57760(AkUInt32 in_playingID, AkUInt32 in_nodeID);
    // Calls the client back with type 0x40 when it asked for it and has a callback; returns the client's choice
    // through io_uSelection and io_uItemDone (inferred NotifyMusicPlaylistSelect).
    void fn_7100A57100(AkUInt32 in_playingID, AkUInt32 in_playlistID, AkUInt32 in_uNumPlaylistItems,
                       AkUInt32& io_uSelection, AkUInt32& io_uItemDone);
    // Fills the event fields of the caller's info and calls the client back with type 0x10 when it asked for it
    // (inferred NotifySpeakerVolumeMatrix).
    void fn_7100A57340(AkUInt32 in_playingID, EventInfo* io_pInfo);
    // Calls the client back with a music sync type (0x100 beat .. 0x2000 user cue) for the segment at in_rInfo when it
    // asked for it (TUnk_ChainItem::fn_7100971D80 calls it per bar, beat, grid, entry and exit; inferred NotifyMusic).
    void fn_7100A574A0(AkUInt32 in_playingID, AkUInt32 in_eSyncType, const SegmentInfo& in_rInfo);
    // The user cue callback (type 0x2000) for in_pszCue (not written; the music segment's fn_710097D3E0 calls it for
    // each cue in a range; inferred NotifyMusicUserCues).
    void fn_7100A57600(AkUInt32 in_playingID, SegmentInfo& in_rInfo, char* in_pszCue);
    // Calls the client back with type 4 for a marker when it asked for it and has a callback (inferred NotifyMarker).
    void fn_7100A57240(AkUInt32 in_playingID, const Marker* in_pMarker);
    // fn_7100A57240 for each marker of a batch.
    void fn_7100A57440(const MarkerNotification* in_pMarkers, AkUInt32 in_uNumMarkers);
    // Calls the client back with type 0x8000 when it has a callback and asked for it.
    void fn_7100A57860(AkUInt32 in_playingID, const TypeBit15Data* in_pData);
    // Adds the voice to the entry's list and takes a reference to its game object for the entry (once); out_uRegisteredNotif
    // gets the entry's callback mask (AK_Fail without a voice or when the list cannot grow; inferred SetPBI). Not
    // written: identical only with AkNodeArray::AddLast forced inline, which costs three matches elsewhere (lane v34).
    AKRESULT fn_7100A57980(AkUInt32 in_playingID, TUnk_E5BE80* in_pVoice, TUnk_A70410* in_pGameObj,
                           AkUInt32* out_uRegisteredNotif);
    // Takes the voice out of the entry's list, then lets fn_7100A56B20 remove the entry (inferred Remove).
    void fn_7100A57BE0(AkUInt32 in_playingID, TUnk_E5BE80* in_pVoice);
    // Adds one to the entry's active count (playing id 0: nothing).
    void fn_7100A57CE0(AkUInt32 in_playingID);
    // Takes one from the entry's active count, then lets fn_7100A56B20 remove it.
    void fn_7100A57D80(AkUInt32 in_playingID);
    // The entry's cookie, or null.
    void* fn_7100A57E20(AkUInt32 in_playingID);

    AkNodeArray<TUnk_A567A0*> m_table;  // 0x00: the buckets (their count is m_length; the name is not the original's)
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

class TUnk_9FA300;   // unit_71009F6DB0.h: the voice contexts that use a path
// Three floats (inferred the SDK's AkVector; named after the function that first takes one, not the original's name).
struct TUnk_A54A30Vector {
    // The sum by components (the path's users add its position with it; role name).
    TUnk_A54A30Vector operator+(const TUnk_A54A30Vector& in_b) const {
        TUnk_A54A30Vector v;
        v.X = X + in_b.X;
        v.Y = Y + in_b.Y;
        v.Z = Z + in_b.Z;
        return v;
    }

    AkReal32 X;
    AkReal32 Y;
    AkReal32 Z;
};
// A point of a path (0x10 bytes; inferred the SDK's AkPathVertex). Role names, not the original's.
struct TUnk_A547A0Point {
    TUnk_A54A30Vector m_position;  // +0x0
    AkInt32 m_iDuration;           // +0xC: the time to the next point in ms (fn_7100A547A0 turns it into buffer ticks)
};
// One list of points of a path's play list (0x18 bytes each; fn_7100A54FE0 keeps the array; inferred the SDK's
// AkPathListItem). The ranges randomize each point the path reaches (fn_7100A54A30); the +0x10 one moves Z and the
// +0x14 one Y. Role names, not the original's.
struct TUnk_A54FE0Vertex {
    TUnk_A547A0Point* m_pPoints;  // +0x0
    AkInt32 m_iNumPoints;         // +0x8
    AkReal32 m_fRangeX;           // +0xC
    AkReal32 m_fRangeZ;           // +0x10
    AkReal32 m_fRangeY;           // +0x14
};
// What a path moves: the voice context's m_pPathTarget (unit_71009F6DB0.h). Laid out only as far as read; role
// names, not the original's.
struct TUnk_A54AE0Target {
    AkUInt8 pad_0[0x4];
    TUnk_A54A30Vector m_position;  // +0x4: the path adds its position to it (fn_7100A54AE0)
};
struct TUnk_A54FE0State;   // a play state a path resumes from (u32 index, then the shared play list)
struct TUnk_A55260;        // a play list paths share (fn_7100A55260 makes it; AkNodeArray + 16-bit count at +0x10)

// A 3D position path (0x98 bytes from pool 0; inferred the SDK's CAkPath, AkPath.cpp): the path manager below
// allocates it and walks the running ones each buffer tick. Named after its constructor fn_7100A54640; no symbol,
// RTTI or string survives, the names are not the original's.
class TUnk_A54640 {
public:
    TUnk_A54640();   // fn_7100A54640 (zeroes the members it owns)
    ~TUnk_A54640();  // fn_7100A54680: lets go of the shared play list at +0x10
    // Frees the users array and the owned buffers, back to idle (inferred Term).
    void fn_7100A546F0();
    // Notes the tick and pauses (state 2; inferred Pause).
    void fn_7100A54B40(AkUInt32 in_uBufferTick);
    // Moves the start times by the paused ticks and runs again (state 1; inferred Resume).
    void fn_7100A54B50(AkUInt32 in_uBufferTick);
    // Moves the users' positions along the path for the tick (inferred UpdatePosition).
    void fn_7100A54F20(AkUInt32 in_uBufferTick);
    // Sets the points, the mode and the play list (shared from io_pState when it has one; inferred SetPathsList).
    AKRESULT fn_7100A54FE0(TUnk_A54FE0Vertex* in_pVertices, AkUInt32 in_uNumVertices, AkUInt32 in_uMode,
                           bool in_bFlag, TUnk_A54FE0State* io_pState);
    // Whether the path is idle (state 0; inferred IsIdle).
    bool fn_7100A54F10();
    // Sets m_bFlag (the voice's fn_7100A45500 passes bit 31 of its positioning word).
    void fn_7100A55370(bool in_bFlag);

    // Starts the path at in_uBufferTick from its current list's first point (AK_Fail without a list, 0x25 without
    // points; inferred Start). Puts the voices at the first point (fn_7100A54AE0, inline here).
    AKRESULT fn_7100A547A0(AkUInt32 in_uBufferTick);
    // Moves io_position by a random amount within the current list's ranges (inferred the SDK's RandomizePosition).
    void fn_7100A54A30(TUnk_A54A30Vector& io_position);
    // Adds the start position to each user's m_pPathTarget and keeps it as the last position.
    void fn_7100A54AE0();

    AkUInt32 m_eState;  // +0x00: 0 idle, 1 running, 2 paused (the name is not the original's)

private:
    AkUInt8 pad_4[0x4];

public:
    TUnk_A54FE0Vertex* m_pLists;         // +0x08: fn_7100A54FE0's in_pVertices (role name)
    TUnk_A1EFB0Shared* m_pPlayedLists;   // +0x10: the play list's flags, shared (the destructor lets go of it)
    TUnk_A54FE0Vertex* m_pCurrentList;   // +0x18: m_pLists + m_uCurrentList
    AkUInt16 m_uCurrentList;             // +0x20
    AkUInt16 m_uNumLists;                // +0x22: fn_7100A54FE0's in_uNumVertices
    AkUInt16 m_uCurrentPoint;            // +0x24: the next point of the current list (role name)

private:
    AkUInt8 pad_26[0x2];

public:
    // +0x28: fn_7100A54FE0's in_uMode; bit 1 marks a continuous path (the voice's slot 0 then resets its node's play
    // state; inferred the SDK's AkPathMode, ContinuousSequence = 2; the name is not the original's).
    AkUInt32 m_eMode;
    bool m_bStarted;  // +0x2C: set by fn_7100A547A0 (the manager's fn_7100A56190 then only moves the users; role name)
    bool m_bFlag;  // +0x2D: bit 31 of the positioning word (role unproven)

private:
    AkUInt8 pad_2E[2];

public:
    AkNodeArray<TUnk_9FA300*> m_potentialUsers;  // +0x30: the voice contexts that may use it (role inferred)
    AkUInt16 m_uNumUsers;           // +0x40: counted by the manager's fn_7100A55FA0 / fn_7100A56040 (role inferred)
    AkUInt16 m_uNumPotentialUsers;  // +0x42: the voices that may use it (role inferred)
    AkUInt32 m_uStartTick;          // +0x44: fn_7100A547A0's tick (role name)
    AkUInt32 m_uEndTick;            // +0x48: m_uStartTick + m_uDurationTicks (role name)
    AkUInt32 m_uDurationTicks;      // +0x4C: the current point's duration in buffer ticks, at least 1 (role name)
    AkReal32 m_fInvDuration;        // +0x50: 1 / m_uDurationTicks (role name)
    AkUInt32 m_uPauseTick;          // +0x54: fn_7100A54B40's tick (role name)
    TUnk_A54A30Vector m_startPosition;  // +0x58: the position at the current point, randomized (role name)
    TUnk_A54A30Vector m_delta;          // +0x64: to the next point's (randomized) position (role name)
    TUnk_A54A30Vector m_lastPosition;   // +0x70: the position the users were last moved by (role name)

private:
    AkUInt8 pad_7C[0xC];

public:
    AkNodeArray<void*> m_listTerm;  // +0x88: ended by fn_7100A546F0 (item type and role unknown)
};

// The path manager behind lbl_71011CA640 (g_pTickedArray, 0x18 bytes from pool 16; inferred the SDK's CAkPathManager):
// the sound engine's init builds it with fn_7100A55730 and sizes it from the init settings (+0x8, inferred
// uMaxNumPaths); the ProcessAllCommands job runs the running paths each buffer tick. Named after its global; the
// names are not the original's.
class TUnk_1CA640 {
public:
    TUnk_1CA640();   // fn_7100A55730
    ~TUnk_1CA640();  // fn_7100A55740
    // Keeps the path limit (0: 255) and reserves the list for it (inferred Init; near miss in lane w46's wip: the
    // inlined array growth's copy loop addresses differ).
    AKRESULT fn_7100A55760(AkUInt32 in_uMaxPaths);
    // Ends and frees every path, then the list (inferred Term).
    void fn_7100A55920();
    // A new path in the list, or null when the list is full or out of memory (inferred AddPathToList).
    TUnk_A54640* fn_7100A559B0();
    // Takes the path out of the list, ends and frees it (AK_PathNotFound when it is not there).
    AKRESULT fn_7100A55A60(TUnk_A54640* in_pPath);
    // Takes a voice context off the path's potential users (AK_PathNodeNotInList when it is not there); a path no
    // one uses any more leaves the list (inferred RemovePotentialUser).
    AKRESULT fn_7100A55E00(TUnk_A54640* in_pPath, TUnk_9FA300* in_pCtx);
    // Counts a user of the path (AK_Fail when it is not listed or the count is full; inferred AddPathUser).
    AKRESULT fn_7100A55FA0(TUnk_A54640* in_pPath);
    // Takes a user of the path off its count; a path no one uses any more leaves the list (inferred RemovePathUser).
    AKRESULT fn_7100A56040(TUnk_A54640* in_pPath);
    // Sets the path's points and play list (inferred SetPathsList).
    AKRESULT fn_7100A56170(TUnk_A54640* in_pPath, TUnk_A54FE0Vertex* in_pVertices, AkUInt32 in_uNumVertices,
                           AkUInt32 in_uMode, bool in_bFlag, TUnk_A54FE0State* io_pState);
    // Starts the path with the node's fn_7100A537C0 value (TUnk_9FA300::fn_71009FA480 and fn_71009FC020 call it; 0x188
    // bytes, not written; inferred Start).
    AKRESULT fn_7100A56190(TUnk_A54640* in_pPath, TUnk_A1EFB0Ref* in_pRef);
    // Pauses a running path at the audio manager's tick (AK_PathNotRunning otherwise; inferred Pause).
    AKRESULT fn_7100A56320(TUnk_A54640* in_pPath);
    // Resumes a paused path at the audio manager's tick (AK_PathNotPaused otherwise; inferred Resume).
    AKRESULT fn_7100A56370(TUnk_A54640* in_pPath);
    // Moves the running paths for the next buffer tick (the ProcessAllCommands job; inferred ProcessPathsList).
    void fn_7100A563C0(AkUInt32 in_uBufferTick);

    AkNodeArray<TUnk_A54640*> m_activePaths;  // +0x00 (the name is not the original's)
    AkUInt32 m_uMaxPaths;                     // +0x10 (the name is not the original's)
};

#endif
