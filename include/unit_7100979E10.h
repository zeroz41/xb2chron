#ifndef UNIT_7100979E10_H
#define UNIT_7100979E10_H

#include "AK/SoundEngine/Common/IAkPlugin.h"
#include "unit_710096A780.h"
#include "unit_71009F6DB0.h"
#include "unit_7100A48490.h"

// Wwise (Audiokinetic) sound-engine node classes with no symbols, RTTI or donor (neither Switch 1 nor the 2.0.0
// dump holds them). The classes are known by their tables only (TUnk_<table>, or TUnk_<constructor> where no table
// of the class itself is seen). Lead (inferred, not applied): the interactive-music library; the three node classes
// report 11, 10 and 12 from their second type slot, the bank (HIRC) type ids of the music track, segment and switch.


// table 0x7100E54108: the node base the classes below derive from (constructor fn_7100974440, destructor
// fn_71009744B0, which restores lbl_7100E54528 and empties its m_children inline); 0x118 bytes. It implements the pure
// slots of TUnk_E5C258/TUnk_E54528 and adds slots 92..95; slots 93 and 95 are the +0x10 base's type slots. Slots it
// overrides are named after TUnk_E5C258's entries (its own entries: slot 41 fn_7100974600, 58 fn_7100975680,
// 59 fn_7100975860).
class TUnk_E54108 : public TUnk_E54528 {
public:
    TUnk_E54108();
    virtual ~TUnk_E54108();
    void fn_7100975C60() override;
    void fn_71009764A0() override;
    void fn_7100975180() override;
    void fn_7100976540() override;
    void fn_7100976700() override;
    void fn_7100976840() override;
    void fn_7100976980() override;
    void fn_7100976A80() override;
    void fn_7100976BA0() override;
    void fn_7100976CE0() override;
    void fn_7100976E20() override;
    void fn_7100A4CE60() override;  // slot 41: fn_7100974600
    void fn_7100A485C0() override;  // slot 58: fn_7100975680
    void fn_7100A48740(AkUInt32 in_id, AkUInt8 in_value) override;  // slot 59: fn_7100975860
    AkUInt32 fn_71009F7400() override;
    AKRESULT fn_71009F7340(TUnk_A4BE10* child) override;
    virtual void fn_710097A540();             // slot 92 (named after lbl_7100E54A90's entry)
    AkUInt32 fn_710097AF50() const override;  // slot 93 (the +0x10 base's slot)
    virtual void fn_71009758A0();             // slot 94
    AkUInt32 fn_710097AF60() const override;  // slot 95 (the +0x10 base's slot)

private:
    unsigned char pad_F8[0x20];
};

// table 0x7100E56158 (constructor fn_71009850D0, destructor fn_7100985120); 0x128 bytes.
class TUnk_E56158 : public TUnk_E54108 {
public:
    TUnk_E56158();
    virtual ~TUnk_E56158();
    void fn_7100A4CE60() override;  // slot 41: fn_7100986260

private:
    unsigned char pad_118[0x10];
};

// An item of TUnk_E551D8's array: a 16-byte record owning a pool-2 block at +8 (role name, not the original's).
struct AkNodeOwnedBlockItem {
    AkUInt32 m_id;         // the name is not the original's
    AkUInt32 m_uPosition;  // fn_710097D390/D3A0/D3C0 measure between items with it (the name is not the original's)
    void* m_block;         // the name is not the original's

    ~AkNodeOwnedBlockItem() {
        if (m_block) {
            fn_710096C3B0(2, m_block);
        }
    }
};

// table 0x7100E551D8 (constructor fn_710097C1C0, created by fn_710097C3A0); 0x130 bytes; type id 10.
class TUnk_E551D8 : public TUnk_E54108 {
public:
    TUnk_E551D8();
    virtual ~TUnk_E551D8();
    static TUnk_E551D8* fn_710097C3A0();

    AkUInt32 fn_710097D390();  // the first item's position
    AkUInt32 fn_710097D3A0();  // m_count less the last item's position
    AkUInt32 fn_710097D3C0();  // the last item's position less the first's

    virtual AkUInt32 fn_710097AF50() const;
    virtual AkUInt32 fn_710097AF60() const;

private:
    AkNodeArray<AkNodeOwnedBlockItem> m_items;  // the name is not the original's
    AkUInt32 m_count;                           // the name is not the original's
};

// Member of TUnk_E55600 at +0x138 (constructor fn_7100A07570, destructor fn_7100A07590); 0x18 bytes.
// fn_7100A07570 sets +0 to 0, +8 to null, +0x10 to 100 and +0x12 to 0; fn_7100A07590 gives the +8 block back to
// pool 1. TUnk_E55600's slot 59 (fn_710097DED0) stores its id-0x3D value at +0x12.
class TUnk_A07570 {
public:
    TUnk_A07570();
    ~TUnk_A07570();

private:
    unsigned char pad_0[0x12];

public:
    AkUInt8 m_value;  // set through id 0x3D (the name is not the original's)

private:
    unsigned char pad_13[0x5];
};

