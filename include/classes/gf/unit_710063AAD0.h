#ifndef CLASSES_GF_UNIT_710063AAD0_H
#define CLASSES_GF_UNIT_710063AAD0_H

#include "classes/gf/unit_7100637770.h"
#include "mm/Vec3.h"
#include "mm/mtl/FixStr.h"
#include "mm/mtl/FixedVector.h"

namespace fw { class EffectPack; }

namespace gf {

class TUnk_E3FD40;
class GF_OBJ_HANDLE;
class GfComSound;

// Switch 2 only (Mercenaries Plus): 0x200 bytes describing a projectile, constructed by fn_710063BE30 for each hit
// with a fourth id, filled by fn_710063B470 from the MP_Bullet and MP_BulletEffect rows (the comments name the
// columns it reads) and handed to the wave projectile's constructor (GfWaveBattleProjectile, unit_7100639270). No
// symbol, RTTI or donor names it (the class and field names are not the original's).
class WaveAttackHitInfo {
public:
    // fn_710063BE30: no handles (-1), everything else empty or zero, its attack part by its constructor
    WaveAttackHitInfo();

    GF_OBJ_HANDLE* m_owner;   // 0x0: the shooter's handle (its object's 0xF8)
    GF_OBJ_HANDLE* m_target;  // 0x8: Homing: the property's first target
    GfComSound* m_sound;      // 0x10: the shooter's sound component
    // 0x18: the packs of the row's "EffPack" for its "WpnType" (fn_7100560810)
    mm::mtl::FixedVector<fw::EffectPack*, 8> m_packs;
    mm::mtl::FixStr<32> m_muzzle;  // 0x60: "Muzzle" (with the attribute's suffix when the row has flag Atr)
    mm::mtl::FixStr<32> m_bullet;  // 0x84: "Bullet"
    mm::mtl::FixStr<32> m_impact;  // 0xA8: "Impact"
    bool m_gravity;                // 0xCC: MP_Bullet flag Gravity
    bool m_homing;                 // 0xCD: MP_Bullet flag Homing
    bool m_retarget;               // 0xCE: the filler sets it
    bool m_multiHit;               // 0xCF: not MP_Bullet flag OneShot
    unsigned int m_attribute;      // 0xD0: the attack's attribute
    int m_seKey;                   // 0xD4: the shooter's watcher id (GfWaveBattleObjWatcher::fn_7100556E20)
    unsigned int m_muzzleSePack;   // 0xD8: "MuzSePack"
    unsigned int m_muzzleSeSlot;   // 0xDC: "MuzSeSlot"
    unsigned int m_impactSePack;   // 0xE0: "ImpSePack"
    unsigned int m_impactSeSlot;   // 0xE4: "ImpSeSlot"
    float m_muzzleScale;           // 0xE8: "MuzzleScale" %
    float m_bulletScale;           // 0xEC: "BulletScale" %
    float m_impactScale;           // 0xF0: "ImpactScale" %
    float m_homingSensingCos;      // 0xF4: cos "HomingSensingRadian"
    float m_homingTrackingCos;     // 0xF8: cos "HomingTrackingRadian"
    float m_homingTime;            // 0xFC: "HomingTime"
    float m_lifeTime;              // 0x100: "LifeTime"
    mm::Vec3 m_position;           // 0x110: where it starts
    mm::Vec3 m_velocity;           // 0x120
    mm::Vec3 m_acceleration;       // 0x130
    GfWaveBattleAttackParam m_attack;  // 0x140: what its attack is made from (fn_71006389A0)
};

class GfComPropertyWaveEnemy;

// Switch 2 only (Mercenaries Plus): the wave battle's projectile attack functions (unit_710063AAD0). No symbol, RTTI
// or donor names them; they keep their placeholder names.

// fills info for a player's projectile attack from the MP bdat row id: the owner's sound component (0x10), the
// owner's handle (0x0), the projectile's rows and motion, and its attack part at 0x140 through
// fn_71006389A0(time, a, b, c, true, property, ...). PlayerStateAttack's and PlayerStateSpecialArtsAttack's hit
// listeners (slot 3) call it.
void fn_710063B470(float time, unsigned int id, unsigned int a, unsigned int b, unsigned int c,
                   TUnk_E3FD40* property, WaveAttackHitInfo* info);

// the same for a wave enemy's projectile attack: EnemyStateAttackUpdate's hit listener (slot 3) calls it with the
// enemy's property (not written)
void fn_710063AAF0(float time, unsigned int id, unsigned int a, unsigned int b, unsigned int c,
                   GfComPropertyWaveEnemy* property, WaveAttackHitInfo* info);

}  // namespace gf

#endif
