#ifndef UNIT_710097EF80_H
#define UNIT_710097EF80_H

#include "AK/SoundEngine/Common/IAkPlugin.h"
#include "AK/SoundEngine/unit_7100195770.h"  // AkPlacementNew
#include "unit_710096A780.h"
#include "unit_71009743E0.h"
#include "unit_7100979E10.h"
#include "unit_7100A13620.h"  // TUnk_SwitchRtpcKey

// Wwise (Audiokinetic) 2024.1 interactive-music switch context, no symbols or RTTI: known by its tables only, the names
// are not the original's. Lead (inferred, not applied): TUnk_E55BC0 reads like CAkMusicSwitchCtx (TUnk_E55600, the
// type-12 node that creates it, like CAkMusicSwitchCntr; TUnk_A07570 its AkDecisionTree), TUnk_E55D20 like the switch
// monitor it registers with the switch manager (lbl_71011CA648), TUnk_97EF00 like CAkScheduledItem.

class TUnk_A70410;
class TUnk_E55BC0;
class TUnk_E5ACE0;  // classes/TUnk_A17B50.h

// TUnk_SwitchRtpcKey moved to unit_7100A13620.h (TUnk_E5ACA8 holds one; that header cannot include this one).

// TUnk_SwitchAware moved to unit_7100A13620.h too (TUnk_E5ACA8 derives from it).

// The switch manager (lbl_71011CA648; code in unit_7100A02D00). Lead (inferred): the SDK's CAkSwitchMgr. Placeholder
// members; the name is not the original's.
class TUnk_SwitchMgr {
public:
    // Registers a monitor for a group (fn_7100A144C0; lead: SubscribeSwitch); 1 on success.
    AkUInt32 fn_7100A144C0(TUnk_SwitchArg in_arg, TUnk_SwitchAware* in_pMonitor);
    // Unregisters it (fn_7100A14860).
    void fn_7100A14860(TUnk_SwitchArg in_arg, TUnk_SwitchAware* in_pMonitor);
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

    TUnk_97EF00* m_pNext;              // +0x0
    AkCountedPtr<TUnk_E565A0> m_pCtx;  // +0x8
    AkInt64 m_iTime;                   // +0x10: zeroed by the constructor (role unproven)
    bool m_bStarted;                   // +0x18: cleared by the constructor (role unproven)

private:
    unsigned char pad_19[0x27];

public:
    TUnk_CtxTransition m_transition;  // +0x40: time 0, curve 4 from the constructor (role unproven)
    // +0x48: three flags the constructor clears (roles unproven).
    AkUInt8 m_bFlag0 : 1;
    AkUInt8 m_bFlag1 : 1;
    AkUInt8 m_bFlag2 : 1;
};

// An item of TUnk_E55BC0's m_values (0x20 bytes).
struct TUnk_CtxValueEntry {
    AkUInt32 m_key;
    TUnk_CtxValue m_value;
};

// table 0x7100E55BC0: the switch context (constructor fn_710097F230, destructor fn_710097F2C0, created by
// TUnk_E55600's slot 92, fn_710097E060); 0xC8 bytes. It overrides slots 13..15 and 17..32 of TUnk_E54930.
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
    void fn_710098B140() override;  // slot 22: fn_7100980FE0 (not written)
    void fn_710098B500() override;  // slot 23: forwarded to the first chained context
    void fn_710098B2E0(TUnk_989F50* in_pWindow, bool in_bFlag) override;  // slot 24: fn_71009814E0 (not written)
    void fn_710098B430(TUnk_989F50* in_pWindow) override;  // slot 25: fn_7100981630 (not written)
    void fn_710098B800(AkUInt64* out_uFirst, AkUInt64* out_uSecond) override;  // slot 26: fn_71009812E0 (not written)
    TUnk_E54108* fn_710097EED0() override;  // slot 27: the node
    bool fn_710098B880() override;  // slot 28
    void fn_710098B8C0(AkInt64 in_iTime) override;  // slot 29: fn_7100981420 (not written)
    void fn_710098B4D0() override;  // slot 30: fn_710097FA40 (not written)
    AkUInt32 fn_7100978600() override;  // slot 31: fn_7100981E90 (not written)
    AkUInt32 fn_7100978610() override;  // slot 32: fn_7100981F90 (not written)

    // The parent as the chain context the constructor took (the base keeps it as a TUnk_E53FC0; role name, not the
    // original's).
    TUnk_E565A0* parentCtx() const { return static_cast<TUnk_E565A0*>(m_pParent); }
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

private:
    unsigned char pad_70[0x8];  // not written by the code seen

public:
    TUnk_E55600* m_pSwitchNode;               // +0x78: referenced while the context lives
    AkNodeArray<TUnk_E55D20> m_monitors;      // +0x80: one per switch argument of the node
    TUnk_97EF00* m_pLastItem;                 // +0x90
    TUnk_97EF00* m_pFirstItem;                // +0x98
    TUnk_97EF00* m_pActiveItem;               // +0xA0 (role unproven)
    AkUInt64 m_iPendingTime;                   // +0xA8: zeroed by slot 22 (role unproven)
    AkNodeArray<TUnk_CtxValueEntry> m_values;  // +0xB0
    AkUInt8 m_bResolvePending : 1;  // +0xC0 bit 0: cleared before a path is resolved (role unproven)
    AkUInt8 m_bStarted : 1;         // +0xC0 bit 1: set by fn_710097F470, cleared by slot 15 (role unproven)
};

#endif
