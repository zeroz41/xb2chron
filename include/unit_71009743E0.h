#ifndef UNIT_71009743E0_H
#define UNIT_71009743E0_H

#include "AK/SoundEngine/Common/IAkPlugin.h"
#include "unit_710096A780.h"
#include "unit_7100A90F00.h"
#include "unit_71009CAE20.h"  // TUnk_E57C70Source (TUnk_971F40::m_params)
#include "unit_7100A54B80.h"  // TUnk_A56450::SegmentInfo (slot 33 of TUnk_E54930)

// Wwise (Audiokinetic) 2024.1 interactive-music context classes, no symbols or RTTI: known by their tables only, the
// names are not the original's. Lead (inferred, not applied): TUnk_E54098 reads like CAkChildCtx, TUnk_E53FC0 like
// CAkMusicCtx, TUnk_E54930 like CAkMatrixAwareCtx (TUnk_971F40 its CAkMatrixSequencer).

class TUnk_E565A0;
class TUnk_989F50;  // the playing window slots 24 and 25 fill (unit_7100986600.h)
class TUnk_E53FC0;
class TUnk_A90F80;
class TUnk_A70410;
class TUnk_E551D8;

// table 0x7100E54098: a child context of a music context (constructor fn_71009743E0 stores the parent at +0x10,
// destructor fn_7100974400); ten pure slots, then the destructors; 0x18 bytes. The parent is any TUnk_E53FC0: a
// chain context (TUnk_E565A0) for the switch and track contexts, a track context (TUnk_E56738) for TUnk_E56BF8
// (fn_710098F560 calls TUnk_E56738::fn_710098C270 on it), and the parent's own slots 7/8/13 and child list are all the
// base's; derived classes read it through a typed accessor named after their constructor's parent type. The parent links it into its child
// list (fn_7100974420 -> fn_7100973690: list head +0x30, link +8, count +0x48). Slots are named after TUnk_E54EE0's
// entries.
class TUnk_E54098 {
public:
    explicit TUnk_E54098(TUnk_E53FC0* in_pParent);
    virtual void fn_710097B7C0(AkUInt32 in_uTime) = 0;
    virtual void fn_710097BC70() = 0;
    virtual void fn_710097B590(AkUInt32 in_uTime) = 0;
    virtual void fn_710097B6B0() = 0;
    virtual void fn_710097B6E0() = 0;
    // Slot 5: a fade value for the context; the owner is the address of the fade's value in the music context that
    // sets it (fn_71009737F0 / fn_7100974130 pass &m_fStopValue / &m_fPauseValue; TUnk_E54EE0 keys its mute item with
    // it). Inferred: the SDK's SetPBIFade(void * in_pOwner, AkReal32 in_fFadeRatio).
    virtual void fn_710097B7E0(void* in_pOwner, AkReal32 in_fValue) = 0;
    virtual void fn_710097B8A0(AkUInt32 in_paramID, AkReal32 in_fValue) = 0;
    virtual void fn_710097BC80() = 0;
    virtual void fn_710097B780() = 0;
    virtual void fn_710097B7A0() = 0;
    virtual ~TUnk_E54098();

    void fn_7100974420();  // links the context into its parent's list (+0x30) and counts it (+0x48)
    void fn_7100974430();  // unlinks it (fn_71009736E0)

public:
    // +8: the next context in the parent's child list (TUnk_E53FC0::fn_7100973690 links in front; the name is not the
    // original's).
    TUnk_E54098* m_pNextSibling;

protected:
    TUnk_E53FC0* m_pParent;  // +0x10
};

