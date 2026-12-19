#ifndef UNIT_710097EF80_H
#define UNIT_710097EF80_H

#include "AK/SoundEngine/Common/IAkPlugin.h"
#include "AK/SoundEngine/unit_7100195770.h"  // AkPlacementNew
#include "unit_710096A780.h"
#include "unit_71009743E0.h"
#include "unit_7100979E10.h"
#include "unit_7100A13620.h"  // TUnk_SwitchRtpcKey
#include "AK/SoundEngine/Common/AkIndexable.h"  // AkIndexablePtr
#include "AK/Tools/Common/AkLock.h"            // TUnk_96A5E0

// Wwise (Audiokinetic) 2024.1 interactive-music switch context, no symbols or RTTI: known by its tables only, the names
// are not the original's. Lead (inferred, not applied): TUnk_E55BC0 reads like CAkMusicSwitchCtx (TUnk_E55600, the
// type-12 node that creates it, like CAkMusicSwitchCntr; TUnk_A07570 its AkDecisionTree), TUnk_E55D20 like the switch
// monitor it registers with the switch manager (lbl_71011CA648), TUnk_97EF00 like CAkScheduledItem.

class TUnk_A70410;
class TUnk_E55BC0;
class TUnk_E5ACE0;  // classes/TUnk_A17B50.h
class TUnk_A17B50;  // classes/TUnk_A17B50.h
struct TUnk_A179A0Options;  // classes/TUnk_A17B50.h
struct TUnk_A171C0Ramp;  // classes/TUnk_A17B50.h
class TUnk_E5B5A0;  // unit_7100A2B760.h

// TUnk_SwitchRtpcKey moved to unit_7100A13620.h (TUnk_E5ACA8 holds one; that header cannot include this one).

// TUnk_SwitchAware moved to unit_7100A13620.h too (TUnk_E5ACA8 derives from it).

// The switch manager's switch-group entries of one group kind: a chained hash list keyed by the group id, the entries
// chained through their own m_pNext (TUnk_A17B50; inferred the SDK's AkHashListBare). Role name, not the original's.
template <class T>
struct TUnk_SwitchEntryHashList {
    // The entry of a group id (its bucket is the id modulo the bucket count), or 0.
    T* Exists(AkUInt32 in_key) const {
        if (!m_buckets.m_length) {
            return 0;
        }
        AkUInt32 uIdx = in_key % m_buckets.m_length;
        T* pItem = m_buckets.m_items[uIdx];
        while (pItem) {
            if (pItem->Key() == in_key) {
                return pItem;
            }
            pItem = pItem->m_pNext;
        }
        return 0;
    }

    // Links in_pItem in at the head of its bucket, the buckets grown first (fn_7100A164A0) when there are none or the
    // load passes 0.9; 0 when there are still none (inferred the SDK's AkHashListBare::Set; the same form as
    // TUnk_AE3D00::Insert).
    T* Set(T* in_pItem) {
        AkUInt32 uiSize = m_buckets.m_length;
        if (uiSize == 0 || (AkReal32)m_uCount / (AkReal32)uiSize > 0.9f) {
            fn_7100A164A0(uiSize);
            if (m_buckets.m_length == 0) {
                return 0;
            }
        }
        AkUInt32 uIdx = in_pItem->Key() % m_buckets.m_length;
        in_pItem->m_pNext = m_buckets.m_items[uIdx];
        m_buckets.m_items[uIdx] = in_pItem;
        ++m_uCount;
        return in_pItem;
    }
    // Grows the buckets to the first of g_akHashPrimes above in_uCurrentSize and rehashes the entries (fn_7100A164A0,
    // out of line; the caller passes the bucket count in w1, as TUnk_AE3D00::fn_7100AE3D00's callers do; not written).
    AKRESULT fn_7100A164A0(AkUInt32 in_uCurrentSize);

