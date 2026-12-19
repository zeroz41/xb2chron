#ifndef AK_SOUNDENGINE_UNIT_710098CF00_H
#define AK_SOUNDENGINE_UNIT_710098CF00_H

#include "AK/SoundEngine/Common/IAkPlugin.h"
#include "unit_7100986600.h"
#include "unit_71009827E0.h"
#include "unit_7100A13620.h"
#include "unit_7100A61E00.h"  // AkNodeGrowArray
#include "unit_7100A54B80.h"  // TUnk_A56450::SegmentInfo
#include "AK/Tools/Common/AkLock.h"
#include "unit_7100A39CA0.h"  // TUnk_A39CA0

// The Opus decoder unit (codec ids 19 and 20, AKCODECID_AKOPUS / AKCODECID_AKOPUS_WEM in the SDK's AkTypes.h). Its
// two codec descriptors hold these factories; each allocates (pool 5) and constructs one object.
// Opus source decoder (0xC8 bytes, constructed by fn_7100992050 over the context); file and bank source factory.
IAkSoftwareCodec* fn_7100990860(TUnk_E5BE80* in_pCtx);
// File codec object (8 bytes: vtable lbl_7100E56FC8 + 0x10 only).
IAkFileCodec* fn_71009908A0();
// The second codec's source decoder factory.
IAkSoftwareCodec* fn_71009908E0(TUnk_E5BE80* in_pCtx);
// The second codec's file codec object.
IAkFileCodec* fn_7100990930();

// A codec's whole-file decoder (the interface of the descriptors' third entry; inferred the SDK's IAkFileCodec, its
// one slot DecodeFile: destination, its size, source, its size, the decoded size out). The base destructor is the
// one both Opus file codecs' tables hold (fn_7100991F20, unit_7100990A50).
class IAkFileCodec {
public:
    virtual ~IAkFileCodec() {}
    // slot 2 (named after lbl_7100E56FC8's entry)
    virtual AKRESULT fn_7100993760(AkUInt8* io_pDst, AkUInt32 in_uDstSize, AkUInt8* in_pSrc, AkUInt32 in_uSrcSize,
                                   AkUInt32& out_uSize) = 0;
};

// A codec's grain decoder (the interface of the descriptors' fourth entry; inferred the SDK's IAkGrainCodec). Only
// its destructor is known: fn_7100A0D8B0 deletes one through slot 0. Its other slots are not recovered.
class IAkGrainCodec {
public:
    virtual ~IAkGrainCodec() {}
};

// table 0x7100E56FC8 (8 bytes from pool 5, made by fn_71009908A0): the Opus codec's file codec; its deleting
// destructor fn_7100993C90 and slot 2 fn_7100993760 are in unit_7100990A50 (not written). The name is not the
// original's.
class TUnk_E56FC8 : public IAkFileCodec {
public:
    AKRESULT fn_7100993760(AkUInt8* io_pDst, AkUInt32 in_uDstSize, AkUInt8* in_pSrc, AkUInt32 in_uSrcSize,
                           AkUInt32& out_uSize) override;
};

// table 0x7100E56E18 (8 bytes from pool 5, made by fn_7100990930): the Opus WEM codec's file codec; its deleting
// destructor fn_7100991F30 and slot 2 fn_71009916A0 are in unit_7100990A50 (not written). The name is not the
// original's.
class TUnk_E56E18 : public IAkFileCodec {
public:
    AKRESULT fn_7100993760(AkUInt8* io_pDst, AkUInt32 in_uDstSize, AkUInt8* in_pSrc, AkUInt32 in_uSrcSize,
                           AkUInt32& out_uSize) override;  // fn_71009916A0
};

// Wwise (Audiokinetic) 2024.1 interactive-music contexts of this unit, no symbols, RTTI or donor: known by their tables
// only (the names are not the original's).

