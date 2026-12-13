#ifndef AK_SOUNDENGINE_UNIT_710098CF00_H
#define AK_SOUNDENGINE_UNIT_710098CF00_H

#include "AK/SoundEngine/Common/IAkPlugin.h"
#include "unit_7100986600.h"
#include "unit_71009827E0.h"
#include "unit_7100A13620.h"
#include "unit_7100A61E00.h"  // AkNodeGrowArray

// The Opus decoder unit (codec ids 19 and 20, AKCODECID_AKOPUS / AKCODECID_AKOPUS_WEM in the SDK's AkTypes.h). Its
// two codec descriptors hold these factories; each allocates (pool 5) and constructs one object.
// Opus source decoder (0xC8 bytes, constructed by fn_7100992050 over the context); file and bank source factory.
IAkSoftwareCodec* fn_7100990860(void* in_pCtx);
// File codec object (8 bytes: vtable lbl_7100E56FC8 + 0x10 only).
IAkFileCodec* fn_71009908A0();
// The second codec's source decoder factory.
IAkSoftwareCodec* fn_71009908E0(void* in_pCtx);
// The second codec's file codec object.
IAkFileCodec* fn_7100990930();

// Wwise (Audiokinetic) 2024.1 interactive-music contexts of this unit, no symbols, RTTI or donor: known by their tables
// only (the names are not the original's).

// table 0x7100E568C8 (constructor fn_710098D5C0, called by the segment node's fn_710097C9A0/fn_710097CC20); 0x98 bytes.
// A chain context that plays one segment node (lead, inferred: the SDK's CAkSequencableSegmentCtx).
class TUnk_E568C8 : public TUnk_E565A0 {
public:
    TUnk_E568C8(TUnk_E551D8* in_pNode, TUnk_E565A0* in_pParent);
    ~TUnk_E568C8() override;
    AkUInt32 fn_710097EEE0(AkUInt32 in_uValue) override;  // slot 13: the node id, else the parent's answer
    void* fn_710097EED0() override;                       // slot 27: the node
    bool fn_710098DCB0() override;                         // slot 34: true

private:
    TUnk_E551D8* m_pNode;  // +0x90: referenced while the context lives (the name is not the original's)
};

// table 0x7100E56A60 (constructor fn_710098DCC0, called by the node class lbl_7100E54A90's slot 94 fn_710097A540 and
// fn_710097A5F0); 0xF8 bytes. A chain context that walks a playlist (lead, inferred: the SDK's CAkSequenceCtx). Its
// node is the lbl_7100E54A90 class (not declared yet): held through the node base.
class TUnk_E56A60 : public TUnk_E565A0 {
public:
    TUnk_E56A60(TUnk_E54108* in_pNode, TUnk_E565A0* in_pParent);
    ~TUnk_E56A60() override;
    void fn_710097B7E0(AkUInt64 in_uKey, AkReal32 in_fValue) override;  // slot 5: the base's
    AkUInt32 fn_710097EEE0(AkUInt32 in_uValue) override;  // slot 13: the node id, else the parent's answer
    void fn_71009785B0() override;                         // slot 17: forwarded to the walker
    void* fn_710097EED0() override;                       // slot 27: the node
    bool fn_710098DCB0() override;                         // slot 34: m_bSlot34
    TUnk_ChainItem* fn_710098B960() override;              // slot 37: clears the flags, then the base's
    void fn_7100982560(TUnk_ChainItem* in_pItem) override;  // slot 40: empty

private:
    TUnk_E54108* m_pNode;     // +0x90: referenced while the context lives (the name is not the original's)
    TUnk_986F70 m_iterator;   // +0x98 (the name is not the original's)
    bool m_bSlot34;           // +0xF0: true from the constructor, slot 34's answer (role unproven)
};

// table 0x7100E56D68 (created by fn_71009902D0 for each switch-mode track (TUnk_E55D50 mode 3) of a track context,
// TUnk_E56738's fn_710098BB60, which chains them through m_pNext); 0x78 bytes. It watches the track's switch group
// and keeps the indices of the track's switch list entries that equal the current value. Lead (inferred): the SDK's
// CAkSwitchTrackInfo. Role names, not the original's.
class TUnk_E56D68 : public TUnk_E5ACA8 {
public:
    TUnk_E56D68(TUnk_E56738* in_pCtx, TUnk_E55D50* in_pTrack)
        : m_pCtx(in_pCtx), m_pTrack(in_pTrack), m_uSwitch(0), m_uPrevSwitch(0) {
        m_pTrack->AddRef();
    }
    // Inline: the deleting destructor (fn_71009907D0) repeats the body instead of calling fn_7100990750.
    virtual ~TUnk_E56D68() {
        fn_7100A16EE0();
        m_indices.term();
        m_pTrack->Release();
        m_pTrack = 0;
    }
    // slot 1: keeps the previous value, takes the new one, rebuilds the indices and tells the context
    void fn_7100990710(TUnk_SwitchRtpcKey* in_pKey, AkUInt32 in_uB, AkUInt32 in_uC,
                       const AkUInt32* in_pValue) override;