    // Empties the list and sizes its buckets to in_uNumBuckets, all null; false when they cannot grow (fn_7100A13A40,
    // out of line: the switch manager's fn_7100A138E0 calls it for its three lists; inferred the SDK's
    // AkHashListBare::Init).
    bool fn_7100A13A40(AkUInt32 in_uNumBuckets) {
        m_uCount = 0;
        if (!m_buckets.Resize(in_uNumBuckets)) {
            return false;
        }
        for (AkUInt32 i = 0; i < m_buckets.m_length; ++i) {
            m_buckets.m_items[i] = 0;
        }
        return true;
    }

    AkNodeArray<T*> m_buckets;  // +0x0
    AkUInt32 m_uCount;          // +0x10
};

// The switch manager (lbl_71011CA648; code in unit_7100A13620). Lead (inferred): the SDK's CAkSwitchMgr. Placeholder
// members; the name is not the original's.
class TUnk_SwitchMgr {
public:
    // Adds a game-parameter watcher to the listeners of its group: a game parameter's (kind 4) +0x30 list, else the
    // group entry's (made when missing); AK_IDNotFound without one, AK_InsufficientMemory when the list cannot grow
    // (fn_7100A140C0; the watcher's maker fn_7100A19340 calls it; counterpart of fn_7100A14680).
    AKRESULT fn_7100A140C0(TUnk_SwitchArg in_arg, TUnk_E5ACE0* in_pWatcher);
    // A game parameter's value for a key (read-locked; fn_7100A14C60 calls it): the parameter answers for io_pKey,
    // set to a copy of the key first (a local copy when there is none); AK_PartialSuccess when it holds no value for
    // the key, AK_IDNotFound without the parameter (fn_7100A15060).
    AKRESULT fn_7100A15060(AkUInt32 in_id, const TUnk_SwitchRtpcKey* in_pKey, AkReal32& out_fValue,
                           TUnk_SwitchRtpcKey* io_pKey);
    // Sets the group's value for the key through its entry (made when missing; TUnk_A17B50::fn_7100A17480):
    // AK_InsufficientMemory without the entry, AK_Fail when a game-parameter watcher drives the group
    // (fn_7100A14A00; the float's place among the parameters follows the order the prologue saves them in).
    AKRESULT fn_7100A14A00(TUnk_SwitchArg in_arg, TUnk_SwitchRtpcKey& in_key, AkReal32 in_fValue,
                           const TUnk_A179A0Options* in_pOptions,
                           AkUInt32 in_uFlags, bool in_bRelease);
    // Drops the group's value for the key through its entry (TUnk_A17B50::fn_7100A185F0); AK_IDNotFound without the
    // entry, AK_Fail during another removal (fn_7100A14B60).
    AKRESULT fn_7100A14B60(TUnk_SwitchArg in_arg, TUnk_SwitchRtpcKey& in_key, const TUnk_A179A0Options* in_pOptions,
                           bool in_bNotify);
    // The entry of a group, made and added when missing (fn_7100A15550; 0 without memory).
    TUnk_A17B50* fn_7100A15550(TUnk_SwitchArg in_arg);
    // The entry of a group: the one in its kind's list, else a new one (fn_7100A15550); 0 without memory. Inlined; it
    // takes the group by value (fn_7100A15660 passes its own copy on unchanged to fn_7100A15780). Role name, not
    // the original's.
    // Defined in classes/TUnk_A17B50.h (it needs the entry's type).
    TUnk_A17B50* GetOrAddEntry(TUnk_SwitchArg in_arg);

