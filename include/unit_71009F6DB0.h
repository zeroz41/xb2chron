#ifndef UNIT_71009F6DB0_H
#define UNIT_71009F6DB0_H

#include "AK/SoundEngine/Common/IAkPlugin.h"
#include "unit_7100A48490.h"

// Wwise (Audiokinetic) 2024.1 code of unit_71009F6DB0 with no symbols, no RTTI. The class and field names are not
// the original's; the roles are read from the code of unit_7100A6FA10.

class TUnk_E5DE88;
class TUnk_E5E048;

// What TUnk_A70410::m_pTracked points to: a counted entry with a key (TUnk_E5DEF8 adds and drops a reference).
class TUnk_A70860 {
public:
    AkUInt8 pad_0[0x28];
    AkUInt32 m_uKey;      // +0x28: compared with TUnk_9FA300::fn_71009FAC30's value
    AkUInt32 m_uRefCount;  // +0x2C
};

// What TUnk_A70410::m_pPositions points to: the game object's positions (the source plug-in node's +0x30 slots read
// the count, the kind bits and the scaling). The names are not the original's.
// One position of the game object, handed out by TUnk_9FA300::fn_71009FAD10 (0x30 bytes, copied as a whole; inferred:
// the SDK's AkWorldTransform with a 64-bit position). The names are not the original's.
struct TUnk_9FAD10Out {
    double m_position[3];            // +0x0
    AkReal32 m_orientationFront[3];  // +0x18
    AkReal32 m_orientationTop[3];    // +0x24
};

// An entry of TUnk_A70410Positions::m_pEmitters (0x38 bytes: the stride fn_71009FAD10 indexes with; inferred: the
// SDK's AkChannelEmitter). The names are not the original's.
struct TUnk_A70410PositionEntry {
    TUnk_9FAD10Out m_transform;  // +0x0
    AkUInt32 m_uInputChannels;   // +0x30 (role unproven)
};

class TUnk_A70410Positions {
public:
    AkUInt8 pad_0[0x20];
    TUnk_A70410PositionEntry* m_pEmitters;  // +0x20: m_uNumPositions entries (fn_71009FAD10)
    AkUInt8 pad_28[0x10];
    AkUInt16 m_uNumPositions;  // +0x38
    AkUInt8 m_eMultiPositionType : 3;  // +0x3A bits 0-2
    AkUInt8 pad_3A_3 : 5;
    AkUInt8 pad_3B[0x3D];
    AkReal32 m_fScaling;  // +0x78
};

// What TUnk_A70410::fn_7100A65590 hands out: a set whose +0x10 array holds 64-bit listener ids (the source plug-in
// node's +0x30 slot 7 copies them out). The names are not the original's.
class TUnk_A65590 {
public:
    AkUInt8 pad_0[0x10];
    AkNodeArray<AkUInt64> m_listeners;  // +0x10
};

// The game object a voice context plays on (TUnk_9FA300::m_pGameObj). Its tracker (TUnk_E5E048) is made from pool 4
// on first use and given the object's id (m_id).
class TUnk_A70410 {
public:
    // The number of the object's emitter-listener pairs (unit_7100A64F90; role from the source plug-in node's +0x30
    // slot 1).
    AkUInt32 fn_7100A65650();
    // The object's listener set (unit_7100A64F90).
    TUnk_A65590* fn_7100A65590();

    // Slot 0 of its table: the MIDI context's release calls it before giving the object back to pool 4.
    virtual ~TUnk_A70410();

    // Reference counting on m_lRef (the SDK's CAkRegisteredObj::AddRef/Release roles, inferred; inline: the MIDI
    // context's constructor and destructor run them on its game object). A count back at 1 with m_bInRegistry set
    // means only the registry holds the object. Role names, not the original's.
    void addRef() {
        if (m_lRef++ != 1 || !m_bInRegistry) {
            return;
        }
        fn_7100A138A0();
    }
    void release() {
        bool bInRegistry = m_bInRegistry;
        AkInt32 lRef = --m_lRef;
        if (lRef == 0 || (lRef == 1 && bInRegistry)) {
            fn_7100A138C0();
            if (m_lRef == 0) {
                this->~TUnk_A70410();
                fn_710096C3B0(4, this);
            }
        }
    }
    // Hand the object to the registry at lbl_71011CA628 (fn_7100A67C20 / fn_7100A67D20; unit_7100A13620).
    void fn_7100A138A0();
    void fn_7100A138C0();