// table 0x7100E55600 (constructor fn_710097D940, created by fn_710097DB10); 0x160 bytes; type id 12.
class TUnk_E55600 : public TUnk_E56158 {
public:
    TUnk_E55600();
    virtual ~TUnk_E55600();
    static TUnk_E55600* fn_710097DB10();

    void fn_7100A485C0() override;                                   // slot 58
    void fn_7100A48740(AkUInt32 in_id, AkUInt8 in_value) override;  // slot 59

    virtual AkUInt32 fn_710097AF50() const;
    virtual AkUInt32 fn_710097AF60() const;

private:
    AkNodeArray<AkUInt32> m_ids;  // the name is not the original's
    TUnk_A07570 m_aux;  // the name is not the original's
    void* m_block;          // a pool-2 block (the name is not the original's)
    AkUInt32 m_blockCount;  // the name is not the original's
    bool m_flag;            // set to true by the constructor (the name is not the original's)
};

// table 0x7100E54EB8: three slots (destructors and one returning 1); 0x28 bytes (the deleting destructor's size).
class TUnk_E54EB8 {
public:
    virtual ~TUnk_E54EB8() {}
    virtual AkUInt32 fn_710097AFB0();

private:
    unsigned char pad_8[0x20];
};

class TUnk_E565A0;

// The primary base of TUnk_E565A0: ten slots before its destructor (entries of lbl_7100E55A28, all in
// unit_71009743E0), 0x18 bytes; TUnk_E565A0's destructor ends with its destructor fn_71009784F0.
class TUnk_9784F0 {
public:
    virtual void fn_71009743D0();
    virtual void fn_7100973C60();
    virtual void fn_7100973A20();
    virtual void fn_7100973B60();
    virtual void fn_7100973BE0();
    virtual void fn_71009742C0();
    virtual void fn_7100974320();
    virtual void fn_7100974380();
    virtual void fn_7100973D50();
    virtual void fn_7100973D60();
    virtual ~TUnk_9784F0();

    void fn_7100973740();  // called twice by TUnk_E55A28's slot 15 (unit_71009743E0)

private:
    unsigned char pad_8[0x8];

protected:
    TUnk_E565A0* m_pParent;  // +0x10: TUnk_E55A28's slot 13 forwards to it (the name is not the original's)
};

// TUnk_E565A0's base at +0x18 (sub-table lbl_7100E566F8): one slot (fn_7100974290; lead: the +0x18 thunk of primary
// slot 16, fn_7100974280) before the destructors.
class TUnk_E566F8 {
public:
    virtual void fn_7100974290();
    virtual ~TUnk_E566F8();

private:
    unsigned char pad_8[0x8];
};

// TUnk_E565A0's base at +0x28 (sub-table lbl_7100E56720): one slot.
class TUnk_E56720 {
public:
    virtual void fn_71009738F0();
};

// table 0x7100E565A0 (destructor fn_710098ADE0, unit_710098AC20); only the slots used here are declared after the
// destructor (lbl_7100E565A0 could not be read with `zkit data`).
class TUnk_E54098;
class TUnk_E5BE80;

class TUnk_E565A0 : public TUnk_9784F0, public TUnk_E566F8, public TUnk_E56720 {
public:
    virtual ~TUnk_E565A0();
    // Slots 12..27, named after the entries of lbl_7100E55A28.
    virtual void fn_71009737F0();
    virtual AkUInt32 fn_710097EEE0(AkUInt32 in_uValue);  // slot 13
    virtual void fn_71009739F0();
    virtual void fn_710097EE70();  // slot 15
    virtual void fn_7100974280();
    virtual void fn_71009785B0();
    virtual void fn_7100978830();
    virtual void fn_7100978840();
    virtual void fn_7100978850();
    virtual void fn_7100978860();
    virtual void fn_710098B140();
    virtual void fn_710098B500();
    virtual void fn_710098B2E0();
    virtual void fn_710098B430();
    virtual void fn_710098B800();
    virtual void* fn_710097EED0();  // slot 27