    // Registers a monitor for a group (fn_7100A144C0; lead: SubscribeSwitch); 1 on success.
    AkUInt32 fn_7100A144C0(TUnk_SwitchArg in_arg, TUnk_SwitchAware* in_pMonitor);
    // Unregisters it (fn_7100A14860): states through the state manager, game parameters (kind 4) through the
    // parameter, else through the group's entry; AK_IDNotFound when there is none (its callers ignore the result).
    AKRESULT fn_7100A14860(TUnk_SwitchArg in_arg, TUnk_SwitchAware* in_pMonitor);
    // Takes a game-parameter watcher out of the parameter's listener list (group kind 4: the parameter object's +0x30
    // list), else out of the manager's own list for the kind; the watcher's maker (fn_7100A19340), the entry's
    // destructor (fn_7100A17BA0) and fn_7100A18950 call it with the watcher's m_arg (fn_7100A14680, unit_7100A13620;
    // the result is never read).
    AKRESULT fn_7100A14680(TUnk_SwitchArg in_arg, TUnk_E5ACE0* in_pWatcher);
    // The group's current value for a key (fn_7100A16260; lead: GetSwitch).
    AkUInt32 fn_7100A16260(TUnk_SwitchRtpcKey* in_pKey, TUnk_SwitchArg in_arg);
    // The group's value for a key as a float (fn_7100A14C60; fn_7100A16260 and TUnk_E5B138::fn_7100A28220 call it
    // with a null last argument, whose type is not recovered; lead: the SDK's GetRTPCValue role). AK_Success when
    // found (fn_7100A16260 compares the answer with 1 and then reads the value's bits as a switch id).
    AKRESULT fn_7100A14C60(TUnk_SwitchArg in_arg, TUnk_SwitchRtpcKey* in_pKey, AkReal32& out_fValue, const void* in_pUnused);

    // Sizes the three entry lists (g_akHashPrimes[5], [1], [3] buckets) and gives group {0x83, kind 1} the default
    // 64.0f; AK_InsufficientMemory when it cannot (fn_7100A138E0; fn_71009D1520 calls it; inferred: the manager's
    // Init).
    AKRESULT fn_7100A138E0();
    // Sets the group's default value through its entry (made when missing; TUnk_A17B50::fn_7100A181C0); false
    // without memory (fn_7100A15200; the bank reader fn_71009EF140 passes each parameter's float; lead: a default
    // parameter value).
    bool fn_7100A15200(TUnk_SwitchArg in_arg, AkReal32 in_fValue);
    // Copies in_ramp into the group's entry (made when missing); false without memory (fn_7100A15460; the bank reader
    // fn_71009EF140 calls it).
    bool fn_7100A15460(TUnk_SwitchArg in_arg, const TUnk_A171C0Ramp& in_ramp);
    // Binds the group to a built-in parameter (0 for none): the entry (made when missing) keeps it,
    // fn_7100A15780 takes the group out of the bindings first and m_builtInBindings[in_uParam] gets it
    // (fn_7100A15660; the bank reader fn_71009EF140 passes a byte it read).
    void fn_7100A15660(TUnk_SwitchArg in_arg, AkUInt32 in_uParam);
    // Takes the group out of every m_builtInBindings list (fn_7100A15780, not written; the result is not read).
    void fn_7100A15780(TUnk_SwitchArg in_arg);
    // Drives the group in_arg by the game parameter in_param through a curve of the points: a watcher
    // (TUnk_E5ACE0::fn_7100A19340) set on the group's entry (made when missing); AK_InvalidParameter for a missing
    // group or parameter, AK_InsufficientMemory without the entry (fn_7100A15C20; fn_7100A15D80 converts the points
    // and calls it).
    AKRESULT fn_7100A15C20(TUnk_SwitchArg in_param, TUnk_SwitchArg in_arg, TUnk_9DA4A0::Point* in_pPoints,
                           AkUInt32 in_uNumPoints);

    // +0x0: the entries by group kind (indexed by the kind byte; fn_7100A138E0 sizes these three, kinds 3 (states)
    // and 4 (game parameters) are kept elsewhere)
    TUnk_SwitchEntryHashList<TUnk_A17B50> m_entries[3];
    // +0x48: raised around an entry's value removal (fn_7100A14B60), which is refused with AK_Fail while it is
    // positive (role unproven)
    AkInt16 m_sRemoveDepth;
    AkUInt8 pad_4A[0x6];
    // +0x50: the groups bound to each built-in parameter, by the parameter's number (fn_7100A15660 adds; 0 is
    // none and stays empty; role unproven)
    AkNodeArray<TUnk_SwitchArg> m_builtInBindings[10];

