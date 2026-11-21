#ifndef GF_MSGUNK_1000026_H
#define GF_MSGUNK_1000026_H

#include "fw/Message.h"

namespace gf {

// message 0x1000026 (no name for it survives): StateField::onDead sends it to the buddy when the PC dies outright
// (dead type 4) in the field
class MsgUnk_1000026 : public ::fw::Message {
public:
    static const unsigned int ID = 0x1000026;
#ifdef XC2_SW2
    static const unsigned int CATEGORY = 0x80;  // Switch 2's (fw/Message.h)
#else
    static const unsigned int CATEGORY = 0x40;
#endif
    MsgUnk_1000026() : fw::Message(ID, CATEGORY) {}
};

}  // namespace gf

#endif
