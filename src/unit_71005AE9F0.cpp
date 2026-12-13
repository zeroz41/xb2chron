// Switch 2 only (Mercenaries Plus): a wave battle enemy's end after its death (EnemyStateDeadEnd; see its header)
#include "gf/FileStaticVec3.h"  // Switch 2: this unit constructs its two constants (its only static initializer)
#include "classes/gf/unit_71005AE9F0.h"
#include "classes/gf/GfComBehaviorWaveEnemy.h"
#include "classes/gf/unit_71005B6980.h"
#include "classes/gf/GfComSlot.h"
#include "classes/gf/GfObj.h"
#include "classes/gf/SCOM_DESTROY_GAME_OBJ.h"

namespace gf {

EnemyStateDeadEnd::EnemyStateDeadEnd() {}

EnemyStateDeadEnd::~EnemyStateDeadEnd() {}

const char* EnemyStateDeadEnd::getName() const {
    return "EnemyStateDeadEnd";
}

void EnemyStateDeadEnd::onEnter(void* owner, ai::State* prev) {
    GfComBehaviorWaveEnemy* behavior = static_cast<GfComBehaviorWaveEnemy*>(owner);
    behavior->fn_71005A4CF0();
    GfComPropertyWaveEnemy* property =
        behavior->getObj()->findComponent<GfComPropertyWaveEnemy>(GFCOM_SLOT_PROPERTY);
    unsigned char attribute = property->m_reservedB;
    SCOM_DESTROY_GAME_OBJ::create(behavior->getObj()->m_handle, 0.5f, attribute);
}

void EnemyStateDeadEnd::onLeave(void* owner, ai::State* next) {}

void EnemyStateDeadEnd::onStep(void* owner, const void* arg) {}

}  // namespace gf
