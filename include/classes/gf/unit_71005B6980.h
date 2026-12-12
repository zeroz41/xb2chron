#ifndef CLASSES_GF_UNIT_71005B6980_H
#define CLASSES_GF_UNIT_71005B6980_H

#include "mm/Vec3.h"
#include "mm/Quat.h"
#include "mm/Mat44.h"
#include "mm/mtl/RTTI.h"
#include "mm/mtl/IntrusivePtr.h"
#include "mm/mtl/StlAllocator.h"
#include <unordered_set>
#include "classes/gf/GfComProperty.h"
#include "classes/gf/unit_710054C580.h"
#include "classes/gf/unit_71005BF9A0.h"
#include "classes/gf/unit_71005BA290.h"

namespace fw { class ReferenceFrame; class Transform; class UpdateInfo; }
namespace gf { class GfComTransform; }
namespace navi { class NvmshAcObj; }
// (the names below are not the original's) the chara data fn_710055ED80/fn_710055EE80 (unit_710055DF00) find for
// the object's handle; the attribute-change work (polymorphic: the property deletes it through slot 1; its code is
// unit_71005BF090's: "ChangeAtr", "cmn_000_025") and the combo-ball work (0x30 bytes, destructor fn_71005BD740;
// EffectManager::destroyComboBall) the property keeps by pointer. No symbol or donor names them.
namespace gf { class WaveChrData; class WaveAttrChange; class WaveComboBalls; }

namespace gf {
// Switch 2 only: a tableless 0x14-byte member of the wave-battle enemy property (0xC4); its code is unit_71005B5DC0's
// (constructor fn_71005B6810 zeroes it, destructor fn_71005B6820 does nothing, fn_71005B6830 sets it from the
// enemy's "BodyTrunk" and MP "Value" row 20). No symbol or donor names it (the names are not the original's).
class WaveTrunkGauge {
public:
    WaveTrunkGauge();   // fn_71005B6810
    ~WaveTrunkGauge();  // fn_71005B6820 (does nothing)
    // sets it up from the enemy's "BodyTrunk" (its CHR_En_MP row) and MP "Value" row 20, not broken
    void fn_71005B6830(unsigned short enemy);
    // while broken, m_value grows by the frame's time step up to m_rate; once there it is whole again (fn_71005A4E60)
    void fn_71005B68B0(const fw::UpdateInfo& info);
    // takes damage off m_last while not broken; at 0 it breaks (fn_71005A5B70)
    void fn_71005B6900(int damage);

    int m_max;  // 0x0: the enemy's "BodyTrunk" (signed: GfComPropertyWaveEnemy::fn_71005B88F0 converts it with scvtf)
    int m_last;          // 0x4: what is left of m_max (signed: fn_71005B6900 tests it <= 0)
    float m_value;       // 0x8: the time broken (fn_71005B68B0 adds time steps); 1 - m_value / m_rate is the
                         // property's kind-1 gauge
    float m_rate;        // 0xC: MP "Value" row 20, how long it stays broken
    bool m_broken;       // 0x10: cleared by fn_71005B6830
};

// Switch 2 only: a tableless member of the wave-battle enemy property (0xE0): a vertical hop under gravity. Its
// constructor (fn_71005B6930, unit_71005B5DC0) zeroes it with a gravity of -9.81; its destructor (fn_71005B6970)
// does nothing. No symbol or donor names it (the names are not the original's).
class WaveHop {
public:
    WaveHop();   // fn_71005B6930
    ~WaveHop();  // fn_71005B6970 (does nothing)
    // one step of dt: the height under gravity; on reaching the ground it bounces back at -0.38 of its speed, and it
    // stops once the time to the next top is under dt; m_offset.y is the height over the ground
    void fn_71005B6980(float dt);
    // starts a hop at speed from the ground
    void fn_71005B6A30(float speed);
    // the ground moves to ground; a hop in progress is carried up with it
    void fn_71005B6A60(float ground);

