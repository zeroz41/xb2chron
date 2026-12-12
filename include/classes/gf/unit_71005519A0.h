#ifndef CLASSES_GF_UNIT_71005519A0_H
#define CLASSES_GF_UNIT_71005519A0_H

#include "classes/mm/mtl/IAllocator.h"
#include "mm/mtl/Vector.h"

namespace gf {
// Switch 2 only: the 0x18-byte block of six base values the effect work's constructor copies into m_base
// (GfWaveBattleEffectWorks::fn_71005533C0 takes it; the name is not the original's)
struct WaveEffectParam {
    int m_base[6];
};

// Switch 2 only (Mercenaries Plus): 0x100 bytes, no table: what fn_71005533E0 (unit_7100551F90, through
// fn_71005533C0) news on its allocator and keeps by id (constructor fn_7100550C00, unit_710054ECC0: the allocator,
// six base values copied from a parameter block, seven vectors on that allocator with room for eight each). A wave
// party member's property keeps it (TUnk_E3FD40::m_effectWork); the party's shared gauge sums every member's first
// value (fn_71005BBFD0). No symbol, RTTI or donor names it (the class and field names are not the original's).
class WaveEffectWork {
public:
    // one modifier in a list: its amount counts while it is on (the names are not the original's)
    struct Modifier {
        int m_amount;
        bool m_on;
    };

    // fn_7100550C00 (unit_710054ECC0): the allocator, the six base values from param, seven lists with room for eight
    // each; GfWaveBattleEffectWorks::fn_71005533E0 news it
    WaveEffectWork(mm::mtl::IAllocator* allocator, const WaveEffectParam& param);
    // fn_7100550FA0 (unit_710054ECC0): deletes the modifiers of the seven lists (GfWaveBattleEffectWorks::fn_7100552600
    // deletes the works)
    ~WaveEffectWork();
    // fn_71005511F0 (unit_710054ECC0): news a modifier of a bond row's type, value and coefficient into its list and
    // returns it (GfWaveBattleEffectWorks::fn_71005533E0 files it under the bond's blades)
    Modifier* fn_71005511F0(unsigned char type, unsigned short value, float coefficient);

    // a base value plus the amounts of the modifiers of its list that are on
    int fn_71005519A0() const;
    int fn_7100551A00() const;
    int fn_7100551A60() const;
    int fn_7100551AC0() const;
    int fn_7100551B20() const;
    int fn_7100551B80() const;
    // the amounts of the modifiers of a list that are on (each sum reads its base value first)
    static int total(const mm::mtl::Vector<Modifier*>& modifiers) {
        int sum = 0;
        for (const Modifier* modifier : modifiers) {
            if (modifier->m_on) {
                sum += modifier->m_amount;
            }
        }
        return sum;
    }
    // whether any modifier of the seven lists is on (fn_7100553B80 asks it)
    bool fn_7100551BE0() const;

    mm::mtl::IAllocator* m_allocator;  // 0x0: the constructor's allocator
    int m_base[6];  // 0x8: the constructor copies them from its parameter block
    mm::mtl::Vector<Modifier*> m_modifiers[7];  // 0x20: one list per base value, and a seventh
};
}  // namespace gf

#endif