    TUnk_96A5E0 m_lock;  // +0xF0 (write-locked by every member but fn_7100A15060, which reads)
};
extern TUnk_SwitchMgr* g_pSwitchMgr;  // lbl_71011CA648 (the name is not the original's)

// table 0x7100E55D20: one switch group a switch context watches (0x50 bytes; an item of its m_monitors). The destructor
// (fn_7100982480) unregisters it from the switch manager unless its group kind is 8 or its group id 0.
class TUnk_E55D20 : public TUnk_SwitchAware {
public:
    TUnk_E55D20() : m_pCtx(0) {
        m_arg.m_groupID = 0;
        m_arg.m_eGroupType = 8;
        m_rtpcKey.GameObj() = 0;
        m_rtpcKey.PlayingID() = 0;
        m_rtpcKey.Target() = 0;
        m_rtpcKey.Channel() = 0xFF;
        m_rtpcKey.Note() = 0xFF;
        m_rtpcKey.Voice() = 0;
    }
    TUnk_SwitchRtpcKey* fn_710097F0C0() override;  // slot 0: the key it registered with
    // slot 1: a new switch value (*in_pValue) for the group; the context then re-resolves its path (fn_710097F0E0; the
    // state manager's fn_7100A8A360 passes the group by value, the key, &old and &new; the body reads only the last).
    void fn_710097F0E0(TUnk_SwitchArg in_arg, TUnk_SwitchRtpcKey* in_pKey, const AkUInt32* in_pOldValue,
                       const AkUInt32* in_pValue) override;
    // In the class: the deleting destructor (fn_71009824C0) repeats the body instead of calling fn_7100982480.
    virtual ~TUnk_E55D20() {
        if (m_arg.m_eGroupType != 8 && m_arg.m_groupID != 0) {
            g_pSwitchMgr->fn_7100A14860(m_arg, this);
        }
    }

    AkUInt32 m_uSwitch;           // +0x8: the group's current value (the name is not the original's)
    TUnk_SwitchArg m_arg;         // +0xC
    TUnk_SwitchRtpcKey m_rtpcKey;  // +0x18
    TUnk_E55BC0* m_pCtx;          // +0x48: the context that owns it
};

// A counted pointer to a context: counts the context up when it takes it (AddRef) and releases that count
// (fn_7100973740) when it lets it go (lead, inferred: the SDK's CAkSmartPtr). Role name, not the original's.
template <class T>
class AkCountedPtr {
public:
    explicit AkCountedPtr(T* in_pT) : m_pT(in_pT) {
        if (m_pT) {
            m_pT->AddRef();
        }
    }
    ~AkCountedPtr() { Release(); }

    AkCountedPtr& operator=(T* in_pT) {
        if (in_pT) {
            in_pT->AddRef();
        }
        T* pOld = m_pT;
        m_pT = in_pT;
        if (pOld) {
            pOld->fn_7100973740();
        }
        return *this;
    }
    void Release() {
        if (m_pT) {
            m_pT->fn_7100973740();
            m_pT = 0;
        }
    }
    T* operator->() const { return m_pT; }
    operator T*() const { return m_pT; }

private:
    T* m_pT;
};

// An item of a switch context's chain (0x50 bytes; constructor fn_710097EF00 and destructor fn_710097EF40 in
// unit_7100979E10): the next item and the segment context it plays (counted while the item holds it). Role names, not
// the original's.
class TUnk_97EF00 {
public:
    explicit TUnk_97EF00(TUnk_E565A0* in_pCtx);
    ~TUnk_97EF00();

