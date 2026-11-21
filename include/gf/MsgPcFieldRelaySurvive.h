#ifndef GF_MSGPCFIELDRELAYSURVIVE_H
#define GF_MSGPCFIELDRELAYSURVIVE_H

#include "fw/Message.h"

namespace gf {

// message 0x100001F (1.0.0's MsgPcFieldRelaySurvive, by the water states' procMsgPcFieldRelaySurvive that take it;
// 1.0.0's id is 0x100001E): a death or revival the PC hands its buddy (StateUtil::sendMessageToBuddy); the buddy's
// water states act on the message it carries
class MsgPcFieldRelaySurvive : public ::fw::Message {
public:
    static const unsigned int ID = 0x100001F;
#ifdef XC2_SW2
    static const unsigned int CATEGORY = 0x80;  // Switch 2's (fw/Message.h)
#else
    static const unsigned int CATEGORY = 0x40;
#endif
    explicit MsgPcFieldRelaySurvive(fw::Message* msg) : fw::Message(ID, CATEGORY), m_msg(msg) {}
    fw::Message* m_msg;  // the message relayed: a MsgObjectNotifyDead or MsgObjectNotifyHealHp (the name is not the original's)
};

}  // namespace gf

#endif
