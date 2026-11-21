#ifndef GF_MSGOBJECTNOTIFYHEALHP_H
#define GF_MSGOBJECTNOTIFYHEALHP_H

#include "fw/Message.h"

namespace gf { class MsgObjectHealHp; }

namespace gf {

// message 0x100003C (1.0.0's MsgObjectNotifyHealHp, by StateFieldWaterDead::procMsgObjectNotifyHealHp that takes
// it; 1.0.0's id is 0x1000039): an object's HP healed
class MsgObjectNotifyHealHp : public ::fw::Message {
public:
#ifdef XC2_SW2
    static const unsigned int ID = 0x100003D, CATEGORY = 0x80;  // Switch 2's (fw/Message.h)
#else
    static const unsigned int ID = 0x100003C, CATEGORY = 0x40;
#endif
    // StateFieldWaterDeadIdle sends itself one (inline: its code has it)
    MsgObjectNotifyHealHp() : fw::Message(ID, CATEGORY), m_heal(nullptr), m_healType(0) {}

    // the heal it reports (GfComProperty::procMsgObjectHealHp's; the name is not the original's)
    const gf::MsgObjectHealHp* m_heal;
    // the hit points before the heal (GfComProperty::procMsgObjectHealHp's): StateFieldWaterDead revives the PC only
    // when it is 0 (the name is not the original's)
    int m_healType;
};

}  // namespace gf

#endif
