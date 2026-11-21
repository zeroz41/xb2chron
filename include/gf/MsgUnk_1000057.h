#ifndef GF_MSGUNK_1000057_H
#define GF_MSGUNK_1000057_H

#include "fw/Message.h"

namespace gf {

// message 0x1000057 (no name for it survives): event::CharaEffectPlayer::stopRimBloom sends it, with nothing after
// the header, to the effect caster, whose recieveMessage handles it inline (ends the rim bloom
// CharaEffectPlayer::RimBloomMessage, 0x1000056, started). Switch 2's id is 0x1000059 (stopRimBloom, 0x71000D8070).
class MsgUnk_1000057 : public ::fw::Message {
public:
#ifdef XC2_SW2
    static const unsigned int ID = 0x1000059, CATEGORY = 0x100;  // Switch 2's (fw/Message.h)
#else
    static const unsigned int ID = 0x1000057, CATEGORY = 0x80;
#endif
    MsgUnk_1000057() : fw::Message(ID, CATEGORY) {}
};

}  // namespace gf

#endif