    // The item's frame work for in_iTime over in_uFrames (fn_710097EF80, called by the switch context's slot 22): the
    // pending start (m_bFlag0) or stop (m_bFlag1) when its time falls in the frame, then, for a playing context, the
    // cutoff (m_iTime when started) and the context's slot 22.
    void fn_710097EF80(AkInt64 in_iTime, AkUInt32 in_uFrames, TUnk_CtxCutoff& io_cutoff);

    TUnk_97EF00* m_pNext;              // +0x0
    AkCountedPtr<TUnk_E565A0> m_pCtx;  // +0x8
    AkInt64 m_iTime;                   // +0x10: zeroed by the constructor (role unproven)
    bool m_bStarted;                   // +0x18: cleared by the constructor (role unproven)
    AkInt64 m_iStartTime;              // +0x20: when the pending start fades in (role unproven)
    TUnk_CtxFade m_fade;               // +0x28: the pending start's fade (role unproven)
    AkInt64 m_iStopTime;               // +0x38: when the pending stop fades out (role unproven)
    TUnk_CtxTransition m_transition;  // +0x40: time 0, curve 4 from the constructor (role unproven)
    // +0x48: three flags the constructor clears (roles unproven).
    AkUInt8 m_bFlag0 : 1;
    AkUInt8 m_bFlag1 : 1;
    AkUInt8 m_bFlag2 : 1;
};

// A singly linked list of items that link through m_pNext and that keeps its last item (role name, not the
// original's; inferred the SDK's AkListBare with the AkLastPolicyWithLast policy, whose m_pLast comes before m_pFirst:
// the switch context keeps its last item at +0x90 and its first at +0x98).
template <class T>
struct AkListBareWithLast {
    // An item with the one before it (inferred AkListBare::IteratorEx).
    struct IteratorEx {
        T* pItem;
        T* pPrevItem;
    };

    IteratorEx BeginEx() {
        IteratorEx it;
        it.pItem = m_pFirst;
        it.pPrevItem = 0;
        return it;
    }
    // Removes the iterator's item; the iterator returned is at the next one.
    IteratorEx Erase(const IteratorEx& in_rIter) {
        IteratorEx returnedIt;
        returnedIt.pItem = in_rIter.pItem->m_pNext;
        returnedIt.pPrevItem = in_rIter.pPrevItem;
        RemoveItem(in_rIter.pItem, in_rIter.pPrevItem);
        return returnedIt;
    }
    void RemoveItem(T* in_pItem, T* in_pPrevItem) {
        if (in_pItem == m_pFirst) {
            m_pFirst = in_pItem->m_pNext;
        } else {
            in_pPrevItem->m_pNext = in_pItem->m_pNext;
        }
        if (in_pItem == m_pLast) {
            m_pLast = in_pPrevItem;
        }
    }
    void RemoveAll() {
        m_pFirst = 0;
        m_pLast = 0;
    }

    T* m_pLast;
    T* m_pFirst;
};

// An item of TUnk_E55BC0's m_values (0x20 bytes).
struct TUnk_CtxValueEntry {
    AkUInt32 m_key;
    TUnk_CtxValue m_value;
};

// table 0x7100E55BC0: the switch context (constructor fn_710097F230, destructor fn_710097F2C0, created by
// TUnk_E55600's slot 92, fn_710097E060); 0xC8 bytes. It overrides slots 13..15 and 17..32 of TUnk_E54930.
// What slots 31/32 hand the transition (their stack): the seek position, in samples or as a fraction, and which
// one. Role names, not the original's (lead, inferred: the SDK's AkSeekingInfo).
struct TUnk_CtxSeek {
    union {
        AkInt32 m_iSeekSamples;
        AkReal32 m_fSeekPercent;
    };
    bool m_bPercent;
};

// The request fn_710097FD20 receives: an optional seek and a flag the callers clear (role unproven). Role names, not
// the original's.
struct TUnk_CtxRequest {
    TUnk_CtxSeek* m_pSeek;
    bool m_bFlag;
};

