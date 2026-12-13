#ifndef CLASSES_GF_UNIT_71005ACA80_H
#define CLASSES_GF_UNIT_71005ACA80_H

#include <new>
#include "classes/gf/unit_71005AD8F0.h"

namespace ai { class State; }
namespace fw { class UpdateInfo; }
namespace gf { class GfComAsm; }
namespace gf { class GfComBehaviorWaveEnemy; }
namespace gf { class GfComPropertyWaveEnemy; }

namespace gf {
// Switch 2 only (Mercenaries Plus): the start of a wave battle enemy's attack (its getName answers
// "EnemyStateAttackBegin"; the field and placeholder member names are not the original's). Table lbl_7100E3EE88
// (0x50 bytes): it plays the arts' opening animation ("C_arts_%02d_00", else the state "S_arts_%02d_00"), turns
// toward its target meanwhile and asks for state 4 once the animation ends.
class EnemyStateAttackBegin : public EnemyStateBase {
public:
    static ai::State* create(void* buffer) { return new (buffer) EnemyStateAttackBegin; }
    EnemyStateAttackBegin();           // fn_71005ACB70
    virtual ~EnemyStateAttackBegin();  // slot 0: fn_71005ACBB0, slot 1 (deleting): fn_71005ACBC0
    // the entry: finds the components, plays the opening animation of the property's m_actIndex, marks how the arts'
    // MP_En_Skill rows hit (the property's m_reservedA) and plays the arts' voice (bdat 6 "SeNum")
    void fn_71005ACC00(GfComBehaviorWaveEnemy* owner, ai::State* prev);
    // the step: turns toward the target (WaveMoveTurn) until the animation ends, then state 4
    void fn_71005ACEB0(GfComBehaviorWaveEnemy* owner, const fw::UpdateInfo& info);
    virtual const char* getName() const;                 // slot 2
    virtual void onEnter(void* owner, ai::State* prev);  // slot 3: fn_71005ACC00
    virtual void onLeave(void* owner, ai::State* next);  // slot 4
    virtual void onStep(void* owner, const void* arg);   // slot 5: fn_71005ACEB0

    GfComAsm* m_asm;                     // 0x18
    GfComPropertyWaveEnemy* m_property;  // 0x20
    // 0x28: the animation ended (the step asked for state 4); onLeave then leaves the property's m_flags bit 0x8 and
    // m_reservedA as they are
    bool m_ended;
};
}  // namespace gf

#endif
