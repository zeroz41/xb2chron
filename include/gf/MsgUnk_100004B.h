#ifndef GF_MSGUNK_100004B_H
#define GF_MSGUNK_100004B_H

#include "fw/Message.h"

namespace gf {

// message 0x100004B (no name for it survives; category 0x400, no payload): GfComBehaviorPc::onWarpNormal sends it to
// the PC's object after a warp
class MsgUnk_100004B : public ::fw::Message {
public:
#ifdef XC2_SW2
    static const unsigned int ID = 0x100004C, CATEGORY = 0x800;  // Switch 2's (fw/Message.h)
#else
    static const unsigned int ID = 0x100004B, CATEGORY = 0x400;
#endif
    MsgUnk_100004B() : fw::Message(ID, CATEGORY) {}
};

}  // namespace gf

#endif