    mm::Vec3 m_offset;   // 0x0: y is the height over the ground
    float m_height;      // 0x10
    float m_speed;       // 0x14
    float m_gravity;     // 0x18: -9.81 from the constructor
    float m_time;        // 0x1C: since the hop started
    float m_topTime;     // 0x20: the time to the top from the last start or bounce
    float m_ground;      // 0x24
    bool m_pastTop;      // 0x28: m_topTime <= m_time
    bool m_landed;       // 0x29: the height reached the ground
    bool m_paused;       // 0x2A: the enemy property sets it while bit 0x20 or 0x40 of its m_flags is set
    bool m_active;       // 0x2B
};

// Switch 2 only: one of the wave-battle enemy property's 15 per-act entries (0x30 bytes; m_actIndex picks one) (the
// names are not the original's).
struct WaveActParam {
    unsigned int m_id = 0;        // 0x0
    float m_value = 0.0f;         // 0x4: what fn_71005B89C0 hands out
    mm::Vec3 m_offsetA = mm::Vec3::zero;  // 0x10: what fn_71005B89E0 hands out
    mm::Vec3 m_offsetB = mm::Vec3::zero;  // 0x20: what fn_71005B8A00 hands out
};

// Switch 2 only: the wave-battle enemy property's 15 per-act entries (0x2D0 bytes, 0x1C0). Its constructor is implicit:
// the property value-initializes it (a zero fill, then fn_71005B6C00, out of line, a call the property's constructor
// makes: a bare array member would be built in place) (the name is not the original's).
struct WaveActParamTable {
    WaveActParam m_entries[15];
};

// Switch 2 only: one of the wave-battle enemy property's three countdowns at 0x490, with an element in the countdown's
// tail padding (stride 0xC; the property's code tests and clears it) (the name is not the original's).
struct WaveFlaggedCountdown : public GfWaveBattleStateData {
    unsigned char m_attr = 0;  // 0xB: the element fn_71005B9200 starts it for
};

// Switch 2 only: a tableless 0x40-byte member of the wave-battle enemy property (0x510): 16 arts and their "ActNo"
// (bdat 6). Its code is unit_71005BF090's (constructor fn_71005BF090 zeroes it, destructor fn_71005BF0B0 does
// nothing, fn_71005BF0C0 fills it from 16 arts ids). No symbol or donor names it (the names are not the original's).
class WaveEnemyArts {
public:
    WaveEnemyArts();   // fn_71005BF090
    ~WaveEnemyArts();  // fn_71005BF0B0 (does nothing)

    struct Entry {
        // hands itself back (an empty function its callers keep the result of)
        Entry& fn_71005BF3C0();

        unsigned short m_id;     // 0x0
        unsigned char m_actNo;   // 0x2: "ActNo" of the arts row
    };
    // entry index (no bounds check)
    Entry& fn_71005BF3B0(int index);
    // fills the entries from 16 arts ids (bdat 6 "ActNo" of each; a 0 id leaves its entry)
    void fn_71005BF0C0(const unsigned short* ids);

