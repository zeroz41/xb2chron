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
    // Makes one (pool 16) for in_param with a curve of the points, for in_pOwner, and adds it to the parameter's
    // listeners (TUnk_SwitchMgr::fn_7100A140C0); null when it cannot (fn_7100A19340, not written; no this: the
    // parameter comes in x0; the switch manager's fn_7100A15C20 calls it).
    static TUnk_E5ACE0* fn_7100A19340(TUnk_SwitchArg in_param, TUnk_A17B50* in_pOwner,
                                      TUnk_9DA4A0::Point* in_pPoints, AkUInt32 in_uNumPoints);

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

// A switch group's value: a game parameter's (a float) or a switch's (an id) in one 4-byte slot. fn_7100A177E0 adds
// offsets as floats and compares the bits; fn_7100A179A0 copies it as a word. Role name, not the original's.
union TUnk_A177E0Number {
    AkReal32 m_fValue;
    AkUInt32 m_uValue;
};

// A value change's transition: a time in milliseconds and a curve (fn_7100A171C0 reads them; the same pair as the
// message queue's TUnk_1CA618MsgRtpcTransition; inferred the SDK's TransParams). Role names, not the original's.
struct TUnk_A171C0Trans {
    AkInt32 m_iTime;    // +0x0
    AkUInt32 m_eCurve;  // +0x4: 4 (linear) when there is none
};

// A switch group's ramping (TUnk_A17B50's +0x10): a kind (1: a rate per second up and down, 2: a time in seconds up
// and down, 0: none) and the two rates (fn_7100A171C0; inferred the SDK's RTPC ramping: slew rate / filtering over
// time). Role names, not the original's.
struct TUnk_A171C0Ramp {
    AkUInt32 m_eKind;  // +0x0
    AkReal32 m_fUp;    // +0x4
    AkReal32 m_fDown;  // +0x8
};

// What fn_7100A17480's fourth argument points at (fn_7100A179A0 reads it): the transition and two flags that decide
// whether the group's ramping applies. Role names, not the original's.
struct TUnk_A179A0Options {
    const TUnk_A171C0Trans* m_pTrans;  // +0x0
    bool m_bNoRamp;                    // +0x8: no ramping when this or the change's m_bRelease is set (role unproven)
    bool m_bRamp;                      // +0x9: else ramping only when this is set (role unproven)
};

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
    // Starts or retargets the transition from in_fStart to *io_pValue (meaning 2: added to the running target, else
    // to in_fStart) over the longer of the transition's time and the ramping's: true when one runs (*io_pValue gets
    // the target, *io_pbRelease moves to m_bReleaseAtEnd), false when there is no time or nothing to move
    // (fn_7100A171C0; fn_7100A179A0 calls it). Role unproven.
    bool fn_7100A171C0(AkReal32* io_pValue, AkReal32 in_fStart, const TUnk_A171C0Trans* in_pTrans,
                       const TUnk_A171C0Ramp* in_pRamp, AkUInt32 in_eMeaning, bool* io_pbRelease);
    // Takes the transition back from the transition manager; m_bReleaseAtEnd is dropped (inlined into
    // fn_7100A179A0). Role name, not the original's.
    void Stop() {
        if (m_pTransition) {
            g_pTransitionManager->fn_7100A91EC0(m_pTransition, this);
            m_pTransition = 0;
        }
        m_bReleaseAtEnd = false;
    }

    TUnk_A17B50* m_pEntry = 0;       // +0x8: the switch group's entry it sets values of (role unproven)
    TUnk_A90F80* m_pTransition = 0;  // +0x10: the running transition (role unproven)
    // +0x18: the object and playing id of the key it fades for (role unproven)
    TUnk_E5B5A0Key<TUnk_A70410*, TUnk_E5B5A0LeafKey<AkUInt32> > m_key;
    bool m_bReleaseAtEnd = false;  // +0x28: handed to the entry with the last step (role unproven)
    bool m_bUpdating = false;      // +0x29: set while a step runs, left set by the last one (role unproven)
};