    // Called for a child context (TUnk_E54098) that leaves (unit_710098CF00).
    void fn_710098FE80(TUnk_E54098* in_pChild);
    // Gives two offsets for a child voice (out_uA, out_uB); false when there are none (unit_710098CF00).
    bool fn_710098FF20(TUnk_E5BE80* in_pVoice, AkUInt32* out_uA, AkUInt32* out_uB);
    void fn_710098AFA0();  // called by TUnk_E55A28's slot 15 (unit_710098AC20)

private:
    unsigned char pad_30[0x18];

protected:
    // +0x48: counted up by TUnk_E55A28's slot 15 and by each child that links in (fn_7100974420) (the name is not the
    // original's).
    AkUInt32 m_uCount;

private:
    unsigned char pad_4C[0x40];

protected:
    bool m_bPending;  // +0x8C: TUnk_E55A28's slot 15 clears it before fn_710098AFA0 (the name is not the original's)

private:
    unsigned char pad_8D[0x3];
};

// table 0x7100E55A28: 0x90 bytes (the deleting destructor's size); destructor with no work of its own.
class TUnk_E55A28 : public TUnk_E565A0 {
public:
    ~TUnk_E55A28() override;
    AkUInt32 fn_710097EEE0(AkUInt32 in_uValue) override;
    void fn_710097EE70() override;
    void* fn_710097EED0() override;
};

// A free function of the unit at 0x7100970940 (AkMeterManager by address): sets lbl_71011CA2D4 to 1 and
// lbl_71011CA2D5 to in_bFlag.
void fn_7100970940(bool in_bFlag);

// table 0x7100E54098: a child context of a TUnk_E565A0 (constructor fn_71009743E0 stores the parent at +0x10,
// destructor fn_7100974400; unit_71009743E0); ten pure slots, then the destructors; 0x18 bytes. The parent's fields
// it uses (+0x30 list head, +0x48 count: fn_7100974420) are TUnk_E565A0's first own fields. Slots are named after
// TUnk_E54EE0's entries.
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
    void fn_7100974430();

private:
    AkUInt8 pad_8[0x8];

protected:
    TUnk_E565A0* m_pParent;  // +0x10
};

// The voice's base at +0 (table lbl_7100E5C0B0, set by fn_7100A41ED0): one slot before the destructors.
class TUnk_E5C0B0 {
public:
    virtual void fn_7100A433C0(AkUInt32 in_eReason, bool in_bFlag);
    virtual ~TUnk_E5C0B0();

private:
    AkUInt8 pad_8[0x8];
};

// The voice's base at +0x10 (table lbl_7100E5C0D8, set by fn_7100A41ED0): one slot.
class TUnk_E5C0D8 {
public:
    virtual void fn_7100A43F60();
};

// Argument of fn_7100A42E70 (8 bytes; the names are not the original's).
struct TUnk_A42E70Arg {
    AkUInt32 m_uValue;
    AkUInt32 m_eKind;
};

// Argument of fn_7100A43A80 (the names are not the original's).
struct TUnk_A43A80Arg {
    AkUInt64 m_uKey;
    AkUInt8 m_eKind;  // 0x76 at every call in this unit
};

// table 0x7100E5BE80: a voice (constructor fn_7100A41ED0, destructor fn_7100A423F0; unit AkHashTable by address);
// 0x388 bytes. Bases: TUnk_E5C0B0 at +0, TUnk_E5C0D8 at +0x10, the voice context TUnk_9FA300 at +0x18. Its own
// primary slots 3..29 are declared in order (named after its table's entries); slots 3, 4, 12 and 22 implement the
// voice context's slots 11, 12, 10 and 14. Slots 5, 13 and 14 are inline.
class TUnk_E5BE80 : public TUnk_E5C0B0, public TUnk_E5C0D8, public TUnk_9FA300 {
public:
    void fn_7100A433C0(AkUInt32 in_eReason, bool in_bFlag) override;  // slot 0
    virtual ~TUnk_E5BE80();
    AKRESULT fn_7100A422C0() override;
    void fn_7100A425A0(bool in_bFlag) override;
    virtual bool fn_710097BC00() { return false; }  // slot 5
    virtual void fn_7100A43E80();
    virtual void fn_7100A44240();
    virtual void fn_7100A43650();
    virtual void fn_7100A43670();
    virtual void fn_7100A436B0();
    virtual void fn_7100A43720();
    void fn_7100A43800(AkUInt64 in_uArg, AkUInt32 in_paramID, AkUInt32 in_uArg2, AkReal32 in_fValue,
                       AkReal32 in_fArg) override;
    virtual void fn_710097BC10(bool in_bFlag) { fn_71009FAA50(in_bFlag, false); }  // slot 13
    virtual void fn_710097BC20(bool in_bFlag) { fn_71009FAA50(in_bFlag, false); }  // slot 14
    virtual void fn_7100A43C40();  // slot 15
    virtual void fn_7100A44230();
    virtual void fn_7100A44250();
    virtual void fn_7100A44270();
    virtual void fn_7100A44260();
    virtual AKRESULT fn_7100A45810();  // slot 20
    virtual void fn_7100A443C0();
    void fn_7100A445A0() override;  // slot 22
    virtual void fn_7100A44F60();
    virtual void fn_7100A434F0(bool in_bFlag);  // slot 24
    virtual void fn_7100A435C0();               // slot 25
    virtual void fn_7100A44200();
    virtual void fn_7100A450E0();
    virtual AkUInt32 fn_7100A099C0();  // slot 28
    virtual void fn_7100A45FC0();

