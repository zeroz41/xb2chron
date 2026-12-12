#ifndef CLASSES_GF_UNIT_7100639270_H
#define CLASSES_GF_UNIT_7100639270_H

#include "classes/gf/unit_710054C580.h"
#include "classes/gf/unit_7100637770.h"
#include "classes/gf/unit_710063AAD0.h"
#include "classes/fw/EffectManager.h"
#include "classes/mm/mtl/ReferenceObject.h"
#include "fw/UpdateInfo.h"
#include "mm/Vec3.h"
#include "mm/mtl/FixStr.h"
#include "mm/mtl/FixedVector.h"
#include "mm/mtl/IntrusivePtr.h"
#include "mm/mtl/StlAllocator.h"
#include <unordered_set>

namespace effect { struct SendParam; }
namespace fw { class EffectPack; }
namespace mm { class Mat44; }

namespace gf {

class GfWaveBattleProjectile;

// Switch 2 only (Mercenaries Plus): what the wave battle's projectile list holds (slots 0/1, update at slot 2, and its
// live flag). No symbol, RTTI or donor names it (the name is not the original's).
class GfWaveBattleProjectileBase {
public:
    GfWaveBattleProjectileBase() : m_flags(0) {}
    virtual ~GfWaveBattleProjectileBase() {}
    // slot 2: one step (reads the info's m_deltaTime)
    virtual void update(const fw::UpdateInfo& info) = 0;

    // deletes it when it lives (inline: the projectile list's clear and remove call slot 1 with no null check, as
    // `delete this` does; the name is not the original's)
    void release() {
        if (m_flags & 1) {
            delete this;
        }
    }

    // 0x8: bit 0 set while it lives (the list deletes the live ones when the party is cleaned up)
    unsigned int m_flags;
};

// Switch 2 only (Mercenaries Plus): 0x18 bytes, table lbl_7100E3EE40 (its destructor is ReferenceObject's): the
// counted link between the projectile event (fn_71005AC100 news one and keeps it) and its projectile, which clears it
// when it goes. No symbol, RTTI or donor names it (the name is not the original's).
class GfWaveBattleProjectileRef : public mm::mtl::ReferenceObject {
public:
    GfWaveBattleProjectileRef() : m_projectile(nullptr) {}

    // fn_710063AAD0: sets the projectile's m_stopped when it still has one (the projectile events'
    // fn_71005ABFC0/AC060/AC100 call it with false)
    void fn_710063AAD0(bool stopped);

    GfWaveBattleProjectile* m_projectile;  // 0x10
};

// Switch 2 only (Mercenaries Plus): 0x1E0 bytes, table lbl_7100E445C8 (IWaveHitListener at 0x10), constructor
// fn_7100639270: a shot of the wave battle made from a WaveAttackHitInfo (fn_71005AC100): it flies (velocity,
// acceleration, gravity, homing), shows its muzzle, bullet and impact effects and plays their sounds, and carries an
// attack (GfWaveBattleAttack) whose hits it is told of. No symbol, RTTI or donor names it (the class, member and field
// names are not the original's).
class GfWaveBattleProjectile : public GfWaveBattleProjectileBase, public IWaveHitListener {
public:
    // its states (m_state)
    enum {
        STATE_NONE = 0,     // removed from the list
        STATE_START = 1,    // the muzzle (fn_7100639960)
        STATE_FLY = 2,      // flying until the life timer ends or a hit ends it
        STATE_IMPACT = 3,   // the impact (fn_710063A410)
        STATE_FADE = 4,     // until the impact effect ends
        STATE_REMOVE = 5,   // until the faded effects end
    };

    GfWaveBattleProjectile(const WaveAttackHitInfo& info, mm::mtl::IntrusivePtr<GfWaveBattleProjectileRef> ref);
    ~GfWaveBattleProjectile() override;
    void update(const fw::UpdateInfo& info) override;  // slot 2: fn_7100639680
    // slot 3 (the listener's slot 2): 0
    unsigned int fn_71005A8CE0() const override;
    // slot 4 (the listener's slot 3): its attack hit something: the first hit of each attack id plays the impact
    // sound, and ends the flight unless it hits many
    void fn_71005A8D00(GfWaveBattleHitShape* shape, GfWaveBattleHitShape* other) override;

