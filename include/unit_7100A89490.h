#ifndef UNIT_7100A89490_H
#define UNIT_7100A89490_H

#include "AK/SoundEngine/Common/IAkPlugin.h"
#include "AK/SoundEngine/unit_7100195770.h"  // AkPlacementNew
#include "unit_710096A780.h"
#include "AK/Tools/NX/AkPlatformFuncs.h"  // AkMemMove
#include "unit_7100A48490.h"  // AkNodeArray
#include "unit_710097EF80.h"  // TUnk_SwitchArg, TUnk_SwitchRtpcKey, TUnk_SwitchAware
#include "unit_71009F6DB0.h"  // TUnk_A70410
#include "AK/Tools/Common/AkLock.h"
#include "AK/SoundEngine/Common/IAkStreamMgr.h"
#include "unit_71009CF7B0.h"  // g_pStreamMgr
#include <string.h>  // memmove
#include "AkAudiolib/Common/AkStatePoolList.h"
#include "unit_7100A90F00.h"  // TUnk_E5C0D8

// Wwise (Audiokinetic) 2024.1 state manager, no symbols or RTTI: the class names are placeholders and the member names
// roles, none is the original's. Lead (inferred, not applied): TUnk_A89490 is the SDK's CAkStateMgr (AkStateMgr.cpp):
// state groups keyed by id (members, transitions, the current state), the objects that follow a state group as a
// switch, and the trigger listeners. The sound engine's init (fn_71009D1520) makes it from pool 16 (0x68 bytes) into
// lbl_71011CA620 and runs fn_7100A894E0; its term (fn_71009D1AC0) runs fn_7100A895A0.

// An object that follows the states of a group (table lbl_7100E5E3D8, constructed by fn_7100A87780; lead: the SDK's
// CAkStateAware). A group keeps its members in a list linked through m_pNextItem. Pure slots are named after the
// overriders in that table; the name is not the original's.
// Slot 0 is the transition user's (TUnk_E5C0D8, unit_7100A90F00.h): the table's slot 0 fn_7100A88F60 takes a transition's
// target, value and end flag (lead: the SDK's AkStateGroupChunk is an ITransitionable).
class TUnk_StateAware : public TUnk_E5C0D8 {
public:
    TUnk_StateAware() : m_pNextItem(0) {}

    // slot 1: the group's new state and the transition time to it (lead: SetStateInternal).
    virtual void fn_7100A88660(AkUInt32 in_groupID, AkUInt32 in_stateID, AkInt32 in_transitionTime) = 0;

    TUnk_StateAware* m_pNextItem;  // +0x8
};

// The state group member a TUnk_E5E320 makes per state group it follows (table lbl_7100E5E3D8, 0x50 bytes from pool
// 2; made by TUnk_E5E320::fn_7100A87780, its functions in unit_7100A867D0). The owner keeps them in a list from its
// block (TUnk_TargetBlock::m_pTarget) linked through m_pNextLightItem. Lead (inferred, not applied): the SDK's
// AkStateGroupChunk. Named after its table; the member names are roles, not the original's.
class TUnk_E5E320;
class TUnk_E5E3D8 : public TUnk_StateAware {
public:
    // One state's entry (0x18 bytes): the block at +0x8 comes from pool 0 (role unproven).
    struct State {
        ~State() {
            if (m_pProps) {
                fn_710096C3B0(0, m_pProps);
            }
            m_pProps = 0;
        }

        AkUInt32 m_stateID;  // +0x0 (role unproven)
        void* m_pProps;      // +0x8 (role unproven)
        AkUInt8 pad_10[0x8];
    };
    // One property's value (0x10 bytes, sorted by id): its value and the transition that drives it.
    struct Value {
        AkUInt16 m_id;                // +0x0 (role unproven)
        AkReal32 m_fValue;            // +0x4 (role unproven)
        TUnk_A90F80* m_pTransition;   // +0x8 (role unproven)
    };

    TUnk_E5E3D8(TUnk_E5E320* in_pOwner, AkUInt32 in_groupID)
        : m_pNextLightItem(0), m_pOwner(in_pOwner), m_groupID(in_groupID), m_actualState(0x2CA33BDB),
          m_bFlag(false) {}

    void fn_7100A43E80(AkInt64 in_eTarget, AkReal32 in_fValue, bool in_bTerminated) override;  // fn_7100A88F60
    void fn_7100A88660(AkUInt32 in_groupID, AkUInt32 in_stateID, AkInt32 in_transitionTime) override;

    // Stops the values' transitions, the owner's slot 3 after each (lead: FlushStateTransitions; inline: its owner's
    // fn_7100A870A0 and fn_7100A88540 repeat it).
    void FlushTransitions();
    void fn_7100A88540();  // Term: the transitions, then both arrays

