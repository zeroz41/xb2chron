#ifndef CLASSES_TUNK_A17B50_H
#define CLASSES_TUNK_A17B50_H

// A switch group's entry in the switch manager and its value store (code in unit_7100A17480). Kept out of
// unit_7100A17480.h: unit_71009F6DB0.h includes that header for TUnk_A1ECE0, and these types need unit_7100A2B760.h,
// whose includes reach unit_71009F6DB0.h (an include cycle).
// Wwise (Audiokinetic) 2024.1 code with no symbols or RTTI; the names are placeholders and roles, not the original's.

#include "AK/SoundEngine/Common/IAkPlugin.h"
#include "unit_7100A2B760.h"  // TUnk_E5B5A0Node, TUnk_E5B5A0List
#include "unit_710097EF80.h"  // TUnk_SwitchAware
#include "unit_7100A90F00.h"  // TUnk_E5C0D8
#include "unit_71009F6DB0.h"  // TUnk_9DA4A0::Curve

// The value index kept per game-object key in a switch group's entry (TUnk_A17B50's +0x40 tree): the levels of
// TUnk_E5B5A0's tree (object, playing id, target id, channel, note, then leaves keyed by the voice) with a 16-bit
// value, an index into the entry's value pool. The levels are 0x20 (object), 0x18 (the others) and 0x10 (leaves)
// bytes (fn_7100A19BA0 and its level gets). Role names, not the original's.
typedef TUnk_E5B5A0LastNode<AkUInt8, AkUInt16, void*> TUnk_A17B50NoteNode;
typedef TUnk_E5B5A0Node<AkUInt8, AkUInt16, TUnk_A17B50NoteNode> TUnk_A17B50MidiChannelNode;
typedef TUnk_E5B5A0Node<AkUInt32, AkUInt16, TUnk_A17B50MidiChannelNode> TUnk_A17B50TargetNode;
typedef TUnk_E5B5A0Node<AkUInt32, AkUInt16, TUnk_A17B50TargetNode> TUnk_A17B50PlayingNode;
typedef TUnk_E5B5A0Node<TUnk_A70410*, AkUInt16, TUnk_A17B50PlayingNode> TUnk_A17B50ObjectNode;
struct TUnk_A17B50Values;
class TUnk_A17B50;

// table 0x7100E5ACE0 (this unit's .data; one slot, no destructor slot): a switch group driven by a game parameter (0x30
// bytes from pool 16, made by fn_7100A19340 for the switch manager's fn_7100A15C20). Its curve turns the parameter's
// value into the group's switch value, which it sets on its owner; the switch manager's fn_7100A14680 takes it out of
// the parameter's listener list (lead, inferred: the SDK's game-parameter-to-switch conversion). Named after its
// table; the names are not the original's.
class TUnk_E5ACE0 : public TUnk_E5B5A0Listener {
public:
    // slot 0: the parameter changed for a key (old and new value); converts the new one through the curve and sets it
    // on the owner (fn_7100A19450, not written).
    void fn_7100A19450(TUnk_SwitchArg in_param, TUnk_SwitchRtpcKey* in_pKey, const AkReal32* in_pOldValue,
                       const AkReal32* in_pValue) override;

    TUnk_9DA4A0::Curve m_curve;  // +0x8
    TUnk_A17B50* m_pOwner;       // +0x20
    TUnk_SwitchArg m_arg;        // +0x28: the game parameter
};

