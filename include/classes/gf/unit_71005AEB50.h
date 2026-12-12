#ifndef CLASSES_GF_UNIT_71005AEB50_H
#define CLASSES_GF_UNIT_71005AEB50_H

#include <new>
#include "classes/gf/unit_71005AD8F0.h"

namespace ai { class State; }
namespace fw { class UpdateInfo; }
namespace gf { class GfComAsm; }
namespace gf { class GfComBehaviorWaveEnemy; }
namespace gf { class GfComPropertyWaveEnemy; }

namespace gf {
// Switch 2 only (Mercenaries Plus): a wave battle enemy's down (its getName answers "EnemyStateDown"; the field and
// placeholder member names are not the original's). Table lbl_7100E3F198 (0x50 bytes, 0x30-byte object): it steps
// through "C_down_00", "C_down_01", "C_bounce", "C_downpose" (from state 9 it starts at the down pose) and, once the
// trunk is whole again, "C_rise"; state 1 when that ends.
class EnemyStateDown : public EnemyStateBase {
public:
    static ai::State* create(void* buffer) { return new (buffer) EnemyStateDown; }
    EnemyStateDown();  // fn_71005AEB50
    virtual ~EnemyStateDown();
    // the entry: finds the components, sets the property's m_flags bit 0x100 (clears 0x4 and 0x200) and plays the
    // first animation
    void fn_71005AEBD0(GfComBehaviorWaveEnemy* owner, ai::State* prev);
    // the step: the next animation once one ends (the rise once the trunk is whole), state 1 after the rise
    void fn_71005AED10(GfComBehaviorWaveEnemy* owner, const fw::UpdateInfo& info);
    virtual const char* getName() const;                // slot 2
    virtual void onEnter(void* owner, ai::State* prev);  // slot 3: fn_71005AEBD0
    virtual void onLeave(void* owner, ai::State* next);  // slot 4
    virtual void onStep(void* owner, const void* arg);   // slot 5: fn_71005AED10

    GfComAsm* m_asm;                     // 0x18
    GfComPropertyWaveEnemy* m_property;  // 0x20
    // 0x28: the animation step: 0 "C_down_00" playing, 1 "C_down_01", 2 "C_bounce" (or the down pose),
    // 3 "C_downpose" (waiting for the trunk), 4 "C_rise"
    unsigned char m_step;
};
}  // namespace gf

#endif
