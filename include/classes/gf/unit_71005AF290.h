#ifndef CLASSES_GF_UNIT_71005AF290_H
#define CLASSES_GF_UNIT_71005AF290_H

#include <new>
#include "classes/gf/unit_71005AD8F0.h"
#include "classes/gf/unit_710054C580.h"
#include "mm/Vec3.h"

namespace ai { class State; }
namespace fw { class UpdateInfo; }
namespace gf { class GfComAsm; }
namespace gf { class GfComBehaviorWaveEnemy; }
namespace gf { class GfComPropertyWaveEnemy; }

namespace gf {
// Switch 2 only (Mercenaries Plus): a wave battle enemy's move (its getName answers "EnemyStateMove"; the field and
// placeholder member names are not the original's). Table lbl_7100E3F238 (0x50 bytes, 0x50-byte object): it plays
// "C_btmoveF" while the property moves the enemy (fn_71005B9B20), timed by the AI move's m_moveValue1 unless it
// follows nothing (m_flags bit 0x100000); state 1 once there is nowhere to move, the move is done, the time is up,
// the followed object is within reach or the enemy is stuck.
class EnemyStateMove : public EnemyStateBase {
public:
    static ai::State* create(void* buffer) { return new (buffer) EnemyStateMove; }
    EnemyStateMove();  // fn_71005AF290
    virtual ~EnemyStateMove();
    // the entry: finds the components, sets m_flags bit 0x4 (and 0x100000 when it follows nothing, else starts the
    // countdown) and plays the move animation (not written)
    void fn_71005AF360(GfComBehaviorWaveEnemy* owner, ai::State* prev);
    // the step: the next state as the idle's, else moves and ends the move (state 1) when it is done
    void fn_71005AF4B0(GfComBehaviorWaveEnemy* owner, const fw::UpdateInfo& info);
    // whether the move of m_moveType 1..3 is over (facing and distance tests on the property's directions; not
    // written)
    bool fn_71005AF600(const fw::UpdateInfo& info);
    // whether the enemy faces where it moves (within about 20 degrees: cos 0.9397; not written)
    bool fn_71005AF9E0();
    // whether the followed position is within the AI move's distance (m_moveValue0; not written)
    bool fn_71005AFA70();
    // past half the countdown, whether the enemy moved less since the last step than 0.8 of its move vector's step
    // (stuck; not written)
    bool fn_71005AFB00(float dt);
    virtual const char* getName() const;                // slot 2
    virtual void onEnter(void* owner, ai::State* prev);  // slot 3: fn_71005AF360
    virtual void onLeave(void* owner, ai::State* next);  // slot 4
    virtual void onStep(void* owner, const void* arg);   // slot 5: fn_71005AF4B0

    GfComAsm* m_asm;                     // 0x18
    GfComPropertyWaveEnemy* m_property;  // 0x20
    GfWaveBattleStateData m_timer;       // 0x28: the move's countdown
    mm::Vec3 m_lastPosition;             // 0x40: the enemy's position at the last step
};
}  // namespace gf

#endif