// The tree's root (TUnk_A17B50's +0x40): the root level, and the unset that gives the values it drops back to the
// entry's value pool. The root's own key is never read; it is at most 2 bytes (the value is at +0x2 of the root):
// AkUInt16 is a guess. Role names, not the original's.
struct TUnk_A17B50Tree : TUnk_E5B5A0Node<AkUInt16, AkUInt16, TUnk_A17B50ObjectNode> {
    // Unsets the value for the key, the pool getting back what is dropped; whether there was one (fn_7100A1A640:
    // the lower levels follow at fn_7100A1A820 and on, freeing values' transition users and terming emptied children
    // with fn_7100A198C0). Not written.
    bool fn_7100A1A640(TUnk_A17B50Values& io_values, SearchKey& in_key);
    // Unsets the values of every key in_key matches (a zero object level matches every object), the pool getting
    // back what is dropped; out_key gets the key of the level being walked (fn_7100A1B1A0: the lower levels follow
    // at fn_7100A1B480 and on). fn_7100A186E0 passes one all-wildcard local as in_scope and out_key. Not written.
    bool fn_7100A1B1A0(TUnk_A17B50Values& io_values, SearchKey& in_key, SearchKey& in_scope, SearchKey& out_key);
};

class TUnk_A17B50;

// A transition user (TUnk_E5C0D8) a switch group's value keeps (0x30 bytes from pool 16; table lbl_7100E5ACC8, its
// constructor fn_7100A17140 is out of line in unit_7100A13620, called by fn_7100A179A0): while its transition runs,
// each step hands the value to its entry for its key (slot 0, fn_7100A173D0). Its destructor fn_7100A17170 takes it
// off its transition through the transition manager and clears +0x8, +0x10 and +0x28. Lead (inferred): the value's
// fade between switch values. Named after its destructor; role names, not the original's. Final: its destructor does
// not store its table first (clang skips that for a final class).
class TUnk_A17170 final : public TUnk_E5C0D8 {
public:
    // The key levels and the flags start at their defaults; the key's object and playing id are copied in.
    TUnk_A17170(TUnk_A17B50* in_pEntry, TUnk_SwitchRtpcKey& in_key);  // fn_7100A17140
    ~TUnk_A17170();  // fn_7100A17170
    // slot 0 (fn_7100A173D0): a transition step: the value goes to the entry for the key; on the last step the
    // transition is gone and m_bReleaseAtEnd is handed on.
    void fn_7100A43E80(AkInt64 in_eTarget, AkReal32 in_fValue, bool in_bTerminated) override;

    TUnk_A17B50* m_pEntry = 0;       // +0x8: the switch group's entry it sets values of (role unproven)
    TUnk_A90F80* m_pTransition = 0;  // +0x10: the running transition (role unproven)
    // +0x18: the object and playing id of the key it fades for (role unproven)
    TUnk_E5B5A0Key<TUnk_A70410*, TUnk_E5B5A0LeafKey<AkUInt32> > m_key;
    bool m_bReleaseAtEnd = false;  // +0x28: handed to the entry with the last step (role unproven)
    bool m_bUpdating = false;      // +0x29: set while a step runs, left set by the last one (role unproven)
};

// One value of a switch group's entry (0x28 bytes, the pool's item): the subscribers of the keys that map to it and the
// switch value. Role names, not the original's.
struct TUnk_A17B50Value {
    // All zero (the pool's AddLast in fn_7100A18760).
    TUnk_A17B50Value() : m_pFade(0), m_uValue(0) {}
    // fn_7100A17780 (out of line: the value array's term calls it per item).
    ~TUnk_A17B50Value();
    // Gives the value's transition user back (inlined into fn_7100A17780 and fn_7100A17D20).
    void ReleaseFade() {
        if (m_pFade) {
            AkDelete(16, m_pFade);
            m_pFade = 0;
        }
    }

    TUnk_A17170* m_pFade;  // +0x0: from pool 16 (role unproven)
    TUnk_E5B5A0List<TUnk_SwitchAware> m_subscribers;  // +0x8
    union {
        AkUInt32 m_uValue;     // +0x20
        // +0x20 while the value is free: the next free pool index, 0xFFFF for none (fn_7100A18760 takes the head,
        // fn_7100A1A820 puts a dropped value back; role name, not the original's)
        AkUInt16 m_uNextFree;
    };
};

