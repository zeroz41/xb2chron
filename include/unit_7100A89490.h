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

// Wwise (Audiokinetic) 2024.1 state manager, no symbols or RTTI: the class names are placeholders and the member names
// roles, none is the original's. Lead (inferred, not applied): TUnk_A89490 is the SDK's CAkStateMgr (AkStateMgr.cpp):
// state groups keyed by id (members, transitions, the current state), the objects that follow a state group as a
// switch, and the trigger listeners. The sound engine's init (fn_71009D1520) makes it from pool 16 (0x68 bytes) into
// lbl_71011CA620 and runs fn_7100A894E0; its term (fn_71009D1AC0) runs fn_7100A895A0.

// An object that follows the states of a group (table lbl_7100E5E3D8, constructed by fn_7100A87780; lead: the SDK's
// CAkStateAware). A group keeps its members in a list linked through m_pNextItem. Pure slots are named after the
// overriders in that table; the name is not the original's.
class TUnk_StateAware {
public:
    virtual void fn_7100A88F60() = 0;
    // slot 1: the group's new state and the transition time to it (lead: SetStateInternal).
    virtual void fn_7100A88660(AkUInt32 in_groupID, AkUInt32 in_stateID, AkInt32 in_transitionTime) = 0;

    TUnk_StateAware* m_pNextItem;  // +0x8
};

// TUnk_SwitchAware (an object that follows a switch group) is declared in unit_710097EF80.h with the switch manager.

// An object that listens to triggers (table lbl_7100E53F68 of TUnk_971F40; lead: the SDK's CAkTriggerAware). The pure
// slot is named after that table's overrider; the name is not the original's.
class TUnk_TriggerAware {
public:
    virtual void fn_7100972B80(AkUInt32 in_triggerID) = 0;
};

// The SDK's forced inlining (inferred AkForceInline; as in unit_7100A61E00.h).
#ifndef AkForceInline
#define AkForceInline inline __attribute__((always_inline))
#endif

// Array of key / value pairs, the items unordered (role name, not the original's; inferred SDK CAkKeyArray): lookups
// walk it, removal moves the last item into the hole. Pool 0; grows by half its size (at least one item).
template <typename K, typename V>
struct AkStateMap {
    struct Item {
        K key;
        V item;
    };

    Item* m_items;
    AkUInt32 m_length;
    AkUInt32 m_reserved;

    AkStateMap() : m_items(0), m_length(0), m_reserved(0) {}

    // Walks the items (inferred SDK AkArray::Iterator).
    struct Iterator {
        Item* pItem;

        Iterator& operator++() {
            ++pItem;
            return *this;
        }
        Item& operator*() { return *pItem; }
        bool operator!=(const Iterator& in_rOp) const { return pItem != in_rOp.pItem; }
    };

    Iterator Begin() {
        Iterator it;
        it.pItem = m_items;
        return it;
    }
    Iterator End() {
        Iterator it;
        it.pItem = m_items + m_length;
        return it;
    }
    Item& Last() { return *(m_items + m_length - 1); }
    // The item for in_key, added (its value left as it is) when missing; null when the array cannot grow (inferred
    // SDK CAkKeyArray::Set(key); TUnk_E5B138's out-of-line copy fn_7100A27FC0).
    V* Set(K in_key) {
        V* pSearch = Exists(in_key);
        if (!pSearch) {
            Item* pStruct = AddLast();
            if (pStruct) {
                pStruct->key = in_key;
                pSearch = &pStruct->item;
            }
        }
        return pSearch;
    }
    // Removes the item, the later ones move down (inferred SDK AkArray::Erase: memmove).
    void Erase(Item* in_pItem) {
        Item* pLastItem = m_items + (m_length - 1);
        if (in_pItem < pLastItem) {
            AKPLATFORM::AkMemMove(in_pItem, in_pItem + 1, (AkUInt32)(pLastItem - in_pItem) * sizeof(Item));
        }
        m_length--;
    }
    // Removes the item for in_key, if any (inferred SDK CAkKeyArray::Unset).
    void Unset(K in_key) {
        Item* it = FindEx(in_key);
        if (it != m_items + m_length) {
            Erase(it);
        }
    }

    Item* FindEx(K in_key) {
        Item* it = m_items;
        for (Item* itEnd = m_items + m_length; it != itEnd; ++it) {
            if (it->key == in_key) {
                break;
            }
        }
        return it;
    }
    V* Exists(K in_key) {
        Item* it = FindEx(in_key);
        if (it != m_items + m_length) {
            return &it->item;
        }
        return 0;
    }

