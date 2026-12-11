#ifndef CLASSES_GF_UNIT_7100637770_H
#define CLASSES_GF_UNIT_7100637770_H

#include "classes/gf/unit_7100541770.h"
#include "classes/gf/unit_71005A7230.h"

namespace mm { class Quat; class Vec3; }

namespace gf {

class GF_OBJ_HANDLE;
class GfWaveBattleHitShape;

// Switch 2 only (Mercenaries Plus): what an attack is made from (fn_7100638130 makes a GfWaveBattleAttackRepeat for
// kind 1, a GfWaveBattleAttackOnce for kind 0; the wave projectile of unit_7100639270 hands it its parameters). No
// symbol, RTTI or donor names it (the names are not the original's).
// The fields up to 0x6B become the attack's hit record (fn_7100637890 copies them); fn_7100638230 (enemy, MP_En_Skill)
// and fn_71006389A0 (player, MP_Bl_Skill) fill them from the columns named below.
struct GfWaveBattleAttackParam {
    // fn_71006391E0: zero up to 0x6F, m_owner 1, m_shapeKind 0 (the shape's parameters are left as they are)
    GfWaveBattleAttackParam();

    mm::Vec3 m_cameraShake;           // 0x0: "CameraShakeMagunitudeX/Y/Z"
    GF_OBJ_HANDLE* m_attacker;        // 0x10: the attacker's handle (its object's m_handle)
    unsigned int m_hitEffect;         // 0x18: "HitEff"
    unsigned int m_skillId;           // 0x1C: the MP skill row
    unsigned int m_arts;              // 0x20: enemy only: its CHR_EnParam "ArtsNum<n>" for the arts in use
    int m_attackPower;                // 0x24: "AttackPower" + "AttackRatio" x the attacker's power
    int m_downPower;                  // 0x28: player only: "DownPower" + "DownRatio" x power
    unsigned int m_feverGaugeValue;   // 0x2C: player only: "FeverGaugeValue"
    int m_hatePower;                  // 0x30: player only: "HatePower" + "HateRatio" x power
    unsigned int m_roleSkillValue;    // 0x34: player only: "RoleSkillValue"
    unsigned int m_spSkillValue;      // 0x38: player only: "SPSkillValue"
    unsigned int m_spSkillValueFever; // 0x3C: player only: "SPSkillValueByFeverTime"
    float m_effectRate;               // 0x40: player only: its effect work's sixth sum / 100, clamped to 0..1
    float m_hitStopDuration;          // 0x44: "HitStopDuration"
    float m_knockBackDistance;        // 0x48: "KnockBackDistance"
    float m_knockBackDuration;        // 0x4C: "KnockBackDuration"
    float m_blowAwayDuration;         // 0x50: enemy: "BlowAwayDuration" (player: 0)
    float m_cameraShakeDuration;      // 0x54: "CameraShakeDuration"
    float m_cameraShakeInterval;      // 0x58: "CameraShakeInterval"
    float m_falloff;                  // 0x5C: fn_7100560600 of the attacker's rate
    unsigned char m_side;             // 0x60: 0 enemy; player 1, 2 with its pad slot enabled
    unsigned char m_attr;             // 0x61: the attack's element
    unsigned char m_hitType;          // 0x62: player only: "HitType"
    unsigned char m_role;             // 0x63: player only: its chara data's role
    unsigned char m_hitKind;          // 0x64: what the caller passes
    unsigned char m_artsKind;         // 0x65: player only: 4 SP skill, 5 its final blow, else by the caller
    bool m_fromBullet;                // 0x66: what the caller passes (true for a projectile's attack)
    bool m_attachElementalBall;       // 0x67: player only: flag AttachElementalBall
    bool m_finalBlow;                 // 0x68: player only: flag FinalBlowOfSPSkill
    bool m_hasBullet;                 // 0x69: "BulletID" is not 0
    bool m_spSkill;                   // 0x6A: player only: flag SPSkill
    bool m_useStrengthPower;          // 0x6B: flag UseStrengthPower
    int m_kind;           // 0x6C: 0 once, 1 repeated
    float m_duration;     // 0x70: GfWaveBattleAttackRepeat: how long it lasts
    float m_interval;     // 0x74: GfWaveBattleAttackRepeat: how often it hits again
    float m_startTime;    // 0x78: GfWaveBattleAttackRepeat: its starting time
    int m_owner;          // 0x7C: the shape's owner
    int m_shapeKind;      // 0x80: 0 box, 1 capsule, 2 sphere (GfWaveBattleHitShape slot 2)
    // 0x90: the shape's parameters, by m_shapeKind
    union {
        GfWaveBattleHitBoxParam m_box;
        GfWaveBattleHitCapsuleParam m_capsule;
        GfWaveBattleHitSphereParam m_sphere;
    };
};

// Switch 2 only (Mercenaries Plus): the primary base of the attacks (slots 0/1 only; the attack table's live set
// holds the attacks by it, fn_710054FA30 takes the object unadjusted). No symbol, RTTI or donor names it (the name
// is not the original's).
class GfWaveBattleAttackBase {
public:
    virtual ~GfWaveBattleAttackBase() {}
};

// Switch 2 only (Mercenaries Plus): an attack of the wave battle (abstract, table lbl_7100E44490, IWaveHitListener at
// 0x8): a hit shape in the party's hit world (box, capsule or sphere by the parameters) whose m_user is the attack,
// and a hit record in GfWaveBattleAttackTable under m_id; the player who is hit asks the attack's id (slot 2 of the
// listener) and reads the record. Constructor fn_71006379B0, destructor fn_7100637BE0. No symbol, RTTI or donor names
// it (the class and field names are not the original's).
class GfWaveBattleAttack : public GfWaveBattleAttackBase, public IWaveHitListener {
public:
    // makes the shape and the hit record, sets the shape's owner and user, registers with the attack table
    // (fn_71006379B0, not written: the record's fields are not known yet)
    explicit GfWaveBattleAttack(const GfWaveBattleAttackParam& param);
    // lets the shape go from the hit world, deletes the record and unregisters
    ~GfWaveBattleAttack() override;
    // slot 2 (the listener's slot 3): passes a hit on to m_listener, when there is one
    void fn_71005A8D00(GfWaveBattleHitShape* shape, GfWaveBattleHitShape* other) override;
    // slot 3 (the listener's slot 2): m_id
    unsigned int fn_71005A8CE0() const override;
    // slot 4: steps the attack (GfWaveBattleAttackRepeat fn_7100637FF0; GfWaveBattleAttackOnce's is empty)
    virtual void fn_7100637FF0(float dt) = 0;

