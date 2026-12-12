#ifndef CLASSES_GF_UNIT_71005AD0D0_H
#define CLASSES_GF_UNIT_71005AD0D0_H

#include <new>
#include "classes/gf/unit_71005AD8F0.h"

namespace ai { class State; }
namespace gf { class GfComAsm; }
namespace gf { class GfComponent; }
namespace gf { class GfComPropertyWaveEnemy; }

namespace gf {
// Switch 2 only (Mercenaries Plus): the end of a wave battle enemy's attack (its getName answers
// "EnemyStateAttackEnd"; the field and placeholder member names are not the original's). Table lbl_7100E3EED8
// (0x50 bytes): it plays the arts' closing animation ("C_arts_%02d_02") and asks for state 1 once it ends.
class EnemyStateAttackEnd : public EnemyStateBase {
public:
    static ai::State* create(void* buffer) { return new (buffer) EnemyStateAttackEnd; }
    EnemyStateAttackEnd();           // fn_71005AD0D0
    virtual ~EnemyStateAttackEnd();  // slot 0: fn_71005AD110, slot 1 (deleting): fn_71005AD120
    // the entry: finds the components, clears the property's m_reservedA and plays the closing animation of the
    // property's m_actIndex
    void fn_71005AD150(GfComponent* owner, ai::State* prev);
    virtual const char* getName() const;                 // slot 2
    virtual void onEnter(void* owner, ai::State* prev);  // slot 3: fn_71005AD150
    virtual void onLeave(void* owner, ai::State* next);  // slot 4
    virtual void onStep(void* owner, const void* arg);   // slot 5

    GfComAsm* m_asm;                     // 0x18
    GfComPropertyWaveEnemy* m_property;  // 0x20
};
}  // namespace gf

#endif