// table 0x7100E568C8 (constructor fn_710098D5C0, called by the segment node's fn_710097C9A0/fn_710097CC20); 0x98 bytes.
// A chain context that plays one segment node (lead, inferred: the SDK's CAkSequencableSegmentCtx).
class TUnk_E568C8 : public TUnk_E565A0 {
public:
    TUnk_E568C8(TUnk_E551D8* in_pNode, TUnk_E565A0* in_pParent);
    // Starts the context for in_pGameObj with in_rUserParams (not written; the segment's slot 87 and 92 call it right
    // after the constructor).
    AKRESULT fn_710098D740(TUnk_A70410* in_pGameObj, TUnk_E57C70Source& in_rUserParams);
    ~TUnk_E568C8() override;
    AkUInt32 fn_710097EEE0(AkUInt32 in_uValue) override;  // slot 13: the node id, else the parent's answer
    TUnk_E54108* fn_710097EED0() override;                // slot 27: the node
    // Slot 33 (fn_710098DB80): the base's timing of the current item, over a window made with true.
    // Slot 31 (fn_710098D8F0): to in_iSeekTime ms (no earlier than the segment's pre-entry), snapped to the segment's
    // grid with the snapped time written back when asked; then fn_710098D9E0.
    AKRESULT fn_7100978600(AkInt32& io_iSeekTime, bool in_bSnap) override;
    // Slot 32 (fn_710098DAE0): to a fraction of the segment's duration, snapped likewise; then fn_710098D9E0.
    AKRESULT fn_7100978610(AkReal32& io_fSeekPercent, bool in_bSnap) override;
    AKRESULT fn_7100978620(TUnk_A56450::SegmentInfo* out_pInfo) override;
    bool fn_710098DCB0() override;                         // slot 34: true

private:
    // Plays the segment from in_iPosition for in_pGameObj (not written: calls slot 23 with eight arguments, which the
    // base declares without any); the offset it starts at goes to *out_pOffset. AK_Success when it plays.
    AKRESULT fn_710098D7B0(TUnk_A70410* in_pGameObj, TUnk_E57C70Source& in_rUserParams, AkInt32 in_iPosition,
                           AkInt32* out_pOffset);
    // Restarts the context at in_iPosition (the tail of slots 31/32): stops the children and the chain, replays
    // through fn_710098D7B0, else stops itself. AK_Fail once stopping.
    AKRESULT fn_710098D9E0(AkInt32 in_iPosition);

    TUnk_E551D8* m_pNode;  // +0x90: referenced while the context lives (the name is not the original's)
};

// table 0x7100E56A60 (constructor fn_710098DCC0, called by the node class lbl_7100E54A90's slot 94 fn_710097A540 and
// fn_710097A5F0); 0xF8 bytes. A chain context that walks a playlist (lead, inferred: the SDK's CAkSequenceCtx). Its
// node is the lbl_7100E54A90 class (not declared yet): held through the node base.
class TUnk_E56A60 : public TUnk_E565A0 {
public:
    TUnk_E56A60(TUnk_E54108* in_pNode, TUnk_E565A0* in_pParent);
    // Starts the context for in_pGameObj with in_rUserParams: TUnk_E54930's fn_7100978530, then the walker and the
    // first item (not written; the play-list track's slots 87 and 92 call it right after the constructor).
    AKRESULT fn_710098DF50(TUnk_A70410* in_pGameObj, TUnk_E57C70Source& in_rUserParams);
    ~TUnk_E56A60() override;
    void fn_710097B7E0(void* in_pOwner, AkReal32 in_fValue) override;  // slot 5: the base's
    AkUInt32 fn_710097EEE0(AkUInt32 in_uValue) override;  // slot 13: the node id, else the parent's answer
    void fn_71009785B0() override;                         // slot 17: forwarded to the walker
    TUnk_E54108* fn_710097EED0() override;                // slot 27: the node
    bool fn_710098DCB0() override;                         // slot 34: m_bSlot34
    // Slot 35 (fn_710098E300): while the walker is valid, whether fn_710098E090 gives an item other than the last.
    bool fn_710098B4E0() override;
    TUnk_ChainItem* fn_710098B960() override;              // slot 37: clears the flags, then the base's
    // The next item of the playlist (null when none; out_bFlag cleared first, then set from the walk; 0x254 bytes, not
    // written; slots 35, 36, 38 and fn_710098DF50 call it). Role unproven.
    TUnk_ChainItem* fn_710098E090(bool& out_bFlag);
    // Slot 39 (fn_710098EB00): hands the walker's current block to the parent's slot 20 under the node's key.
    void fn_7100982550() override;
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
    void fn_710097F0E0(TUnk_SwitchArg in_arg, TUnk_SwitchRtpcKey* in_pKey, const AkUInt32* in_pOldValue,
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

    // +0x18: the child context the rule is about (TUnk_E56CD0::fn_710098CFE0 drops the entries holding a leaving
    // child; role name, not the original's)
    TUnk_E54098* m_pChild;

private:
    unsigned char pad_20[0x8];
};

// table 0x7100E56CD0: the rule list a TUnk_E56BF8 holds at +0x60 (its constructor stores the table over
// TUnk_CtxRuleList's; nothing but the destructors: the complete one is TUnk_CtxRuleList's, the deleting one is
// fn_7100990180). The name is not the original's.
class TUnk_E56CD0 : public TUnk_CtxRuleList {
public:
    // Removes and destroys (pool 0) the kind-1 entries that hold in_pChild (+0x18): TUnk_E56BF8::fn_710098FE80's
    // first step (not written).
    void fn_710098CFE0(TUnk_E54098* in_pChild);
};

// An entry of TUnk_E56BF8's voice list (pool 0, given back without a destructor; next at +0x18). Role names, not the
// original's.
struct TUnk_E56BF8Item {
    TUnk_E55D50Entry* m_pEntry;  // +0x0: the track's curve the entry follows (role name)
    TUnk_E54EE0* m_pVoice;  // +0x8: compared as a child context (fn_710098FE80)
    AkInt32 m_iStart;  // +0x10: subtracted from the position before the curve is read (role unproven)
    unsigned char pad_14[0x4];
    TUnk_E56BF8Item* m_pNext;  // +0x18
};

// table 0x7100E56BF8 (made by fn_710098EBF0 for a kind-0 rule of a TUnk_E56738, pool 0, 0xB0 bytes; constructor
// fn_710098EC50, destructor fn_710098ECF0): a child context of a track context that plays one of its track nodes
// (TUnk_E55D50, referenced while it lives) at one switch list index. Its voices (TUnk_E54EE0) are its children: they
// call fn_710098FE80 when they leave. Lead (inferred): the SDK's CAkSubTrackCtx. Role names, not the original's.
class TUnk_E56BF8 : public TUnk_E53FC0 {
public:
    TUnk_E56BF8(TUnk_E56738* in_pParent, TUnk_E55D50* in_pTrack, AkUInt32 in_uIndex);  // fn_710098EC50
    ~TUnk_E56BF8() override;                                                         // fn_710098ECF0
    void fn_710097B6B0() override;                                // slot 3: the base's (fn_710098F5F0)
    void fn_710097BC80() override;  // slot 7 (fn_71009900C0): the track's slot 46 with kind 2
    void fn_710097B7E0(void* in_pOwner, AkReal32 in_fValue) override;  // slot 5: the base's (fn_7100990150)
    AkUInt32 fn_710097EEE0(AkUInt32 in_uValue) override;  // slot 13: the parent's answer (fn_7100990160)
    // Slot 14 (fn_710098EE20): the base's, the track's slot 46 with kind 1, then fn_710098EEE0 once (m_bStarted).
    void fn_71009739F0() override;
    void fn_7100973B40() override;                        // slot 15 (fn_710098F560)

