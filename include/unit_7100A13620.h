#ifndef UNIT_7100A13620_H
#define UNIT_7100A13620_H

#include "AK/SoundEngine/Common/IAkPlugin.h"
#include "unit_7100A48490.h"

// Wwise (Audiokinetic) 2024.1 switch watchers, no symbols or RTTI: known by their tables only, the names are not the
// original's.

class TUnk_A70410;
class SpatialComponentBase;  // unit_7100A70AE0.h

// Deletes the component in a game object's slot (pool 4) and empties the slot (fn_7100A13660; the spatial-audio code
// calls it with the slots at +0x40 / +0x48 of TUnk_A70410; role inferred).
void fn_7100A13660(SpatialComponentBase*& io_pComponent);
// One switch argument of TUnk_E55600 (8 bytes): a group id and its kind (8 when the node has none at that depth).
// Role names, not the original's (lead: the SDK's AkSwitchGroupKey / AkGroupType pair). Defined here (not with
// TUnk_E55600 in unit_7100979E10.h) because TUnk_E5BF98's entries hold one by value.
// Built as {0, 8} (no group): the switch watcher's sorted insert (fn_7100A16C00) default-builds the new item before it
// copies the group over, and the copy moves 5 bytes (the data size of a non-POD struct: it has a constructor).
struct TUnk_SwitchArg {
    AkUInt32 m_groupID = 0;
    AkUInt8 m_eGroupType = 8;
};

// One level of a nested key (lead, inferred: the SDK's nested AkRTPCKey levels): a field on its own 8 bytes, then the
// rest of the key. A level is "any" at its wildcard, 0, or 0xFF for the 8-bit levels (the channel and note levels of
// TUnk_E5B5A0's tree: fn_7100A2F5C0 retries a missed note with 0xFF, the object level with 0). Each level of that tree
// is given the rest of the key (fn_7100A2C100 passes key+8 to fn_7100A2F220, and so on). Role names, not the original's.
template <typename T>
inline T TUnk_E5B5A0WildcardKey() {
    return 0;
}
template <>
inline AkUInt8 TUnk_E5B5A0WildcardKey<AkUInt8>() {
    return 0xFF;
}

template <typename T, typename TNext>
struct TUnk_E5B5A0Key {
    // Whether this level and every one after it is at its wildcard.
    bool IsAny() const { return m_key == TUnk_E5B5A0WildcardKey<T>() && m_next.IsAny(); }
    // Puts this level and every one after it at its wildcard.
    void SetAny() {
        m_key = TUnk_E5B5A0WildcardKey<T>();
        m_next.SetAny();
    }
    // Whether this key fits in_filter: each of its levels is at its wildcard or equal to this one's (the voice-level
    // node's slot 31, fn_7100A6F280, tests each voice's key so; inferred: the SDK's MatchValidFields).
    bool MatchValidFields(const TUnk_E5B5A0Key& in_filter) const {
        return (in_filter.m_key == TUnk_E5B5A0WildcardKey<T>() || m_key == in_filter.m_key) &&
               m_next.MatchValidFields(in_filter.m_next);
    }

    T m_key = TUnk_E5B5A0WildcardKey<T>();
    TNext m_next;
};

// The last level of a nested key.
template <typename T>
struct TUnk_E5B5A0LeafKey {
    bool IsAny() const { return m_key == TUnk_E5B5A0WildcardKey<T>(); }
    void SetAny() { m_key = TUnk_E5B5A0WildcardKey<T>(); }
    bool MatchValidFields(const TUnk_E5B5A0LeafKey& in_filter) const {
        return in_filter.m_key == TUnk_E5B5A0WildcardKey<T>() || m_key == in_filter.m_key;
    }

    T m_key = TUnk_E5B5A0WildcardKey<T>();
};