// The music context's base at +0x18 (sub-table lbl_7100E54058 of TUnk_E53FC0): one slot (TUnk_E53FC0 overrides it
// with primary slot 16, fn_7100974280; its thunk is fn_7100974290) before the destructors.
class TUnk_E566F8 {
public:
    TUnk_E566F8() : m_uValue(0) {}
    virtual void fn_7100974280();
    virtual ~TUnk_E566F8() {}
    // The music callbacks the context was registered for (TUnk_971F40 masks them with 0x7F00, the SDK's
    // AK_MusicSyncAll: inferred, the SDK's GetRegisteredNotif; the name is not the original's).
    AkUInt32 registeredNotif() const { return m_uValue; }

protected:
    // +8: the music context's constructor zeroes it (+0x20); TUnk_E54930::fn_71009787E0 sets it (fn_7100970960 passes
    // flags it got from the playing-id registry; role unknown).
    AkUInt32 m_uValue;

private:
    unsigned char pad_C[0x4];
};

// The music context's base at +0x28 is the transition user TUnk_E5C0D8 (unit_7100A90F00.h).

// TUnk_CtxTransition (the transition fn_7100973EC0 stops a context with) is in unit_7100A48490.h: the action
// parameters hold one.

// What a node's slot 87 (fn_71009F7400) plays with, laid out as far as read: the play-list track's fn_710097A5F0
// starts its context for m_pGameObj with m_userParams, fading in over *m_pTransition; TUnk_E5ACF8's slot 87 reads the
// playing id in m_userParams (+0x34). Lead, inferred: the SDK's AkPBIParams. Role names, not the original's.
struct TUnk_A3A390Params;  // unit_7100A06DD0.h
struct TUnk_97A5F0Params {
    // +0x0: the kind; fn_7100A39F00 takes the continuation list only when it is not 0 (lead, inferred: AkPBIParams::
    // eType, PBI = 0; role name)
    AkUInt32 m_eType;
    unsigned char pad_4[0xC];           // +0x4: instigator (not read here)
    TUnk_A70410* m_pGameObj;            // +0x10
    TUnk_CtxTransition* m_pTransition;  // +0x18
    TUnk_E57C70Source m_userParams;     // +0x20

    // Hands the play's initial sound parameters over for in_pNode (0x1D8 bytes in unit_7100A40B70, not written; the
    // layer and switch containers' slot 87 run it first; lead, inferred: the SDK's
    // AkPBIParams::PopulateInitialSoundParams).
    void fn_7100A45D60(TUnk_A4BE10* in_pNode);
    // m_pNote's +0x98 for a MIDI play (m_midiEvent's type set), else 0 (0x20 bytes in unit_7100A40B70, not written;
    // the layer context's fn_7100A229A0 stores it as its trigger's m_uTargetKey; role unproven).
    AkUInt32 fn_7100A45D40();

private:
    unsigned char pad_38[0x48];

public:
    AkUInt32 m_uMarked;         // +0x80: the layer context copies it into its m_uMarked (role unproven)
    AkUInt32 m_uSeekPosition;   // +0x84: the layer context's trigger takes it as m_uSeekPosition (role unproven)
    // +0x88: the continuation parameters of a continuous play (fn_7100A39F00, fn_7100A3A390; lead, inferred:
    // AkPBIParams::pContinuousParams; role name)
    TUnk_A3A390Params* m_pContParams;

private:
    unsigned char pad_90[0x4];

public:
    // +0x94: the MIDI target the layer context keys on when m_midiEvent has a type (and keeps in m_uParamValue; role
    // unproven)
    AkUInt32 m_uMidiTargetID;
    TUnk_E5BE80Event m_midiEvent;  // +0x98: the MIDI event of the play (0 type for none; role unproven)
    TUnk_9CD6A0* m_pNote;          // +0xA8: the layer context's trigger takes it as m_pNote (role unproven)

private:
    unsigned char pad_B0[0x240];

public:
    // +0x2F0: bit 1 becomes the layer context's trigger kind (role unproven)
    AkUInt8 m_uPlayFlags;
};

// The fade a context starts with (12 bytes: time, curve kind, offset; fn_7100973D70 reads all three). Role names, not
// the original's.
struct TUnk_CtxFade {
    AkInt32 m_iTime;
    AkUInt32 m_eCurve;
    AkInt32 m_iOffset;
};