    TUnk_A70410Positions* m_pPositions;  // +0x8 (the name is not the original's)
    AkUInt8 pad_10[0x28];
    TUnk_E5E048* m_pTracker;  // +0x38
    AkUInt8 pad_40[0x10];
    TUnk_A70860* m_pTracked;  // +0x50
    AkUInt64 m_id;            // +0x58
    AkInt32 m_lRef;           // +0x60: the reference count (the name is not the original's)
    AkUInt8 m_bInRegistry : 1;  // +0x64 bit 0 (role unproven; the name is not the original's)
};

// What TUnk_9FA300::fn_71009DA4A0 hands out (inferred: the context's attenuation, the SDK's CAkAttenuation): 19 curves
// (+0x30, 0x18 bytes each) and the index of the curve each use takes (+0x1F8, 0xFF for none). The names are not the
// original's.
class TUnk_9DA4A0 {
public:
    // A curve point (12 bytes; inferred AkRTPCGraphPoint: the distance, the value, the interpolation).
    struct Point {
        AkReal32 m_fFrom;  // +0x0
        AkReal32 m_fTo;    // +0x4
        AkUInt32 m_eInterp;  // +0x8
    };
    // A curve (0x18 bytes; inferred CAkConversionTable).
    struct Curve {
        Point* m_pPoints;      // +0x0
        AkUInt32 m_uNumPoints;  // +0x8
        AkUInt8 pad_C[0xC];
    };

    AkUInt8 pad_0[0x30];
    Curve m_aCurves[19];          // +0x30
    AkUInt8 m_aCurveToUse[2];     // +0x1F8: [0] the dry volume's, [1] the auxiliary sends' (inferred)
};

// A voice context (made at fn_71009FA300's callers; fn_71009FA300 stores TUnk_E5DE88's factory result in
// m_pVoiceTracker). Fields: m_fVolumeDB is a level in dB (TUnk_E5DFD8 turns it into a gain the SDK's fast 10^(x/20)
// way and compares it with the -96.3 dB threshold); m_uTrackKey is the key TUnk_E5E048 files the tracked object
// under.
//
// The voice context is polymorphic: TUnk_E5BE80 holds it at +0x18 (its sub-table lbl_7100E5BF98 there, 24 slots) with
// a second table at its +0x68 (sub-table lbl_7100E5C068, 7 slots). The slots are known from TUnk_E5BE80's tables
// only; each is named after the entry there. Slots 0, 5, 6, 8 and 19-23 and the +0x68 base's slots 2-6 are inline
// (their one copy is in unit_7100979E10).
// Out records of TUnk_9FA300's lookups (types not read here).
struct TUnk_9FAEF0Out;
struct TUnk_9FAD60Out;
struct TUnk_9FAE20Out;

// What the voice context's slot 13 fills (fn_71009FA500): the game object at +0 and a kind at +0x30. The names are
// not the original's.
struct TUnk_9FA500Record {
    TUnk_A70410* m_pGameObj;  // +0x0
    AkUInt8 pad_8[0x28];
    AkUInt32 m_eKind;         // +0x30: 1 or 2 (role unproven)
};

// table 0x7100E5C1F0: the base of every context the node root lists (11 slots, constructor fn_7100A47060, destructor
// fn_7100A470C0, deleting destructor fn_7100A47150 a trap: abstract; code in unit_7100A46060); 0x68 bytes. Derived:
// the voice context TUnk_9FA300 (tables E59818, E5EE00, TUnk_E5BE80's +0x18), the MIDI clip context's +0x70 base
// (table E57AD0) and table E5C650 (constructor fn_7100A4B600). Slots 0..10 are the same in all of them; slots
// 11..23 are TUnk_9FA300's own.
class TUnk_E5BF98 {
public:
    virtual TUnk_A70410** fn_710097BC90() { return &m_pGameObj; }  // slot 0
    virtual void fn_7100A473A0();
    virtual ~TUnk_E5BF98();
    // Slot 4: the node root's slots 82/83 call it for a listed context; forwards to slot 10 (the id becomes 13 when it
    // is 4 and io_pTarget's node key is not that of the node at +0x50).
    virtual void fn_7100A47350(AkNodeParamTarget* io_pTarget, AkUInt32 in_id, AkReal32 in_fValue, AkReal32 in_fDelta);
    // Slots 5/6: the node root's slots 84/85 hand both of their arguments on (the second is in w2 / x2). Empty in the
    // base (fn_7100A47E30, fn_7100A47E40).
    virtual void fn_710097BCA0(bool in_bFlag, AkUInt32 in_uValue);  // slot 5
    virtual void fn_710097BCB0(bool in_bFlag, AkUInt64 in_uValue);  // slot 6
    // slot 7: a 64-bit mask (0x0103FFFA47FFFFFF in TUnk_9FA300's fn_71009FD660); pure in the base
    virtual AkUInt64 fn_71009FD660() const = 0;
    virtual bool fn_71009CAE10() { return true; }  // slot 8 (the one copy is in unit_71009C9530)
    virtual void fn_7100A47680();
    // slot 10: pure in the base (named after TUnk_E5BE80's entry)
    virtual void fn_7100A43800(AkUInt64 in_uArg, AkUInt32 in_paramID, AkUInt32 in_uArg2, AkReal32 in_fValue,
                               AkReal32 in_fArg) = 0;

