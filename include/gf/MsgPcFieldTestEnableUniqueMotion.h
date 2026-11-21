#ifndef GF_MSGPCFIELDTESTENABLEUNIQUEMOTION_H
#define GF_MSGPCFIELDTESTENABLEUNIQUEMOTION_H

#include "fw/Message.h"

namespace gf {

// message 0x1000024 (1.0.0's MsgPcFieldTestEnableUniqueMotion, by
// StateFieldIdle::procMsgPcFieldTestEnableUniqueMotion's parameter): GfGamePlayerUniqueScheduler::judge asks a
// waiting party member with it whether it can play a unique motion now; the receiver sets m_result
class MsgPcFieldTestEnableUniqueMotion : public ::fw::Message {
public:
    static const unsigned int ID = 0x1000024;
#ifdef XC2_SW2
    static const unsigned int CATEGORY = 0x80;  // Switch 2's (fw/Message.h)
#else
    static const unsigned int CATEGORY = 0x40;
#endif
    MsgPcFieldTestEnableUniqueMotion() : fw::Message(ID, CATEGORY), m_result(false) {}

    bool m_result;  // the name is not the original's
};

}  // namespace gf

#endif