    // Grows the reserve by in_uGrowBy items: reallocates a block it has, else allocates one and copies the items over.
    bool GrowArray(AkUInt32 in_uGrowBy) {
        AkUInt32 uNewReserve = m_reserved + in_uGrowBy;
        size_t cbNewSize = sizeof(Item) * uNewReserve;
        Item* pNewItems;
        if (m_items) {
            pNewItems = static_cast<Item*>(fn_710096C390(0, m_items, cbNewSize));
            if (!pNewItems) {
                return false;
            }
        } else {
            AkUInt32 cItems = m_length;
            pNewItems = static_cast<Item*>(fn_710096C370(0, cbNewSize));
            if (!pNewItems) {
                return false;
            }
            if (m_items && m_items != pNewItems) {
                for (AkUInt32 i = 0; i < cItems; ++i) {
                    AkPlacementNew(pNewItems + i) Item;
                    pNewItems[i] = m_items[i];
                }
                fn_710096C3B0(0, m_items);
            }
        }
        m_items = pNewItems;
        m_reserved = uNewReserve;
        return true;
    }
    // By half the reserve, at least one item.
    bool GrowArray() { return GrowArray(m_reserved == 0 ? 1 : m_reserved + (m_reserved >> 1)); }
    // Inlined into every caller (Set's out-of-line copy fn_7100A89B60 has it and the growth inlined).
    AkForceInline Item* AddLast() {
        AkUInt32 cItems = m_length;
        if (cItems >= m_reserved && !GrowArray()) {
            return 0;
        }
        if (cItems < m_reserved) {
            AkUInt32 uIndex = m_length++;
            return AkPlacementNew(m_items + uIndex) Item;
        }
        return 0;
    }
    V* Set(K in_key, const V& in_item) {
        V* pSearch = Exists(in_key);
        if (pSearch) {
            *pSearch = in_item;
        } else {
            Item* pStruct = AddLast();
            if (pStruct) {
                pStruct->key = in_key;
                pStruct->item = in_item;
                pSearch = &pStruct->item;
            }
        }
        return pSearch;
    }
    // Moves the last item into the hole; the iterator stays on it.
    Iterator EraseSwap(Iterator& in_rIter) {
        if (in_rIter.pItem < m_items + m_length - 1) {
            *in_rIter.pItem = Last();
        }
        --m_length;
        return in_rIter;
    }
    void Term() {
        if (m_items) {
            m_length = 0;
            fn_710096C3B0(0, m_items);
            m_items = 0;
            m_reserved = 0;
        }
    }
};

// A singly linked list of items from a pool block made up front, extra items from pool 0 (role name, not the
// original's; inferred SDK CAkList2 with the AkAllocAndFree policy). Removed pool items go to m_pFree.
template <typename T>
struct AkStatePoolList {
    struct ListItem {
        ListItem* pNextItem;
        T Item;
    };

    ListItem* m_pFirst;
    ListItem* m_pLast;
    ListItem* m_pFree;
    ListItem* m_pvMemStart;
    AkUInt32 m_ulMinNumListItems;
    AkUInt32 m_ulNumListItems;

    AkStatePoolList()
        : m_pFirst(0), m_pLast(0), m_pFree(0), m_pvMemStart(0), m_ulMinNumListItems(0), m_ulNumListItems(0) {}

    AKRESULT Init(AkUInt32 in_ulMinNumListItems) {
        m_pvMemStart = static_cast<ListItem*>(fn_710096C370(0, sizeof(ListItem) * in_ulMinNumListItems));
        if (!m_pvMemStart) {
            return AK_InsufficientMemory;
        }
        m_pFree = m_pvMemStart;
        m_ulMinNumListItems = in_ulMinNumListItems;
        ListItem* pItem = m_pFree;
        for (AkUInt32 i = 0; i < m_ulMinNumListItems; ++i) {
            pItem->pNextItem = pItem + 1;
            ++pItem;
        }
        (pItem - 1)->pNextItem = 0;
        return AK_Success;
    }
    bool InPool(ListItem* in_pItem) {
        return in_pItem >= m_pvMemStart && in_pItem < m_pvMemStart + m_ulMinNumListItems;
    }
    void FreeItem(ListItem* in_pItem) {
        if (InPool(in_pItem)) {
            in_pItem->pNextItem = m_pFree;
            m_pFree = in_pItem;
        } else {
            fn_710096C3B0(0, in_pItem);
        }
        --m_ulNumListItems;
    }
    void RemoveAll() {
        while (m_pFirst) {
            ListItem* pItem = m_pFirst;
            m_pFirst = pItem->pNextItem;
            if (m_pLast == pItem) {
                m_pLast = 0;
            }
            FreeItem(pItem);
        }
    }
    // Out of line in the original (fn_7100A897E0, fn_7100A89920).
    void Term();

