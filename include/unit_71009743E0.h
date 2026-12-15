#ifndef UNIT_71009743E0_H
#define UNIT_71009743E0_H

#include "AK/SoundEngine/Common/IAkPlugin.h"
#include "unit_710096A780.h"
#include "unit_7100A90F00.h"
#include "unit_71009CAE20.h"  // TUnk_E57C70Source (TUnk_971F40::m_params)

// Wwise (Audiokinetic) 2024.1 interactive-music context classes, no symbols or RTTI: known by their tables only, the
// names are not the original's. Lead (inferred, not applied): TUnk_E54098 reads like CAkChildCtx, TUnk_E53FC0 like
// CAkMusicCtx, TUnk_E54930 like CAkMatrixAwareCtx (TUnk_971F40 its CAkMatrixSequencer).

class TUnk_E565A0;
class TUnk_989F50;  // the playing window slots 24 and 25 fill (unit_7100986600.h)
class TUnk_E53FC0;
class TUnk_A90F80;
class TUnk_A70410;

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
    virtual void fn_710097B7E0(AkUInt64 in_uKey, AkReal32 in_fValue) = 0;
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

protected:
    // +8: the music context's constructor zeroes it (+0x20); TUnk_E54930::fn_71009787E0 sets it (fn_7100970960 passes
    // flags it got from the playing-id registry; role unknown).
    AkUInt32 m_uValue;

private:
    unsigned char pad_C[0x4];
};

// The music context's base at +0x28 is the transition user TUnk_E5C0D8 (unit_7100A90F00.h).

// A transition (8 bytes: time in milliseconds, curve kind 4 by default; lead, inferred: the SDK's TransParams): what
// fn_7100973EC0 stops a context with (it reads both words only; the chain item builds one on its stack). Role names,
// not the original's.
struct TUnk_CtxTransition {
    AkInt32 m_iTime;
    AkUInt32 m_eCurve;
};

// What a node's slot 87 (fn_71009F7400) plays with, laid out as far as read: the play-list track's fn_710097A5F0
// starts its context for m_pGameObj with m_userParams, fading in over *m_pTransition; TUnk_E5ACF8's slot 87 reads the
// playing id in m_userParams (+0x34). Lead, inferred: the SDK's AkPBIParams. Role names, not the original's.
struct TUnk_97A5F0Params {
    unsigned char pad_0[0x10];          // +0x0: kind and instigator (not read here)
    TUnk_A70410* m_pGameObj;            // +0x10
    TUnk_CtxTransition* m_pTransition;  // +0x18
    TUnk_E57C70Source m_userParams;     // +0x20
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
    void fn_710097B7E0(AkUInt64 in_uKey, AkReal32 in_fValue) override;
    void fn_710097B8A0(AkUInt32 in_paramID, AkReal32 in_fValue) override;
    void fn_710097BC80() override;
    void fn_710097B780() override;
    void fn_710097B7A0() override;
    // Slot 12: fn_71009737F0 (not written; its +0x28 sub-table holds fn_71009738F0, a thunk with the body inlined).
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
    AkUInt16 m_uAux;  // +0x58: zeroed by the constructor (role unknown; the name is not the original's)
    // +0x5A: a 4-bit state (slot 14 sets 1, slot 2 sets 2, slot 15 sets 4) and a flag slot 3 sets and slot 4 clears.
    AkUInt8 m_uState : 4;
    AkUInt8 m_bPaused : 1;
};

// The object a context tree shares (constructor fn_7100971F40, unit_7100971C80; 0x80 bytes): the root context
// creates it (fn_7100970940's unit, fn_7100970960), the children copy their parent's (fn_7100978530). The constructor
// stores table lbl_7100E53F68, copies the play parameters (+0x18, counting the block up), counts the game object up
// (+0x30) and sets +0x40 to 0 and +0x44 to 1.0f. Role names, not the original's.
class TUnk_971F40 {
public:
    void fn_71009723C0();  // called by a root context's slot 15
    void fn_7100972460();  // called by a root context before its release (fn_71009787F0)

private:
    unsigned char pad_0[0x18];  // +0x0: the table, +0x8, +0x10 (the constructor's second argument): not mapped

public:
    // +0x18: the play parameters (the same 0x18-byte counted record a MIDI context is made from; its m_uC, +0x2C, is
    // what the children read as the playing id: inferred, the SDK's UserParams).
    TUnk_E57C70Source m_params;
    TUnk_A70410* m_pGameObj;  // +0x30: counted up by the constructor (+0x60 of the game object)

private:
    unsigned char pad_38[0x8];

public:
    AkUInt32 m_uSharedValue;  // +0x40: 0 from the constructor (role unproven)

private:
    unsigned char pad_44[0x3C];  // +0x44: 1.0f from the constructor; +0x48 u16; +0x50 a TUnk_E57CE8
};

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
    virtual void fn_710098B140() = 0;
    virtual void fn_710098B500() = 0;
    // Slots 24/25 fill a playing window (its constructor fn_7100989F80 calls slot 24 with false; slot 25 sets the time
    // left to the next chain item).
    virtual void fn_710098B2E0(TUnk_989F50* in_pWindow, bool in_bFlag) = 0;
    virtual void fn_710098B430(TUnk_989F50* in_pWindow) = 0;
    virtual void fn_710098B800(AkUInt64* out_uFirst, AkUInt64* out_uSecond) = 0;  // slot 26 (fn_71009785C0)
    // Slot 27: the context's music node (the switch node, the sequence node, ...; null for TUnk_E55A28).
    virtual TUnk_E54108* fn_710097EED0() = 0;
    virtual bool fn_710098B880() = 0;
    virtual void fn_710098B8C0() = 0;
    virtual void fn_710098B4D0() = 0;
    virtual AkUInt32 fn_7100978600();  // slot 31
    virtual AkUInt32 fn_7100978610();  // slot 32
    virtual void fn_7100978620();      // slot 33

    void fn_71009785A0(TUnk_971F40* in_pShared);
    // The base's fn_7100973680, then the parent's m_pShared (AK_Success) or, at the root, fn_7100970960 for this
    // context (lead, inferred: the SDK's CAkMatrixAwareCtx::Init(game object, user params); its callers are the
    // derived contexts' setup members).
    AKRESULT fn_7100978530(TUnk_A70410* in_pGameObj, TUnk_E57C70Source& in_rParams);
    AkInt32 fn_71009785C0();  // slot 26's second value minus its first
    void fn_71009787E0(AkUInt32 in_uValue);  // sets TUnk_E566F8::m_uValue (+0x20)
    void fn_71009787F0();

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

#endif