// A switch group's values per game-object key (TUnk_A17B50's +0x28; 0x30 bytes): a pool of values with a free-list
// head, and the tree mapping keys to pool indices. fn_7100A17D20 terms it (the tree's root term is inlined there).
// Lead (inferred, not applied): the SDK's AkRTPCValueTree-like keyed value store. Role names, not the original's.
struct TUnk_A17B50Values {
    // The pool starts with no free index and the tree all zero (fn_7100A17B50 inlines it).
    TUnk_A17B50Values() : m_uFreeHead(0xFFFF), m_tree() {}

    AkNodeArray<TUnk_A17B50Value> m_values;  // +0x0
    AkUInt16 m_uFreeHead;                    // +0x10: 0xFFFF when there is none (role unproven)
    TUnk_A17B50Tree m_tree;                  // +0x18

    // Terms the tree, gives every value's transition user back and empties its subscribers, then the values; no free
    // index is left (fn_7100A17D20; the entry's fn_7100A17BA0 calls it).
    void fn_7100A17D20();
    // The entry's destructor (fn_7100A17BA0) runs Clear again after fn_7100A17D20.
    ~TUnk_A17B50Values() { Clear(); }
    // Gives every value's transition user back and empties its subscribers, then the values; no free index is left
    // (inlined into fn_7100A17D20 and fn_7100A17BA0). Role name, not the original's.
    void Clear() {
        for (TUnk_A17B50Value* pValue = m_values.Begin(); pValue != m_values.End(); ++pValue) {
            pValue->ReleaseFade();
            pValue->m_subscribers.m_items.removeAll();
        }
        m_values.term();
        m_uFreeHead = 0xFFFF;
    }

    // The value for the key, made when missing (a free pool index, else a new value at the end; when there is none
    // the key is unset again and null returned): *out_pbExists whether it was there, out_ppParent the value of the
    // deepest set level above it when there is one (fn_7100A18760; called by fn_7100A17480; inferred the SDK's
    // AkRTPCKeyTree-like Set). Role unproven.
    TUnk_A17B50Value* fn_7100A18760(TUnk_SwitchRtpcKey& in_key, bool* out_pbExists, TUnk_A17B50Value** out_ppParent);
    // The value at a pool index (the index is read before the array: fn_7100A185F0).
    TUnk_A17B50Value& At(AkUInt16 in_uIndex) { return m_values.m_items[in_uIndex]; }
};

