#ifndef GF_MSGFXFOOTPRINTEV_H
#define GF_MSGFXFOOTPRINTEV_H

#include "fw/Message.h"

namespace gf {

// message 0x100005B: GfComEffectCaster::recieveMessage hands it to procMsgFxFootPrintEv(fw::MessageObject*,
// gf::MsgFxFootPrintEv&), whose symbol names it (Switch 1 0x71004ACB7C, case +0x1a0). event::CharaEvaPlayer::playFoot
// sends it (Switch 2 0x71000E79F0). The field names are not the original's.
class MsgFxFootPrintEv : public ::fw::Message {
public:
#ifdef XC2_SW2
    static const unsigned int ID = 0x100005E, CATEGORY = 0x100;  // Switch 2's (fw/Message.h)
#else
    static const unsigned int ID = 0x100005B, CATEGORY = 0x80;
#endif
    MsgFxFootPrintEv(int side) : fw::Message(ID, CATEGORY), m_side(side), pad_c(0) {}

    int m_side;  // 0 when playFoot's foot is set, else 1
    int pad_c;   // 0xc: 0
};

}  // namespace gf

#endif
