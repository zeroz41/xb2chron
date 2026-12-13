#ifndef UNIT_71009743E0_H
#define UNIT_71009743E0_H

#include "AK/SoundEngine/Common/IAkPlugin.h"
#include "unit_710096A780.h"

// Wwise (Audiokinetic) 2024.1 interactive-music context classes, no symbols or RTTI: known by their tables only, the
// names are not the original's. Lead (inferred, not applied): TUnk_E54098 reads like CAkChildCtx, TUnk_E53FC0 like
// CAkMusicCtx, TUnk_E54930 like CAkMatrixAwareCtx (TUnk_971F40 its CAkMatrixSequencer).

class TUnk_E565A0;
class TUnk_E53FC0;

// table 0x7100E54098: a child context of a TUnk_E565A0 (constructor fn_71009743E0 stores the parent at +0x10,
// destructor fn_7100974400); ten pure slots, then the destructors; 0x18 bytes. The parent links it into its child
// list (fn_7100974420 -> fn_7100973690: list head +0x30, link +8, count +0x48). Slots are named after TUnk_E54EE0's
// entries.
class TUnk_E54098 {
public:
    explicit TUnk_E54098(TUnk_E565A0* in_pParent);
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

private:
    AkUInt8 pad_8[0x8];

protected:
    TUnk_E565A0* m_pParent;  // +0x10
};

// The music context's base at +0x18 (sub-table lbl_7100E54058 of TUnk_E53FC0): one slot (TUnk_E53FC0 overrides it
// with primary slot 16, fn_7100974280; its thunk is fn_7100974290) before the destructors.
class TUnk_E566F8 {
public:
    virtual void fn_7100974280();
    virtual ~TUnk_E566F8();

private:
    unsigned char pad_8[0x8];
};

// The music context's base at +0x28 (sub-table lbl_7100E54080 of TUnk_E53FC0): one slot.
class TUnk_E56720 {
public:
    virtual void fn_71009738F0();
};

// table 0x7100E53FC0: the music context (constructor fn_7100973550 passes the parent to TUnk_E54098's, destructor
// fn_71009735C0; code in unit_7100972DB0); 0x60 bytes. Slots 0..9 implement TUnk_E54098's, then the destructors and
// slots 12..16. Its child contexts hang in a list at +0x30 (fn_7100973690 links one in front and counts it).
class TUnk_E53FC0 : public TUnk_E54098, public TUnk_E566F8, public TUnk_E56720 {
public:
    explicit TUnk_E53FC0(TUnk_E565A0* in_pParent);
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
    virtual void fn_71009737F0();                             // slot 12
    virtual AkUInt32 fn_710097EEE0(AkUInt32 in_uValue) = 0;  // slot 13 (named after TUnk_E55A28's entry)
    virtual void fn_71009739F0();                             // slot 14
    virtual void fn_7100973B40();                             // slot 15: sets the low bits of +0x5A to 4
    void fn_7100974280() override;                            // slot 16

    void fn_7100973690(TUnk_E54098* in_pChild);  // links a child context in front of the list and counts it
    void fn_71009736E0(TUnk_E54098* in_pChild);  // unlinks a child context
    void fn_7100973740();                         // releases one count (+0x48); the last one destroys the context

protected:
    TUnk_E54098* m_pFirstChild;  // +0x30 (the name is not the original's)

private:
    unsigned char pad_38[0x10];

protected:
    // +0x48: counted up by each child that links in (fn_7100973690) and by TUnk_E55A28's slot 15 (the name is not
    // the original's).
    AkUInt32 m_uCount;

private:
    unsigned char pad_4C[0x14];
};

// The object a context tree shares (constructor fn_7100971F40, unit_7100971C80; 0x80 bytes): the root context
// creates it (fn_7100970940's unit, fn_7100970960), the children copy their parent's (fn_7100978530).
class TUnk_971F40 {
public:
    void fn_71009723C0();  // called by a root context's slot 15
    void fn_7100972460();  // called by a root context before its release (fn_71009787F0)

private:
    unsigned char pad_0[0x80];
};

// table 0x7100E54930: a music context in a tree that shares one TUnk_971F40 (constructor fn_71009784A0, destructor
// fn_71009784F0); 0x70 bytes. Slots 22..30 are pure (named after TUnk_E55A28's entries).
class TUnk_E54930 : public TUnk_E53FC0 {
public:
    explicit TUnk_E54930(TUnk_E565A0* in_pParent);
    ~TUnk_E54930() override;
    void fn_7100973B40() override;  // slot 15: fn_7100978710
    virtual void fn_71009785B0();     // slot 17
    virtual AkUInt32 fn_7100978830();  // slot 18
    virtual AkUInt32 fn_7100978840();  // slot 19
    virtual AkUInt32 fn_7100978850();  // slot 20
    virtual void* fn_7100978860();     // slot 21
    virtual void fn_710098B140() = 0;
    virtual void fn_710098B500() = 0;
    virtual void fn_710098B2E0() = 0;
    virtual void fn_710098B430() = 0;
    virtual void fn_710098B800(AkUInt64* out_uFirst, AkUInt64* out_uSecond) = 0;  // slot 26 (fn_71009785C0)
    virtual void* fn_710097EED0() = 0;  // slot 27
    virtual void fn_710098B880() = 0;
    virtual void fn_710098B8C0() = 0;
    virtual void fn_710098B4D0() = 0;
    virtual AkUInt32 fn_7100978600();  // slot 31
    virtual AkUInt32 fn_7100978610();  // slot 32
    virtual void fn_7100978620();      // slot 33

    void fn_71009785A0(TUnk_971F40* in_pShared);
    AkInt32 fn_71009785C0();  // slot 26's second value minus its first
    void fn_71009787F0();

protected:
    TUnk_971F40* m_pShared;  // +0x60 (the name is not the original's)
    AkUInt64 m_uOffset;      // +0x68: fn_7100978620 sums it up the parent chain (the name is not the original's)
};

#endif
