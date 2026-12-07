#ifndef GF_MSGPCFIELDNOTIFYCHANGEPLAYERID_H
#define GF_MSGPCFIELDNOTIFYCHANGEPLAYERID_H

#include "fw/Message.h"

namespace gf {

// message 0x100001D (1.0.0's MsgPcFieldNotifyChangePlayerID, 0x100001C there: GfGamePlayerFormation::swapFormation
// sends it in both, and GfComPropertyPc::procMsgPcFieldNotifyChangePlayerID keeps its index): a PC's new player index
class MsgPcFieldNotifyChangePlayerID : public ::fw::Message {
public:
    static const unsigned int ID = 0x100001D;
    static const unsigned int CATEGORY = 0x40;  // Switch 2's (fw/Message.h)
    MsgPcFieldNotifyChangePlayerID(unsigned int playerID) : fw::Message(ID, CATEGORY), m_playerID(playerID) {}

    unsigned int m_playerID;
};

}  // namespace gf

#endif
