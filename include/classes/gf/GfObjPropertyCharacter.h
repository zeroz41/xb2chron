#ifndef CLASSES_GF_GFOBJPROPERTYCHARACTER_H
#define CLASSES_GF_GFOBJPROPERTYCHARACTER_H

#include <stddef.h>
#include <string.h>
#include "mm/mtl/Array.h"
#include "mm/mtl/Vector.h"
#include "classes/gf/GfAllocator.h"
#include "plugin/Bdat.h"

namespace gf {
// no table: the character part of a driver's, blade's or enemy's property (at their 0x88; GfObjProperty's
// m_character points at it). Its constructor is out of line in gf_obj_property (the three constructors call it).
// The member names are not the original's.
class GfObjPropertyCharacter {
public:
    // one entry per row of the BTL_Buff table (the constructor sizes m_buffs by its ID count)
    struct Buff {
        unsigned short pad_0;
        unsigned int pad_4;
    };

    // clears its fields and sizes m_buffs by the BTL_Buff table (out of line in gf_obj_property)
    GfObjPropertyCharacter();
    // empties m_buffs before its vector frees it: Switch 2's property destructors write the vector's end back to
    // its begin before the null test of the buffer (the vector's own destructor clears only a non-null one)
    ~GfObjPropertyCharacter() { m_buffs.clear(); }
    // clears what the constructor clears and every entry of m_buffs (the constructors of the three properties
    // that hold one call it again)
    void reset() {
        memset(&m_uiMaxHp, 0, offsetof(GfObjPropertyCharacter, pad_C) + sizeof(pad_C));  // m_uiMaxHp (at 0) to pad_C
        pad_28 = -1;
        for (Buff* it = m_buffs.begin(); it != m_buffs.end(); ++it) {
            it->pad_0 = 0;
            it->pad_4 = 0;
        }
    }

    // 0x0..0xE: cleared (as one 14-byte block) by the constructor and reset
    // the HP the UI shows (GfGameUtil::getMaxHpForUi / getNowHpForUi read them); the names are not the original's
    unsigned int m_uiMaxHp;
    unsigned int m_uiHp;
    // added to the UI HP (GfGameUtil::getNowHpForUi) by GfMenuGfObjAdapter::update_IRA_TemporaryHp
    int m_temporaryHp;  // the name is not the original's
    unsigned char pad_C[0x2];
    // SW2 keeps them in a libc++ vector with its allocator (the constructor: begin/end/capacity at 0x10..0x20, the
    // allocator at 0x28, std::vector::reserve's length check), 8 more than SW1's Array: every later field is 8 higher
    mm::mtl::Vector<Buff> m_buffs;  // 0x10
    long pad_28;  // -1 from the constructor and reset
    // false from the constructor; GfObjUtil::isBattle, GfMenuObjUtil::isInBattle and GfMenuGfObjAdapter::update_Battle
    // answer it (the name is not the original's)
    bool m_inBattle;
};
}  // namespace gf

#endif
