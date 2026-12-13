#ifndef AKAUDIOLIB_COMMON_AKVBAP_H
#define AKAUDIOLIB_COMMON_AKVBAP_H

#include "AK/SoundEngine/Common/IAkPlugin.h"

// Wwise (Audiokinetic) VBAP panning (unit AkAudiolib/Common/AkVBAP: the .rodata string "../Common\AkVBAP.h" its
// allocations pass ties it to the SDK's AkVBAP.h). No symbols; the names are not the original's.

// A spherical VBAP map (0x30 bytes; the mixing nodes' mixer-context slot 20, TUnk_E5F358::fn_7100ABE880, makes it
// through the plug-in allocator, slot 22 destroys it). Constructor fn_7100A95170: +0x0 = 0, +0x4 = true, the rest
// zeroed. Named after its constructor (lead: the SDK's spherical VBAP panner data).
class TUnk_A95170 {
public:
    TUnk_A95170();   // fn_7100A95170
    ~TUnk_A95170();  // fn_7100A95190: empty, out of line
    // fn_7100A959C0: builds the map from in_uNumPoints points (+0x0 = in_uNumPoints + in_bFlag; two pool-5 arrays at
    // +0x8 / +0x18); AK_Success when it could (roles unproven).
    AKRESULT fn_7100A959C0(AK::IAkPluginMemAlloc* in_pAllocator, const void* in_pPoints, AkUInt32 in_uNumPoints,
                           bool in_bFlag);
    // fn_7100A95E50: gives the two arrays back to pool 5 and the +0x28 block to in_pAllocator.
    void fn_7100A95E50(AK::IAkPluginMemAlloc* in_pAllocator);
    // fn_7100A96280 (unit_7100A96280, right after this unit): the gains of a direction for in_uNumChannels channels
    // (lead: the SDK's ComputeSphericalVBAPGains body).
    void fn_7100A96280(AkUInt32 in_uNumChannels, AkReal32* out_pVolumes, AkReal32 in_fAzimuth, AkReal32 in_fElevation);

    AkUInt32 m_uNumPoints;  // +0x0 (role unproven)
    bool m_bFlag;           // +0x4: true when built (role unproven)

private:
    AkUInt8 pad_5[0x2B];
};

#endif
