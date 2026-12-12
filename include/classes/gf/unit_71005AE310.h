#ifndef CLASSES_GF_UNIT_71005AE310_H
#define CLASSES_GF_UNIT_71005AE310_H

#include <new>
#include "classes/gf/unit_71005AD8F0.h"

namespace ai { class State; }
namespace gf { class GfComAsm; }
namespace gf { class GfComBehaviorWaveEnemy; }
namespace gf { class GfComPropertyWaveEnemy; }

namespace gf {
// Switch 2 only (Mercenaries Plus): a wave battle enemy's death (its getName answers "EnemyStateDead"; the field and
// placeholder member names are not the original's). Table lbl_7100E3F0F8 (0x50 bytes, 0x28-byte object): it drops
// the hit component, clears the property's m_flags bit 0x200, removes its effects and plays "C_dead" (else holds
// "S_dead"); state 11 once the animation ends; leaving drops the enemy's ether cubes and items.
class EnemyStateDead : public EnemyStateBase {
public:
    static ai::State* create(void* buffer) { return new (buffer) EnemyStateDead; }
    EnemyStateDead();  // fn_71005AE310
    virtual ~EnemyStateDead();
    // the entry: drops the hit component, the property's effects and kizuna line, plays the death animation
    void fn_71005AE390(GfComBehaviorWaveEnemy* owner, ai::State* prev);
    // the exit: drops the "DropEtherID" row's ether cubes at the enemy and its items (fn_71005B9620's), forgets
    // the components (not written)
    void fn_71005AE4E0(GfComBehaviorWaveEnemy* owner, ai::State* next);
    virtual const char* getName() const;                // slot 2
    virtual void onEnter(void* owner, ai::State* prev);  // slot 3: fn_71005AE390
    virtual void onLeave(void* owner, ai::State* next);  // slot 4: fn_71005AE4E0
    virtual void onStep(void* owner, const void* arg);   // slot 5

    GfComAsm* m_asm;                     // 0x18
    GfComPropertyWaveEnemy* m_property;  // 0x20
};
}  // namespace gf

#endif
