#ifndef GF_MSGPCFIELDNOTIFYACTION_H
#define GF_MSGPCFIELDNOTIFYACTION_H

#include "fw/Message.h"

namespace gf {

// message 0x100000D (name from 1.0.0's GfComBehaviorGmk::procMsgPcFieldNotifyAction): the PC's action on an
// object (GfComBehaviorGmk acts on the bound gimmick for action 0)
class MsgPcFieldNotifyAction : public ::fw::Message {
public:
    static const unsigned int ID = 0x100000D;
#ifdef XC2_SW2
    static const unsigned int CATEGORY = 0x80;  // Switch 2's (fw/Message.h)
#else
    static const unsigned int CATEGORY = 0x40;
#endif
    explicit MsgPcFieldNotifyAction(int action) : fw::Message(ID, CATEGORY), m_action(action) {}

    int m_action;  // (the name is not the original's)
};

}  // namespace gf

#endif