// table 0x7100E53FC0: the music context (constructor fn_7100973550 passes the parent to TUnk_E54098's, destructor
// fn_71009735C0; code in unit_7100972DB0); 0x60 bytes. Slots 0..9 implement TUnk_E54098's, then the destructors and
// slots 12..16. Its child contexts hang in a list at +0x30 (fn_7100973690 links one in front and counts it).
class TUnk_E53FC0 : public TUnk_E54098, public TUnk_E566F8, public TUnk_E5C0D8 {
public:
    explicit TUnk_E53FC0(TUnk_E53FC0* in_pParent);
    ~TUnk_E53FC0() override;
    void fn_710097B7C0(AkUInt32 in_uTime) override;
    void fn_710097BC70() override;
    void fn_710097B590(AkUInt32 in_uTime) override;
    void fn_710097B6B0() override;
    void fn_710097B6E0() override;
    void fn_710097B7E0(void* in_pOwner, AkReal32 in_fValue) override;
    void fn_710097B8A0(AkUInt32 in_paramID, AkReal32 in_fValue) override;
    void fn_710097BC80() override;
    void fn_710097B780() override;
    void fn_710097B7A0() override;
    // Slot 12: fn_71009737F0 (its +0x28 sub-table holds fn_71009738F0, a thunk with the body inlined).
    void fn_7100A43E80(AkInt64 in_eTarget, AkReal32 in_fValue, bool in_bTerminated) override;
    virtual AkUInt32 fn_710097EEE0(AkUInt32 in_uValue) = 0;  // slot 13 (named after TUnk_E55A28's entry)
    virtual void fn_71009739F0();                             // slot 14
    virtual void fn_7100973B40();                             // slot 15: sets the low bits of +0x5A to 4
    void fn_7100974280() override;                            // slot 16

    void fn_7100973690(TUnk_E54098* in_pChild);  // links a child context in front of the list and counts it
    void fn_71009736E0(TUnk_E54098* in_pChild);  // unlinks a child context
    void fn_7100973740();                         // releases one count (+0x48); the last one destroys the context
    void fn_7100973680();                         // links the context into its parent's list when it has a parent
    void fn_7100974030();                         // slot 2 with time 0
    void fn_7100974260(AkUInt32 in_paramID, AkReal32 in_fValue);  // forwards to slot 6
    void fn_7100974270();                                          // forwards to slot 7
    void fn_7100973D70(TUnk_CtxFade* in_pFade);  // starts the context with a fade (unit_7100972DB0)
    void fn_7100973EC0(TUnk_CtxTransition* in_pTrans, AkInt32 in_iOffset);  // stops it with a fade (unit_7100972DB0)
    // The first pause (m_uPauseCount 0 -> 1) fades the context out over in_pTrans (target 0x4000000; unit_7100972DB0,
    // no callers in the binary).
    void fn_7100974040(TUnk_CtxTransition* in_pTrans);
    // The last resume (or a master one) fades the pause back in over in_pTrans (target 0x8000000), then slot 4; other
    // resumes count m_uPauseCount down (caller fn_71009701C0; inferred: the SDK's CAkMusicCtx::_Resume).
    void fn_7100974130(TUnk_CtxTransition* in_pTrans, bool in_bMaster);
    // Slot 1's body (the same code; no callers in the binary).
    void fn_7100973CE0();
    // Whether the stop/play transition (+0x38) runs a pause or resume target (fn_7100A90F80); false without one (no
    // callers in the binary).
    bool fn_71009742A0() const;
    // Inline (no copy): counts the context up, as slot 8 (fn_710097B780) does; the chain item's constructor runs it
    // (inferred the SDK's AddRef; the name is not the original's).
    void AddRef() { ++m_uCount; }
    // Inline readers of the state bits at +0x5A for the chain item (role names, not the original's).
    AkUInt8 state() const { return m_uState; }
    bool isPaused() const { return m_bPaused; }

protected:
    TUnk_E54098* m_pFirstChild;  // +0x30 (the name is not the original's)
    // +0x38/+0x40: running transitions of the transition manager (the destructor gives both back through
    // fn_7100A91EC0; slots 3/4 call fn_7100A91F40/fn_7100A91F70 on the first). Role names, not the original's.
    TUnk_A90F80* m_pStopTransition;
    TUnk_A90F80* m_pPauseTransition;

protected:
    // +0x48: counted up by each child that links in (fn_7100973690) and by TUnk_E55A28's slot 15 (the name is not
    // the original's).
    AkUInt32 m_uCount;

