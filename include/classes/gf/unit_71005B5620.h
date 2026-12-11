#ifndef CLASSES_GF_UNIT_71005B5620_H
#define CLASSES_GF_UNIT_71005B5620_H

#include <new>

#include "classes/gf/GfComponent.h"
#include "classes/gf/unit_71005B1670.h"

namespace ai { class State; }
namespace fw { class Transform; }
namespace fw { class UpdateInfo; }
namespace gf { class GfComAsm; }
namespace gf { class GfComBehaviorWavePlayer; }
namespace gf { class GfComEffectCaster; }
namespace gf { class TUnk_E3FD40; }

namespace gf {
// Switch 2 only (Mercenaries Plus): the base of the wave battle's hit components (unit_71005B5DC0's box, capsule and
// sphere), the kind of component Switch 2 added at slot 5 (GfComSlot.h; the wave battle's builders fn_71005A4620,
// fn_71005A6B50 and fn_71005A7E20 register one there). Each keeps a shape of the party's GfWaveBattleHitWorld while
// it is active. 0x20 bytes, table lbl_7100E3FAC8 (slots 7-11 pure), m_rtti lbl_7100E3FAB0 (initialized data,
// GfComponent's as its base). No symbol, RTTI or donor names it (the class, member and field names are not the
// original's).
class GfComWaveHit : public GfComponent {
public:
    GfComWaveHit();  // fn_71005B5C10
    // fn_71005B5C30 (nothing to do); the deleting destructor fn_71005B5C40 traps, as an abstract class's does
    ~GfComWaveHit() override;
    const mm::mtl::RTTI* getRTTI() const override;           // fn_71005B5D80
    void changeLayer(unsigned int, unsigned int) override;  // fn_71005B5D90: nothing
    // slot 5: the owner number its shape gets (2 from the constructor; the builders pass 2)
    virtual void fn_71005B5DA0(int owner);
    // slot 6: what its shape gets at its 0x8 (the builders pass their object's 0x80)
    virtual void fn_71005B5DB0(void* user);
    // slot 7: takes the position and rotation of its shape (box fn_71005B5EF0, capsule fn_71005B6230, sphere
    // fn_71005B6530; slots 7-11 are named after the box's functions)
    virtual void fn_71005B5EF0(const fw::Transform& transform) = 0;
    // slots 8-11: makes its shape in the hit world's first set / lets it go, the same in the second set (box
    // fn_71005B5F80, fn_71005B5FF0, fn_71005B6030, fn_71005B60A0)
    virtual void fn_71005B5F80() = 0;
    virtual void fn_71005B5FF0() = 0;
    virtual void fn_71005B6030() = 0;
    virtual void fn_71005B60A0() = 0;
    // makes or lets go of its shape when active changes (in the set FLAG_FIRST_SET picks)
    void fn_71005B5C50(bool active);
    // which set its shape lives in: the second for true (the builders pass true); an active component moves its
    // shape over
    void fn_71005B5CC0(bool second);

    static mm::mtl::RTTI m_rtti;

    // 0x10: FLAG_ACTIVE, FLAG_FIRST_SET (a word: the original reads and writes it 32 bits wide)
    enum : unsigned int { FLAG_ACTIVE = 1u << 0, FLAG_FIRST_SET = 1u << 1 };
    unsigned int m_flags;
    int m_shapeOwner;  // 0x14: handed to its shape's m_owner
    void* m_user;      // 0x18: handed to its shape's m_user
};

// Switch 2 only (Mercenaries Plus): two more wave battle player states (their getName answers these class names; the
// field and placeholder member names are not the original's). The wave player behavior (unit_71005A7230) registers
// their create functions; the owner the slots get is that behavior.

// table lbl_7100E3FA00 (0x48 bytes): the special arts direction, PlayerStateFeverTimeDirection's twin: plays the
// arts scene over the animation's CHR_Bl_MP range, then state 13
class PlayerStateSpecialArtsDirection : public PlayerStateBase {
public:
    static ai::State* create(void* buffer) { return new (buffer) PlayerStateSpecialArtsDirection; }
    PlayerStateSpecialArtsDirection();  // fn_71005B5620
    virtual ~PlayerStateSpecialArtsDirection();
    // the entry: finds the components, sets the property's bit 0x100, reads the animation's range and the additive
    // weights from CHR_Bl_MP ("SP_SkillEffS"/"SP_SkillEffE", the brow and eye weights)
    void fn_71005B56A0(GfComBehaviorWavePlayer* owner, ai::State* prev);
    // the step: starts the arts scene when m_time crosses m_start, ends it and goes to state 13 after m_end
    void fn_71005B5860(GfComBehaviorWavePlayer* owner, const fw::UpdateInfo& info);
    virtual const char* getName() const;                // slot 2
    virtual void onEnter(void* owner, ai::State* prev);  // slot 3: fn_71005B56A0
    virtual void onLeave(void* owner, ai::State* next);  // slot 4
    virtual void onStep(void* owner, const void* arg);   // slot 5: fn_71005B5860
    GfComAsm* m_asm;                    // 0x18
    GfComEffectCaster* m_effectCaster;  // 0x20
    TUnk_E3FD40* m_property;            // 0x28
    float m_time;                       // 0x30
    float m_start;                      // 0x34: the animation range's start (frames / 30)
    float m_end;                        // 0x38: its end
    float m_third;                      // 0x3C: a third of the range (the scene's time)
    float m_browWeight;                 // 0x40: CHR_Bl_MP "SPSkillBrowAdditiveStateWeight"
    float m_eyeWeight;                  // 0x44: CHR_Bl_MP "SPSkillEyeAdditiveStateWeight"
};

// table lbl_7100E3FA58 (0x28 bytes): getting up ("C_knockback_00_02"), state 4 when the animation ends
class PlayerStateWakeUp : public PlayerStateBase {
public:
    static ai::State* create(void* buffer) { return new (buffer) PlayerStateWakeUp; }
    PlayerStateWakeUp();  // fn_71005B5A40
    virtual ~PlayerStateWakeUp();
    virtual const char* getName() const;                // slot 2
    virtual void onEnter(void* owner, ai::State* prev);  // slot 3
    virtual void onLeave(void* owner, ai::State* next);  // slot 4
    virtual void onStep(void* owner, const void* arg);   // slot 5
    GfComAsm* m_asm;          // 0x18
    TUnk_E3FD40* m_property;  // 0x20
};
}  // namespace gf

#endif
