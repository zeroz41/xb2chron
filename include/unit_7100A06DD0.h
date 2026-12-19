#ifndef UNIT_7100A06DD0_H
#define UNIT_7100A06DD0_H

#include "AK/SoundEngine/Common/IAkPlugin.h"
#include "unit_71009743E0.h"
#include "unit_7100A90F00.h"
#include "unit_7100A48490.h"  // AkNodeArray
#include "AK/SoundEngine/Common/AkIndexable.h"  // AkIndexablePtr
#include "unit_7100A35800.h"  // TUnk_A38D40 (TUnk_A3A390Params::m_ctxs)

// Wwise (Audiokinetic) 2024.1 code of unit_7100A06DD0, no symbols or RTTI: the names are not the original's.

class TUnk_E59980;

// table 0x7100E5A348 (one slot, fn_7100A084A0, over TUnk_E5C0D8's; 0x20 bytes): a fade of a bus (TUnk_E59980) that a
// transition drives. unit_71009F7060's fn_7100A006E0 makes one in the bus's lists at +0x138 / +0x160 and starts its
// transition (fn_7100A919A0); the bus's destructor stops every one (fn_7100A08430). Role names, not the original's.
class TUnk_E5A348 : public TUnk_E5C0D8 {
public:
    // fn_7100A084A0 (not written; stores the new value at m_fValue).
    void fn_7100A43E80(AkInt64 in_eTarget, AkReal32 in_fValue, bool in_bTerminated) override;
    // Gives the running transition back to the transition manager and clears it; AK_Success.
    AKRESULT fn_7100A08430();
    // Takes the bus and clears the rest; AK_Success (fn_7100A006E0 calls it on a new one).
    AKRESULT fn_7100A08480(TUnk_E59980* in_pBus);

    TUnk_E59980* m_pBus;          // +0x8 (role unproven)
    TUnk_A90F80* m_pTransition;   // +0x10
    AkReal32 m_fValue;            // +0x18: slot fn_7100A084A0 stores the new value (role unproven)
    bool m_bActive;               // +0x1C (role unproven)
};

class TUnk_E5B8A0;  // AkAudiolib/Common/TUnk_E5B198.h
class TUnk_E5CEB0;  // unit_7100A61E00.h
class TUnk_PlaylistInfo;  // unit_7100A5D500.h

// The loop state of a TUnk_A06E20Item (3 bytes of data: a copy moves a short and a byte, the constructor makes it
// non-POD). Lead, inferred: the SDK's AkLoop; role names, not the original's.
struct TUnk_A06E20Loop {
    TUnk_A06E20Loop() : m_iCount(0), m_bEnabled(false), m_bInfinite(false) {}

    AkInt16 m_iCount;          // +0x0
    AkUInt8 m_bEnabled : 1;    // +0x2 bit 0
    AkUInt8 m_bInfinite : 1;   // +0x2 bit 1
};

// One item of TUnk_A06E20 (0x28 bytes): the container (counted), a copy of its play-list state, the loop state, the
// node (counted) and its list. Lead, inferred: the SDK's CAkContinueListItem (m_pContainer, m_pContainerInfo,
// m_LoopingInfo, m_pMultiPlayNode, m_pAlternateContList); role names, not the original's.
struct TUnk_A06E20Item {
    TUnk_A06E20Item();   // fn_7100A06C10
    ~TUnk_A06E20Item();  // fn_7100A06C30: destroys the play-list state, then releases the node and the container
    // fn_7100A06CC0: takes the container and node (counted), a clone of the play-list state sized for the container's
    // play list, the loop state and the list (not written: 14 words of tail duplication, see the lane notes).
    TUnk_A06E20Item& operator=(const TUnk_A06E20Item& in_item);

    AkIndexablePtr<TUnk_E5CEB0> m_pContainer;  // +0x0 (role unproven)
    TUnk_PlaylistInfo* m_pContainerInfo;       // +0x8 (role unproven)
    TUnk_A06E20Loop m_loop;                    // +0x10
    AkIndexablePtr<TUnk_E5B8A0> m_pNode;       // +0x18 (role unproven)
    TUnk_A06E20* m_pAltList;  // +0x20: a list m_pNode keeps a count of (role unproven)
};

