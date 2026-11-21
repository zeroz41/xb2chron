#ifndef GF_MSGUNK_1000007_H
#define GF_MSGUNK_1000007_H

#include "fw/Message.h"

namespace gf {

// message 0x1000007 (no name for it survives, 1.0.0 inlines its constructor too): GfObjUtil::setWarpTransform
// sends it to the object before it moves the object's transform when asked to
class MsgUnk_1000007 : public ::fw::Message {
public:
    static const unsigned int ID = 0x1000007;
#ifdef XC2_SW2
    static const unsigned int CATEGORY = 0x80;  // Switch 2's (fw/Message.h)
#else
    static const unsigned int CATEGORY = 0x40;
#endif
    MsgUnk_1000007() : fw::Message(ID, CATEGORY) {}
};

}  // namespace gf

#endif
