#ifndef GF_MSGOBJECTGETVELOCITY_H
#define GF_MSGOBJECTGETVELOCITY_H

#include "fw/Message.h"
#include "mm/Vec3.h"

namespace gf {

// message 0x1000049: asks an object how fast it moves; GfComPropertyEvent answers along its facing
class MsgObjectGetVelocity : public ::fw::Message {
public:
#ifdef XC2_SW2
    static const unsigned int ID = 0x100004A, CATEGORY = 0x80;  // Switch 2's (fw/Message.h)
#else
    static const unsigned int ID = 0x1000049, CATEGORY = 0x40;
#endif
    // the question: no velocity yet (FootStepPlugin::update's)
    MsgObjectGetVelocity() : fw::Message(ID, CATEGORY), m_velocity(mm::Vec3::zero) {}
    mm::Vec3 m_velocity;  // the answer
};

}  // namespace gf

#endif
