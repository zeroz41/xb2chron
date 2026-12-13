#ifndef UNIT_7100ACC4D0_H
#define UNIT_7100ACC4D0_H

#include "AK/SoundEngine/Common/IAkPlugin.h"

// Wwise (Audiokinetic) code of unit_7100ACC4D0 with no symbols, no RTTI. The names are not the original's.

// The root of the voice pipeline's source nodes (vtable lbl_7100E5FD28, constructor fn_7100ACD0C0 over the voice
// context it keeps at +0x18). Every source class (tables lbl_7100E56E60, lbl_7100E5E160, lbl_7100E5EF18,
// lbl_7100E5F058, lbl_7100E5F988/F9F8/FA68, ...) shares its slots 2, 9, 11, 12, 19, 20, 21 and 32. Its inline slots
// are emitted by the first unit that needs them (unit_7100990A50). A pure slot is named after its first overrider.
class TUnk_E5FD28 {
public:
    virtual ~TUnk_E5FD28();  // fn_7100ACADE0 (D0 fn_7100ACD600)
    virtual void fn_7100993B50() {}
    virtual void fn_7100AAE5A0();
    virtual void fn_7100ACD4B0();
    virtual void fn_7100AAE5B0();
    virtual void fn_7100AAE5C0();
    virtual void fn_7100ACD470();
    virtual AkReal32 fn_7100993B60();  // reads a float at +0xA4 of the voice context
    // Slots 9 and 10 forward to the node this one pulls from.
    virtual void fn_7100993B70(AkUInt32 in_uArg) {
        if (m_pInput) {
            m_pInput->fn_7100993B70(in_uArg);
        }
    }
    virtual void fn_7100993B90() {
        if (m_pInput) {
            m_pInput->fn_7100993B90();
        }
    }
    virtual void fn_7100ACD490();
    virtual void fn_7100ACD170();
    virtual void fn_7100AAEAD0() = 0;
    virtual void fn_7100AADEB0() = 0;
    virtual void fn_7100992120() = 0;
    virtual void fn_7100ACD4A0();
    virtual void fn_7100AAE050() = 0;
    virtual void fn_7100AADEC0() = 0;
    virtual bool fn_7100993BB0() { return false; }
    virtual bool fn_7100993BC0() { return false; }
    virtual void fn_7100ACD5F0();
    virtual bool fn_7100993BD0() { return false; }
    virtual void fn_7100993BE0();  // calls its argument's slot 22: 4 when it answers true, else 1
    virtual void fn_7100AAE5D0();
    virtual void fn_7100AAE5E0();
    virtual bool fn_7100993C10() { return false; }
    virtual void fn_7100AAE5F0();
    virtual void fn_7100AAF6A0() = 0;
    virtual void fn_7100ACD610();
    virtual AkUInt32 fn_7100993C20() { return 0; }
    virtual bool fn_7100993C30() { return fn_7100993C20() == 1; }
    virtual AkUInt32 fn_7100993C60() { return 3; }
    virtual void fn_7100993C70() {}
    virtual void fn_7100AAE550() = 0;

    TUnk_E5FD28* m_pInput;  // +0x8: the node slots 9 and 10 forward to (the name is not the original's)
    AkUInt8 pad_10[0x10];
    AkUInt8 pad_20;
};

#endif
