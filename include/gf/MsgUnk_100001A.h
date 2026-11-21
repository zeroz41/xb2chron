#ifndef GF_MSGUNK_100001A_H
#define GF_MSGUNK_100001A_H

#include "fw/Message.h"

namespace gf {

// message 0x100001A (no name for it survives): StateFieldTalk::onLeave broadcasts it to the party when a talk ends
class MsgUnk_100001A : public ::fw::Message {
public:
    static const unsigned int ID = 0x100001A;
#ifdef XC2_SW2
    static const unsigned int CATEGORY = 0x40;  // Switch 2's (fw/Message.h)
#else
    static const unsigned int CATEGORY = 0x20;
#endif
    MsgUnk_100001A() : fw::Message(ID, CATEGORY) {}
};

}  // namespace gf

#endif
