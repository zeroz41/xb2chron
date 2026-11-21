#ifndef GF_MSGPCFIELDWALLJUMP_H
#define GF_MSGPCFIELDWALLJUMP_H

#include "fw/Message.h"

namespace gf {

// message 0x1000013 (in 1.0.0 too; 1.0.0's StateFieldOnWall::procMsgPcFieldWallJump names it): asks a PC on a
// wall to jump; TaskFieldWallJumpWait::update sends it once no other player is in the way
class MsgPcFieldWallJump : public ::fw::Message {
public:
    static const unsigned int ID = 0x1000013;
#ifdef XC2_SW2
    static const unsigned int CATEGORY = 0x80;  // Switch 2's (fw/Message.h)
#else
    static const unsigned int CATEGORY = 0x40;
#endif
    MsgPcFieldWallJump() : fw::Message(ID, CATEGORY), m_accepted(false) {}

    bool m_accepted;  // set by the state that takes it (the name is not the original's)
};

}  // namespace gf

#endif
