#ifndef UNIT_7100AA8E90_H
#define UNIT_7100AA8E90_H

#include "unit_7100ACC4D0.h"

// Wwise (Audiokinetic) code of unit_7100AA8E90 with no symbols, no RTTI. The names are not the original's.

// A source node base (vtable lbl_7100E5EF18, constructor fn_7100AADE10 over the voice context, D2 fn_7100AADE80, D0
// fn_7100AADEA0). Abstract: slots 13, 15 and 28 stay pure. It adds slots 35..37.
class TUnk_E5EF18 : public TUnk_E5FD28 {
public:
    TUnk_E5EF18(void* in_pCtx);
    virtual ~TUnk_E5EF18();
    virtual void fn_7100ACD4B0();  // fn_7100AADEE0
    virtual void fn_7100ACD470();  // fn_7100AADFD0
    virtual void fn_7100AADEB0();
    virtual void fn_7100ACD4A0();  // fn_7100AADED0
    virtual void fn_7100AAE050();
    virtual void fn_7100AADEC0();
    virtual void fn_7100ACD610();  // fn_7100AAE0E0
    virtual void fn_7100AAE550();
    virtual void fn_7100993C80() { m_uLoopCount = 0; }
    virtual void fn_7100AAE040();
    virtual void fn_7100AAE600();

    AkUInt32 pad_24[0xE];
    // +0x5C: the voice context's 16-bit value at +0x300, 1 without a context; slot 35 clears it. Inferred: the loop
    // count (the name is not the original's).
    AkUInt16 m_uLoopCount;
};

// A streamed source base (vtable lbl_7100E5F058, constructor fn_7100AAE630, D2 fn_7100AAE690, D0 fn_7100AAE700).
// Abstract: slots 15, 38 and 39 stay pure. It adds slots 38..42. Its streamed data is read through +0x68/+0x70.
class TUnk_E5F058 : public TUnk_E5EF18 {
public:
    TUnk_E5F058(void* in_pCtx);
    virtual ~TUnk_E5F058();
    virtual void fn_7100AAE5B0();   // fn_7100AAF200
    virtual void fn_7100AAE5C0();   // fn_7100AAF350
    virtual void fn_7100AAEAD0();
    virtual void fn_7100AADEB0();   // fn_7100AAEBF0
    virtual void fn_7100AADEC0();   // fn_7100AAEC40
    virtual void fn_7100AAE5D0();   // fn_7100AAEB00
    virtual void fn_7100AAE5E0();   // fn_7100AAEB10
    virtual void fn_7100AAE5F0();   // fn_7100AAEB70
    virtual void fn_7100AAF6A0();
    virtual void fn_7100992F80() = 0;
    virtual bool fn_7100993200() = 0;
    virtual void fn_7100AAEE20();
    virtual void fn_7100AAF4C0();
    virtual void fn_7100AAEF60();

    void fn_7100AAF170();

    AkUInt64 pad_60;
    AkUInt8* m_pReadCursor;   // +0x68: advanced by what a read takes (the name is not the original's)
    AkUInt32 m_uBytesLeft;    // +0x70: bytes left at the cursor (the name is not the original's)
    AkUInt64 m_uReadOffset;   // +0x78: advanced by what a read takes (the name is not the original's)
    AkUInt64 m_uBlockOffset;  // +0x80: stream offset of the block (the name is not the original's)
    AkUInt8 pad_88[0x13];
};

#endif
