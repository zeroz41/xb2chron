#ifndef GF_MSGPCFIELDWATERWARPBUDDY_H
#define GF_MSGPCFIELDWATERWARPBUDDY_H

#include "fw/Message.h"

namespace gf {

// message 0x1000021 (1.0.0's MsgPcFieldWaterWarpBuddy, by the handler that takes it; 1.0.0's id is 0x1000020): asks a
// PC to act on AIAgentField's buddy water warp notice (MsgPcFieldNotifyWaterWarpBuddy, 0x100001F);
// StateFieldWaterNormal::procMsgPcFieldWaterWarpBuddy accepts it
class MsgPcFieldWaterWarpBuddy : public ::fw::Message {
public:
    static const unsigned int ID = 0x1000021;
#ifdef XC2_SW2
    static const unsigned int CATEGORY = 0x80;  // Switch 2's (fw/Message.h)
#else
    static const unsigned int CATEGORY = 0x40;
#endif
    MsgPcFieldWaterWarpBuddy() : fw::Message(ID, CATEGORY), m_accepted(false) {}

    bool m_accepted;  // the handler's answer (the name is not the original's)
};

}  // namespace gf

#endif
