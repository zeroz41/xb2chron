#ifndef UNIT_7100A867D0_H
#define UNIT_7100A867D0_H

#include "AK/SoundEngine/Common/IAkPlugin.h"

// Wwise (Audiokinetic) code of unit_7100A867D0 with no symbols or RTTI; the names are not the original's.

template <typename T>
struct AkNodeArray;
struct TUnk_A13410;
struct TUnk_A13410Entry;

// An abstract interface (table lbl_7100E5E320: two destructors and 19 slots, 12 of them pure). It is the same table
// layout as TUnk_E54470 of unit_7100A48490.h (the node classes' base at +0x28: fn_7100A87630 / fn_7100A87670 /
// fn_7100A87160 / fn_7100A87BA0 sit in the same slots), declared apart until the two are merged. Its constructor
// fn_7100A86F40 sets the flag at +8; its destructor fn_7100A86F60 is out of line (the derived destructors call it).
// Pure slots are named after their first overrider (TUnk_E5ABD0 of unit_7100A02D00).
class TUnk_E5E320 {
public:
    TUnk_E5E320();           // fn_7100A86F40
    virtual ~TUnk_E5E320();  // fn_7100A86F60, D0 fn_7100A86F70
    virtual bool fn_7100A12E00() = 0;  // slot 2
    virtual void fn_7100A12E10() = 0;
    virtual void fn_7100A87630();
    virtual void fn_7100A87670();
    virtual void fn_7100A87700();
    virtual void fn_7100A876F0();
    virtual void fn_7100A87160();
    virtual AkNodeArray<TUnk_A13410Entry>* fn_7100A12E20() = 0;
    virtual AkNodeArray<TUnk_A13410Entry>* fn_7100A12E40() = 0;
    virtual void fn_7100A135A0() = 0;
    virtual void fn_7100A13520() = 0;
    virtual void fn_7100A135E0() = 0;
    virtual void fn_7100A87BA0();
    virtual void fn_7100A13480() = 0;
    virtual void fn_7100A87D00();
    virtual bool fn_7100A13410() = 0;
    virtual bool fn_7100A12E60() = 0;
    virtual TUnk_A13410* fn_7100A12E70() = 0;
    virtual TUnk_A13410* fn_7100A12E80() = 0;

    // Called by TUnk_E5ABD0's destructor while its block at +0x10 is still set (0x10C bytes; role unknown).
    void fn_7100A86F80();

    bool m_bEnabled;  // +0x8: 1 from the constructor (role unproven; the name is not the original's)
};

// The media stream of a TUnk_E5E160 source (its +0x40, 0x58 bytes; role name after its first function, the
// release fn_7100A867D0; not the original's).
class TUnk_A867D0 {
public:
    void fn_7100A867D0();       // releases the stream (inferred Term)
    AKRESULT fn_7100A86BE0();   // AK_Success once the stream is ready (role unproven)
    bool fn_7100A86E50();
    AKRESULT fn_7100A86E70(AkUInt8* in_pNewMedia, AkUInt8* in_pOldMedia);  // relocates the media

    AkUInt8 pad_0[0x52];
    AkUInt8 pad_52_0 : 2;
    AkUInt8 m_bTwoBlocks : 1;  // +0x52 bit 2 (the name is not the original's; role unproven)
    AkUInt8 pad_52_3 : 5;
    AkUInt8 pad_53[0x5];
};

#endif
