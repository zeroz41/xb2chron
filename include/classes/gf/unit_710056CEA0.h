#ifndef CLASSES_GF_UNIT_710056CEA0_H
#define CLASSES_GF_UNIT_710056CEA0_H

#include <unordered_set>

#include "mm/mtl/StlAllocator.h"
#include "mm/mtl/Vector.h"

namespace mm { namespace mtl { class IAllocator; } }
namespace fw { class UpdateInfo; }

namespace gf {

class GfWaveBattleProjectileBase;

// Switch 2 only (Mercenaries Plus): the wave battle's live projectiles, GfWaveBattleParty's 0x68 (unit_710056CEA0).
// It holds its set (0x80 bytes) through a pointer. No symbol, RTTI or donor names it (the names are not the
// original's). The set is built as GfWaveBattleHitShapeSet (unit_71005439D0) without its allocator field.
class GfWaveBattleProjectileList {
public:
    // the set, made on allocator (0x80 bytes): the projectiles, the adds and removes made while it is walked
    class Impl {
    public:
        typedef std::unordered_set<GfWaveBattleProjectileBase*, std::hash<GfWaveBattleProjectileBase*>,
                                   std::equal_to<GfWaveBattleProjectileBase*>,
                                   mm::mtl::StlAllocator<GfWaveBattleProjectileBase*> >
            ProjectileSet;

        // reserves 32 in the set and both queues (fn_710056CF00)
        explicit Impl(mm::mtl::IAllocator* allocator);
        // deletes the live projectiles (fn_710056D0A0)
        ~Impl();
        // adds projectile, or queues it while adds are deferred; nothing while the set is walked
        void fn_710056D450(GfWaveBattleProjectileBase* projectile);
        // removes projectile and deletes it when it lives, or queues it while removes are deferred; nothing while
        // the set is walked
        void fn_710056D5A0(GfWaveBattleProjectileBase* projectile);
        // deletes the live projectiles and empties the set and both queues (inline, defined in unit_710056CEA0.cpp: the destructor
        // and fn_710056D2C0; the name is not the original's)
        inline void clear();
        // updates each projectile (adds and removes are queued meanwhile), then applies the queued removes (deleting
        // each) and adds (code in unit_710056D720)
        void fn_710056D740(const ::fw::UpdateInfo& info);

        ProjectileSet m_projectiles;                                    // 0x0
        mm::mtl::Vector<GfWaveBattleProjectileBase*> m_pendingAdds;     // 0x38
        mm::mtl::Vector<GfWaveBattleProjectileBase*> m_pendingRemoves;  // 0x58
        // bit 0: walking m_projectiles (no projectile is added or removed); bit 1: adds and removes are queued
        unsigned int m_flags;  // 0x78
    };

    // news the set on allocator
    explicit GfWaveBattleProjectileList(mm::mtl::IAllocator* allocator);
    // deletes the set (fn_710056D050; GfWaveBattleParty's destructor calls it before deleting the 0x10 bytes)
    ~GfWaveBattleProjectileList();
    // adds projectile (its set's fn_710056D450; while the set is walked, the add waits); the projectile's
    // constructor calls it
    void fn_710056D440(GfWaveBattleProjectileBase* projectile);
    // removes projectile (its set's fn_710056D5A0); the projectile's destructor and its last state call it
    void fn_710056D590(GfWaveBattleProjectileBase* projectile);
    // deletes the live projectiles and empties the set (GfWaveBattleParty::fn_7100556CD0 tail-calls it)
    void fn_710056D2C0();
    // m_impl's fn_710056D740 with the frame's info (the end-wave and exec-battle states' steps call it; code in
    // unit_710056D720)
    void fn_710056D720(const ::fw::UpdateInfo& info);

    Impl* m_impl;           // 0x0
    unsigned int m_unused;  // 0x8: the constructor clears it
};

}  // namespace gf

#endif
