#ifndef CLASSES_GF_UNIT_71005AFC90_H
#define CLASSES_GF_UNIT_71005AFC90_H

#include <new>
#include "classes/gf/unit_71005AD8F0.h"
#include "classes/gf/unit_710054C580.h"
#include "mm/Vec3.h"

namespace ai { class State; }
namespace fw { class UpdateInfo; }
namespace gf { class GfComAsm; }
namespace gf { class GfComModel; }
namespace gf { class GfComBehaviorWaveEnemy; }
namespace gf { class GfComPropertyWaveEnemy; }

namespace gf {
// Switch 2 only (Mercenaries Plus): a wave battle enemy thrown up and spun (its getName answers
// "EnemyStateRisingSmash"; the field and placeholder member names are not the original's). Table lbl_7100E3F288
// (0x50 bytes, 0x90-byte object): it plays "C_down_00", hops the enemy (WaveHop) at MP "Value" row 61's speed,
// spins its model around the GfBdatRsc enemy row's rotate axis and bone (setBlowRotate) at its RotateDeg speed,
// eased out by rows 58/59/60, and steps through "C_down_01", "C_bounce" and "C_rise"; state 8 (trunk broken) or 1
// once it is over.
class EnemyStateRisingSmash : public EnemyStateBase {
public:
    static ai::State* create(void* buffer) { return new (buffer) EnemyStateRisingSmash; }
    EnemyStateRisingSmash();  // fn_71005AFC90
    virtual ~EnemyStateRisingSmash();
    // the entry: finds the components, plays "C_down_00", turns on the blow rotate IK, reads the GfBdatRsc enemy
    // row's rotate speed, axis and bone and the MP "Value" rows 56..62, and starts the hop
    void fn_71005AFDA0(GfComBehaviorWaveEnemy* owner, ai::State* prev);
    // the step: the timers, the gauges, the smash (m_smashStep), the hop, the animation and the spin
    void fn_71005B01C0(GfComBehaviorWaveEnemy* owner, const fw::UpdateInfo& info);
    // the hop: past its top (m_hopStep 1), then down once smashed or the spin time is up (2)
    void fn_71005B0390();
    // the animation: "C_down_01" once landed, "C_bounce", then "C_rise" (or the trunk broken), 4 when done
    void fn_71005B04B0();
    // the spin while m_spinTimer runs: the angle steps by RotateDeg (eased out at the end) and the model is turned
    // around the rotate axis as the rotate bone sees it (not written)
    void fn_71005B05F0(const fw::UpdateInfo& info);
    virtual const char* getName() const;                // slot 2
    virtual void onEnter(void* owner, ai::State* prev);  // slot 3: fn_71005AFDA0
    virtual void onLeave(void* owner, ai::State* next);  // slot 4
    virtual void onStep(void* owner, const void* arg);   // slot 5: fn_71005B01C0

    GfComAsm* m_asm;                     // 0x18
    GfComModel* m_model;                 // 0x20
    GfComPropertyWaveEnemy* m_property;  // 0x28
    GfWaveBattleStateData m_bounceTimer;  // 0x30: 1 s from "C_bounce"
    GfWaveBattleStateData m_spinTimer;    // 0x3C: MP "Value" row 56 (plus row 57 while m_flags bit 0x10000)
    GfWaveBattleStateData m_gaugeTimer;   // 0x48: 1 s once smashed (the property's m_gaugeB)
    int m_rotateDeg;          // 0x54: the GfBdatRsc enemy row's RotateDeg, the spin speed
    short m_rotateBone;       // 0x58: the RotateBone's index in the skeleton (1 when it has none)
    unsigned char m_animStep;   // 0x5A: 0 down, 1 "C_down_01", 2 "C_bounce", 3 "C_rise", 4 done
    unsigned char m_hopStep;    // 0x5B: 0 rising, 1 past the top, 2 down
    unsigned char m_smashStep;  // 0x5C: 0, 1 once m_flags bit 0x40000, 2 smashed down
    float m_angle;      // 0x60: the spin angle
    float m_minSpeed;   // 0x64: MP "Value" row 60 percent, in radians: the eased spin speed's floor
    float m_extraTime;  // 0x68: MP "Value" row 57
    float m_smashSpeed; // 0x6C: MP "Value" row 62 percent: the hop's downward speed once smashed
    float m_easeTime;   // 0x70: MP "Value" row 59
    float m_easeStart;  // 0x74: MP "Value" row 58
    mm::Vec3 m_rotateAxis;  // 0x80: the GfBdatRsc enemy row's RotateX/Y/Z
};
}  // namespace gf

#endif
