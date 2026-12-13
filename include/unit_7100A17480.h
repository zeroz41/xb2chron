#ifndef UNIT_7100A17480_H
#define UNIT_7100A17480_H

#include "AK/SoundEngine/Common/IAkPlugin.h"

class TUnk_9DA4A0;  // unit_71009F6DB0.h

// The voice context's member at +0x168 (TUnk_9FA300::m_positioning; 0x28 bytes): out-of-line constructor
// fn_7100A1ECE0 (clears m_pAttenuation) and destructor fn_7100A1ECF0 (releases it), both here; the context's
// constructor and destructor call them at +0x168. It holds the attenuation the context looks up (fn_71009DA4A0) and
// the kind/spatial bits the mixer-input context's slots hand out. No table; named after its constructor, the names
// are not the original's.
class TUnk_A1ECE0 {
public:
    TUnk_A1ECE0();   // fn_7100A1ECE0
    ~TUnk_A1ECE0();  // fn_7100A1ECF0
    // fn_7100A1ED50: releases m_pAttenuation and clears it (TUnk_9FA300's fn_71009F9960 calls it on m_positioning
    // when the cached attenuation is set; the destructor runs the same body).
    void fn_7100A1ED50();

    AkUInt8 pad_0[0x4];
    // +0x4 (+0x16C of the context): the id TUnk_9FA300::fn_71009DA4A0 looks the attenuation up by (role unproven)
    AkUInt32 m_attenuationID;
    AkReal32 m_fDistanceScale;  // +0x8 (+0x170): applies when m_bScaleDistance is set
    AkUInt8 pad_C[0xC];
    AkUInt16 m_eKind : 3;           // +0x18 (+0x180) bits 0-2 (also the mixer-input context's slot 9)
    AkUInt16 m_eSpatialMode : 3;    // bits 3-5: the mixer-input context's slot 15 (role unproven)
    AkUInt16 m_bScaleDistance : 1;  // bit 6
    AkUInt16 pad_18_7 : 2;
    AkUInt16 m_bReported : 1;  // bit 9: TUnk_E5DFD8 slots 7 and 8 answer it (kinds other than 1 and 2)
    AkUInt16 pad_18_10 : 6;
    AkUInt8 pad_1A[0x6];
    // +0x20 (+0x188): the attenuation TUnk_9FA300::fn_71009DA4A0 caches; counted (the destructor releases it) (role
    // unproven)
    TUnk_9DA4A0* m_pAttenuation;
};

#endif
