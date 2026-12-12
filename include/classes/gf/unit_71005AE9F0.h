#ifndef CLASSES_GF_UNIT_71005AE9F0_H
#define CLASSES_GF_UNIT_71005AE9F0_H

#include <new>
#include "classes/gf/unit_71005AD8F0.h"

namespace ai { class State; }
namespace gf { class GfComBehaviorWaveEnemy; }

namespace gf {
// Switch 2 only (Mercenaries Plus): a wave battle enemy's end after its death (its getName answers
// "EnemyStateDeadEnd"; the placeholder member names are not the original's). Table lbl_7100E3F148 (0x50 bytes,
// 0x18-byte object, no fields of its own): entering tells the bound gimmick and asks for the object's destruction
// (SCOM_DESTROY_GAME_OBJ after 0.5 s with the property's 0x3D); leaving and stepping do nothing.
class EnemyStateDeadEnd : public EnemyStateBase {
public:
    static ai::State* create(void* buffer) { return new (buffer) EnemyStateDeadEnd; }
    EnemyStateDeadEnd();  // fn_71005AE9F0
    virtual ~EnemyStateDeadEnd();
    virtual const char* getName() const;                // slot 2
    virtual void onEnter(void* owner, ai::State* prev);  // slot 3
    virtual void onLeave(void* owner, ai::State* next);  // slot 4: does nothing
    virtual void onStep(void* owner, const void* arg);   // slot 5: does nothing
};
}  // namespace gf

#endif
