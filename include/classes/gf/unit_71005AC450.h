#ifndef CLASSES_GF_UNIT_71005AC450_H
#define CLASSES_GF_UNIT_71005AC450_H

#include "mm/Vec3.h"

namespace gf { class GfComAsm; }

namespace gf {
// Switch 2 only (Mercenaries Plus): a wave battle character's speed change over a step (0x40 bytes, no table). The
// move states build it on the stack (PlayerStateMove::fn_71005B3520, fn_71005AF600) and copy m_velocity back. No
// symbol, RTTI or donor names it (the class and field names are not the original's).
class WaveMoveAccel {
public:
    // brings |m_velocity| toward the speed between m_speedLow and m_speedHigh at m_rate, by m_accel or m_decel a
    // second over dt, without passing it; m_velocity becomes m_dir at that length
    void fn_71005AC470(float dt);

    mm::Vec3 m_dir;       // 0x0: the direction (unit length)
    mm::Vec3 m_velocity;  // 0x10: in: the velocity now; out: the new one
    float m_rate;         // 0x20: 0 for m_speedLow, 1 for m_speedHigh
    float m_accel;        // 0x24
    float m_decel;        // 0x28
    float m_speedHigh;    // 0x2C
    float m_speedLow;     // 0x30
};

// Switch 2 only (Mercenaries Plus): a wave battle character's turn blend (0x30 bytes, no table), built on the stack
// as WaveMoveAccel is (PlayerStateMove::fn_71005B3520, fn_71005AF600). No symbol, RTTI or donor names it (the class
// and field names are not the original's).
class WaveMoveTurn {
public:
    // m_blend: the value between m_blendLow and m_blendHigh at m_rate, negated when m_target lies clockwise of m_dir
    // (seen from above). dt is unused: every caller passes the step's UpdateInfo::m_deltaTime (s0)
    void fn_71005AC550(float dt);

    mm::Vec3 m_dir;     // 0x0: the facing
    mm::Vec3 m_target;  // 0x10: the direction wanted
    float m_rate;       // 0x20
    float m_blend;      // 0x24: out
    float m_blendHigh;  // 0x28
    float m_blendLow;   // 0x2C
};

// sets the asm's "V_speed" variable to velocity's horizontal speed in km/h (its length in m/s times 3.6)
void fn_71005AC5C0(GfComAsm* com, const mm::Vec3& velocity);
}  // namespace gf

#endif
