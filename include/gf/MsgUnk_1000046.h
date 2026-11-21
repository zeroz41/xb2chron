#ifndef GF_MSGUNK_1000046_H
#define GF_MSGUNK_1000046_H

#include "fw/Message.h"

namespace gf {

// message 0x1000046 (no name for it survives): GfComBehaviorPc::recieveMessage keeps its flag; TerrainDamagePlugin
// sends it set as the PC enters a damaging area and clear as it leaves, DeadColCheckPlugin set after a dead fall
class MsgUnk_1000046 : public ::fw::Message {
public:
#ifdef XC2_SW2
    static const unsigned int ID = 0x1000047, CATEGORY = 0x40;  // Switch 2's (fw/Message.h)
#else
    static const unsigned int ID = 0x1000046, CATEGORY = 0x20;
#endif
    explicit MsgUnk_1000046(bool value) : fw::Message(ID, CATEGORY), m_value(value) {}

    bool m_value;
};

}  // namespace gf

#endif
