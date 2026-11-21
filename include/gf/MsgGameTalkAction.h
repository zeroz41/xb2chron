#ifndef GF_MSGGAMETALKACTION_H
#define GF_MSGGAMETALKACTION_H

#include "fw/Message.h"

namespace gf {

// message 0x100002E (the name by StateFieldTalk::procMsgGameTalkAction, which its recieveMessage hands it)
class MsgGameTalkAction : public ::fw::Message {
public:
    static const unsigned int ID = 0x100002E;
#ifdef XC2_SW2
    // Switch 2's category (fw/Message.h; CharaPlayActionAuto's destructor, 0x71000ECB40, stores 0x80 after the id)
    static const unsigned int CATEGORY = 0x80;
#else
    static const unsigned int CATEGORY = 0x40;
#endif
    // CharaPlayActionAuto's destructor builds one to put the character back to its talk motion
    MsgGameTalkAction() : fw::Message(ID, CATEGORY) {}
    // the talk motion: 0-2 the talk states S_talkA_00-02 (0 and 2 try their command first), 3 S_idle (the names
    // are not the original's)
    unsigned int m_action;
    bool m_setState;  // set: the state is set straight away, no command tried
    bool m_result;    // the handler's answer: whether the motion was set
};

}  // namespace gf

#endif
