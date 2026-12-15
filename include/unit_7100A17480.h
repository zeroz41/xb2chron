#ifndef UNIT_7100A17480_H
#define UNIT_7100A17480_H

#include "AK/SoundEngine/Common/IAkPlugin.h"

class TUnk_9DA4A0;  // unit_71009F6DB0.h
class TUnk_A54640;              // unit_7100A54B80.h
struct TUnk_A54FE0Vertex;       // unit_7100A54B80.h
struct TUnk_A54FE0State;        // unit_7100A54B80.h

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

// The first 0x38 bytes of TUnk_A1EFB0 (unit_7100A48490.h; not applied there yet, its +0x0..+0x38 is still pad_0):
// fn_7100A503E0 value-initialises a 0x48-byte TUnk_A1EFB0 from pool 2 and calls this constructor at its +0x0;
// fn_7100A53AC0 makes a pool-5 copy of the first 0x38 bytes (this constructor, then a 0x38-byte copy); TUnk_A1EFB0's
// destructor fn_7100A1EFB0 gives the two pool-2 arrays back and tail-calls this destructor. Members read by
// unit_7100A1EDE0 (fn_7100A1EDE0 sets m_uStamp, fn_7100A1EE40 hands out m_uCount and the lists). No table; named after
// its constructor, role names, not the original's.
struct TUnk_A1EDB0 {
    TUnk_A1EDB0();   // fn_7100A1EDB0
    ~TUnk_A1EDB0();  // fn_7100A1EDD0: empty, out of line
    // Sets m_uStamp and the duration of each list's last point to in_uStamp (TUnk_9FA300::fn_71009FA770 calls it).
    void fn_7100A1EDE0(AkUInt32 in_uStamp);
    // Hands the lists, m_uCount and m_bListsFlag with in_pPath to g_pTickedArray's fn_7100A56170 (inferred SetPathsList).
    AKRESULT fn_7100A1EE40(TUnk_A54640* in_pPath, TUnk_A54FE0State* io_pState);

    AkUInt32 m_uOwnerID;  // +0x0: fn_7100A503E0 copies the node's +0x20 into it (role unproven)
    AkUInt32 m_uWordB;    // +0x4: only the constructor writes it here (role unproven)
    AkUInt64 m_uWordC;    // +0x8: only the constructor writes it here (role unproven)
    AkUInt32 m_uCount;    // +0x10: fn_7100A1EE40 hands it out (role unproven)
    AkUInt32 m_uStamp;    // +0x14: fn_7100A1EDE0 sets it and each list's last item (role unproven)
    void* m_pItems;       // +0x18: pool 2, given back by fn_7100A1EFB0 (role unproven)
    AkUInt32 m_uNumItems; // +0x20: cleared with it (role unproven)
    AkUInt8 pad_24[0x4];
    TUnk_A54FE0Vertex* m_pLists;  // +0x28: 0x18-byte lists, pool 2 (fn_7100A1EDE0 walks them; role unproven)
    AkUInt32 m_uNumLists : 31;  // +0x30 (fn_7100A1EFB0 clears it and keeps bit 31)
    AkUInt32 m_bListsFlag : 1;  // +0x30 bit 31: fn_7100A1EE40 hands it out (role unproven)
    AkUInt8 pad_34[0x4];
};

#endif
