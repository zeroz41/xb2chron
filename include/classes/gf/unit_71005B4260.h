#ifndef CLASSES_GF_UNIT_71005B4260_H
#define CLASSES_GF_UNIT_71005B4260_H

#include <new>

#include "classes/gf/unit_71005AB9F0.h"
#include "classes/gf/unit_71005AC750.h"
#include "classes/gf/unit_71005B1670.h"

namespace ai { class State; }
namespace fw { class UpdateInfo; }
namespace gf { class GfComAsm; }
namespace gf { class GfComBehaviorWavePlayer; }
namespace gf { class GfComSound; }
namespace gf { class TUnk_E3FD40; }

namespace gf {
// Switch 2 only (Mercenaries Plus): more wave battle player states (their getName answers these class names; the
// field and placeholder member names are not the original's). The wave player behavior (unit_71005A7230) registers
// their create functions; the owner the slots get is that behavior.

// table lbl_7100E3F8E0 (0x28 bytes): the special arts ("C_specialskill_00_00"), state 4 when the animation ends
class PlayerStateSpecialArts : public PlayerStateBase {
public:
    static ai::State* create(void* buffer) { return new (buffer) PlayerStateSpecialArts; }
    PlayerStateSpecialArts();
    virtual ~PlayerStateSpecialArts();
    // the entry: finds the components, stops the property's second sound trigger, sets its bits, plays the arts
    void fn_71005B42E0(GfComBehaviorWavePlayer* owner, ai::State* prev);
    virtual const char* getName() const;                // slot 2
    virtual void onEnter(void* owner, ai::State* prev);  // slot 3: fn_71005B42E0
    virtual void onLeave(void* owner, ai::State* next);  // slot 4
    virtual void onStep(void* owner, const void* arg);   // slot 5
    GfComAsm* m_asm;          // 0x18
    TUnk_E3FD40* m_property;  // 0x20
};

// table lbl_7100E3F938 (0xB8 bytes): the special arts' attack, state 13 (after PlayerStateSpecialArtsDirection),
// PlayerStateAttack's twin: it reports its timeline's hits (base at 0x18) and plays its timed sounds (base at 0x20)
class PlayerStateSpecialArtsAttack : public PlayerStateBase, public IWaveAttackHitListener, public IWaveAttackSePlayer {
public:
    static ai::State* create(void* buffer) { return new (buffer) PlayerStateSpecialArtsAttack; }
    PlayerStateSpecialArtsAttack();  // fn_71005B44C0
    virtual ~PlayerStateSpecialArtsAttack();
    // the entry: finds the components and builds the timeline and sounds from the arts' rows (not written)
    void fn_71005B4680(GfComBehaviorWavePlayer* owner, ai::State* prev);
    // the step: steps the timeline and sounds with the animation (not written)
    void fn_71005B52D0(GfComBehaviorWavePlayer* owner, const fw::UpdateInfo& info);
    virtual const char* getName() const;                // slot 2
    virtual void onEnter(void* owner, ai::State* prev);  // slot 3: fn_71005B4680
    virtual void onLeave(void* owner, ai::State* next);  // slot 4
    virtual void onStep(void* owner, const void* arg);   // slot 5: fn_71005B52D0
    // IWaveAttackHitListener: fn_71006389A0 / fn_710063B470 with the property
    virtual void fn_71005B1360(float time, unsigned int a, unsigned int b, unsigned int c,
                               GfWaveBattleAttackParam* param);
    virtual void fn_71005B13A0(float time, unsigned int a, unsigned int b, unsigned int c, unsigned int d,
                               WaveAttackHitInfo* info);
    // IWaveAttackSePlayer: plays name through the sound component with the property's attribute variable
    virtual void fn_71005B13E0(const char* name, float volume);

    GfComAsm* m_asm;                // 0x28
    GfComSound* m_sound;            // 0x30
    TUnk_E3FD40* m_property;        // 0x38
    const char* m_anim;             // 0x40: the animation playing
    WaveAttackTimeline m_timeline;  // 0x48
    WaveAttackSeList m_ses;         // 0x78
    float m_time;                   // 0xA8: the attack's time
    float m_animTime;               // 0xAC: the animation's local time last step
    float m_playbackTime;           // 0xB0: getPlaybackTime's for m_anim
    float m_animOffset;             // 0xB4: what fn_710057C5F0 gives for the state playing
};
}  // namespace gf

#endif