    // Calls TUnk_9FA300::fn_71009FAA50 through +0x2FC checks (unit AkHashTable).
    void fn_7100A42E70(const TUnk_A42E70Arg* in_pArg, bool in_bFlag);
    void fn_7100A43A80(const TUnk_A43A80Arg* in_pArg, AkReal32 in_fValue);

private:
    AkUInt8 pad_220[0x8C];

protected:
    AkReal32 m_fRate;  // +0x2AC: 1.0 by default; a time over it gives the pending offset (the name is not the original's)

private:
    AkUInt8 pad_2B0[0x4];

protected:
    AkReal32 m_fLevel;  // +0x2B4: 1.0 by default, set back to 1.0 by TUnk_E54EE0's slot 35 (the name is not the original's)

private:
    AkUInt8 pad_2B8[0x44];

protected:
    AkUInt32 m_uFrameOffset;  // +0x2FC: the constructor's last argument (the name is not the original's)

private:
    AkUInt8 pad_300[0x2];

protected:
    // +0x302..+0x306: one run of bit fields (read and written as 32 bits at +0x302 and 8 bits at +0x306);
    // fn_7100A433C0 and fn_7100A42E70 test bits 20 and 22 of +0x302.
    AkUInt8 pad_302_0 : 8;
    AkUInt8 pad_303_0 : 8;
    AkUInt8 pad_304_0 : 8;
    AkUInt8 pad_305_0 : 5;
    AkUInt8 pad_305_5 : 1;
    AkUInt8 m_eOffsetState : 2;   // 1 once the offsets are set (the name is not the original's)
    AkUInt8 m_bOffsetsStale : 1;  // +0x306 bit 0: cleared when the offsets are set (the name is not the original's)
    AkUInt8 pad_306_1 : 7;

private:
    AkUInt8 pad_307[0x19];

protected:
    AkUInt32 m_uSeekPosition;  // +0x320 (the name is not the original's)

private:
    AkUInt8 pad_324[0x5C];

protected:
    AkUInt32 m_uPendingOffset;  // +0x380: -1 when none (the name is not the original's)

private:
    AkUInt8 pad_384[0x4];
};

// table 0x7100E54EE0: a voice that is also a child context (constructor fn_710097AFC0, destructor fn_710097B0A0);
// 0x3D0 bytes. Its new primary slots (30..40) implement TUnk_E54098's slots and the voice context's slot 7.
class TUnk_E54EE0 : public TUnk_E5BE80, public TUnk_E54098 {
public:
    ~TUnk_E54EE0() override;
    void fn_7100A433C0(AkUInt32 in_eReason, bool in_bFlag) override;
    AKRESULT fn_7100A422C0() override;
    void fn_7100A425A0(bool in_bFlag) override;
    void fn_7100A436B0() override;
    void fn_7100A43720() override;
    void fn_7100A43800(AkUInt64 in_uArg, AkUInt32 in_paramID, AkUInt32 in_uArg2, AkReal32 in_fValue,
                       AkReal32 in_fArg) override;
    AKRESULT fn_7100A45810() override;
    void fn_7100A445A0() override;
    AkUInt32 fn_7100A099C0() override;

    void fn_710097B7C0(AkUInt32 in_uTime) override;
    AkUInt64 fn_71009FD660() const override;
    void fn_710097BC70() override;
    void fn_710097B590(AkUInt32 in_uTime) override;
    void fn_710097B6B0() override;
    void fn_710097B6E0() override;
    void fn_710097B7E0(AkUInt64 in_uKey, AkReal32 in_fValue) override;
    void fn_710097B8A0(AkUInt32 in_paramID, AkReal32 in_fValue) override;
    void fn_710097BC80() override;
    void fn_710097B780() override;
    void fn_710097B7A0() override;

private:
    AkUInt8 pad_3A0[0x20];
    AkReal32 m_fValueA;  // +0x3C0 (the name is not the original's)
    AkReal32 m_fValueB;  // +0x3C4 (the name is not the original's)
    AkUInt8 m_bNoPendingOffset : 1;  // +0x3C8 bit 0: slot 28 then answers -1 (the name is not the original's)
    AkUInt8 pad_3C8_1 : 7;
    AkUInt8 pad_3C9[0x7];
};

#endif