    // Hands slot 7's mask and slot 8's answer on (unit_7100A46060; callers pass a pointer to the mask).
    void fn_7100A47790(const AkUInt64* in_pMask, bool in_bFlag);

    TUnk_A70410* m_pGameObj;  // +0x8

private:
    AkUInt8 pad_10[0x58];
};

// The voice context's second base, at its +0x68 (sub-table lbl_7100E5C068 of TUnk_E5BE80): destructors and five
// inline slots.
class TUnk_E5C068 {
public:
    virtual ~TUnk_E5C068();
    virtual AKRESULT fn_710097BD40() { return AK_Fail; }
    virtual void* fn_710097BD50() { return 0; }
    virtual AKRESULT fn_710097BD60() { return AK_Fail; }
    virtual AKRESULT fn_710097BD70() { return AK_Fail; }
    virtual AKRESULT fn_710097BD80() { return AK_Fail; }
};

class TUnk_9FA300 : public TUnk_E5BF98, public TUnk_E5C068 {
public:
    // The key of the context's entry (reads +0x20 of the object at +0x1C0).
    AkUInt32 fn_71009FAC30();
    // The attenuation when m_bScaleDistance is set (cached at +0x188, else looked up by the id at +0x16C under the
    // engine's lock; unit_71009CF7B0), else NULL.
    TUnk_9DA4A0* fn_71009DA4A0();
    // Clears m_bCacheValid and sets m_bHeld to in_bFlag (in_bUnused is passed, never read).
    void fn_71009FAA50(bool in_bFlag, bool in_bUnused);
    // Lookups the source plug-in node's +0x30 slots 2, 4, 8 and 9 forward to (out records of unknown types).
    AKRESULT fn_71009FAEF0(AkUInt32 in_uIndex, TUnk_9FAEF0Out& out_rRecord);
    AKRESULT fn_71009FAD10(AkUInt32 in_uIndex, TUnk_9FAD10Out& out_rRecord);
    AKRESULT fn_71009FAD60(AkUInt64 in_id, TUnk_9FAD60Out& out_rRecord);
    AKRESULT fn_71009FAE20(AkUInt64 in_id, TUnk_9FAE20Out& out_rRecord);
    // Members of unit_71009F7060 (placeholders; roles from the bodies, the names are not the original's):
    void fn_71009FA300();  // m_pVoiceTracker = TUnk_E5DE88's factory result for this context
    void fn_71009FAA30();  // m_pVoiceTracker's slot 4 (fn_7100A702C0) when there is one
    void fn_71009FAC40();  // m_pNode's slot 36 (fn_7100A4CDF0)
    // m_pVoiceTracker's slot 7 answer (2), else m_pGameObj's multi-position type.
    AkUInt32 fn_71009FAC50();
    bool fn_71009FACB0();  // m_pVoiceTracker's slot 7 (fn_7100A702F0), false without one
    bool fn_71009FACD0();  // m_pVoiceTracker's slot 11 (fn_7100A70A30), false without one
    bool fn_71009FACF0();  // m_pVoiceTracker's slot 10 (fn_7100A70A20), false without one

    void fn_710097BCA0(bool in_bFlag, AkUInt32 in_uValue) override { fn_71009FAA50(in_bFlag, false); }
    void fn_710097BCB0(bool in_bFlag, AkUInt64 in_uValue) override { fn_71009FAA50(in_bFlag, false); }
    AkUInt64 fn_71009FD660() const override;      // slot 7
    bool fn_71009CAE10() override { return true; }  // slot 8: fn_710097BCE0

