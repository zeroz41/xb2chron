#ifndef CLASSES_GF_UNIT_710056CEA0_H
#define CLASSES_GF_UNIT_710056CEA0_H

namespace mm { namespace mtl { class IAllocator; } }

namespace gf {

class GfWaveBattleProjectileBase;

// Switch 2 only (Mercenaries Plus): the wave battle's live projectiles, GfWaveBattleParty's 0x68 (unit_710056CEA0).
// It holds its set (0x80 bytes: an unordered set of the objects, the adds and removes made while it walks it, and its
// walking flags at 0x78) through a pointer. No symbol, RTTI or donor names it (the names are not the original's).
class GfWaveBattleProjectileList {
public:
    // the set, made on allocator: 0x80 bytes (an unordered set of the objects, the adds and removes made while it
    // walks it, and its walking flags at 0x78; not laid out yet)
    class Impl {
    public:
        explicit Impl(mm::mtl::IAllocator* allocator);  // fn_710056CF00 (not written)
        void fn_710056D450(GfWaveBattleProjectileBase* projectile);  // adds (not written)
        void fn_710056D5A0(GfWaveBattleProjectileBase* projectile);  // removes (not written)

        unsigned char pad_0[0x80];
    };

    // news the set on allocator
    explicit GfWaveBattleProjectileList(mm::mtl::IAllocator* allocator);
    // adds projectile (its set's fn_710056D450; while the set is walked, the add waits); the projectile's
    // constructor calls it
    void fn_710056D440(GfWaveBattleProjectileBase* projectile);
    // removes projectile (its set's fn_710056D5A0); the projectile's destructor and its last state call it
    void fn_710056D590(GfWaveBattleProjectileBase* projectile);

    Impl* m_impl;           // 0x0
    unsigned int m_unused;  // 0x8: the constructor clears it
};

}  // namespace gf

#endif