    static TUnk_E56D68* fn_71009902D0(TUnk_E56738* in_pCtx, TUnk_E55D50* in_pTrack);  // pool 0; null when out
    static void fn_7100990350(TUnk_E56D68* in_pWatcher);  // destroys one (pool 0); null is ignored
    bool fn_71009903A0(AkUInt16 in_uIndex);  // whether in_uIndex is one of m_indices
    void fn_7100990400();  // rebuilds m_indices from the track's switch list and m_uSwitch
    void fn_7100990620();  // registers with the track's group and takes its current value (else the default)

    TUnk_E56738* m_pCtx;              // +0x48: the context that created it
    TUnk_E55D50* m_pTrack;            // +0x50: referenced while it lives
    AkNodeGrowArray<AkUInt16> m_indices;  // +0x58
    AkUInt32 m_uSwitch;               // +0x68: the current value
    AkUInt32 m_uPrevSwitch;           // +0x6C: the value before the last change
    TUnk_E56D68* m_pNext;             // +0x70: the next watcher of the context
};

// An entry of TUnk_E56CF0's list (pool 0, given back without a destructor; next at +0x18). Not mapped further.
struct TUnk_E56CF0Item {
    unsigned char pad_0[0x18];
    TUnk_E56CF0Item* m_pNext;  // +0x18
};

// table 0x7100E56CF0 (used by TUnk_E56BF8's fn_710098EEE0, 0x48 bytes): kind 0; frees its entry list when destroyed.
// The fields before the list are not mapped. The name is not the original's.
class TUnk_E56CF0 : public TUnk_CtxRuleBase {
public:
    // Inline: the deleting destructor (fn_7100990220) repeats the body instead of calling fn_71009901C0.
    ~TUnk_E56CF0() override {
        while (TUnk_E56CF0Item* pItem = m_pFirstItem) {
            m_pFirstItem = pItem->m_pNext;
            pItem->m_pNext = 0;
            fn_710096C3B0(0, pItem);
        }
    }
    AkUInt32 fn_710098CCC0() override;  // slot 2: 0

private:
    unsigned char pad_18[0x28];
    TUnk_E56CF0Item* m_pFirstItem;  // +0x40
};

// table 0x7100E56D18 (used by fn_710098EEE0, 0x18 bytes): kind 3. The name is not the original's.
class TUnk_E56D18 : public TUnk_CtxRuleBase {
public:
    AkUInt32 fn_710098CCC0() override;  // slot 2: 3
};

// The rules of a track context (TUnk_E56738::m_rules; their tables are in unit_710098AC20).
// table 0x7100E56830 (made by TUnk_E56738::fn_710098C000, pool 0, 0x38 bytes): a kind-0 rule on one of the node's
// tracks, counted while it lives. Role names, not the original's.
class TUnk_E56830 : public TUnk_CtxRuleBase {
public:
    // Inline: the deleting destructor (fn_710098CC30) repeats the body instead of calling fn_710098CBF0.
    ~TUnk_E56830() override { m_pTrack->Release(); }
    AkUInt32 fn_710098CCC0() override;  // slot 2: 0 (fn_710098CCA0)

    TUnk_E55D50* m_pTrack;  // +0x18
    AkUInt32 m_uIndex;      // +0x20: the switch list index, else the track's fn_71009841E0 (role unproven)

private:
    unsigned char pad_24[0xC];  // +0x24: 0 from fn_710098C000

public:
    AkInt32 m_iEndOffset;  // +0x30: the context's m_iEndOffset (role unproven)
};

// table 0x7100E56858 (made by fn_710098C760, pool 0, 0x30 bytes): a kind-1 rule on one child context (+0x18; with
// a 12-byte value copied to +0x20). The name is not the original's.
class TUnk_E56858 : public TUnk_CtxRuleBase {
public:
    AkUInt32 fn_710098CCC0() override;  // slot 2: 1 (fn_710098CCC0)

    TUnk_E54098* m_pChild;  // +0x18 (role name)

private:
    unsigned char pad_20[0x10];
};

// table 0x7100E56880 (0x28 bytes): a kind-2 rule; its fields are not mapped. The name is not the original's.
class TUnk_E56880 : public TUnk_CtxRuleBase {
public:
    AkUInt32 fn_710098CCC0() override;  // slot 2: 2 (fn_710098CCF0)

private:
    unsigned char pad_18[0x10];
};

// table 0x7100E56D40 (0x28 bytes: its deleting destructor fn_71009902B0 frees 0x28; its complete destructor is the
// base's fn_710098CCD0): kind 1. Made by fn_710098EEE0 (not written). The name is not the original's.
class TUnk_E56D40 : public TUnk_CtxRuleBase {
public:
    AkUInt32 fn_710098CCC0() override;  // slot 2: 1

private:
    unsigned char pad_8[0x20];
};

#endif
