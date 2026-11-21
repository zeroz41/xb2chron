#ifndef GF_MSGGAMECHANGETARGET_H
#define GF_MSGGAMECHANGETARGET_H

#include "fw/Message.h"

namespace gf { class GF_OBJ_HANDLE; }

namespace gf {

// tells an object its target changed (1.0.0's GfGameTarget, GfComBehaviorPc, GfComProperty and TargetIKPlugin
// procMsgGameChangeTarget take it)
class MsgGameChangeTarget : public ::fw::Message {
public:
    static const unsigned int ID = 0x100002C;
#ifdef XC2_SW2
    static const unsigned int CATEGORY = 0x40;  // Switch 2's (fw/Message.h)
#else
    static const unsigned int CATEGORY = 0x20;
#endif
    explicit MsgGameChangeTarget(gf::GF_OBJ_HANDLE* target) : fw::Message(ID, CATEGORY), m_target(target) {}
    gf::GF_OBJ_HANDLE* m_target;  // the new target, -1 for none (the name is not the original's)
};

}  // namespace gf

#endif
