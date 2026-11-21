#ifndef GF_MSGUNK_1000048_H
#define GF_MSGUNK_1000048_H

#include "fw/Message.h"

namespace gf {

// message 0x1000048 (no name for it survives): GfObjUtil::setLimitHP sends it to the object with the hit points (the field names are not the original's)
class MsgUnk_1000048 : public ::fw::Message {
public:
#ifdef XC2_SW2
    static const unsigned int ID = 0x1000049, CATEGORY = 0x40;  // Switch 2's (fw/Message.h)
#else
    static const unsigned int ID = 0x1000048, CATEGORY = 0x20;
#endif
    explicit MsgUnk_1000048(unsigned int hp) : fw::Message(ID, CATEGORY), m_hp(hp) {}

    unsigned int m_hp;
};

}  // namespace gf

#endif
