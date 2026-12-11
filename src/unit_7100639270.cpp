// Switch 2 only (Mercenaries Plus): the wave battle's projectile (GfWaveBattleProjectile, see the header). No symbol,
// RTTI or donor names this unit.
#include "gf/FileStaticVec3.h"  // Switch 2: this unit constructs its two constants (its only static initializer)
#include "classes/gf/unit_7100639270.h"
#include "classes/gf/unit_710056CEA0.h"
#include "classes/gf/unit_7100638130.h"
#include "classes/gf/GfAllocator.h"
#include "classes/fw/EffectManager.h"
#include "classes/fw/EffectPack.h"
#include "gf/GfObjUtil.h"

namespace gf {

GfWaveBattleProjectile::GfWaveBattleProjectile(const WaveAttackHitInfo& info,
                                               mm::mtl::IntrusivePtr<GfWaveBattleProjectileRef> ref)
    : m_ref(ref),
      m_attack(nullptr),
      m_sound(info.m_sound),
      m_owner(info.m_owner),
      m_target(info.m_target),
      m_muzzle(info.m_muzzle),
      m_bullet(info.m_bullet),
      m_impact(info.m_impact),
      m_state(STATE_START),
      m_homing(info.m_homing),
      m_retarget(info.m_retarget),
      m_stopped(false),
      m_multiHit(info.m_multiHit),
      m_attribute(info.m_attribute),
      m_seKey(info.m_seKey),
      m_muzzleSePack(info.m_muzzleSePack),
      m_muzzleSeSlot(info.m_muzzleSeSlot),
      m_impactSePack(info.m_impactSePack),
      m_impactSeSlot(info.m_impactSeSlot),
      m_muzzleScale(info.m_muzzleScale),
      m_bulletScale(info.m_bulletScale),
      m_impactScale(info.m_impactScale),
      m_homingSensingCos(info.m_homingSensingCos),
      m_homingTrackingCos(info.m_homingTrackingCos),
      m_muzzleEffect(0),
      m_bulletEffect(0),
      m_impactEffect(0),
      m_packs(info.m_packs),
      m_hitIds(mm::mtl::StlAllocator<unsigned int>(getAllocator(ALLOCATOR(0)))),
      m_start(info.m_position),
      m_position(info.m_position),
      m_velocity(info.m_velocity),
      m_acceleration(info.m_acceleration) {
    m_ref->m_projectile = this;
    if (info.m_gravity == true) {
        m_acceleration += mm::Vec3(0.0f, -9.81f, 0.0f);
    }
    m_homingTimer.m_duration = info.m_homingTime;
    m_lifeTimer.m_duration = info.m_lifeTime;
    m_flags |= 1;
    m_attack = fn_7100638130(info.m_attack);
    m_attack->m_listener = this;
    GfGameWaveBattle::sys()->fn_710054D590()->m_projectiles->fn_710056D440(this);
}

GfWaveBattleProjectile::~GfWaveBattleProjectile() {
    m_ref->m_projectile = nullptr;
    m_flags &= ~1;
    fn_71006381F0(m_attack);
    GfGameWaveBattle::sys()->fn_710054D590()->m_projectiles->fn_710056D590(this);
}

unsigned int GfWaveBattleProjectile::fn_71005A8CE0() const { return 0; }

}  // namespace gf