    // Its own slots 11..23 (tables E59818, E5EE00 and TUnk_E5BE80's +0x18 sub-table; named after TUnk_E5BE80's
    // entries; table E59818 has its own entries at 11..13 and 16..18 and pure slots 14 and 15).
    virtual AKRESULT fn_7100A422C0();             // slot 11
    virtual void fn_7100A425A0(bool in_bFlag);     // slot 12
    // Slot 13 (base body fn_71009FA500): fills the game object and a kind (1 with in_bFlag, else 2) into io_pRecord.
    virtual void fn_7100A44420(TUnk_9FA500Record* io_pRecord, bool in_bFlag);
    virtual void fn_7100A445A0();  // slot 14
    virtual void fn_7100A45020();
    virtual void fn_7100A43D40();  // slot 16 (base body fn_71009FAA70): clears m_bBit4
    virtual void fn_7100A46000();
    virtual void fn_7100A45200();  // slot 18 (base body fn_71009FD670): empty
    virtual void* fn_710097BCF0() { return 0; }          // slot 19
    virtual AKRESULT fn_710097BD00() { return AK_Fail; }  // slot 20
    virtual AKRESULT fn_710097BD10() { return AK_Fail; }
    virtual AKRESULT fn_710097BD20() { return AK_Fail; }
    virtual AKRESULT fn_710097BD30() { return AK_Fail; }  // slot 23

    AkUInt8 pad_70[0x78];
    AkReal32 m_fVolumeDB;  // +0xE8
    AkUInt8 pad_EC[0x28];
    AkUInt32 m_uTrackKey;  // +0x114
    AkUInt8 pad_118[0x12];
    AkUInt16 m_bAlwaysTracked : 1;  // +0x12A bit 0
    AkUInt16 pad_12A_1 : 15;
    AkUInt8 pad_12C[0x24];
    AkUInt8 pad_150_0 : 3;
    AkUInt8 m_bTrackable : 1;  // +0x150 bit 3
    AkUInt8 pad_150_4 : 4;
    AkUInt8 pad_151[0x1F];
    AkReal32 m_fDistanceScale;  // +0x170: applies when m_bScaleDistance is set
    AkUInt8 pad_174[0xC];
    AkUInt16 m_eKind : 3;          // +0x180 bits 0-2
    AkUInt16 pad_180_3 : 3;
    AkUInt16 m_bScaleDistance : 1;  // +0x180 bit 6
    AkUInt16 pad_180_7 : 2;
    AkUInt16 m_bReported : 1;  // +0x180 bit 9: TUnk_E5DFD8 slots 7 and 8 answer it (kinds other than 1 and 2)
    AkUInt16 pad_180_10 : 6;
    AkUInt8 pad_182[0x3E];
    // +0x1C0: the node the context plays (its m_key is fn_71009FAC30's value; inferred: the SDK's sound node) (role
    // name, not the original's).
    TUnk_A4BE10* m_pNode;
    TUnk_E5DE88* m_pVoiceTracker;  // +0x1C8
    AkUInt8 pad_1D0[0x28];
    // +0x1F8: bit 0 is cleared whenever a setting it depends on changes (fn_71009FAA50, TUnk_E54EE0's id-0x21 slot);
    // bit 2 is fn_71009FAA50's flag (the names are not the original's).
    AkUInt8 m_bCacheValid : 1;
    AkUInt8 pad_1F8_1 : 1;
    AkUInt8 m_bHeld : 1;
    AkUInt8 pad_1F8_3 : 1;
    AkUInt8 m_bBit4 : 1;  // bit 4: slot 16's base body clears it (role unproven)
    AkUInt8 pad_1F8_5 : 3;
    AkUInt8 pad_1F9[0xF];
};

// table 0x7100E58FB0 (constructor fn_71009F7160, made by fn_71009F7300 from pool 2); 0xF8 bytes; type id 4 (slot
// fn_710097AF60), 0 from fn_710097AF50. A node with children (TUnk_E54528) adding no fields. Its slots 2, 23, 24,
// 26..28, 30..34 are the same functions TUnk_E54108's table holds (a shared intermediate class is a lead, not
// applied); slots 21 (fn_71009F7520), 87 and 91 are its own.
class TUnk_E58FB0 : public TUnk_E54528 {
public:
    TUnk_E58FB0();
    virtual ~TUnk_E58FB0();
    static TUnk_E58FB0* fn_71009F7300();

    void fn_7100A10380(AkUInt8 in_index, const void* in_pUnused) override;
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
    AkUInt32 fn_71009F7400() override;  // slot 87: 0
    AKRESULT fn_71009F7340(TUnk_A4BE10* child) override;
    AkUInt32 fn_710097AF50() const override;
    AkUInt32 fn_710097AF60() const override;
};

#endif
