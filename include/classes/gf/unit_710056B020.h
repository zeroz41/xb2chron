#ifndef CLASSES_GF_UNIT_710056B020_H
#define CLASSES_GF_UNIT_710056B020_H

namespace gf { class GF_OBJ_HANDLE; }
namespace gf { class GfGameWaveBattle; }
#include "mm/mtl/Vector.h"

namespace gf {
// Switch 2 only: an object of unit_710056B020 that GfGameWaveBattle holds at 0x98 (fn_710054D6A0 returns it). Its
// first field points back at the GfGameWaveBattle; fn_710056C730 answers the handle of the mover the player controls
// in the wave battle. No symbol, RTTI or donor names it (the name is not the original's).
class GfWaveBattleMoverCtrl {
public:
    // GfGameWaveBattle's constructor makes it (0x40 bytes) and its destructor deletes it; both out of line
    // (fn_710056B7A0 / fn_710056B7E0)
    explicit GfWaveBattleMoverCtrl(GfGameWaveBattle* owner);
    ~GfWaveBattleMoverCtrl();
    // the battle's current member index (fn_7100545C60 of the battle's +0xA0 object's +0x78 one's +0x18, at most 5)
    // picks the member (fn_7100556F50) whose first field is the handle; -1 without one
    GF_OBJ_HANDLE* fn_710056C730();
    // fills ids with the ids of the battle's movers (the 0x1D8-byte placeholder in unit_710056B020; unit_71005B9C90's
    // fn_71005B9F00 and fn_710065A1E0 pass an empty vector)
    void fn_710056C7A0(mm::mtl::Vector<unsigned int>& ids);

    GfGameWaveBattle* m_owner;  // the constructor's argument (the name is not the original's)
    unsigned char pad_8[0x38];
};
}  // namespace gf

#endif