    Entry m_entries[16];
};

// Switch 2 only: a property component (0x550 bytes, table lbl_7100E3FCD0, m_rtti lbl_71011B2A30 naming
// GfComProperty's as its base) that GfObjFactory's enemy builders (fn_7100616700, fn_7100617E70: GfObjSetupEnemy)
// register in the property slot of every wave-battle enemy: it keeps the enemy's chara data (MP bdat), hit points,
// hop, trunk gauge, arts and effects. Switch 2 keeps no class names (its m_rtti names ""), and no symbol or donor names
// it (the name is not the original's).
class GfComPropertyWaveEnemy : public ::gf::GfComProperty {
public:
    GfComPropertyWaveEnemy();
    virtual const mm::mtl::RTTI* getRTTI() const { return &m_rtti; }  // slot 0
    virtual ~GfComPropertyWaveEnemy();  // slot 1
    // shows or hides the object (GfObjAcc::setDisp, OBJDISP 0x10)
    void fn_71005B7C70(bool on);
    // the world position of the object's frame
    const mm::Vec3& fn_71005B7DE0();
    // the world transform of the object's frame (fn_71005A5470 hands it to fn_7100561740, which reads its position
    // and rotation)
    const fw::Transform& fn_71005B7E10();
    // sets the world position of the object's frame
    void fn_71005B7E40(const mm::Vec3& position);
    // the world rotation of the object's frame
    const mm::Quat& fn_71005B7E80();
    // sets the world rotation of the object's frame
    void fn_71005B7EB0(const mm::Quat& rotation);
    // the z axis of the object's world matrix
    void fn_71005B7EE0(mm::Vec3& out);
    // the object's world matrix
    const mm::Mat44& fn_71005B7F30();
    // the frame that places the object (GfComTransform::getFrame)
    mm::mtl::IntrusivePtr<fw::ReferenceFrame>& fn_71005B7F60();
    // the world positions of the two bone frames
    const mm::Vec3& fn_71005B7F80();
    const mm::Vec3& fn_71005B7FB0();
    // m_linkPosition (the kizuna line's end): where the effect caster places "EFP_SYS_100" for a kind-1 chara data
    // (fn_7100561180), else the position raised by the chara data's m_effectHeight
    void fn_71005B7FE0();
    // steps the hop (paused while bit 0x20 or 0x40 of m_flags)
    void fn_71005B89A0(float dt);
    // one step of the property (not written; GfComBehaviorWaveEnemy::update calls it while the battle runs)
    void fn_71005B8A20(const fw::UpdateInfo& info);
    // the entry of m_actParams in use (m_actIndex): its value and offsets
    float fn_71005B89C0() const;
    const mm::Vec3& fn_71005B89E0() const;
    const mm::Vec3& fn_71005B8A00() const;
    // removes the "cmn_000_011" effect (m_effect)
    void fn_71005B9380();
    // removes the "cmn_000_024" effect (m_subEffect)
    void fn_71005B9500();
    // places the "cmn_000_024" effect (m_subEffect) on this enemy, scaled by the chara data's m_effectScale times
    // m_effectRate percent (fn_7100561C90)
    void fn_71005B9540();
    // shows or hides the two effects
    void fn_71005B95A0(bool disp);
    void fn_71005B95D0(bool disp);
    void fn_71005B9930(int hp);  // sets m_hp
    // the chara data's level (its int at 0x20; GfMenuWaveEnemyAdapter's level number)
    int fn_71005B8770() const;
    // the chara data's maximum hit points (its int at 0x38; GfMenuWaveEnemyAdapter's HP gauge maximum)
    int fn_71005B8780() const;
    // alive: m_hp above 0, asked of the master's property instead when the chara data's kind (0x95) is 1 and there
    // is a master
    bool fn_71005B8800() const;
    // the hit points over their maximum in percent (0 without a maximum, 100 from it)
    float fn_71005B8720() const;
    // the attribute-change work's attribute (m_attrChange 0x17) while its 0x14 is 1 and it is under 9, else the chara
    // data's 0x25
    unsigned char fn_71005B8790() const;
    // the combo balls' value in percent (fn_71005BDC60 x 100, clamped to 0..100)
    float fn_71005B8870() const;
    // the combo balls' element (fn_71005BDAC0)
    unsigned char fn_71005B88C0() const;
    // the trunk's 0x4 over 0x0 in percent (0..100)
    int fn_71005B88F0() const;
    // the gauge of m_gaugeKind in percent (0..100)
    int fn_71005B8930() const;
    // the chara data's two defenses (the damage code, fn_71005A5B70, picks one by the attack's kind) and resistance
    int fn_71005B87C0() const;
    int fn_71005B87D0() const;
    float fn_71005B87E0() const;
    // starts the attribute change for time (WaveAttrChange::fn_71005BF560)
    bool fn_71005B8830(float time);
    // the attribute change's state and whether an arts spent a use of it
    bool fn_71005B8840() const;
    unsigned char fn_71005B8850() const;
    // one step of the attribute change
    void fn_71005B8860(const fw::UpdateInfo& info);
    // the combo balls' fn_71005BD940, fn_71005BDE00 (adds a ball of attr), step and display
    unsigned int fn_71005B88B0();
    int fn_71005B88D0(unsigned char attr, unsigned char* out);
    void fn_71005B88E0(const fw::UpdateInfo& info);
    void fn_71005B9590(bool show);
    // clears m_flags bits 0x1 and 0x80000, deletes the combo balls and the attribute change, releases the navi object
    void fn_71005B7CC0();
    // adds id to m_ids
    void fn_71005B8E80(unsigned int id);
    // where the object's enemy property shows element attr (its index in GfObjPropertyEnemy::m_resAttrList; 0 when
    // it does not), and whether it shows any
    unsigned int fn_71005B8EC0(unsigned char attr) const;
    bool fn_71005B8F30() const;
    // moves the kizuna line's ends to the two properties' m_linkPosition, and removes it
    void fn_71005B9440();
    void fn_71005B9470();
    // creates the "cmn_000_024" effect (m_subEffect) unless there is one
    void fn_71005B94B0();
    // the chara data's CHR_EnArrange_MP "DropEtherID"
    unsigned int fn_71005B9600() const;
    // takes arts entry index of m_arts (its ActNo picks m_actIndex), drops the nav goal
    void fn_71005B9940(int index);
    // the navi object loses its move vector; then m_flags bit 0x20000, the nav goal dropped, or the nav goal set
    void fn_71005B99C0();
    void fn_71005B99F0();
    void fn_71005B9A10(const mm::Vec3& position);
    // starts the AI move m_moveType asks for (syncs m_followTarget's frame, then fn_71005B81E0); the move functions
    // of unit_7100568D60 (mpAiData's moveChaseTarget, moveDirectionTarget, moveStepBack, moveSatellite) call it
    void fn_71005B9A50();
    // a move step (m_navi and m_transform; fn_71005B81E0 again); the wave enemy's move state calls it every step
    // and ignores its answer
    bool fn_71005B9B20();
    // creates the "cmn_000_011" effect (m_effect) for a kind-1 chara data or one with m_effectKind 1, unless there
    // is one, and hands it to the object's effect caster
    void fn_71005B7D40();
    // where to move: the navi object's move vector while it has one, else the nav goal; returns whether there is one
    bool fn_71005B8060(mm::Vec3& out) const;
    // whether that (the navi move vector, else the nav goal) is off zero in x or z
    bool fn_71005B8110() const;
    // creates the kizuna line to the master's property for a kind-1 chara data unless there is one
    void fn_71005B93C0();
    // the position of m_followTarget's frame plus m_followOffset; whether there is that object
    bool fn_71005B8530(mm::Vec3& out) const;
    // the world position of the target (GfComProperty::m_target) object's frame, none without that object
    // (fn_710063AAF0 calls it)
    // the unit direction from this enemy to the target (GfComProperty::m_target) object; whether there is that
    // object (fn_71005ACEB0 calls it)
    bool fn_71005B85C0(mm::Vec3& out) const;
    const mm::Vec3* fn_71005B86B0() const;
    // the first and last MP_En_Skill rows of arts entry act from the enemy's GfBdatChrEnMP row (the attack states'
    // entries walk them)
    void fn_71005B79C0(unsigned char act, unsigned int* first, unsigned int* last);
    // the unit direction from this enemy to the followed position (fn_71005B8530's), zero where they meet
    bool fn_71005B8430(mm::Vec3& out) const;
    // takes element attr off the object's enemy property's shown elements
    void fn_71005B8CA0(unsigned char attr);
    // sets element attr's resistance flags (6) on the object's enemy property and starts the first idle countdown
    // for it (m_valueA)
    void fn_71005B9200(unsigned char attr);
    // tells the effect caster the combo balls' element (its rim bloom message, 0x1000058) or none (0x1000059)
    void fn_71005B92C0();
    static mm::mtl::RTTI m_rtti;

