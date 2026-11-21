#ifndef GF_MSGFXFOOTPRINT_H
#define GF_MSGFXFOOTPRINT_H

#include "fw/Message.h"

namespace gf {

// a foot touched the ground: the effect caster emits the ground's foot step effect
// (GfEffectGround::emitFootStepEffect). The field names are not the original's.
class MsgFxFootPrint : public ::fw::Message {
public:
#ifdef XC2_SW2
    static const unsigned int ID = 0x100004F, CATEGORY = 0x100;  // Switch 2's (fw/Message.h)
#else
    static const unsigned int ID = 0x100004D, CATEGORY = 0x80;
#endif
    // FootStepPlugin::notifyStep's: it sets m_alternate after
    explicit MsgFxFootPrint(int groundIndex) : fw::Message(ID, CATEGORY), m_groundIndex(groundIndex) {}
    // which ground (1.0.0's FootStepPlugin::emissionEffect stores its GfEnvProperty::GROUND_INDEX here)
    int m_groundIndex;
    // 1.0.0's FootStepPlugin::emissionEffect copies its byte at 0x9 here; emitFootStepEffect then emits effect
    // kind 3 instead of 2
    bool m_alternate;
};

}  // namespace gf

#endif
