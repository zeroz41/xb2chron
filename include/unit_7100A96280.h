#ifndef UNIT_7100A96280_H
#define UNIT_7100A96280_H

#include "AK/SoundEngine/Common/AkIndexable.h"
#include "unit_71009CF7B0.h"  // g_pIndex, AkIndexItem, TUnk_A1F540

// Wwise (Audiokinetic) code of unit_7100A96280 with no symbols; every name below is a placeholder or a role name.

// What an index-12 object holds (0x1C bytes): an id, then six reals its slot 8 sets by parameter number 0-5.
// Lead (inferred, not applied): the SDK's AkAcousticTexture {ID, fAbsorptionOffset, fAbsorptionLow,
// fAbsorptionMidLow, fAbsorptionMidHigh, fAbsorptionHigh, fScattering}; fn_7100A96BA0 then is the plug-in context's
// GetAcousticTexture. The member names follow that lead and are not the original's.
struct TUnk_E5E928Params {
    AkUInt32 m_id;                  // +0x0
    AkReal32 m_fAbsorptionOffset;   // +0x4: parameter 0
    AkReal32 m_fAbsorptionLow;      // +0x8: parameter 1
    AkReal32 m_fAbsorptionMidLow;   // +0xC: parameter 2
    AkReal32 m_fAbsorptionMidHigh;  // +0x10: parameter 3
    AkReal32 m_fAbsorptionHigh;     // +0x14: parameter 4
    AkReal32 m_fScattering;         // +0x18: parameter 5
};

// An object of the engine's index 12, type 23 (vtable lbl_7100E5E928, 0x38 bytes from pool 2; fn_7100A96D40 makes and
// indexes it). Its destructor is implicit (the table's D1 slot resolves to the base's fn_7100A12F60). Lead (inferred):
// the SDK's CAkAcousticTexture. The parameters are its second base (+0x18): fn_7100A96BA0 converts with a null check.
// Named after its table; the name is not the original's.
class TUnk_E5E928 : public TUnk_E5AB90, public TUnk_E5E928Params {
public:
    TUnk_E5E928();  // fn_7100A96920

    AkUInt32 fn_7100A083C0() override;  // fn_7100A96D00: 7 (the key function: the table and D0 come out here)
    AkUInt32 fn_7100A083D0() override;  // fn_7100A96D10: type 23
    void fn_7100A08420() override;      // fn_7100A96D20: index 12
    // Sets one of the six reals by its parameter number (others are ignored).
    virtual void fn_7100A96950(AkInt32 in_eParam, AkReal32 in_fValue);
    // Does nothing.
    virtual void fn_7100A969C0();

    // Makes (or finds) the object with in_id and, when it is new, copies the parameters into it; AK_Success, else
    // AK_InsufficientMemory, or 91 when the index already held the id (inferred AK_DuplicateUniqueID).
    static AKRESULT fn_7100A969E0(AkUInt32 in_id, const TUnk_E5E928Params* in_pParams);
};

// The parameters of the index-12 object with in_id, its reference count raised, or null (inferred the plug-in
// context's GetAcousticTexture; TUnk_E57D28::fn_71009D0CD0 returns it).
const TUnk_E5E928Params* fn_7100A96BA0(AkUInt32 in_id);

// unit_7100A96D40: makes an index-12 object with in_id under the entry's write lock and indexes it (pool 2, 0x38 bytes;
// grows the buckets at 80% load); sets *out_pExisted when the id was already there; null on failure.
TUnk_E5E928* fn_7100A96D40(AkIndexItem* io_pIndex, AkUInt32 in_id, bool* out_pExisted);

#endif