// The game-object key a monitor registers with (0x30 bytes: object, playing id, MIDI target id, channel and note, then
// a voice; lead: the SDK's AkRTPCKey, whose accessors read the nested levels). Each field sits on its own 8 bytes (the
// monitor's deleting destructor frees 0x50 bytes; fn_710097F5A0 writes +0x18/+0x20/+0x28/+0x30/+0x38/+0x40 of the
// monitor). The defaults (0, 0, 0, 0xFF, 0xFF, null) are the levels' wildcards: TUnk_E5ACA8's implicit constructor
// sets them. Role names, not the original's.
struct TUnk_SwitchRtpcKey
    : TUnk_E5B5A0Key<TUnk_A70410*,                         // the game object
                     TUnk_E5B5A0Key<AkUInt32,              // the playing id
                                    TUnk_E5B5A0Key<AkUInt32,  // the MIDI target id
                                                   TUnk_E5B5A0Key<AkUInt8,  // the channel
                                                                  TUnk_E5B5A0Key<AkUInt8,  // the note
                                                                                 TUnk_E5B5A0LeafKey<void*> > > > > > {  // the voice
    // the game object, reference counted by the switch watchers
    TUnk_A70410*& GameObj() { return m_key; }
    TUnk_A70410* GameObj() const { return m_key; }
    AkUInt32& PlayingID() { return m_next.m_key; }
    AkUInt32& Target() { return m_next.m_next.m_key; }
    AkUInt8& Channel() { return m_next.m_next.m_next.m_key; }
    AkUInt8& Note() { return m_next.m_next.m_next.m_next.m_key; }
    AkUInt8 Note() const { return m_next.m_next.m_next.m_next.m_key; }
    void*& Voice() { return m_next.m_next.m_next.m_next.m_next.m_key; }
    void* Voice() const { return m_next.m_next.m_next.m_next.m_next.m_key; }
};

// An object that follows a switch group (lead: the SDK's CAkSwitchAware). TUnk_E55D20, the switch watcher of
// unit_7100A89490 (table lbl_7100E5E3F8) and TUnk_E5ACA8 implement it (it is passed unadjusted to the manager's
// fn_7100A144C0 / fn_7100A14860 by TUnk_E5ACA8's members); the switch
// manager registers it per group. Slot 1 takes the group by value, the game-object key and pointers to the old and the
// new value (fn_7100A8A360 passes them). Pure slots are named after TUnk_E55D20's overriders; the name is not the
// original's.
class TUnk_SwitchAware {
public:
    virtual TUnk_SwitchRtpcKey* fn_710097F0C0() = 0;
    virtual void fn_710097F0E0(TUnk_SwitchArg in_arg, TUnk_SwitchRtpcKey* in_pKey, const AkUInt32* in_pOldValue,
                               const AkUInt32* in_pValue) = 0;
};

