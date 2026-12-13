#ifndef UNIT_7100A31FE0_H
#define UNIT_7100A31FE0_H

#include "AK/SoundEngine/Common/AkIndexable.h"
#include "unit_71009CF7B0.h"
#include "unit_7100A13620.h"

// Wwise (Audiokinetic) 2024.1 switch watchers of unit_7100A31FE0 with no symbols or RTTI: known by their tables only
// (lbl_7100E5B720 and its three derived tables, all made by the factory fn_7100A322C0 from a kind 0, 1 or 2). The
// names are not the original's.

struct TUnk_E5B720Item;   // what the +0x48 array holds (not recovered)
struct TUnk_E5B720Entry;  // what the +0x90 array holds (fn_7100A6B5C0 adds to it; not recovered)

// What slots 6 and 7 hand out (+0xE0, 0x18 bytes up to the derived classes' fields; not recovered).
struct TUnk_E5B720Target {
    AkUInt8 pad_0[0x18];
};

// table lbl_7100E5B720 (constructor fn_7100A323E0, D2 fn_7100A33F70, D0 fn_7100A32540 a trap: abstract): a switch
// watcher over a reference-counted node (+0x68, kept from the constructor's second argument). Slots 4 and 6..9 are
// pure; a pure slot is named after its first overrider (lbl_7100E5B780's).
class TUnk_E5B720 : public TUnk_E5ACA8 {
public:
    // Inline: the derived classes' deleting destructors (fn_7100A33DA0, fn_7100A33EB0, fn_7100A34010) have the body
    // inlined; its one copy (fn_7100A33F70) is slot 2 of all four tables.
    virtual ~TUnk_E5B720() {
        m_pNode->Release();
        m_entries.term();
        m_items.term();
    }
    // Slot 1: fn_7100A32F00 (not written).
    void fn_7100990710(TUnk_SwitchRtpcKey* in_pKey, AkUInt32 in_uB, AkUInt32 in_uC, const AkUInt32* in_pValue) override;
    // Slot 4: sets the parameter in_paramID to in_fValue; whether it is one of the class's (types unproven).
    virtual bool fn_7100A33230(AkUInt32 in_paramID, AkReal32 in_fValue) = 0;
    virtual void fn_7100A33E40(AkUInt32 in_uFrames);  // slot 5 (not written)
    virtual TUnk_E5B720Target* fn_7100A33E90() = 0;  // slot 6: &m_target in all three
    virtual TUnk_E5B720Target* fn_7100A33EA0() = 0;  // slot 7: &m_target in all three
    virtual void fn_7100A33370() = 0;                 // slot 8: sets m_uFrames
    virtual void fn_7100A33610() = 0;                 // slot 9

    AkNodeArray<TUnk_E5B720Item*> m_items;  // +0x48 (role unproven)

private:
    AkUInt8 pad_58[0x10];

public:
    TUnk_A1F340* m_pNode;  // +0x68: the node it watches for (reference counted; its class not recovered)

private:
    AkUInt8 pad_70[0x20];

public:
    AkNodeArray<TUnk_E5B720Entry*> m_entries;  // +0x90 (role unproven)

private:
    AkUInt8 pad_A0[0x34];

public:
    AkUInt32 m_uFrames;  // +0xD4: slot 8 sets it (a frame count; role unproven)

private:
    AkUInt8 pad_D8[0x4];

public:
    AkInt16 m_sCount;  // +0xDC: slot 8 tests it for > 0 (role unproven)

private:
    AkUInt8 pad_DE[0x2];

public:
    TUnk_E5B720Target m_target;  // +0xE0
};

// table lbl_7100E5B840 (kind 2 of fn_7100A322C0, 0x110 bytes, pool 0): a watcher with one parameter (0x13) of its
// own.
class TUnk_E5B840 : public TUnk_E5B720 {
public:
    bool fn_7100A33230(AkUInt32 in_paramID, AkReal32 in_fValue) override;  // fn_7100A335E0
    void fn_7100A33E40(AkUInt32 in_uFrames) override;                       // fn_7100A340B0 (not written)
    TUnk_E5B720Target* fn_7100A33E90() override { return &m_target; }      // fn_7100A34180
    TUnk_E5B720Target* fn_7100A33EA0() override { return &m_target; }      // fn_7100A34190
    void fn_7100A33370() override;                                         // fn_7100A33D40
    void fn_7100A33610() override {}                                       // fn_7100A341A0

private:
    AkUInt8 pad_F8[0x8];

public:
    AkReal32 m_fValue;  // +0x100: parameter 0x13 (role unproven)

private:
    AkUInt8 pad_104[0x4];

public:
    bool m_bFlag;  // +0x108: the factory clears it (role unproven)
};

#endif