    TUnk_E5E3D8* m_pNextLightItem;  // +0x10: the next in the owner's list
    TUnk_E5E320* m_pOwner;          // +0x18
    AkNodeArray<State> m_states;    // +0x20 (role unproven)
    AkNodeArray<Value> m_values;    // +0x30
    AkUInt32 m_groupID;             // +0x40
    AkUInt32 m_actualState;         // +0x44: the group's state ("None" until the manager's is read)
    bool m_bFlag;                   // +0x48 (role unproven; the name is not the original's)
};

// TUnk_SwitchAware (an object that follows a switch group) is declared in unit_710097EF80.h with the switch manager.

// An object that listens to triggers (table lbl_7100E53F68 of TUnk_971F40; lead: the SDK's CAkTriggerAware). The pure
// slot is named after that table's overrider; the name is not the original's.
class TUnk_TriggerAware {
public:
    virtual void fn_7100972B80(AkUInt32 in_triggerID) = 0;
};

#include "AkAudiolib/Common/AkKeyArray.h"  // AkStateMap

// A transition between two states of a group (key of the transition times).
struct TUnk_StateTransition {
    AkUInt32 m_stateFrom;
    AkUInt32 m_stateTo;
    bool operator==(const TUnk_StateTransition& in_other) const {
        return m_stateFrom == in_other.m_stateFrom && m_stateTo == in_other.m_stateTo;
    }
};

// One state group (0x20 bytes from pool 2; lead: the SDK's AkStateGroupInfo). Its current state starts as 0x2CA33BDB,
// the id of the state "None" (the SDK's hash of "none").
struct TUnk_StateGroupInfo {
    TUnk_StateGroupInfo() : m_defaultTransitionTime(0), m_actualState(0x2CA33BDB), m_pFirstMember(0) {}
    // No destructor (an SDK AkArray has none): owners run Term() before the delete.
    void Term() {
        m_transitions.Term();
        m_pFirstMember = 0;
    }

    AkInt32 m_defaultTransitionTime;  // +0x0
    AkUInt32 m_actualState;           // +0x4
    TUnk_StateAware* m_pFirstMember;  // +0x8
    AkStateMap<TUnk_StateTransition, AkInt32> m_transitions;  // +0x10: time per transition
};

// A switch object registered on a state group (0x18-byte list items).
struct TUnk_RegisteredSwitch {
    TUnk_SwitchAware* m_pSwitch;
    AkUInt32 m_groupID;
};

// A trigger listener (0x20-byte list items): the trigger it waits for (0: any) and its game object (null: any).
struct TUnk_RegisteredTrigger {
    TUnk_TriggerAware* m_pTrigger;
    AkUInt32 m_triggerID;
    TUnk_A70410* m_pGameObj;
};

// The state manager (0x68 bytes; see above). The name is not the original's.
class TUnk_A89490 {
public:
    TUnk_A89490();   // fn_7100A89490
    ~TUnk_A89490();  // fn_7100A894C0 (empty)
    AKRESULT fn_7100A894E0();  // Init: the two lists' pools of 8 items
    void fn_7100A895A0();      // Term
    // Removes the groups (only the ones without members when in_bOnlyUnused); lead: RemoveStateGroups.
    AKRESULT fn_7100A89680(bool in_bOnlyUnused);
    AKRESULT fn_7100A89A40(AkUInt32 in_groupID);  // AddStateGroup
    AKRESULT fn_7100A89DC0(AkUInt32 in_groupID, TUnk_StateAware* in_pMember);  // AddStateGroupMember
    AKRESULT fn_7100A89E40(AkUInt32 in_groupID, AkInt32 in_transitionTime);  // the default transition time
    AKRESULT fn_7100A89EC0(AkUInt32 in_groupID, TUnk_StateAware* in_pMember);  // RemoveStateGroupMember
    // A transition time between two states (both ways when in_bBothWays); lead: AddStateTransition.
    AKRESULT fn_7100A89F80(AkUInt32 in_groupID, AkUInt32 in_stateFrom, AkUInt32 in_stateTo, AkInt32 in_time,
                           bool in_bBothWays);
    // Sets a group's state (lead: SetStateInternal).
    void fn_7100A8A1C0(AkUInt32 in_groupID, AkUInt32 in_stateID, bool in_bSkipTransitionTime, bool in_bSkipExtension);
    // Tells the switches registered on a group (lead: UpdateSwitches).
    AKRESULT fn_7100A8A360(AkUInt32 in_groupID, AkUInt32 in_stateFrom, AkUInt32 in_stateTo);
    AkUInt32 fn_7100A8A520(AkUInt32 in_groupID);  // GetState
    AKRESULT fn_7100A8A580(TUnk_SwitchAware* in_pSwitch, AkUInt32 in_groupID);  // RegisterSwitch
    AKRESULT fn_7100A8A660(TUnk_SwitchAware* in_pSwitch);  // UnregisterSwitch
    AKRESULT fn_7100A8A790(TUnk_TriggerAware* in_pTrigger, TUnk_A70410* in_pGameObj);  // RegisterTrigger
    AKRESULT fn_7100A8A860(TUnk_TriggerAware* in_pTrigger);  // UnregisterTrigger
    // Trigger: the game object is a pointer (the trigger action passes its pending action's m_pGameObj, the message
    // queue a registry lookup or null for the invalid id).
    void fn_7100A8A960(AkUInt32 in_triggerID, TUnk_A70410* in_pGameObj);

