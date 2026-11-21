#ifndef GF_MSGPCGETLOOKPOINT_H
#define GF_MSGPCGETLOOKPOINT_H

#include "fw/Message.h"
#include "mm/Vec3.h"

namespace gf {

// message 0x1000008: asks an object for the point to look at on it (1.0.0's GfComBehaviorEnemy, Npc, Gmk and Pc
// procMsgPcGetLookPoint answer it with their look frame's world position)
class MsgPcGetLookPoint : public ::fw::Message {
public:
    static const unsigned int ID = 0x1000008;
#ifdef XC2_SW2
    static const unsigned int CATEGORY = 0x80;  // Switch 2's (fw/Message.h)
#else
    static const unsigned int CATEGORY = 0x40;
#endif
    MsgPcGetLookPoint() : fw::Message(ID, CATEGORY), m_point(mm::Vec3::zero), m_found(false) {}

    mm::Vec3 m_point;  // the answer
    bool m_found;      // set by the object that answers (the name is not the original's)
};

}  // namespace gf

#endif
