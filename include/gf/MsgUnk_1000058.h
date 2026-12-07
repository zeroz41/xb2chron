#ifndef GF_MSGUNK_1000058_H
#define GF_MSGUNK_1000058_H

#include "fw/Message.h"

namespace gf {

// message 0x1000058 (no name for it survives): GfGameTarget::notifyTarget sends it, with nothing after the header,
// to a new target of object type 5
class MsgUnk_1000058 : public ::fw::Message {
public:
    static const unsigned int ID = 0x100005A, CATEGORY = 0x100;  // Switch 2's (fw/Message.h)
    MsgUnk_1000058() : fw::Message(ID, CATEGORY) {}
};

}  // namespace gf

#endif