    // starts: the muzzle and bullet effects at its place, facing its velocity (not written)
    void fn_7100639960();
    // homing: turns its velocity toward its target, or looks for one (not written)
    void fn_7100639B40(float dt);
    // moves the bullet effect (not written)
    void fn_710063A270();
    // the impact effect, and its attack is deleted (not written)
    void fn_710063A410();
    // moves its attack's shape to its place, turned as the matrix (not written)
    void fn_710063A790(const mm::Mat44& matrix);
    // makes the effect name from its packs (the plain one when it has none; false when its owner is gone or no pack
    // has it) with param, and stores its handle in handle when given
    bool fn_710063A9A0(const char* name, const effect::SendParam* param, unsigned int* handle);
    // fades the effect out, when there is one, and keeps its handle in m_fadingEffects (inline: update does so four
    // times; the name is not the original's)
    void fadeOutEffect(unsigned int& effect) {
        unsigned int handle = effect;
        if (handle != 0) {
            fw::EffectManager::sys()->fadeOutDead(handle);
            effect = 0;
            m_fadingEffects.push_back(handle);
        }
    }

    mm::mtl::IntrusivePtr<GfWaveBattleProjectileRef> m_ref;  // 0x18: points back here while it lives
    GfWaveBattleAttack* m_attack;                            // 0x20
    GfComSound* m_sound;                                     // 0x28
    GF_OBJ_HANDLE* m_owner;                                  // 0x30
    GF_OBJ_HANDLE* m_target;                                 // 0x38: homing's
    mm::mtl::FixStr<32> m_muzzle;                            // 0x40: effect names
    mm::mtl::FixStr<32> m_bullet;                            // 0x64
    mm::mtl::FixStr<32> m_impact;                            // 0x88
    GfWaveBattleStateData m_homingTimer;                     // 0xAC: "HomingTime"
    GfWaveBattleStateData m_lifeTimer;                       // 0xB8: "LifeTime"
    unsigned char m_state;                                   // 0xC4
    bool m_homing;                                           // 0xC5
    bool m_retarget;                                         // 0xC6: homing may look for a new target
    bool m_stopped;                                          // 0xC7: update does nothing (the constructor clears it)
    bool m_multiHit;                                         // 0xC8: a hit does not end it
    unsigned int m_attribute;                                // 0xCC
    int m_seKey;                                             // 0xD0: the impact sound's key
    unsigned int m_muzzleSePack;                             // 0xD4
    unsigned int m_muzzleSeSlot;                             // 0xD8
    unsigned int m_impactSePack;                             // 0xDC
    unsigned int m_impactSeSlot;                             // 0xE0
    float m_muzzleScale;                                     // 0xE4
    float m_bulletScale;                                     // 0xE8
    float m_impactScale;                                     // 0xEC
    float m_homingSensingCos;                                // 0xF0
    float m_homingTrackingCos;                               // 0xF4
    unsigned int m_muzzleEffect;                             // 0xF8: effect handles
    unsigned int m_bulletEffect;                             // 0xFC
    unsigned int m_impactEffect;                             // 0x100
    mm::mtl::FixedVector<unsigned int, 2> m_fadingEffects;   // 0x108: faded out, waited for before removal
    mm::mtl::FixedVector<fw::EffectPack*, 8> m_packs;        // 0x118
    // 0x160: the attack ids it was hit by (libc++ __hash_table, on ALLOCATOR(0))
    std::unordered_set<unsigned int, std::hash<unsigned int>, std::equal_to<unsigned int>,
                       mm::mtl::StlAllocator<unsigned int> >
        m_hitIds;
    mm::Vec3 m_start;         // 0x1A0
    mm::Vec3 m_position;      // 0x1B0
    mm::Vec3 m_velocity;      // 0x1C0
    mm::Vec3 m_acceleration;  // 0x1D0
};

}  // namespace gf

#endif
