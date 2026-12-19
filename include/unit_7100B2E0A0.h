#ifndef UNIT_7100B2E0A0_H
#define UNIT_7100B2E0A0_H

#include "source/SpatialAudio/Common/AkGeometrySet.h"  // SpatialPodArray, SpatialVec3f

// Wwise (Audiokinetic) 2024.1 spatial-audio geometry helpers of unit_7100B2E0A0 (no symbols, RTTI or donor): the
// names are placeholders, the roles read from the code.

// The items of TUnk_B35500::m_items (0x38 bytes of doubles: fn_7100B35AA0 reads an origin and a direction at +0x0
// and +0x18 and a length at +0x30; not mapped yet; role name, not the original's).
struct TUnk_B35AA0Item {
    double m_values[7];
};

// An object of the geometry set with a pool-9 array at +0x40 (named after fn_7100B35500, which empties it and the
// fields +0x90..+0xA0 for fn_7100B1D680; fn_7100B35C00 and fn_7100B3B160 call fn_7100B35A60 when they drop it).
// Only the array is mapped; the name is not the original's.
class TUnk_B1D680;  // the object that holds a TUnk_B35500 at +0x8B0 (built by fn_7100B1D680; not mapped yet)

class TUnk_B35500 {
public:
    // Empties the array and the links (fn_7100B1D680 runs it on the member at +0x8B0 of the object it builds).
    void fn_7100B35500();
    // Keeps the owner, then rebuilds the planes from it (fn_7100B2D920 passes the object that holds this).
    void fn_7100B35510(TUnk_B1D680* in_pOwner);
    // Builds the eight planes at +0x0..+0x30 and +0x50..+0x80 from the owner's floats at +0x18..+0x44 (not written).
    void fn_7100B35520();
    void fn_7100B35A60();  // gives the array's block back (pool 9)

private:
    unsigned char pad_0[0x40];

public:
    SpatialPodArray<TUnk_B35AA0Item, 9> m_items;  // +0x40

private:
    unsigned char pad_50[0x40];

public:
    void* m_pLinks[2];        // +0x90: cleared by fn_7100B35500 (role unproven; not the original's name)
    TUnk_B1D680* m_pOwner;  // +0xA0: the object that holds this (fn_7100B35510; not the original's name)
};


// Whether the triangle in_rVertexA, in_rVertexB, in_rVertexC overlaps the box of half extents in_rHalf on in_rAxis (a separating-axis
// test: the triangle's projection against the box's radius; fn_7100B33D10 calls it). Inferred role.
bool fn_7100B34120(const SpatialVec3f& in_rAxis, const SpatialVec3f& in_rVertexA, const SpatialVec3f& in_rVertexB,
                   const SpatialVec3f& in_rVertexC, const SpatialVec3f& in_rHalf);

#endif
