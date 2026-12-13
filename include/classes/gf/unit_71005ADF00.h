#ifndef CLASSES_GF_UNIT_71005ADF00_H
#define CLASSES_GF_UNIT_71005ADF00_H

#include <new>
#include "classes/gf/unit_71005AD8F0.h"

namespace ai { class State; }
namespace gf { class GfComAsm; }
namespace gf { class GfComPropertyWaveEnemy; }

namespace gf {
// Switch 2 only (Mercenaries Plus): a wave battle enemy blade's send state (its getName answers
// "EnemyStateBladeSend"; the field names are not the original's). Table lbl_7100E3F058 (0x50 bytes, 0x28-byte
// object): it plays "C_send", clears the property's m_flags bit 0x20000 and makes the kizuna line to the master;
// state 2 once the step timer is idle, bit 0x2000 is clear and there is somewhere to move.
class EnemyStateBladeSend : public EnemyStateBase {
public:
    static ai::State* create(void* buffer) { return new (buffer) EnemyStateBladeSend; }
    EnemyStateBladeSend();  // fn_71005ADF00
    virtual ~EnemyStateBladeSend();
    virtual const char* getName() const;                // slot 2
    virtual void onEnter(void* owner, ai::State* prev);  // slot 3
    virtual void onLeave(void* owner, ai::State* next);  // slot 4
    virtual void onStep(void* owner, const void* arg);   // slot 5

    GfComAsm* m_asm;                     // 0x18
    GfComPropertyWaveEnemy* m_property;  // 0x20
};
}  // namespace gf

#endif
