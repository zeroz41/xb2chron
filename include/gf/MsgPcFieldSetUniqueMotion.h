#ifndef GF_MSGPCFIELDSETUNIQUEMOTION_H
#define GF_MSGPCFIELDSETUNIQUEMOTION_H

#include "fw/Message.h"

namespace gf {

// message 0x1000023 (1.0.0's MsgPcFieldSetUniqueMotion, by StateFieldIdle::procMsgPcFieldSetUniqueMotion's
// parameter; 1.0.0 sends the same message as 0x1000022, which GfComBehaviorExtra::recieveMessage answers by playing
// "C_schedule_00_00"): GfGamePlayerUniqueScheduler::update sends it to a party member whose wait ran out, with the
// motion (0 to 2) the member is to play
class MsgPcFieldSetUniqueMotion : public ::fw::Message {
public:
    static const unsigned int ID = 0x1000023;
#ifdef XC2_SW2
    static const unsigned int CATEGORY = 0x80;  // Switch 2's (fw/Message.h)
#else
    static const unsigned int CATEGORY = 0x40;
#endif
    explicit MsgPcFieldSetUniqueMotion(unsigned int motion) : fw::Message(ID, CATEGORY), m_motion(motion), m_flag(false) {}

    unsigned int m_motion;  // the name is not the original's
    bool m_flag;            // the sender clears it (meaning not known)
};

}  // namespace gf

#endif
