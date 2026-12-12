#ifndef CLASSES_GF_UNIT_71005AD940_H
#define CLASSES_GF_UNIT_71005AD940_H

#include <new>
#include <vector>
#include "classes/gf/unit_71005AD8F0.h"
#include "classes/gf/unit_710054C580.h"
#include "mm/mtl/StlAllocator.h"

namespace ai { class State; }
namespace gf { class GfComBehaviorWaveEnemy; }
namespace gf { class GfComPropertyWaveEnemy; }

namespace gf {
// Switch 2 only (Mercenaries Plus): a wave battle enemy's battle state (its getName answers "EnemyStateBattle"; the
// field and placeholder member names are not the original's). Table lbl_7100E3F008 (0x50 bytes): while the enemy
// lives it picks its target each step (the party member or field gimmick with the highest value) and asks for state
// 9 or 8 when its property says so; once it is dead, for state 10.
class EnemyStateBattle : public EnemyStateBase {
public:
    static ai::State* create(void* buffer) { return new (buffer) EnemyStateBattle; }
    typedef std::vector<GfWaveBattleObjWatcher::Slot*, mm::mtl::StlAllocator<GfWaveBattleObjWatcher::Slot*> >
        SlotList;

    EnemyStateBattle();           // fn_71005AD940
    virtual ~EnemyStateBattle();  // slot 0: fn_71005ADA90, slot 1 (deleting): fn_71005ADB00
    // the step: target pick (fn_71005ADC20) while alive and not held, state 9 (property m_flags bit 0x8000) or 8
    // (its trunk broken); state 10 once dead
    void fn_71005ADB30(GfComBehaviorWaveEnemy* owner);
    // takes as the property's target the slot with the highest value: the party members' (TUnk_E3FD40's
    // m_chrParams) and the field gimmick's (TUnk_E3FD08's counter m_value, while it has some left); tells the
    // battle's effect control the pick
    void fn_71005ADC20();
    virtual const char* getName() const;                 // slot 2
    virtual void onEnter(void* owner, ai::State* prev);  // slot 3
    virtual void onLeave(void* owner, ai::State* next);  // slot 4
    virtual void onStep(void* owner, const void* arg);   // slot 5: fn_71005ADB30

    GfComPropertyWaveEnemy* m_property;  // 0x18
    SlotList m_partySlots;               // 0x20: room for the six party slots
    SlotList m_gimmickSlots;             // 0x40: room for one (GfWaveBattleObjWatcher::fn_7100557390's)
};
}  // namespace gf

#endif
