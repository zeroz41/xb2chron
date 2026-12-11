#ifndef CLASSES_GF_UNIT_71005B0B00_H
#define CLASSES_GF_UNIT_71005B0B00_H

#include <new>

#include "classes/gf/unit_71005AB9F0.h"
#include "classes/gf/unit_71005AC750.h"
#include "classes/gf/unit_71005B1670.h"

namespace ai { class State; }
namespace fw { class UpdateInfo; }
namespace gf { class GfComAsm; }
namespace gf { class GfComBehaviorWavePlayer; }
namespace gf { class GfComEffectCaster; }
namespace gf { class GfComSound; }
namespace gf { class TUnk_E3FD40; }

namespace gf {
// Switch 2 only (Mercenaries Plus): the wave battle player's attack, state 6 of the wave player behavior (its getName
// answers "PlayerStateAttack"; the field and placeholder member names are not the original's). Table lbl_7100E3F2D8
// (0xD0 bytes): it reports its timeline's hits (base at 0x18) and plays its timed sounds (base at 0x20); a combo
// attack goes back to state 6 with the next animation.
class PlayerStateAttack : public PlayerStateBase, public IWaveAttackHitListener, public IWaveAttackSePlayer {
public:
    static ai::State* create(void* buffer) { return new (buffer) PlayerStateAttack; }
    PlayerStateAttack();  // fn_71005B0B00
    virtual ~PlayerStateAttack();
    // the entry: finds the components, plays the attack's animation and builds its timeline and sounds from the
    // member's MP rows for the combo step (m_mpIds, m_mpIds2 or m_mpIds3 by the property's m_count)
    void fn_71005B0CC0(GfComBehaviorWavePlayer* owner, ai::State* prev);
    // the step: steps the timeline and sounds with the animation and picks the next state (not written)
    void fn_71005B1060(GfComBehaviorWavePlayer* owner, const fw::UpdateInfo& info);
    virtual const char* getName() const;                // slot 2
    virtual void onEnter(void* owner, ai::State* prev);  // slot 3: fn_71005B0CC0
    virtual void onLeave(void* owner, ai::State* next);  // slot 4
    virtual void onStep(void* owner, const void* arg);   // slot 5: fn_71005B1060
    // slot 8 (fn_71005B14E0): while the animation runs, removes the caster's effects for states 8 and 12, else sends
    // it MsgFxForceCancel; then asks for id
    virtual void fn_71005B16B0(unsigned int id);
    // IWaveAttackHitListener: fn_71006389A0 / fn_710063B470 with the property
    virtual void fn_71005B1360(float time, unsigned int a, unsigned int b, unsigned int c,
                               GfWaveBattleAttackParam* param);
    virtual void fn_71005B13A0(float time, unsigned int a, unsigned int b, unsigned int c, unsigned int d,
                               WaveAttackHitInfo* info);
    // IWaveAttackSePlayer: plays name through the sound component with the property's attribute variable
    virtual void fn_71005B13E0(const char* name, float volume);

    GfComAsm* m_asm;                    // 0x28
    GfComSound* m_sound;                // 0x30
    TUnk_E3FD40* m_property;            // 0x38
    GfComEffectCaster* m_effectCaster;  // 0x40
    const char* m_nextAnim;             // 0x48: the combo's next animation (of the three, after m_anim)
    const char* m_anim;                 // 0x50: the animation playing
    WaveAttackTimeline m_timeline;      // 0x58
    WaveAttackSeList m_ses;             // 0x88
    float m_time;                       // 0xB8: the attack's time
    float m_hitEnd;                     // 0xBC: the latest hit event's start
    float m_animTime;                   // 0xC0: the animation's local time last step
    float m_playbackTime;               // 0xC4: getPlaybackTime's for m_anim
    float m_animOffset;                 // 0xC8: what fn_710057C5F0 gives for the state playing
    bool m_combo;                       // 0xCC: the attack goes on to the next one (handed to fn_71005BC1A0)
};
}  // namespace gf

#endif