// A reference-counted list of 0x28-byte items (no table; items at +0x0, count +0x8, capacity +0xC, count of references
// +0x10, not atomic). TUnk_E5A360 (the voice for kind-1 parameters) keeps one. Inferred the SDK's CAkContinuationList
// role; named after its release function, the name is not the original's.
class TUnk_A06E20 {
public:
    TUnk_A06E20();  // fn_7100A06DC0 (unit_7100A03900): empty, one reference
    // Makes one from pool 0 (the constructor stays out of line; lead, inferred: the SDK's CAkContinuationList::Create).
    static TUnk_A06E20* fn_7100A06DD0();
    void fn_7100A06E10();  // adds a reference
    // Drops a reference; at 0 each item's node and list go to the node's fn_7100A3A2C0, the items are destroyed
    // (fn_7100A06C30), the array and the list go back to pool 0.
    void fn_7100A06E20();

    AkNodeArray<TUnk_A06E20Item> m_items;  // +0x0 (the name is not the original's)
    AkInt32 m_iRefCount;  // +0x10 (the name is not the original's)
};

// A counted pointer to a continuation list: a copy takes a reference, the destructor gives it back (lead, inferred: the
// SDK's CAkSmartPtr<CAkContinuationList>; TUnk_E58418's constructor copies one, its destructor releases it after
// m_modData; play parameters hold one in TUnk_A3A390Params). Attach takes over a reference already raised and releases
// the one it held; an assignment raises the new one's count first. The name is not the original's.
class TUnk_A06E20Ptr {
public:
    TUnk_A06E20Ptr() : m_pList(0) {}
    TUnk_A06E20Ptr(const TUnk_A06E20Ptr& in_rOther) : m_pList(in_rOther.m_pList) {
        if (m_pList) {
            m_pList->fn_7100A06E10();
        }
    }
    ~TUnk_A06E20Ptr() {
        if (m_pList) {
            m_pList->fn_7100A06E20();
            m_pList = 0;
        }
    }
    TUnk_A06E20Ptr& operator=(TUnk_A06E20* in_pList) {
        if (in_pList) {
            in_pList->fn_7100A06E10();
        }
        Attach(in_pList);
        return *this;
    }
    void Attach(TUnk_A06E20* in_pList) {
        TUnk_A06E20* pOld = m_pList;
        m_pList = in_pList;
        if (pOld) {
            pOld->fn_7100A06E20();
        }
    }

    TUnk_A06E20* m_pList;
};

// The continuation parameters of a play (fn_7100A260E0 builds one on its stack; the play parameters point at another,
// TUnk_97A5F0Params::m_pContParams). Lead, inferred: the SDK's ContParams; role names, not the original's.
class TUnk_A54640;  // the path (unit_7100A54B80.h)
// What TUnk_A3A390Params::m_pPathInfo points at: the path a play follows (lead, inferred: the SDK's AkPathInfo; role
// names, not the original's).
struct TUnk_A39FA0PathInfo {
    TUnk_A54640* m_pPath;  // +0x0
};

// The continuation parameters of a play (0x40 bytes; fn_7100A260E0 builds one on its stack from the play's, the play
// parameters point at another, TUnk_97A5F0Params::m_pContParams). Lead, inferred: the SDK's ContParams; role names, not
// the original's.
struct TUnk_A3A390Params {
    // Takes in_pFrom's transitions, path and flags (not its list or contexts) and registers this as a user of the
    // path with the path manager (g_pTickedArray), keeping the path to give back (fn_7100A39FA0).
    explicit TUnk_A3A390Params(TUnk_A3A390Params* in_pFrom);
    // Gives the path back to the path manager, releases the contexts and the list (fn_7100A3A030).
    ~TUnk_A3A390Params();

    TUnk_A90F80* m_pPlayStopTransition;     // +0x0 (role unproven)
    TUnk_A90F80* m_pPauseResumeTransition;  // +0x8 (role unproven)
    TUnk_A39FA0PathInfo* m_pPathInfo;       // +0x10
    TUnk_A06E20Ptr m_spContList;            // +0x18: the continuation list
    AkUInt32 m_uFadeFlags;                  // +0x20: copied as one word (role unproven)
    TUnk_A38D40 m_ctxs;                     // +0x28: modulator contexts (role unproven)
    TUnk_A54640* m_pPath;                   // +0x38: the path this registered with (role name)
};

struct TUnk_97A5F0Params;  // unit_71009743E0.h

