#ifndef CLASSES_GF_UNIT_71005AD330_H
#define CLASSES_GF_UNIT_71005AD330_H

#include <new>
#include "classes/gf/unit_71005AD8F0.h"
#include "classes/gf/unit_71005AB9F0.h"

namespace ai { class State; }
namespace fw { class UpdateInfo; }
namespace gf { class GfComAsm; }
namespace gf { class GfComponent; }
namespace gf { class GfComPropertyWaveEnemy; }

namespace gf {
// Switch 2 only (Mercenaries Plus): a wave battle enemy's attack (its getName answers "EnemyStateAttackUpdate"; the
// field and placeholder member names are not the original's). Table lbl_7100E3EF28 (0x90 bytes): it plays the
// enemy's arts animation ("C_arts_%02d_01") and reports its timeline's hits (base at 0x18), built from the arts'
// MP_En_Skill rows; state 5 when the animation ends. The owner its slots get is the enemy's behavior component.
class EnemyStateAttackUpdate : public EnemyStateBase, public IWaveAttackHitListener {
public:
    static ai::State* create(void* buffer) { return new (buffer) EnemyStateAttackUpdate; }
    EnemyStateAttackUpdate();  // fn_71005AD330
    virtual ~EnemyStateAttackUpdate();
    // the entry: finds the components, plays the arts animation of the property's m_actIndex and builds the timeline
    // from the arts' rows (fn_71005B79C0's first..last)
    void fn_71005AD460(GfComponent* owner, ai::State* prev);
    // the step: steps the timeline with the animation; state 5 once it ends
    void fn_71005AD680(GfComponent* owner, const fw::UpdateInfo& info);
    virtual const char* getName() const;                // slot 2
    virtual void onEnter(void* owner, ai::State* prev);  // slot 3: fn_71005AD460
    virtual void onLeave(void* owner, ai::State* next);  // slot 4
    virtual void onStep(void* owner, const void* arg);   // slot 5: fn_71005AD680
    // IWaveAttackHitListener: fn_7100638230 / fn_710063AAF0 with the property
    virtual void fn_71005B1360(float time, unsigned int a, unsigned int b, unsigned int c,
                               GfWaveBattleAttackParam* param);
    virtual void fn_71005B13A0(float time, unsigned int a, unsigned int b, unsigned int c, unsigned int d,
                               WaveAttackHitInfo* info);

    GfComAsm* m_asm;                     // 0x20
    GfComPropertyWaveEnemy* m_property;  // 0x28
    const char* m_anim;                  // 0x30: the animation playing
    WaveAttackTimeline m_timeline;       // 0x38
    float m_time;                        // 0x68: the attack's time
    float m_animTime;                    // 0x6C: the animation's local time last step
    float m_playbackTime;                // 0x70: getPlaybackTime's for m_anim
    float m_animOffset;                  // 0x74: what fn_710057C5F0 gives for the state playing
    // 0x78: the animation ended (the step set state 5); onLeave then leaves the property's m_flags bit 0x8 and
    // m_reservedA as they are
    bool m_ended;
};
}  // namespace gf

#endif