class TUnk_E55BC0 : public TUnk_E54930 {
public:
    TUnk_E55BC0(TUnk_E55600* in_pNode, TUnk_E565A0* in_pParent);
    ~TUnk_E55BC0() override;
    AkUInt32 fn_710097EEE0(AkUInt32 in_uValue) override;  // slot 13: the node id, else the parent's answer
    void fn_71009739F0() override;  // slot 14: fn_71009816D0 (not written)
    void fn_7100973B40() override;  // slot 15: fn_7100981760 (not written)
    void fn_71009785B0() override;                         // slot 17: forwarded to every chained context
    bool fn_7100978830() override;                         // slot 18: true (keeps the per-key values)
    bool fn_7100978840(AkUInt32 in_key, AkUInt32 in_uA, AkUInt32 in_uB) override;  // slot 19
    bool fn_7100978850(AkUInt32 in_key, const TUnk_CtxBlock* in_pBlock) override;  // slot 20 (fn_7100982220, not written)
    TUnk_CtxValue* fn_7100978860(AkUInt32 in_key) override;                        // slot 21
    // Slot 22 (fn_7100980FE0): the chain items starting in the frame become the active item (fn_7100981180); started or
    // pending items do their frame work (fn_710097EF80, each with its own copy of io_cutoff); the rest but the active
    // item are dropped; then the base's frame work.
    void fn_710098B140(AkInt64 in_iTime, AkUInt32 in_uFrames, TUnk_CtxCutoff& io_cutoff) override;
    void fn_710098B500() override;  // slot 23: forwarded to the first chained context
    void fn_710098B2E0(TUnk_989F50* in_pWindow, bool in_bFlag) override;  // slot 24: fn_71009814E0 (not written)
    void fn_710098B430(TUnk_989F50* in_pWindow) override;  // slot 25: fn_7100981630 (not written)
    void fn_710098B800(AkUInt64* out_uFirst, AkUInt64* out_uSecond) override;  // slot 26: fn_71009812E0 (not written)
    TUnk_E54108* fn_710097EED0() override;  // slot 27: the node
    bool fn_710098B880() override;  // slot 28
    void fn_710098B8C0(AkInt64 in_iTime) override;  // slot 29: fn_7100981420
    void fn_710098B4D0() override;  // slot 30: fn_710097FA40
    AKRESULT fn_7100978600(AkInt32& io_iSeekTime, bool in_bSnap) override;      // slot 31: fn_7100981E90
    AKRESULT fn_7100978610(AkReal32& io_fSeekPercent, bool in_bSnap) override;  // slot 32: fn_7100981F90 (wip: 2 words of scheduling)

