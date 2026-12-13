#ifndef UNIT_71009F6DB0_H
#define UNIT_71009F6DB0_H

#include "AK/SoundEngine/Common/IAkPlugin.h"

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

// A voice context (made at fn_71009FA300's callers; fn_71009FA300 stores TUnk_E5DE88's factory result in
// m_pVoiceTracker). Fields: m_fVolumeDB is a level in dB (TUnk_E5DFD8 turns it into a gain the SDK's fast 10^(x/20)
// way and compares it with the -96.3 dB threshold); m_uTrackKey is the key TUnk_E5E048 files the tracked object
// under.
class TUnk_9FA300 {
public:
    // The key of the context's entry (reads +0x20 of the object at +0x1C0).
    AkUInt32 fn_71009FAC30();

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

#endif
