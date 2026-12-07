#ifndef GF_MSGFXFORCECANCEL_H
#define GF_MSGFXFORCECANCEL_H

#include "fw/Message.h"

namespace gf {

// message 0x100004C: GfComEffectCaster::recieveMessage hands it to procMsgFxForceCancel(fw::MessageObject*,
// gf::MsgFxForceCancel&), whose symbol names it (Switch 1 0x71004ACB7C, case +0x5c). BattleCharacter::ForceDeleteEffect
// sends it, with nothing after the header.
class MsgFxForceCancel : public ::fw::Message {
public:
    static const unsigned int ID = 0x100004D, CATEGORY = 0x100;  // Switch 2's (fw/Message.h)
    MsgFxForceCancel() : fw::Message(ID, CATEGORY) {}
};

}  // namespace gf

#endif