    // The switch the node's decision tree picks for the monitors' values (fn_7100A07BB0 over a stack copy; not written).
    AkUInt32 fn_710097FB40();
    // The chained context playing in_switchID (fn_71009818C0), else a new TUnk_E55A28 started under this one; 0 when
    // it cannot start (not written).
    TUnk_E565A0* fn_710097FC50(AkUInt32 in_switchID);
    // Starts the context after its construction (fn_710097F470; called after the constructor by TUnk_E55600's slot 92,
    // fn_710097E060): the base's fn_7100978530, the monitors (fn_710097F5A0), a count, then the first chain item
    // (fn_710097F800; at the root its failure gives AK_Fail and the switch is resolved again).
    AKRESULT fn_710097F470(TUnk_A70410* in_pGameObj, TUnk_E57C70Source& in_rParams);
    // Rebuilds m_monitors for the node's decision tree depth and subscribes each to its switch group; AK_Success, or
    // AK_InsufficientMemory when the array cannot grow (fn_710097F5A0, 0x244 bytes, not written: it needs the SDK
    // Resize form that destroys the dropped items).
    AKRESULT fn_710097F5A0();
    // Moves the chain aside and chains a context for the current switch (switch 0 when in_bRoot is false) through slot
    // 23; the old items are stopped and freed on success, put back on failure (AK_Fail) (fn_710097F800, not written).
    AKRESULT fn_710097F800(bool in_bRoot);
    // The transition rule from the segment in_pWindow plays to the one a window on in_pDestCtx starts with (the
    // destination's parent node in *out_ppDestParent); past 64 nested lookups (*io_pDepth) the default rule
    // (fn_7100981A50; fn_710097FD20 calls it). *out_pbDestFlag: the rule's first destination is not the segment and the
    // parent node's type is 11 (role unproven).
    const AkNodeTransitionRule* fn_7100981A50(TUnk_989F50* in_pWindow, TUnk_E54930* in_pDestCtx, AkUInt32* io_pDepth,
                                              TUnk_E54108** out_ppDestParent, bool* out_pbDestFlag);
    // Chains io_ppCtx for in_switchID after the current item (4.8 KB; not written).
    void fn_710097FD20(AkUInt32 in_switchID, TUnk_CtxRequest* in_pRequest, TUnk_E565A0** io_ppCtx);
    // Sets the active item to in_pItem (slot 22 passes its list iterator's item, as TUnk_989F50::fn_710098AA30 takes
    // one) and, when the shared object asks for it (bit 0x4000), posts the playing segment's
    // information to the playing id registry; then forwardToItems() (called by slot 22 for the items it passes; role
    // names, not the original's).
    void fn_7100981180(TUnk_97EF00* const& in_pItem);
    // Slot 30 for every chained context unless this context or one above it has a next item chained (inline in slot
    // 30 and fn_7100981180; role name, not the original's).
    void forwardToItems() {
        for (TUnk_E55BC0* pCtx = this; pCtx; pCtx = static_cast<TUnk_E55BC0*>(pCtx->m_pParent)) {
            if (pCtx->m_pActiveItem && pCtx->m_pActiveItem->m_pNext) {
                return;
            }
        }
        for (TUnk_97EF00* pItem = m_chain.m_pFirst; pItem; pItem = pItem->m_pNext) {
            if (pItem->m_pCtx) {
                pItem->m_pCtx->fn_710098B4D0();
            }
        }
    }
    // The common part of slots 31/32 (inline in both): only a stopped or playing top context seeks (role names, not
    // the original's).
    AKRESULT seek(TUnk_CtxSeek* in_pSeek) {
        if ((state() & 0xE) != 0 || m_pParent) {
            return AK_Fail;
        }
        TUnk_CtxRequest request;
        request.m_pSeek = in_pSeek;
        request.m_bFlag = false;
        resolveSwitch(&request);
        return AK_Success;
    }
    // Resolves the switch again and chains its context (inline in slots 30..32; the inlined locals' frame slots say
    // it is a helper of its own; role names, not the original's).
    void resolveSwitch(TUnk_CtxRequest* in_pRequest) {
        m_bResolvePending = false;
        if ((state() & 0xE) != 0) {
            return;
        }
        AkUInt32 switchID = fn_710097FB40();
        TUnk_E565A0* pCtx = fn_710097FC50(switchID);
        if (pCtx) {
            fn_710097FD20(switchID, in_pRequest, &pCtx);
            if (pCtx) {
                pCtx->fn_71009785B0();
            }
        }
    }

