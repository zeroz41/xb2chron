#ifndef CLASSES_GF_UNIT_71005B4260_H
#define CLASSES_GF_UNIT_71005B4260_H

#include <new>

#include "classes/gf/unit_71005B1670.h"

namespace ai { class State; }
namespace gf { class GfComAsm; }
namespace gf { class GfComBehaviorWavePlayer; }
namespace gf { class TUnk_E3FD40; }

namespace gf {
// Switch 2 only (Mercenaries Plus): more wave battle player states (their getName answers these class names; the
// field and placeholder member names are not the original's). The wave player behavior (unit_71005A7230) registers
// their create functions; the owner the slots get is that behavior. This unit also holds PlayerStateSpecialArtsAttack
// (table lbl_7100E3F938, 0xB8 bytes, two more bases at 0x18 and 0x20; not declared yet: its members at 0x48 and 0x78
// are the unwritten classes of unit_71005AB9F0 and unit_71005AC750).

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
}  // namespace gf

#endif