    // A new item at the end (a spare one, else one from pool 0); null when out of memory.
    T* AddLast() {
        ListItem* pItem = m_pFree;
        if (!pItem) {
            pItem = static_cast<ListItem*>(fn_710096C370(0, sizeof(ListItem)));
            if (!pItem) {
                return 0;
            }
            pItem->pNextItem = m_pFree;
            m_pFree = pItem;
        }
        if (m_pLast) {
            m_pLast->pNextItem = pItem;
        } else {
            m_pFirst = pItem;
        }
        m_pLast = pItem;
        m_pFree = pItem->pNextItem;
        pItem->pNextItem = 0;
        ++m_ulNumListItems;
        return &m_pLast->Item;
    }
    // Unlinks in_pItem (after in_pPrev, null for the first) and frees it; returns the next one.
    ListItem* Erase(ListItem* in_pItem, ListItem* in_pPrev) {
        ListItem* pNext = in_pItem->pNextItem;
        if (m_pFirst == in_pItem) {
            m_pFirst = pNext;
        } else {
            in_pPrev->pNextItem = pNext;
        }
        if (m_pLast == in_pItem) {
            m_pLast = in_pPrev;
        }
        FreeItem(in_pItem);
        return pNext;
    }
    // The same, unlinking before it reads the next item (fn_7100A8A660 has this form, the other removals Erase's).
    ListItem* RemoveItem(ListItem* in_pItem, ListItem* in_pPrev) {
        if (m_pFirst == in_pItem) {
            m_pFirst = in_pItem->pNextItem;
        } else {
            in_pPrev->pNextItem = in_pItem->pNextItem;
        }
        ListItem* pNext = in_pItem->pNextItem;
        if (m_pLast == in_pItem) {
            m_pLast = in_pPrev;
        }
        FreeItem(in_pItem);
        return pNext;
    }
};

template <typename T>
void AkStatePoolList<T>::Term() {
    RemoveAll();
    ListItem* pItem = m_pFree;
    while (pItem) {
        ListItem* pNext = pItem->pNextItem;
        if (!InPool(pItem)) {
            fn_710096C3B0(0, pItem);
        }
        pItem = pNext;
    }
    if (m_pvMemStart) {
        fn_710096C3B0(0, m_pvMemStart);
        m_pvMemStart = 0;
    }
    m_ulMinNumListItems = 0;
    m_pFirst = 0;
    m_pLast = 0;
    m_pFree = 0;
}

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
    AkNodeGameObject* m_pGameObj;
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
    AKRESULT fn_7100A8A790(TUnk_TriggerAware* in_pTrigger, AkNodeGameObject* in_pGameObj);  // RegisterTrigger
    AKRESULT fn_7100A8A860(TUnk_TriggerAware* in_pTrigger);  // UnregisterTrigger
    // Trigger: the game object is a pointer (the trigger action passes its pending action's m_pGameObj, the message
    // queue a registry lookup or null for the invalid id).
    void fn_7100A8A960(AkUInt32 in_triggerID, AkNodeGameObject* in_pGameObj);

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
    AkUInt32* BinarySearch(AkUInt32 in_key, bool& out_bFound, AkUInt32& out_uIndex) {
        AkUInt32 uTop = 0;
        AkUInt32 uBottom = m_length;
        while (uBottom > 0) {
            AkUInt32 uThis = uBottom / 2;
            AkInt32 iIndex = uTop + uThis;
            AkUInt32 key = m_items[iIndex];
            if (key == in_key) {
                out_bFound = true;
                out_uIndex = iIndex;
                return m_items + iIndex;
            }
            if (key < in_key) {
                uTop = iIndex + 1;
                uBottom -= uThis + 1;
            } else {
                uBottom = uThis;
            }
        }
        out_bFound = false;
        out_uIndex = uTop;
        return m_items + uTop;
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

// The switch groups a watcher follows (8-byte items), ordered by group type, then id. Role name.
struct TUnk_WatchedSwitchArray : AkNodeArray<TUnk_SwitchArg> {
    // The order key: the group type above the id.
    static AkUInt64 Key(const TUnk_SwitchArg& in_arg) {
        return (static_cast<AkUInt64>(in_arg.m_eGroupType) << 32) | in_arg.m_groupID;
    }
    // Takes over the items of another array (inferred SDK AkArray::Transfer).
    void Transfer(TUnk_WatchedSwitchArray& io_source) {
        term();
        m_items = io_source.m_items;
        m_length = io_source.m_length;
        m_reserved = io_source.m_reserved;
        io_source.m_items = 0;
        io_source.m_length = 0;
        io_source.m_reserved = 0;
    }
};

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
        m_key.m_pGameObj = in_pGameObj;
        m_key.m_playingID = 0;
        m_key.m_uTarget = 0;
        m_key.m_uChannel = 0xFF;
        m_key.m_uNote = 0xFF;
        m_key.m_pVoice = 0;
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