    AkStateMap<AkUInt32, TUnk_StateGroupInfo*> m_stateGroups;  // +0x0
    AkStatePoolList<TUnk_RegisteredSwitch> m_switches;         // +0x10
    bool m_bNotifying;       // +0x38: set while fn_7100A8A360 walks m_switches
    bool m_bSwitchRemoved;   // +0x39: a switch unregistered during that walk (its item is cleared, removed after)
    AkStatePoolList<TUnk_RegisteredTrigger> m_triggers;  // +0x40
};

// A hook the game may set (lbl_71011CAA10, unit_71009CF7B0's .bss; proposed name, lead: the SDK's external state
// handler): fn_7100A8A1C0 asks it first and stops when it returns true.
extern bool (*g_pExternalStateHandler)(AkUInt32 in_groupID, AkUInt32 in_stateID);

class TUnk_E5A598;

// The bucket counts of the sound engine's hash lists (lbl_7100C32A80, 27 primes from 29; proposed name, lead: the SDK's
// AkPrimeNumbers): a resize takes the first one above the current count (every hash-list resize inlines that search).
extern const AkUInt32 g_akHashPrimes[27];

// The ids a switch watcher has pinned with one priority, kept sorted (inferred SDK AkSortedKeyArray of AkFileID):
// binary search, inserts in order. Pool 0; grows by half its size (at least one item). Role names.
struct TUnk_PinnedIdArray : AkNodeArray<AkUInt32> {
    AkForceInline bool GrowArray() { return AkNodeArray<AkUInt32>::GrowArray(m_reserved == 0 ? 1 : m_reserved + (m_reserved >> 1)); }
    // Room for one item at in_uIndex, the ones after it moved up (fn_7100A8C280, out of line; lead: AkArray::Insert).
    AkUInt32* fn_7100A8C280(AkUInt32 in_uIndex);
    // The SDK's AkSortedKeyArray::BinarySearch form (the count halves; one less when the search goes up).
    AkUInt32* BinarySearch(AkUInt32 in_key, bool& out_bFound, AkUInt32& out_uIndex) {
        AkUInt32 uNumToSearch = m_length;
        AkInt32 iBase = 0;
        while (uNumToSearch > 0) {
            AkInt32 iPivot = iBase + (uNumToSearch >> 1);
            AkUInt32 pivotKey = m_items[iPivot];
            if (pivotKey == in_key) {
                out_bFound = true;
                out_uIndex = iPivot;
                return m_items + iPivot;
            }
            if (pivotKey < in_key) {
                iBase = iPivot + 1;
                uNumToSearch--;
            }
            uNumToSearch >>= 1;
        }
        out_bFound = false;
        out_uIndex = iBase;
        return m_items + iBase;
    }
    // Room for one item at the end (the base's AddLast with this array's growth); null when it cannot grow.
    AkForceInline AkUInt32* AddLast() {
        AkUInt32 cItems = m_length;
        if (cItems >= m_reserved) {
            if (!GrowArray()) {
                return 0;
            }
        }
        if (cItems < m_reserved) {
            return m_items + m_length++;
        }
        return 0;
    }
    bool Exists(AkUInt32 in_key) {
        bool bFound;
        AkUInt32 uIndex;
        BinarySearch(in_key, bFound, uIndex);
        return bFound;
    }
    // Adds the id in order unless there (fn_7100A8C020; lead: AkSortedKeyArray::Set); null when out of memory.
    AkUInt32* fn_7100A8C020(AkUInt32 in_key, bool& out_bFound);
};

// TUnk_WatchedSwitchArray (the groups a watcher follows) is in unit_7100A13620.h: TUnk_E5ACA8 holds one too.

class TUnk_E5E3F8;

// The watchers by owner and game object (lbl_71011CB830; inferred an SDK AkHashListBare): chained buckets from pool 0,
// 29 buckets at first, grown to the next prime past 0.9 items per bucket. Role name, not the original's.
struct TUnk_SwitchWatcherList {
    TUnk_SwitchWatcherList() : m_uiSize(0) {}

    AkNodeArray<TUnk_E5E3F8*> m_table;  // +0x0: the buckets
    AkUInt32 m_uiSize;                  // +0x10: the number of watchers