    // The parent as the chain context the constructor took (the base keeps it as a TUnk_E53FC0; role name, not the
    // original's).
    TUnk_E565A0* parentCtx() const { return static_cast<TUnk_E565A0*>(m_pParent); }
    // The parent as a switch context (how forwardToItems() and the monitor's slot 1 walk the parents; role name, not
    // the original's).
    TUnk_E55BC0* parentSwitchCtx() const { return static_cast<TUnk_E55BC0*>(m_pParent); }
    // The entry for in_key, else the end (inline; the SDK's AkKeyArray::FindEx role, inferred).
    AkNodeArray<TUnk_CtxValueEntry>::Iterator findEntry(AkUInt32 in_key) const {
        AkNodeArray<TUnk_CtxValueEntry>::Iterator it = m_values.BeginIt();
        AkNodeArray<TUnk_CtxValueEntry>::Iterator itEnd = m_values.EndIt();
        for (; it != itEnd; ++it) {
            if ((*it).m_key == in_key) {
                break;
            }
        }
        return it;
    }
    // The value for in_key, else null (inline; the SDK's AkKeyArray::Exists role, inferred).
    TUnk_CtxValue* findValue(AkUInt32 in_key) const {
        AkNodeArray<TUnk_CtxValueEntry>::Iterator it = findEntry(in_key);
        return it != m_values.EndIt() ? &(*it).m_value : 0;
    }
    // The value for in_key, added (zeroed) when missing; null when the array cannot grow (inline in the slots; the
    // SDK's AkKeyArray::Set role, inferred).
    TUnk_CtxValue* setValue(AkUInt32 in_key) {
        AkNodeArray<TUnk_CtxValueEntry>::Iterator it = findEntry(in_key);
        if (it != m_values.EndIt()) {
            return &(*it).m_value;
        }
        AkUInt32 uLength = m_values.m_length;
        if (uLength >= m_values.m_reserved &&
            !m_values.GrowArray(m_values.m_reserved ? m_values.m_reserved + (m_values.m_reserved >> 1) : 1)) {
            return 0;
        }
        if (uLength >= m_values.m_reserved) {
            return 0;
        }
        AkUInt32 uIndex = m_values.m_length++;
        TUnk_CtxValueEntry* pEntry = m_values.m_items + uIndex;
        pEntry = AkPlacementNew(pEntry) TUnk_CtxValueEntry;
        if (!pEntry) {
            return 0;
        }
        pEntry->m_key = in_key;
        return &pEntry->m_value;
    }
    // setValue() with one exit for the found and the added entry (inline in slot 20, whose code joins both entry
    // pointers before it sets the block; with setValue() slot 20 keeps a value pointer per case, and slot 19 needs
    // setValue()'s early return). Role name, not the original's.
    TUnk_CtxValue* findOrAddValue(AkUInt32 in_key) {
        AkNodeArray<TUnk_CtxValueEntry>::Iterator it = findEntry(in_key);
        TUnk_CtxValueEntry* pEntry;
        if (it != m_values.EndIt()) {
            pEntry = &*it;
        } else {
            AkUInt32 uLength = m_values.m_length;
            if (uLength >= m_values.m_reserved &&
                !m_values.GrowArray(m_values.m_reserved ? m_values.m_reserved + (m_values.m_reserved >> 1) : 1)) {
                return 0;
            }
            if (uLength >= m_values.m_reserved) {
                return 0;
            }
            AkUInt32 uIndex = m_values.m_length++;
            pEntry = m_values.m_items + uIndex;
            pEntry = AkPlacementNew(pEntry) TUnk_CtxValueEntry;
            if (!pEntry) {
                return 0;
            }
            pEntry->m_key = in_key;
        }
        return &pEntry->m_value;
    }

private:
    unsigned char pad_70[0x8];  // not written by the code seen

public:
    TUnk_E55600* m_pSwitchNode;               // +0x78: referenced while the context lives
    AkNodeArray<TUnk_E55D20> m_monitors;      // +0x80: one per switch argument of the node
    AkListBareWithLast<TUnk_97EF00> m_chain;  // +0x90: the chained items (last at +0x90, first at +0x98)
    TUnk_97EF00* m_pActiveItem;               // +0xA0 (role unproven)
    AkUInt64 m_iPendingTime;                   // +0xA8: zeroed by slot 22 (role unproven)
    AkNodeArray<TUnk_CtxValueEntry> m_values;  // +0xB0
    AkUInt8 m_bResolvePending : 1;  // +0xC0 bit 0: cleared before a path is resolved (role unproven)
    AkUInt8 m_bStarted : 1;         // +0xC0 bit 1: set by fn_710097F470, cleared by slot 15 (role unproven)
};

#endif