// What a switch group's entry passes down when a key's value changes (0x20 bytes, built on the stack by fn_7100A17480
// and fn_7100A18360 for fn_7100A177E0): the entry, the key, fn_7100A17480's argument, a mode (2: the new value adds
// to the old one, as floats) and a flag. Role names, not the original's.
struct TUnk_A17B50SetParams {
    TUnk_A17B50* m_pEntry;      // +0x0
    TUnk_SwitchRtpcKey* m_pKey;  // +0x8
    const TUnk_A179A0Options* m_pOptions;  // +0x10: fn_7100A17480's in_pOptions
    AkUInt32 m_eMode;           // +0x18: fn_7100A17480's in_uFlags; fn_7100A18360 passes 1 (role unproven)
    bool m_bRelease;            // +0x1C: fn_7100A17480's in_bRelease; fn_7100A18360 passes true (role unproven)
};

// One value of a switch group's entry (0x28 bytes, the pool's item): the subscribers of the keys that map to it and the
// switch value. Role names, not the original's.
struct TUnk_A17B50Value {
    // All zero (the pool's AddLast in fn_7100A18760).
    TUnk_A17B50Value() : m_pFade(0), m_value() {}
    // fn_7100A17780 (out of line: the value array's term calls it per item).
    ~TUnk_A17B50Value();
    // Gives the value's transition user back (inlined into fn_7100A17780 and fn_7100A17D20).
    void ReleaseFade() {
        if (m_pFade) {
            AkDelete(16, m_pFade);
            m_pFade = 0;
        }
    }

    // Takes the value *io_pValue (mode 2: added to *in_pOldValue) and, when it differs from *in_pOldValue, sets
    // *out_pbChanged and tells the subscribers (slot 1: the group, the key, old, new); *io_pValue gets the value back
    // and *io_pbResult is settled against a running pass (fn_7100A177E0, not written; fn_7100A179A0 is asked first
    // with the same arguments). Called by fn_7100A17480 and fn_7100A18360. Role unproven.
    void fn_7100A177E0(const TUnk_A177E0Number* in_pOldValue, TUnk_A177E0Number* io_pValue,
                       const TUnk_A17B50SetParams* in_pParams, bool* io_pbRelease, bool* out_pbChanged);
    // Hands the change to the value's transition (made on first use: TUnk_A17170, from pool 16) when the options or
    // the group's ramping ask for one: true when it runs (the value stays at *in_pOldValue until its steps; nothing
    // changed); with neither, a transition that is not stepping is stopped. False when the value is to be set at once
    // (fn_7100A179A0; fn_7100A177E0 asks it first). Role unproven.
    bool fn_7100A179A0(const TUnk_A177E0Number* in_pOldValue, TUnk_A177E0Number* io_pValue,
                       const TUnk_A17B50SetParams* in_pParams, bool* io_pbRelease, bool* out_pbChanged);