    // +0x4C/+0x50: the values fn_71009737F0 (slot 12) receives for the targets 0x1000000/0x2000000 and 0x4000000/0x8000000
    // (0 and 1 after construction); +0x54: the smallest time slot 2 was given (starts at 0xFFFFFFFF). Role names, not
    // the original's.
    AkReal32 m_fStopValue;
    AkReal32 m_fPauseValue;
    AkUInt32 m_uMinTime;
    // +0x58: the pauses in effect (fn_7100974040 fades out on the first; fn_7100974130 counts down). Role name, not
    // the original's.
    AkUInt16 m_uPauseCount;
    // +0x5A: a 4-bit state (slot 14 sets 1, slot 2 sets 2, slot 15 sets 4) and a flag slot 3 sets and slot 4 clears.
    AkUInt8 m_uState : 4;
    AkUInt8 m_bPaused : 1;
};

// The object a context tree shares (lead: the SDK's CAkMatrixSequencer): defined in unit_7100971C80.h (its members
// hold a MIDI manager, whose header includes this one).
class TUnk_971F40;

// A shared, reference-counted block (the first word of the block is its count; given back to pool m_pool at 0):
// 0x10 bytes. Role names, not the original's.
struct TUnk_CtxBlock {
    AkInt32* m_pBlock;
    AkUInt32 m_uSize;
    AkInt32 m_pool;
};

// A value TUnk_E55BC0 keeps per key (slots 19..21 of TUnk_E54930): two numbers and a shared block; 0x18 bytes. The
// destructor and assignment are defined in unit_710097EF80 (fn_71009827E0, fn_7100982840; the callers there call
// them, they are not inlined). Role names, not the original's.
struct TUnk_CtxValue {
    AkUInt32 m_uA;
    AkUInt32 m_uB;
    TUnk_CtxBlock m_block;

    TUnk_CtxValue() : m_uA(0), m_uB(0) {
        m_block.m_pBlock = 0;
        m_block.m_uSize = 0;
        m_block.m_pool = -1;
    }
    ~TUnk_CtxValue();  // fn_71009827E0 (unit_710097EF80): releaseBlock()
    void releaseBlock() {
        if (m_block.m_pBlock && --*m_block.m_pBlock == 0) {
            fn_710096C3B0(m_block.m_pool, m_block.m_pBlock);
        }
        m_block.m_pBlock = 0;
        m_block.m_uSize = 0;
    }
    void setBlock(const TUnk_CtxBlock& in_block) {
        releaseBlock();
        // field by field (a struct copy merges the pointer and size loads into one ldp)
        m_block.m_pBlock = in_block.m_pBlock;
        m_block.m_uSize = in_block.m_uSize;
        m_block.m_pool = in_block.m_pool;
        if (m_block.m_pBlock) {
            ++*m_block.m_pBlock;
        }
    }
    TUnk_CtxValue& operator=(const TUnk_CtxValue& in_other);  // fn_7100982840 (unit_710097EF80)
};

class TUnk_E54108;  // unit_7100979E10.h (the music node base slot 27 answers)

