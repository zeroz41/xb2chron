#ifndef GF_MSGOBJECTMAXHP_H
#define GF_MSGOBJECTMAXHP_H

#include "fw/Message.h"

namespace gf {

// message 0x1000037 (1.0.0's MsgObjectMaxHp, by GfComProperty::procMsgObjectMaxHp that takes it and stores the word
// at 0x8 as the maximum hit points): sets an object's maximum hit points
class MsgObjectMaxHp : public ::fw::Message {
public:
#ifdef XC2_SW2
    static const unsigned int ID = 0x1000038, CATEGORY = 0x40;  // Switch 2's (fw/Message.h)
#else
    static const unsigned int ID = 0x1000037, CATEGORY = 0x20;
#endif
    explicit MsgObjectMaxHp(unsigned int hpMax) : fw::Message(ID, CATEGORY), m_hpMax(hpMax) {}

    unsigned int m_hpMax;  // the name is not the original's
};

}  // namespace gf

#endif
