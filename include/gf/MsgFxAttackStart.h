#ifndef GF_MSGFXATTACKSTART_H
#define GF_MSGFXATTACKSTART_H

#include "fw/Message.h"

namespace gf {

// Switch 2 only: message 0x100004E, the one Switch 2 inserts after MsgFxForceCancel (fw/Message.h):
// GfComEffectCaster::recieveMessage clears the caster's two words at 0x30 and 0x38 for it (0x7100583220, case
// 0x100004E). The wave player's attack state sends it on entry, with nothing after the header. No symbol names it
// (the name is not the original's).
class MsgFxAttackStart : public ::fw::Message {
public:
    static const unsigned int ID = 0x100004E, CATEGORY = 0x100;
    MsgFxAttackStart() : fw::Message(ID, CATEGORY) {}
};

}  // namespace gf

#endif