// A switch group's entry in the switch manager (0x90 bytes from fn_7100A15550, constructor fn_7100A17B50; chained by
// m_pNext in the manager's per-kind hash buckets, keyed by m_arg's group id: TUnk_SwitchMgr::fn_7100A14860). It keeps
// the group's values per game-object key, the subscribers of keys with no value (+0x58) and the group's default value
// (+0x70). Named after its constructor; role names, not the original's.
class TUnk_A17B50 {
public:
    // fn_7100A17BA0 (AkDelete(16) in fn_7100A13C00 and fn_7100A15550's failure path): the watcher goes first, then
    // the values.
    // fn_7100A17B50 (fn_7100A15550 makes the entry for a group).
    TUnk_A17B50(TUnk_SwitchArg in_arg);
    ~TUnk_A17B50();
    // Subscribes in_pSubscriber to the value kept for its key, else to m_listA (once); AK_InsufficientMemory when the
    // list cannot grow (fn_7100A17E80; the switch manager's fn_7100A144C0 calls it; twin of TUnk_E5B5A0::fn_7100A2BF40).
    AKRESULT fn_7100A17E80(TUnk_SwitchAware* in_pSubscriber);
    // Takes in_pSubscriber out of the list fn_7100A17E80 would put it in (TUnk_SwitchMgr::fn_7100A14860 calls it; twin
    // of TUnk_E5B5A0::fn_7100A2C220).
    AKRESULT fn_7100A18060(TUnk_SwitchAware* in_pSubscriber);
    // The group's value for the key (the key is narrowed to the level that answered), else the default and false
    // (TUnk_SwitchMgr::fn_7100A14C60 calls it).
    bool fn_7100A182F0(TUnk_SwitchRtpcKey& io_key, AkUInt32& out_uValue);
    // Moves the subscribers of in_pValue's key (parent value in_pParent, or none) as the value goes (fn_7100A18360;
    // fn_7100A17480 and fn_7100A185F0 call it; in_pArg is fn_7100A17480's fourth argument, type unproven); false when
    // the value is to stay. Not written.
    bool fn_7100A18360(TUnk_SwitchRtpcKey& in_key, TUnk_A17B50Value* in_pValue, TUnk_A17B50Value* in_pParent,
                       const void* in_pArg);
    // Drops the group's value for the key (with in_bNotify, through fn_7100A18360 first: AK_Success when it keeps
    // it); the values are termed once the tree is empty. AK_Fail when the key has no value (fn_7100A185F0).
    AKRESULT fn_7100A185F0(TUnk_SwitchRtpcKey& in_key, const void* in_pArg, bool in_bNotify);
    // Drops the group's values for every key in_key matches; the values are termed once the tree is empty
    // (fn_7100A186E0; the switch manager's fn_7100A15EA0 calls it).
    void fn_7100A186E0(TUnk_SwitchRtpcKey& in_key);
    // Sets the group's default value; when it changed, m_listA's subscribers are told (slot 1: m_arg, the wildcard
    // key, &old, &new) unless they are being told already (fn_7100A181C0, not written).
    void fn_7100A181C0(const AkUInt32* in_pValue);
    // Hands the values over between the old game-parameter watcher and the new one (fn_7100A18A60; null when there is
    // no old one; not written).
    void fn_7100A18A60(TUnk_E5ACE0* in_pOldWatcher);
    // Sets the game-parameter watcher: the old one is taken off the switch manager and freed; a new one first sets the
    // default value from the parameter's value through its curve (fn_7100A18950, not written; the switch manager's fn_7100A15C20
    // calls it with the watcher fn_7100A19340 made).
    void fn_7100A18950(TUnk_E5ACE0* in_pWatcher);
    // Sets the group's value for the key (fn_7100A17480; not written): gets or makes the key's value
    // (fn_7100A18760 fills *io_bExists), AK_InsufficientMemory when it cannot. A fade's step (fn_7100A173D0) passes
    // its value, a false flag, null, 0 and m_bReleaseAtEnd; types of the last four unproven.
    AKRESULT fn_7100A17480(TUnk_SwitchRtpcKey& in_key, const AkReal32* in_pValue, bool* io_bExists, const void* in_pArg,
                           AkUInt32 in_uFlags, bool in_bRelease);

    // The hash key of the manager's lists (TUnk_SwitchEntryHashList): the group id.
    AkUInt32 Key() const { return m_arg.m_groupID; }

    TUnk_A17B50* m_pNext;  // +0x0: the next entry of the manager's bucket
    TUnk_SwitchArg m_arg;  // +0x8: the group
    // +0x10: two words only the constructor clears; nothing of this unit reads them (role unproven).
    AkUInt64 m_uSpare[2];
    // +0x20: the game-parameter watcher that sets this group's values (taken off the switch manager and freed by the
    // destructor; role unproven)
    TUnk_E5ACE0* m_pWatcher;
    TUnk_A17B50Values m_values;                     // +0x28
    TUnk_E5B5A0List<TUnk_SwitchAware> m_listA;      // +0x58: subscribers with no value for their key (role unproven)
    AkUInt32 m_uDefault;                            // +0x70: the group's default value (role unproven)
    AkUInt8 pad_74[0x4];
    // +0x78: told of value changes: their slot 0 gets (m_arg, the key, &old, &new) (fn_7100A17480; same role as
    // TUnk_E5B5A0's m_listB; role unproven)
    TUnk_E5B5A0List<TUnk_E5B5A0Listener> m_listeners;
};

#endif
