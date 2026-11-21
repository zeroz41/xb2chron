#ifndef GF_MSGPCGETSTATE_H
#define GF_MSGPCGETSTATE_H

#include "fw/Message.h"

namespace gf {

// message 0x1000005 (1.0.0's MsgPcGetState: GfComBehaviorPc::procMsgPcGetState stores the current state's ID at
// its 0x8): asks a PC which state it is in (StateFieldWaterNormal::procMsgPcFieldWaterWarp builds one on the stack)
class MsgPcGetState : public ::fw::Message {
public:
    static const unsigned int ID = 0x1000005;
#ifdef XC2_SW2
    static const unsigned int CATEGORY = 0x80;  // Switch 2's (fw/Message.h)
#else
    static const unsigned int CATEGORY = 0x40;
#endif
    MsgPcGetState() : fw::Message(ID, CATEGORY), m_state(-1) {}
    int m_state;  // the state's ID, -1 for none (the name is not the original's)
};

}  // namespace gf

#endif
