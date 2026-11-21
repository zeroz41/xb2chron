#ifndef GF_MSGPCFIELDNOTIFYRIDEREVENT_H
#define GF_MSGPCFIELDNOTIFYRIDEREVENT_H

#include "fw/Message.h"

namespace gf {

// message 0x1000025 (the name by StateFieldRideOn::procMsgPcFieldNotifyRiderEvent, which its recieveMessage hands it)
class MsgPcFieldNotifyRiderEvent : public ::fw::Message {
public:
    static const unsigned int ID = 0x1000025;
#ifdef XC2_SW2
    static const unsigned int CATEGORY = 0x80;  // Switch 2's (fw/Message.h)
#else
    static const unsigned int CATEGORY = 0x40;
#endif
    // StateUtilField::notifyRiderEvent sends one to the rider with its event
    explicit MsgPcFieldNotifyRiderEvent(unsigned int event) : fw::Message(ID, CATEGORY), m_event(event) {}
    unsigned int m_event;  // a gf::pc::VehicleEvent (the name is not the original's)
};

}  // namespace gf

#endif
