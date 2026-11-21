#ifndef GF_MSGUNK_1000044_H
#define GF_MSGUNK_1000044_H

#include "fw/Message.h"

namespace gf {

// message 0x1000044 (no name for it survives; 1.0.0's StateFieldLure::update sends 0x1000041 in its place):
// StateFieldLure::update sends it to the lure's target once the PC is back to idle
class MsgUnk_1000044 : public ::fw::Message {
public:
#ifdef XC2_SW2
    static const unsigned int ID = 0x1000045, CATEGORY = 0x80;  // Switch 2's (fw/Message.h)
#else
    static const unsigned int ID = 0x1000044, CATEGORY = 0x40;
#endif
    MsgUnk_1000044() : fw::Message(ID, CATEGORY) {}
};

}  // namespace gf

#endif