    // (the names below are not the original's)
    // bits: 0x10 set when an arts entry is taken (fn_71005B9940), 0x20000 by fn_71005B99C0, 0x20/0x40 pause the hop,
    // 0x200/0x400 set at setup when the chara data's 0x98 float is positive; fn_71005B7CC0 clears 0x1 and 0x80000
    unsigned int m_flags;  // 0x38
    // 0x3C: the constructor clears it; EnemyStateAttackBegin's entry sets 3 when one of the arts' MP_En_Skill rows
    // blows away, 2 when one knocks back far enough; the attack end state clears it
    unsigned char m_reservedA;
    unsigned char m_reservedB;  // 0x3D: the constructor clears it; nothing in this unit reads it
    unsigned char m_gaugeKind;  // 0x3E: what fn_71005B8930 reports (1 trunk, 2 m_gaugeA, 3 m_gaugeB)
    unsigned char m_reservedD;  // 0x3F: the constructor leaves it; nothing in this unit reads it
    unsigned char m_actIndex;   // 0x40: the taken arts entry's ActNo - 1, the m_actParams entry in use
    unsigned short m_artsId;    // 0x42: the taken arts entry's id
    // 0x44: the turn blend (WaveMoveTurn::m_blend) the move and attack-begin states carry from step to step; their
    // onLeave clears it
    float m_turnBlend;
    float m_valueA;   // 0x48: MP "Value" row 41 at setup
    float m_rateB;    // 0x4C: the enemy's GfBdatChrEnMP value (1 when not positive) at setup
    float m_rateA;    // 0x50: MP "Value" row 24 / 100 at setup
    float m_gaugeA;   // 0x54
    float m_gaugeB;   // 0x58
    unsigned int m_effect;      // 0x5C: the "cmn_000_011" effect
    unsigned int m_kizunaLine;  // 0x60: the kizuna line to the master's property (EffectManager::createKizunaLine)
    unsigned int m_subEffect;   // 0x64: the "cmn_000_024" effect
    mm::mtl::IntrusivePtr<fw::ReferenceFrame> m_boneFrame;  // 0x68
    mm::mtl::IntrusivePtr<fw::ReferenceFrame> m_subBoneFrame;  // 0x70
    WaveChrData* m_chrData;  // 0x78: setup finds it for the object's handle
    WaveAttrChange* m_attrChange;  // 0x80
    WaveComboBalls* m_comboBalls;  // 0x88
    GfComPropertyWaveEnemy* m_master;  // 0x90: the master's property, for an enemy blade
    navi::NvmshAcObj* m_navi;  // 0x98: setup makes it (NaviManager::createObject)
    GfComTransform* m_transform;  // 0xA0
    int m_hp;   // 0xA8: the chara data's 0x38 (the maximum) at setup
    int m_statA;  // 0xAC: the chara data's 0x3C at setup
    int m_statB;  // 0xB0: the chara data's 0x40 at setup
    int m_statC;  // 0xB4: the chara data's 0x44 at setup
    WaveStepTimer m_stepTimer;  // 0xB8
    WaveTrunkGauge m_trunk;     // 0xC4
    WaveHop m_hop;              // 0xE0
    WaveVecTimer m_vecTimer;    // 0x110
    // 0x160: made on the allocator of ALLOCATOR(0) (libc++ __hash_table, max load factor 1.0f); the element type is
    // a guess from its trivially destroyed nodes
    std::unordered_set<unsigned int, std::hash<unsigned int>, std::equal_to<unsigned int>,
                       mm::mtl::StlAllocator<unsigned int> > m_ids;
    mm::Vec3 m_linkPosition;  // 0x1A0: the kizuna line's end (the frame's position raised by the chara data's 0x2C)
    mm::Vec3 m_linkPositionB;  // 0x1B0
    WaveActParamTable m_actParams;  // 0x1C0
    WaveFlaggedCountdown m_countdowns[3];  // 0x490
    // 0x4C0: a position and whether it is set (fn_71005B9A10 sets it, fn_71005B99F0 clears it; fn_71005B8060 hands it
    // out while the navi object has none); 16-aligned as one member: m_moveType follows at 0x4E0
    WaveMark m_navGoal;
    // 0x4E0: the AI move the mpAiData script last asked for, fn_71005B9A50 starts it: the twin of
    // btl::BattleCharacter::AI_MOVE_PARAM's type and two values (unit_7100568D60's move functions set 0 to chase
    // m_followTarget, 1 to step back; fn_71005B81E0 switches on 1..3)
    int m_moveType;
    float m_moveValue0;  // 0x4E4: the move's distance (btl::Utility::AI_StartMoveTarget's value0)
    float m_moveValue1;  // 0x4E8: the move's time or speed (value1)
    GF_OBJ_HANDLE* m_followTarget;  // 0x4F0: -1 from the constructor; fn_71005B8530 follows its frame
    mm::Vec3 m_followOffset;  // 0x500: added to m_followTarget's position
    WaveEnemyArts m_arts;  // 0x510
};
}  // namespace gf

#endif