// The switch groups a watcher follows (8-byte items), ordered by group type, then id (the 40-bit compares of
// fn_7100A16C00 / fn_7100A16DE0; inferred: the SDK's AkSortedKeyArray). Role name, not the original's.
struct TUnk_WatchedSwitchArray : AkNodeArray<TUnk_SwitchArg> {
    // The order key: the group type above the id. By value: the searches load the whole 8-byte item and mask it.
    static AkUInt64 Key(TUnk_SwitchArg in_arg) {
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
    // Halves an index range: the item of in_key, or where it would go (the SDK's AkSortedKeyArray search role).
    TUnk_SwitchArg* BinarySearch(TUnk_SwitchArg in_key, bool& out_bFound) const {
        AkInt32 iBase = 0;
        AkUInt32 uNumToSearch = m_length;
        while (uNumToSearch > 0) {
            AkInt32 iPivot = iBase + (uNumToSearch >> 1);
            TUnk_SwitchArg* pPivot = m_items + iPivot;
            AkUInt64 pivotKey = Key(*pPivot);
            if (pivotKey == Key(in_key)) {
                out_bFound = true;
                return pPivot;
            }
            if (pivotKey < Key(in_key)) {
                iBase = iPivot + 1;
                uNumToSearch--;
            }
            uNumToSearch >>= 1;
        }
        out_bFound = false;
        return m_items + iBase;
    }
    // The search as Set runs it: the item pointer is formed from m_items after out_bFound is written.
    TUnk_SwitchArg* BinarySearchSet(TUnk_SwitchArg in_key, bool& out_bFound) const {
        AkInt32 iBase = 0;
        AkUInt32 uNumToSearch = m_length;
        while (uNumToSearch > 0) {
            AkInt32 iPivot = iBase + (uNumToSearch >> 1);
            AkUInt64 pivotKey = Key(m_items[iPivot]);
            if (pivotKey == Key(in_key)) {
                out_bFound = true;
                return m_items + iPivot;
            }
            if (pivotKey < Key(in_key)) {
                iBase = iPivot + 1;
                uNumToSearch--;
            }
            uNumToSearch >>= 1;
        }
        out_bFound = false;
        return m_items + iBase;
    }
    TUnk_SwitchArg* Exists(TUnk_SwitchArg in_key) const {
        bool bFound;
        TUnk_SwitchArg* pItem = BinarySearch(in_key, bFound);
        return bFound ? pItem : 0;
    }
    // Inserts a default-built item at in_uIndex, moving the following ones up (the SDK's AkArray::Insert role).
    TUnk_SwitchArg* Insert(AkUInt32 in_uIndex) {
        AkUInt32 cItems = m_length;
        if (cItems >= m_reserved && !GrowArray()) {
            return 0;
        }
        if (cItems < m_reserved) {
            TUnk_SwitchArg* pItem = m_items + in_uIndex;
            if (in_uIndex < m_length) {
                AKPLATFORM::AkMemMove(pItem + 1, pItem, (AkUInt32)(m_length - in_uIndex) * sizeof(TUnk_SwitchArg));
            }
            AkPlacementNew(pItem) TUnk_SwitchArg;
            ++m_length;
            return m_items + in_uIndex;
        }
        return 0;
    }
    // The item of in_item's group, a copy of in_item inserted when missing; null without memory (fn_7100A16C00; the
    // SDK's AkSortedKeyArray::Set role).
    TUnk_SwitchArg* fn_7100A16C00(TUnk_SwitchArg in_item, bool& out_bExists);
    // Takes in_key's item out, the later ones move down (the SDK's AkSortedKeyArray::Unset role).
    void Unset(TUnk_SwitchArg in_key) {
        bool bFound;
        TUnk_SwitchArg* pItem = BinarySearch(in_key, bFound);
        if (bFound) {
            TUnk_SwitchArg* pItemLast = m_items + (m_length - 1);
            if (pItem < pItemLast) {
                AKPLATFORM::AkMemMove(pItem, pItem + 1, (AkUInt32)(pItemLast - pItem) * sizeof(TUnk_SwitchArg));
            }
            --m_length;
        }
    }
};

// table 0x7100E5ACA8: an object that watches switch groups for one key (0x48 bytes; lead, inferred: the SDK's
// CAkSwitchAware). Two slots and no destructor slot: its destructor (fn_7100A16A60) is not virtual. It registers each
// group of m_args with the switch manager (fn_7100A16B00) and unregisters them all (fn_7100A16EE0, and again in the
// destructor, which then frees the array). Its only derived class seen is TUnk_E56D68 (unit_710098CF00).
class TUnk_E5ACA8 : public TUnk_SwitchAware {
public:
    // The constructor is the implicit one (the key's defaults, the empty array): TUnk_E5BF98's constructor
    // value-initializes this base, which zeroes +0x8..+0x48 before those stores (fn_7100A47060); TUnk_E56D68's
    // default-initializes it (the field stores only).
    TUnk_E5ACA8() = default;
    ~TUnk_E5ACA8();  // fn_7100A16A60: restores its table, unregisters the groups, frees the array

    // slot 0: the key it registers with (the linker kept one copy of this body: fn_710097BC90, which TUnk_E5BF98's
    // table holds too). Slot 1 (a new value for a watched group) stays pure: TUnk_E56D68 and the derived contexts
    // override it.
    TUnk_SwitchRtpcKey* fn_710097F0C0() override { return &m_rtpcKey; }

    void fn_7100A16B00(TUnk_SwitchArg in_arg);  // registers one group (adds it to m_args)
    void fn_7100A16EE0();                       // unregisters every group of m_args and empties it
    // Unregisters one group (TUnk_SwitchMgr::fn_7100A14860) when m_args has it, and takes it out of m_args (binary
    // search on the 40-bit group; unit_7100A13620). Its callers drop the last entry that used the group first.
    void fn_7100A16DE0(TUnk_SwitchArg in_arg);

public:  // the node root and the voice code read the key of a listed context (unit_7100A4D340, unit_7100ACD620)
    TUnk_SwitchRtpcKey m_rtpcKey;         // +0x8
    TUnk_WatchedSwitchArray m_args;      // +0x38: the groups it registered
};


#endif
