#ifndef UNIT_7100ACC4D0_H
#define UNIT_7100ACC4D0_H

#include "AK/SoundEngine/Common/IAkPlugin.h"
#include "unit_7100ACAA40.h"

class TUnk_E5BE80;  // the voice (unit_7100979E10.h)

// Wwise (Audiokinetic) code of unit_7100ACC4D0 with no symbols, no RTTI. The names are not the original's.

// The root of the voice pipeline's source nodes (vtable lbl_7100E5FD28, constructor fn_7100ACD0C0 over the voice
// context it keeps at +0x18), a pipeline node (TUnk_ACADC0, whose slots 2, 9 and 10 it keeps). Every source class
// (tables lbl_7100E56E60, lbl_7100E5E160, lbl_7100E5EF18, lbl_7100E5F058, ...) shares its slots 19, 20, 21 and 32.
// A pure slot is named after its first overrider.
class TUnk_E5FD28 : public TUnk_ACADC0 {
public:
    virtual ~TUnk_E5FD28();  // fn_7100ACADE0 (D0 fn_7100ACD600)
    virtual void fn_7100AAE5A0();
    virtual AKRESULT fn_7100ACD4B0(AkUInt32& io_uFrames);
    virtual void fn_7100AAE5B0(AkUInt32 in_eBehavior);
    virtual AKRESULT fn_7100AAE5C0(AkUInt32 in_eBehavior, bool in_bUseSourceOffset);
    virtual AKRESULT fn_7100ACD470();
    virtual AkReal32 fn_7100993B60();  // reads a float at +0xA4 of the voice context
    virtual void fn_7100ACD490(TUnk_ACADC0* in_pInput);  // ignores it (a source has no input)
    virtual void fn_7100ACD170();
    virtual void fn_7100AAEAD0() = 0;
    virtual void fn_7100AADEB0() = 0;
    virtual void fn_7100992120() = 0;
    virtual void fn_7100ACD4A0();
    virtual AkReal32 fn_7100AAE050() = 0;  // slot 17
    virtual AKRESULT fn_7100AADEC0() = 0;  // slot 18
    virtual bool fn_7100993BB0() { return false; }
    virtual bool fn_7100993BC0() { return false; }
    virtual void fn_7100ACD5F0();
    virtual bool fn_7100993BD0() { return false; }
    virtual void fn_7100993BE0();  // calls its argument's slot 22: 4 when it answers true, else 1
    virtual void fn_7100AAE5D0();
    virtual void fn_7100AAE5E0();
    virtual bool fn_7100993C10() { return false; }
    virtual void fn_7100AAE5F0();
    virtual AKRESULT fn_7100AAF6A0() = 0;  // slot 28
    virtual AkReal32 fn_7100ACD610();  // slot 29: 0
    virtual AkUInt32 fn_7100993C20() { return 0; }
    virtual bool fn_7100993C30() { return fn_7100993C20() == 1; }
    virtual AkUInt32 fn_7100993C60() { return 3; }
    virtual void fn_7100993C70() {}
    virtual void fn_7100AAE550() = 0;

    AkUInt8 pad_10[0x8];
    // +0x18: the voice the node plays (the constructor's argument; the source plug-in node reads its playing id at
    // +0x270, loop count at +0x300 and priority at +0x308) (the name is not the original's)
    TUnk_E5BE80* m_pCtx;
    AkUInt8 pad_20;
};

#endif
