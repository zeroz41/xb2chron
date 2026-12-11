// Switch 2 only (Mercenaries Plus): the wave battle's attack functions (see the header; fn_71006389A0 and the
// GfWaveBattleAttackParam constructor fn_71006391E0 are not written). No symbol, RTTI or donor names this unit.
#include "gf/FileStaticVec3.h"  // Switch 2: this unit constructs its two constants (its only static initializer)
#include "classes/gf/unit_7100638130.h"
#include "classes/gf/GfAllocator.h"

namespace gf {

GfWaveBattleAttack* fn_7100638130(const GfWaveBattleAttackParam& param) {
    switch (param.m_kind) {
    case 1:
        return new (getAllocator(ALLOCATOR(0)), GF_NEW_FILE, GF_NEW_LINE, 8) GfWaveBattleAttackRepeat(param);
    case 0:
        return new (getAllocator(ALLOCATOR(0)), GF_NEW_FILE, GF_NEW_LINE, 8) GfWaveBattleAttackOnce(param);
    }
    return nullptr;
}

void fn_71006381F0(GfWaveBattleAttack*& attack) {
    if (attack != nullptr) {
        delete attack;
        attack = nullptr;
    }
}

}  // namespace gf
