// Switch 2 only (Mercenaries Plus): the wave battle's projectile list (GfWaveBattleProjectileList, see the header). No
// symbol, RTTI or donor names this unit.
#include "classes/gf/unit_710056CEA0.h"
#include "classes/mm/mtl/IAllocator.h"

namespace gf {

GfWaveBattleProjectileList::GfWaveBattleProjectileList(mm::mtl::IAllocator* allocator) {
    m_impl = new (allocator, 16, MM_NEW_FILE, MM_NEW_LINE) Impl(allocator);
    m_unused = 0;
}

void GfWaveBattleProjectileList::fn_710056D440(GfWaveBattleProjectileBase* projectile) {
    m_impl->fn_710056D450(projectile);
}

void GfWaveBattleProjectileList::fn_710056D590(GfWaveBattleProjectileBase* projectile) {
    m_impl->fn_710056D5A0(projectile);
}

}  // namespace gf
