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

// The game object a voice context plays on (TUnk_9FA300::m_pGameObj). Its tracker (TUnk_E5E048) is made from pool 4
// on first use and given the object's id (m_id).
class TUnk_A70410 {
public:
    AkUInt8 pad_0[0x38];
    TUnk_E5E048* m_pTracker;  // +0x38
    AkUInt8 pad_40[0x10];
    TUnk_A70860* m_pTracked;  // +0x50
    AkUInt64 m_id;            // +0x58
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
class TUnk_9FA300 {
public:
    // The key of the context's entry (reads +0x20 of the object at +0x1C0).
    AkUInt32 fn_71009FAC30();
    // The attenuation when m_bScaleDistance is set (cached at +0x188, else looked up by the id at +0x16C under the
    // engine's lock; unit_71009CF7B0), else NULL.
    TUnk_9DA4A0* fn_71009DA4A0();

    AkUInt8 pad_0[0x8];
    TUnk_A70410* m_pGameObj;  // +0x8
    AkUInt8 pad_10[0xD8];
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
    AkUInt8 pad_182[0x46];
    TUnk_E5DE88* m_pVoiceTracker;  // +0x1C8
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
    AkUInt32 fn_71009F7400() override;  // slot 87: 0
    AKRESULT fn_71009F7340(TUnk_A4BE10* child) override;
    AkUInt32 fn_710097AF50() const override;
    AkUInt32 fn_710097AF60() const override;
};

#endif
