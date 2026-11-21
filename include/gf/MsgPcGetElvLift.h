#ifndef GF_MSGPCGETELVLIFT_H
#define GF_MSGPCGETELVLIFT_H

#include "fw/Message.h"
#include "mm/mtl/FixedVector.h"

namespace gf { class GF_OBJ_HANDLE; }

namespace gf {

// message 0x1000027 (name from 1.0.0's GfComBehaviorGmk::procMsgPcGetElvLift): asks an elevator gimmick for its
// lifts' objects and whether the asking object is on its switch (the field names are not the original's)
class MsgPcGetElvLift : public ::fw::Message {
public:
    static const unsigned int ID = 0x1000027;
#ifdef XC2_SW2
    static const unsigned int CATEGORY = 0x80;  // Switch 2's (fw/Message.h)
#else
    static const unsigned int CATEGORY = 0x40;
#endif
    // StateFieldAccess::enter asks the accessed object with one
    MsgPcGetElvLift() : fw::Message(ID, CATEGORY), m_isLiftSwitch(false) {}

    mm::mtl::FixedVector<gf::GF_OBJ_HANDLE*, 16> m_lifts;  // the lift objects found
    bool m_isLiftSwitch;
};

}  // namespace gf

#endif