    AkUInt32 HashSize() const { return m_table.m_length; }
    // A fresh table of in_uHashSize empty buckets (fn_7100A8B440, out of line).
    bool fn_7100A8B440(AkUInt32 in_uHashSize);
    // Grows to the first prime above in_uCurrentSize (fn_7100A8BC20, out of line); AK_Fail when none or out of memory.
    AKRESULT fn_7100A8BC20(AkUInt32 in_uCurrentSize);
};

// table 0x7100E5E3F8: a switch watcher (0x80 bytes from pool 16; lead, inferred: the SDK's caching of the files a
// switch container may play). One per owner (a TUnk_E5A598) and game object, in the static list s_watchers: it follows
// the switch groups the owner's choice depends on and keeps the files of the current choice pinned in the stream
// manager's cache with two priorities. Named after its table; the member names are roles, not the original's.
class TUnk_E5E3F8 : public TUnk_SwitchAware {
public:
    TUnk_E5E3F8(TUnk_E5A598* in_pOwner, TUnk_A70410* in_pGameObj)
        : m_pOwner(in_pOwner), m_uPriority(0), m_uPriorityB(0), m_pNextItem(0) {
        m_key.GameObj() = in_pGameObj;
        m_key.PlayingID() = 0;
        m_key.Target() = 0;
        m_key.Channel() = 0xFF;
        m_key.Note() = 0xFF;
        m_key.Voice() = 0;
        if (in_pGameObj) {
            in_pGameObj->addRef();
        }
    }
    // Unpins its files, unregisters its groups, releases its game object (inlined into fn_7100A8B840).
    ~TUnk_E5E3F8();

    TUnk_SwitchRtpcKey* fn_710097F0C0() override;  // slot 0 (fn_7100A8BC00): its key
    // slot 1 (fn_7100A8AEC0): a watched group changed: re-pins and re-registers under the lock.
    void fn_710097F0E0(TUnk_SwitchArg in_arg, TUnk_SwitchRtpcKey* in_pKey, const AkUInt32* in_pOldValue,
                       const AkUInt32* in_pValue) override;

    // Pins the files of the owner's current choice for one changed group (0, 0: all), unpins the ones no longer
    // chosen, and fills io_args with the groups the choice depends on (fn_7100A8ABC0).
    void fn_7100A8ABC0(AkUInt32 in_groupID, AkUInt32 in_value, TUnk_WatchedSwitchArray* io_args);
    // Registers the groups of io_args it does not follow yet, unregisters the ones it no longer needs, then takes
    // io_args over (fn_7100A8AF40); false when a registration fails.
    bool fn_7100A8AF40(TUnk_WatchedSwitchArray* io_args);
    // Destroys and frees it (fn_7100A8B840).
    void fn_7100A8B840();

    // A watcher for an owner and game object, made or re-prioritized under the lock (fn_7100A8B240).
    static void fn_7100A8B240(TUnk_E5A598* in_pOwner, TUnk_A70410* in_pGameObj, AkUInt8 in_uPriority,
                              AkUInt8 in_uPriorityB);
    // Makes one and registers its groups (fn_7100A8B600); null when out of memory or a registration fails.
    static TUnk_E5E3F8* fn_7100A8B600(TUnk_E5A598* in_pOwner, TUnk_A70410* in_pGameObj, AkUInt8 in_uPriority,
                                      AkUInt8 in_uPriorityB);
    // Removes and destroys the watcher of an owner and game object (fn_7100A8B740).
    static void fn_7100A8B740(TUnk_E5A598* in_pOwner, TUnk_A70410* in_pGameObj);
    // Removes and destroys every watcher of an owner (fn_7100A8BA00; the owner's destructor calls it).
    static void fn_7100A8BA00(TUnk_E5A598* in_pOwner);

    TUnk_SwitchRtpcKey m_key;          // +0x8
    TUnk_E5A598* m_pOwner;             // +0x38
    TUnk_WatchedSwitchArray m_args;    // +0x40: the groups it registered
    TUnk_PinnedIdArray m_pinned;       // +0x50: files pinned with m_uPriority
    TUnk_PinnedIdArray m_pinnedB;      // +0x60: files pinned with m_uPriorityB
    AkUInt8 m_uPriority;               // +0x70
    AkUInt8 m_uPriorityB;              // +0x71
    TUnk_E5E3F8* m_pNextItem;          // +0x78: the next watcher of its bucket

    static CAkLock s_lock;                     // lbl_71011CB810 (proposed name)
    static TUnk_SwitchWatcherList s_watchers;  // lbl_71011CB830 (proposed name)
};

// Empty, no callers or table (fn_7100A8B220); kept as a free function until its class is known.
void fn_7100A8B220();

#endif