    // pool 0; null when out of memory (the track context's fn_710098BD00)
    static TUnk_E56BF8* fn_710098EBF0(TUnk_E56738* in_pParent, TUnk_E55D50* in_pTrack, AkUInt32 in_uIndex);
    void fn_710098EE00();                       // links the context into its parent's list (fn_7100973680)
    void fn_710098EE10(AkInt32 in_iOffset);     // sets m_iOffset
    // Slot 14 runs it the first time (0x668 bytes, not written; it makes a TUnk_E56CF0 rule list entry).
    void fn_710098EEE0();
    // Counts the context up, runs fn_710098F700 (from m_uMinTime while state bit 1 is set), hands each voice its
    // curve's value at the position, then releases the count (TUnk_E56738::fn_710098BC40 calls it).
    void fn_710098F600(AkInt32 in_iPosition, AkInt32 in_iOffset, AkReal32 in_fValue);
    void fn_710098F700(AkInt32 in_iPosition, AkInt32 in_iOffset, AkReal32 in_fValue);  // 0x5F4 bytes, not written
    void fn_710098FE80(TUnk_E54098* in_pChild);  // a child voice leaves: its rules and list entries go
    // Gives two offsets for a child voice (out_uA, out_uB); false when there are none (not written).
    bool fn_710098FF20(TUnk_E5BE80* in_pVoice, AkUInt32* out_uA, AkUInt32* out_uB);

    // The parent as the track context the constructor took (the base keeps it as a TUnk_E53FC0; role name, not the
    // original's).
    TUnk_E56738* parentCtx() const { return static_cast<TUnk_E56738*>(m_pParent); }