// A continuation list a multi-play node keeps a count on while a play is being set up (fn_7100A260E0 and the switch
// container's slot 87 make one on the stack). Lead, inferred: the SDK's SafeContinuationList; named after its
// constructor, the name is not the original's.
class TUnk_A39F00 {
public:
    // Takes the play's continuation list (with a reference) and counts it in in_pNode's list, unless the play is a
    // plain one (kind 0) or has none (fn_7100A39F00).
    TUnk_A39F00(TUnk_97A5F0Params& in_rParams, TUnk_E5B8A0* in_pNode);

    TUnk_A06E20Ptr m_spList;  // +0x0
};

// Empty, with no references in code or data (4 bytes between the list's release and fn_7100A06F20; role unknown).
void fn_7100A06F00();

// The key of a g_pluginDataTable entry: a bus, a game object and a plug-in id (type, company and plug-in number packed as
// type + company << 4 + plug-in << 16). Its constructor zeroes it (the grow copy, fn_7100A07380, builds each new entry
// so). Lead, inferred: the SDK's plug-in custom game data; role names, not the original's.
struct TUnk_A06F20Key {
    TUnk_A06F20Key() : m_busID(0), m_gameObjID(0), m_pluginID(0) {}

    AkUInt32 m_busID;      // +0x0
    AkUInt64 m_gameObjID;  // +0x8
    AkUInt32 m_pluginID;   // +0x10
};

// The block of a g_pluginDataTable entry (role names, not the original's).
struct TUnk_A06F20Block {
    void* m_pData;     // +0x0
    AkUInt32 m_uSize;  // +0x8
    bool m_bOwned;     // +0xC: the table gives the block back to pool 5
};

// One entry of g_pluginDataTable (0x28 bytes; the grow copy moves all 0x28 bytes, so the block is a member of its own:
// the SDK's MapStruct of a key array reads like this, inferred).
struct TUnk_A06F20Record {
    TUnk_A06F20Key m_key;      // +0x0
    TUnk_A06F20Block m_block;  // +0x18
};

// The table of plug-in data blocks (lbl_71011CACD8; the name is not the original's). Its grow step
// AkNodeArray<TUnk_A06F20Record>::GrowArray() is out of line (fn_7100A07380).
struct TUnk_A06F20Table : public AkNodeArray<TUnk_A06F20Record> {
    // The entry of the key, else the end (inline; the SDK's AkKeyArray::FindEx role, inferred).
    TUnk_A06F20Record* Find(AkUInt32 in_busID, AkUInt64 in_gameObjID, AkUInt32 in_pluginID) {
        Iterator it = BeginIt();
        // The key is compared through the item pointer: a member compare (a reference) lets the compiler load the
        // second field early, which the original does not.
        for (; it != EndIt(); ++it) {
            if (it.pItem->m_key.m_busID == in_busID && it.pItem->m_key.m_pluginID == in_pluginID &&
                it.pItem->m_key.m_gameObjID == in_gameObjID) {
                break;
            }
        }
        return it.pItem;
    }
};
extern TUnk_A06F20Table g_pluginDataTable;

// Sets (in_pData non-null) or removes the block of a bus, game object and plug-in (type, company, number); an owned
// block goes back to pool 5 when it is replaced or removed, or when there is no room (AK_InsufficientMemory).
// Callers: TUnk_1CA618::fn_71009DD060, fn_7100B29E80, fn_7100B2A520. Lead, inferred: the SDK's
// SendPluginCustomGameData; role unproven.
AKRESULT fn_7100A06F20(AkUInt32 in_busID, AkUInt64 in_gameObjID, AkUInt8 in_eType, AkUInt32 in_uCompanyID,
                       AkUInt32 in_uPluginID, void* in_pData, AkUInt32 in_uSize, bool in_bOwned);
// A plug-in's data block (pointer and size) for a kind, game object and id, from the 0x28-byte entries of the table at
// lbl_71011CACD8; the entry of game object -1 answers when there is none for the object (callers: the source plug-in
// node's fn_7100ACE470, TUnk_E5F358::fn_7100ABD220, both with kind 0; role unproven).
void fn_7100A071C0(AkUInt32 in_uKind, AkUInt64 in_gameObjID, AkUInt32 in_uID, void*& out_rpData,
                   AkUInt32& out_rDataSize);
// The lower engine's term (fn_7100A988F0) calls it: gives back the owned blocks of g_pluginDataTable and its array
// (role unproven).
void fn_7100A072C0();

#endif