    // moves the shape (its slot 3; the wave projectile's fn_710063A790 calls it)
    void fn_7100637CF0(const mm::Vec3& position, const mm::Quat& rotation);
    // gives the hit record a new id: copies it, deletes it and makes a new one with the copy, so that what it hit
    // already is hit again (fn_7100637D40, not written: the record's fields are not known yet)
    void fn_7100637D40();

    GfWaveBattleHitShape* m_shape;   // 0x10
    IWaveHitListener* m_listener;    // 0x18: where hits are passed on (the wave projectile sets itself)
    unsigned int m_id;               // 0x20: the hit record's id
};

// Switch 2 only (Mercenaries Plus): 0x38 bytes, table lbl_7100E444F8, constructor fn_7100637F00: an attack that hits
// again every m_interval while m_remaining lasts. No symbol, RTTI or donor names it (the name is not the
// original's).
class GfWaveBattleAttackRepeat : public GfWaveBattleAttack {
public:
    explicit GfWaveBattleAttackRepeat(const GfWaveBattleAttackParam& param);
    ~GfWaveBattleAttackRepeat() override;
    void fn_7100637FF0(float dt) override;

    // (the field names are not the original's)
    float m_time;       // 0x24: time since the last hit record
    float m_remaining;  // 0x28
    float m_interval;   // 0x2C
    bool m_first;       // 0x30: the first step does not add its time
};

// Switch 2 only (Mercenaries Plus): 0x28 bytes, table lbl_7100E44560, constructor fn_7100638050: an attack that hits
// once. No symbol, RTTI or donor names it (the name is not the original's).
class GfWaveBattleAttackOnce : public GfWaveBattleAttack {
public:
    explicit GfWaveBattleAttackOnce(const GfWaveBattleAttackParam& param);
    ~GfWaveBattleAttackOnce() override;
    void fn_7100637FF0(float dt) override;
};

}  // namespace gf

#endif