    TUnk_A17170* m_pFade;  // +0x0: from pool 16 (role unproven)
    TUnk_E5B5A0List<TUnk_SwitchAware> m_subscribers;  // +0x8
    union {
        TUnk_A177E0Number m_value;  // +0x20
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
    // fn_7100A17480 and fn_7100A185F0 call it; in_pOptions is fn_7100A17480's fourth argument): when the
    // value differs from the parent's, the value takes the parent's (fn_7100A177E0) and m_listeners are told (slot 0:
    // the group, the key, old, new); false when the value is to stay.
    bool fn_7100A18360(TUnk_SwitchRtpcKey& in_key, TUnk_A17B50Value* in_pValue, TUnk_A17B50Value* in_pParent,
                       const TUnk_A179A0Options* in_pOptions);
    // Drops the group's value for the key (with in_bNotify, through fn_7100A18360 first: AK_Success when it keeps
    // it); the values are termed once the tree is empty. AK_Fail when the key has no value (fn_7100A185F0).
    AKRESULT fn_7100A185F0(TUnk_SwitchRtpcKey& in_key, const TUnk_A179A0Options* in_pOptions, bool in_bNotify);
    // Drops the group's values for every key in_key matches; the values are termed once the tree is empty
    // (fn_7100A186E0; the switch manager's fn_7100A15EA0 calls it).
    void fn_7100A186E0(TUnk_SwitchRtpcKey& in_key);
    // Sets the group's default value; when it changed, m_listA's subscribers are told (slot 1: m_arg, the wildcard
    // key, &old, &new) unless they are being told already (fn_7100A181C0, not written).
    void fn_7100A181C0(const TUnk_A177E0Number* in_pValue);
    // Hands the values over between the old game-parameter watcher and the new one (fn_7100A18A60; null when there is
    // no old one; not written).
    void fn_7100A18A60(TUnk_E5ACE0* in_pOldWatcher);
    // Sets the game-parameter watcher: the old one is taken off the switch manager and freed; a new one first sets the
    // default value from the parameter's value through its curve (fn_7100A18950, not written; the switch manager's fn_7100A15C20
    // calls it with the watcher fn_7100A19340 made).
    void fn_7100A18950(TUnk_E5ACE0* in_pWatcher);
    // Sets the group's value for the key (fn_7100A17480; not written): gets or makes the key's value
    // (fn_7100A18760 fills *io_bExists), AK_InsufficientMemory when it cannot. A fade's step (fn_7100A173D0) passes
    // its value, a false flag, no options, 0 and m_bReleaseAtEnd.
    AKRESULT fn_7100A17480(TUnk_SwitchRtpcKey& in_key, TUnk_A177E0Number* io_pValue, bool* io_bExists,
                           const TUnk_A179A0Options* in_pOptions, AkUInt32 in_uFlags, bool in_bRelease);

    // The hash key of the manager's lists (TUnk_SwitchEntryHashList): the group id.
    AkUInt32 Key() const { return m_arg.m_groupID; }

    TUnk_A17B50* m_pNext;  // +0x0: the next entry of the manager's bucket
    TUnk_SwitchArg m_arg;  // +0x8: the group
    TUnk_A171C0Ramp m_ramp;  // +0x10: the group's ramping (fn_7100A179A0 hands it to the value's transition)
    // +0x1C: the built-in parameter the group is bound to, 0 for none (the switch manager's fn_7100A15660 sets it,
    // fn_7100A14C60 reads it; role unproven)
    AkUInt32 m_uBuiltInParam;
    // +0x20: the game-parameter watcher that sets this group's values (taken off the switch manager and freed by the
    // destructor; role unproven)
    TUnk_E5ACE0* m_pWatcher;
    TUnk_A17B50Values m_values;                     // +0x28
    TUnk_E5B5A0List<TUnk_SwitchAware> m_listA;      // +0x58: subscribers with no value for their key (role unproven)
    TUnk_A177E0Number m_default;                    // +0x70: the group's default value (role unproven)
    AkUInt8 pad_74[0x4];
    // +0x78: told of value changes: their slot 0 gets (m_arg, the key, &old, &new) (fn_7100A17480; same role as
    // TUnk_E5B5A0's m_listB; role unproven)
    TUnk_E5B5A0List<TUnk_E5B5A0Listener> m_listeners;
};

// TUnk_SwitchMgr's entry lookup (unit_710097EF80.h), defined where TUnk_A17B50 is complete.
inline TUnk_A17B50* TUnk_SwitchMgr::GetOrAddEntry(TUnk_SwitchArg in_arg) {
    TUnk_A17B50* pEntry = m_entries[in_arg.m_eGroupType].Exists(in_arg.m_groupID);
    if (!pEntry) {
        pEntry = fn_7100A15550(in_arg);
    }
    return pEntry;
}

#endif