    TUnk_E56CD0 m_rules;             // +0x60 (role name)
    TUnk_E56BF8Item* m_pFirstItem;   // +0x78: the voice list (role name)
    TUnk_E55D50* m_pTrack;           // +0x80: referenced while the context lives
    AkUInt32 m_uIndex;               // +0x88: the rule's switch list index (role unproven)
    TUnk_A39CA0 m_trackArg;          // +0x90: passed to the track's slot 46 (role unproven)
    AkUInt8 pad_A0[0x8];             // not set by the constructor
    AkInt32 m_iOffset;               // +0xA8: the node's first item position plus the rule's end offset (role unproven)
    AkUInt8 m_bStarted : 1;          // +0xAC bit 0: slot 14 set it once fn_710098EEE0 ran (role unproven)
    AkUInt8 m_bStopped : 1;          // +0xAC bit 1: slot 15 set it before its last count release (role unproven)
    AkUInt8 pad_AC_2 : 6;

private:
    unsigned char pad_AD[0x3];
};

// An entry of an TUnk_98D3E0: the key, then its item (role names, not the original's; inferred SDK
// AkKeyArray::MapStruct).
template <typename T_KEY, typename T_ITEM>
struct AkNodeMapStruct {
    T_KEY key;
    T_ITEM item;
};

// AkNodeGrowArray of key / item pairs searched linearly (role name, not the original's; inferred SDK AkKeyArray). Its
// no-argument growth is a function of its own (fn_710098D3E0 for TUnk_98D0C0's table), called by AddLast.
template <typename T_KEY, typename T_ITEM>
struct TUnk_98D3E0 : AkNodeGrowArray<AkNodeMapStruct<T_KEY, T_ITEM> > {
    typedef AkNodeMapStruct<T_KEY, T_ITEM> MapStruct;
    typedef typename AkNodeGrowArray<MapStruct>::Iterator Iterator;

    // Grows by half the reserve, at least one item (inferred SDK AkArray::GrowArray()).
    bool GrowArray() {
        return this->grow(this->m_reserved == 0 ? 1 : this->m_reserved + (this->m_reserved >> 1));
    }
    MapStruct* AddLast() {
        AkUInt32 cItems = this->m_length;
        if (cItems >= this->m_reserved && !GrowArray()) {
            return 0;
        }
        if (cItems < this->m_reserved) {
            return this->m_items + this->m_length++;
        }
        return 0;
    }
    Iterator FindEx(T_KEY in_key) {
        Iterator it = this->Begin();
        for (Iterator itEnd = this->End(); it != itEnd; ++it) {
            if ((*it).key == in_key) {
                break;
            }
        }
        return it;
    }
    // The item of the key, added at the end when missing; null when out of memory.
    T_ITEM* Set(T_KEY in_key) {
        Iterator it = FindEx(in_key);
        if (it != this->End()) {
            return &(*it).item;
        }
        MapStruct* pStruct = AddLast();
        if (!pStruct) {
            return 0;
        }
        pStruct->key = in_key;
        return &pStruct->item;
    }
    T_ITEM* Exists(T_KEY in_key) {
        Iterator it = FindEx(in_key);
        return it != this->End() ? &(*it).item : 0;
    }
    void Unset(T_KEY in_key) {
        Iterator it = FindEx(in_key);
        if (it != this->End()) {
            this->Erase(it);
        }
    }
};

// A playing id's last music segment timing and the system tick it was taken at (0x30 bytes; role names, not the
// original's).
struct TUnk_98D0C0Info {
    TUnk_A56450::SegmentInfo m_info;  // +0x0
    AkInt64 m_iTick;                  // +0x28: nn::os::GetSystemTick() when m_info was written
};

// A locked table of the music segment timing per playing id (constructor fn_710098D0C0, destructor fn_710098D0E0;
// 0x30 bytes). Its one instance lbl_71011CA278 is constructed by _GLOBAL__sub_I_AkMeterManager.cpp; the interactive
// music engine adds an entry for a playing id with a segment callback (fn_7100970960), writes the timing each frame
// (fn_710096F360) and removes it (fn_7100970B40). The name is not the original's (lead, inferred: the SDK's playing
// segment info table of CAkMusicRenderer).
class TUnk_98D0C0 {
public:
    TUnk_98D0C0();
    ~TUnk_98D0C0();
    void fn_710098D0F0();                          // empty; called by the engine's init (fn_710096F480)
    void fn_710098D100();                          // empties the table (the engine's term, fn_710096F600)
    AKRESULT fn_710098D140(AkUInt32 in_playingID);  // adds (or resets) the id's entry; AK_Fail when out of memory
    void fn_710098D240(AkUInt32 in_playingID, const TUnk_A56450::SegmentInfo& in_info);  // writes an entry's timing
    void fn_710098D320(AkUInt32 in_playingID);     // removes the id's entry

private:
    TUnk_98D3E0<AkUInt32, TUnk_98D0C0Info> m_table;  // +0x0
    CAkLock m_lock;                                    // +0x10
};

#endif
