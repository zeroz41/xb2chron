#ifndef CLASSES_GF_UNIT_71005AEEE0_H
#define CLASSES_GF_UNIT_71005AEEE0_H

#include <new>
#include "classes/gf/unit_71005AD8F0.h"

namespace ai { class State; }
namespace gf { class GfComAsm; }
namespace gf { class GfComBehaviorWaveEnemy; }
namespace gf { class GfComPropertyWaveEnemy; }

namespace gf {
// Switch 2 only (Mercenaries Plus): a wave battle enemy's idle (its getName answers "EnemyStateIdle"; the field and
// placeholder member names are not the original's). Table lbl_7100E3F1E8 (0x50 bytes, 0x28-byte object): it plays
// "C_btidle" (the first time "S_btidle" at a time staggered by the enemy's place in the battle) with the property's
// m_flags bit 0x4 set, and picks the next state: 7 (bit 0x80), 3 (bit 0x10), 2 (somewhere to move) or 6 (bit
// 0x20000 for a kind-1 chara data).
class EnemyStateIdle : public EnemyStateBase {
public:
    static ai::State* create(void* buffer) { return new (buffer) EnemyStateIdle; }
    EnemyStateIdle();  // fn_71005AEEE0
    virtual ~EnemyStateIdle();
    // the entry: finds the components and plays the idle animation
    void fn_71005AEF60(GfComBehaviorWaveEnemy* owner, ai::State* prev);
    virtual const char* getName() const;                // slot 2
    virtual void onEnter(void* owner, ai::State* prev);  // slot 3: fn_71005AEF60
    virtual void onLeave(void* owner, ai::State* next);  // slot 4
    virtual void onStep(void* owner, const void* arg);   // slot 5

    GfComAsm* m_asm;                     // 0x18
    GfComPropertyWaveEnemy* m_property;  // 0x20
};
}  // namespace gf

#endif
