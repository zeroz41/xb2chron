// Switch 2 only (Mercenaries Plus): the wave battle's projectile list (GfWaveBattleProjectileList, see the header). No
// symbol, RTTI or donor names this unit.
#include "classes/gf/unit_710056CEA0.h"
#include "classes/gf/unit_7100639270.h"
#include "classes/mm/mtl/IAllocator.h"

namespace gf {

GfWaveBattleProjectileList::GfWaveBattleProjectileList(mm::mtl::IAllocator* allocator) {
    m_impl = new (allocator, 16, MM_NEW_FILE, MM_NEW_LINE) Impl(allocator);
    m_unused = 0;
}

GfWaveBattleProjectileList::Impl::Impl(mm::mtl::IAllocator* allocator)
    : m_projectiles(mm::mtl::StlAllocator<GfWaveBattleProjectileBase*>(allocator)), m_pendingAdds(allocator),
      m_pendingRemoves(allocator), m_flags(0) {
    m_projectiles.reserve(32);
    m_pendingAdds.reserve(32);
    m_pendingRemoves.reserve(32);
}

inline void GfWaveBattleProjectileList::Impl::clear() {
    m_flags |= 1;
    for (GfWaveBattleProjectileBase* projectile : m_projectiles) {
        projectile->release();
    }
    m_flags &= ~1;
    m_projectiles.clear();
    m_pendingAdds.clear();
    m_pendingRemoves.clear();
}

GfWaveBattleProjectileList::~GfWaveBattleProjectileList() {
    if (m_impl != nullptr) {
        delete m_impl;
        m_impl = nullptr;
    }
}

GfWaveBattleProjectileList::Impl::~Impl() {
    clear();
}

void GfWaveBattleProjectileList::fn_710056D2C0() {
    m_impl->clear();
}

void GfWaveBattleProjectileList::fn_710056D440(GfWaveBattleProjectileBase* projectile) {
    m_impl->fn_710056D450(projectile);
}

void GfWaveBattleProjectileList::Impl::fn_710056D450(GfWaveBattleProjectileBase* projectile) {
    if (m_flags & 1) {
        return;
    }
    if (!(m_flags & 2)) {
        m_projectiles.insert(projectile);
        return;
    }
    m_pendingAdds.push_back(projectile);
}

void GfWaveBattleProjectileList::fn_710056D590(GfWaveBattleProjectileBase* projectile) {
    m_impl->fn_710056D5A0(projectile);
}

void GfWaveBattleProjectileList::Impl::fn_710056D5A0(GfWaveBattleProjectileBase* projectile) {
    if (m_flags & 1) {
        return;
    }
    if (!(m_flags & 2)) {
        ProjectileSet::iterator it = m_projectiles.find(projectile);
        if (it != m_projectiles.end()) {
            m_projectiles.erase(it);
            projectile->release();
        }
        return;
    }
    m_pendingRemoves.push_back(projectile);
}

}  // namespace gf
