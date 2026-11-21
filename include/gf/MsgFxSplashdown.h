#ifndef GF_MSGFXSPLASHDOWN_H
#define GF_MSGFXSPLASHDOWN_H

#include "fw/Message.h"

namespace gf {

// message 0x1000059 (1.0.0's GfComEffectCaster::procMsgFxSplashdown(fw::MessageObject*, gf::MsgFxSplashdown&) names
// it): WaterInPlugin::onEvent sends it to the effect caster as the PC lands in water; the caster emits the splash
// (GfEffectGround::emitSplashdownEffect). The field name is not the original's.
class MsgFxSplashdown : public ::fw::Message {
public:
#ifdef XC2_SW2
    static const unsigned int ID = 0x100005B, CATEGORY = 0x100;  // Switch 2's (fw/Message.h)
#else
    static const unsigned int ID = 0x1000059, CATEGORY = 0x80;
#endif
    explicit MsgFxSplashdown(bool big) : fw::Message(ID, CATEGORY), m_big(big) {}

    bool m_big;  // the big splash (a big-splash fall into water deeper than the sound's water threshold)
};

}  // namespace gf

#endif