// The cutoff slot 22 carries down a switch context's chain: the earliest time of a started chain item (16 bytes; role
// names, not the original's; inferred the SDK's AkCutoffInfo).
struct TUnk_CtxCutoff {
    void Set(AkInt64 in_iTime) {
        if (!m_bSet) {
            m_iTime = in_iTime;
            m_bSet = true;
        } else if (in_iTime < m_iTime) {
            m_iTime = in_iTime;
        }
    }

    AkInt64 m_iTime;
    bool m_bSet;
};

// table 0x7100E54930: a music context in a tree that shares one TUnk_971F40 (constructor fn_71009784A0, destructor
// fn_71009784F0); 0x70 bytes. Slots 22..30 are pure (named after TUnk_E55A28's entries).
class TUnk_E54930 : public TUnk_E53FC0 {
public:
    explicit TUnk_E54930(TUnk_E565A0* in_pParent);
    ~TUnk_E54930() override;
    void fn_7100973B40() override;  // slot 15: fn_7100978710
    virtual void fn_71009785B0();     // slot 17
    virtual bool fn_7100978830();  // slot 18: whether it keeps the per-key values (false here)
    // Slots 19..21 keep a TUnk_CtxValue per key (TUnk_E55BC0 implements them; the base answers false / null).
    virtual bool fn_7100978840(AkUInt32 in_key, AkUInt32 in_uA, AkUInt32 in_uB);  // slot 19
    virtual bool fn_7100978850(AkUInt32 in_key, const TUnk_CtxBlock* in_pBlock);  // slot 20
    virtual TUnk_CtxValue* fn_7100978860(AkUInt32 in_key);                        // slot 21
    // Slot 22: the frame work for in_iTime over in_uFrames; the switch context hands io_cutoff (a copy per item) to its
    // chain items (TUnk_97EF00::fn_710097EF80), which set it and call this slot of their context.
    virtual void fn_710098B140(AkInt64 in_iTime, AkUInt32 in_uFrames, TUnk_CtxCutoff& io_cutoff) = 0;
    virtual void fn_710098B500() = 0;
    // Slots 24/25 fill a playing window (its constructor fn_7100989F80 calls slot 24 with false; slot 25 sets the time
    // left to the next chain item).
    virtual void fn_710098B2E0(TUnk_989F50* in_pWindow, bool in_bFlag) = 0;
    virtual void fn_710098B430(TUnk_989F50* in_pWindow) = 0;
    virtual void fn_710098B800(AkUInt64* out_uFirst, AkUInt64* out_uSecond) = 0;  // slot 26 (fn_71009785C0)
    // Slot 27: the context's music node (the switch node, the sequence node, ...; null for TUnk_E55A28).
    virtual TUnk_E54108* fn_710097EED0() = 0;
    virtual bool fn_710098B880() = 0;
    virtual void fn_710098B8C0(AkInt64 in_iTime) = 0;  // slot 29
    virtual void fn_710098B4D0() = 0;
    // Slots 31/32: a seek to a time in milliseconds / to a fraction of the duration (the switch context's overrides read
    // the argument; lead, inferred: the SDK's SeekTimeAbsolute / SeekPercent). AK_Fail here. The flag snaps the
    // position and writes it back (TUnk_E568C8's overrides read it: lead, inferred: the SDK's in_bSnapToCue).
    virtual AKRESULT fn_7100978600(AkInt32& io_iSeekTime, bool in_bSnap);
    virtual AKRESULT fn_7100978610(AkReal32& io_fSeekPercent, bool in_bSnap);
    // Slot 33: the segment timing of the playing window's current item at the shared time line's now (made relative to
    // the window and to the item), AK_Fail without an item (lead, inferred: the SDK's GetPlayingSegmentInfo).
    virtual AKRESULT fn_7100978620(TUnk_A56450::SegmentInfo* out_pInfo);

