#ifndef GF_MSGPCFIELDNOTIFYSKILLEVENT_H
#define GF_MSGPCFIELDNOTIFYSKILLEVENT_H

#include "fw/Message.h"

namespace gf {

// message 0x100001E (name from 1.0.0's GfComBehaviorGmk::procMsgPcFieldNotifySkillEvent): a field skill's event
// for an object (GfComBehaviorGmk: 0 hides a jump or warp gimmick's effects, else recreates its icon)
class MsgPcFieldNotifySkillEvent : public ::fw::Message {
public:
    static const unsigned int ID = 0x100001E;
#ifdef XC2_SW2
    static const unsigned int CATEGORY = 0x80;  // Switch 2's (fw/Message.h)
#else
    static const unsigned int CATEGORY = 0x40;
#endif
    // StateUtilField::notifySkillAct sends it with category 0x40
    explicit MsgPcFieldNotifySkillEvent(int event) : fw::Message(ID, CATEGORY), m_event(event) {}

    int m_event;  // (the name is not the original's)
};

}  // namespace gf

#endif
