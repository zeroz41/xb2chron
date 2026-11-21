#ifndef GF_MSGUNK_100005A_H
#define GF_MSGUNK_100005A_H

#include "fw/Message.h"

namespace gf {

// message 0x100005A (no name for it survives): GfGameScene::setIraBoneMount sends it, with its flag after the
// header, to the target's appended objects (the field name is not the original's)
class MsgUnk_100005A : public ::fw::Message {
public:
#ifdef XC2_SW2
    static const unsigned int ID = 0x100005C, CATEGORY = 0x100;  // Switch 2's (fw/Message.h)
#else
    static const unsigned int ID = 0x100005A, CATEGORY = 0x80;
#endif
    explicit MsgUnk_100005A(bool flag) : fw::Message(ID, CATEGORY), m_flag(flag) {}

    bool m_flag;  // setIraBoneMount's flag
};

}  // namespace gf

#endif