    void fn_71009785A0(TUnk_971F40* in_pShared);
    // The base's fn_7100973680, then the parent's m_pShared (AK_Success) or, at the root, fn_7100970960 for this
    // context (lead, inferred: the SDK's CAkMatrixAwareCtx::Init(game object, user params); its callers are the
    // derived contexts' setup members).
    AKRESULT fn_7100978530(TUnk_A70410* in_pGameObj, TUnk_E57C70Source& in_rParams);
    AkInt32 fn_71009785C0();  // slot 26's second value minus its first
    void fn_71009787E0(AkUInt32 in_uValue);  // sets TUnk_E566F8::m_uValue (+0x20)
    // At the root: the shared object's frame work for in_iTime over in_uFrames (TUnk_971F40::fn_7100972460, which
    // uses both); then the release (fn_7100973740).
    void fn_71009787F0(AkInt64 in_iTime, AkUInt32 in_uFrames);
    // The playing window's segment node (TUnk_989F50::fn_710098A000) with its parent node in *out_ppParentNode; null
    // (and a null parent, when asked) without a current item.
    TUnk_E551D8* fn_7100978760(TUnk_E54108** out_ppParentNode);
    // The parent as a matrix-aware context: every parent of one is (role name, not the original's).
    TUnk_E54930* parentMatrixCtx() { return static_cast<TUnk_E54930*>(m_pParent); }
    // The sum of m_uOffset over this context and its parents (role name, not the original's).
    AkInt64 globalOffset() {
        AkInt64 iOffset = 0;
        for (TUnk_E54930* pCtx = this; pCtx; pCtx = pCtx->parentMatrixCtx()) {
            iOffset += pCtx->m_uOffset;
        }
        return iOffset;
    }

public:
    TUnk_971F40* m_pShared;  // +0x60 (the name is not the original's; read by TUnk_E56738's accessors)

public:
    // +0x68: fn_7100978620 sums it up the parent chain; the switch context resets its first item's (the name is not
    // the original's).
    AkUInt64 m_uOffset;
};

class TUnk_A4BE10;

// A node's key: its id and whether it is a bus (8 bytes; it reads like the SDK's WwiseObjectIDext, inferred). Role
// names, not the original's.
struct AkNodeObjectKey {
    // Both fields equal (the mute action's except-list test, TUnk_E58808, compares in this order; the SDK's
    // WwiseObjectIDext::operator== role, inferred).
    bool operator==(const AkNodeObjectKey& in_rOther) const {
        return in_rOther.m_id == m_id && in_rOther.m_bIsBus == m_bIsBus;
    }

    AkUInt32 m_id;  // +0x0
    bool m_bIsBus;  // +0x4: picks the bus index over the node index
};

// The node with the key, its reference count raised, or null (looked up under the index's lock in *lbl_71011CA610;
// it reads like the SDK's g_pIndex->GetNodePtrAndAddRef, inferred; not written).
TUnk_A4BE10* fn_7100978260(const AkNodeObjectKey& in_key);

// The music engine's bank reader, installed as g_pBankChunkHook (by fn_710096F480): reads HIRC chunk types 10..13
// (the music nodes TUnk_E551D8, TUnk_E55D50, TUnk_E55600, TUnk_E54A90) with the bank manager's readers, zeroing
// *out_pResult; 3 (not handled) for other types. Lead, inferred: the SDK music engine's bank callback.
AKRESULT fn_7100978870(const TUnk_9EE920Section& in_rSection, TUnk_9EB7D0* in_pSlot, AkUInt32* out_pResult,
                       TUnk_A1F340*& out_pObject);

// The music engine's hooks for the audio manager's messages 26 / 27 (installed as g_pMsg26Hook / g_pMsg27Hook by
// fn_710096F480; TUnk_1CA618::fn_71009DD060 calls them with the message's bank slot / data pointer, then false, false):
// pass the item on to fn_7100970840 / fn_71009708C0 with in_bReload true (in_bArg2 is not used).
void fn_7100979270(TUnk_9EB7D0* in_pSlot);
void fn_7100979280(const AkUInt8* in_pData, bool in_bArg2, bool in_bArg3);

#endif
