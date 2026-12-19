#ifndef AKAUDIOLIB_COMMON_AKVBAP_H
#define AKAUDIOLIB_COMMON_AKVBAP_H

#include "AK/SoundEngine/Common/IAkPlugin.h"

// Wwise (Audiokinetic) VBAP panning (unit AkAudiolib/Common/AkVBAP: the .rodata string "../Common\AkVBAP.h" its
// allocations pass ties it to the SDK's AkVBAP.h). No symbols; the names are not the original's.

// A VBAP region of the map (0x40 bytes, both arrays of TUnk_A95170 hold them): the output channels it pans between,
// the plane a direction must be on the inner side of, and the inverse of its speaker matrix (column-major; a pair of
// the 2D array uses its upper-left 2x2 part row-major). The name and the roles are not the original's.
struct TUnk_A96680Region {
    AkUInt32 uChannel[3];  // +0x0: the output channel of each speaker (a pair uses two)
    AkReal32 fNormal[3];   // +0xC
    AkReal32 fMinDot;      // +0x18: the direction's dot product with fNormal must reach it
    AkReal32 fMatrix[9];   // +0x1C: speaker gains from the direction (role inferred)
};

// The map's region arrays (inferred SDK AkArray: items, length, reserve). The name is not the original's.
struct TUnk_A96680RegionList {
    TUnk_A96680Region* m_pItems;  // +0x0
    AkUInt32 m_uLength;           // +0x8
    AkUInt32 m_uReserved;         // +0xC
};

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
    // fn_7100A96440 (unit_7100A96280): the raw gains (squared, unnormalized) of a direction given as azimuth and
    // elevation (fast sine / cosine), through fn_7100A96780's two paths.
    void fn_7100A96440(AkUInt32 in_uNumChannels, AkReal32* out_pVolumes, AkReal32 in_fAzimuth, AkReal32 in_fElevation);
    // fn_7100A96680 (unit_7100A96280): adds the gains of the 3D regions that contain a unit direction.
    static void fn_7100A96680(const TUnk_A96680RegionList& in_regions, AkReal32* io_pVolumes, AkReal32 in_fX,
                              AkReal32 in_fY, AkReal32 in_fZ);
    // fn_7100A96780 (unit_7100A96280): the same gains for a direction vector (normalized here); a direction below the
    // horizon of a map with m_bFlag set uses the 2D pairs instead.
    void fn_7100A96780(AkUInt32 in_uNumChannels, AkReal32* out_pVolumes, AkReal32 in_fX, AkReal32 in_fY,
                       AkReal32 in_fZ);

    AkUInt32 m_uNumPoints;               // +0x0 (role unproven)
    bool m_bFlag;                        // +0x4: true when built; directions at or below the horizon use m_pairs
    TUnk_A96680RegionList m_triangles;   // +0x8: 3D regions (three speakers each)
    TUnk_A96680RegionList m_pairs;       // +0x18: 2D regions (two speakers each)
    void* m_pAllocatorBlock;             // +0x28: given back to the plug-in allocator by fn_7100A95E50 (role unproven)
};

#endif
