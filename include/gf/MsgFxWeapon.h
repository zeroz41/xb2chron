#ifndef GF_MSGFXWEAPON_H
#define GF_MSGFXWEAPON_H

#include "fw/Message.h"

namespace gf { class GF_OBJ_HANDLE; }

namespace gf {

// message 0x1000054 (1.0.0's GfComEffectCaster::procMsgFxWeapon(fw::MessageObject*, gf::MsgFxWeapon&) names it):
// GfComBehavior::callbackAnim sends it to the effect caster as a weapon is attached or detached. The field names are
// not the original's.
class MsgFxWeapon : public ::fw::Message {
public:
#ifdef XC2_SW2
    static const unsigned int ID = 0x1000056, CATEGORY = 0x100;  // Switch 2's (fw/Message.h)
#else
    static const unsigned int ID = 0x1000054, CATEGORY = 0x80;
#endif
    MsgFxWeapon() : fw::Message(ID, CATEGORY), m_type(0), m_param(0) {}

    int m_type;    // 0 "weaponAttach", 1 "weaponDetach" (procMsgFxWeapon starts or ends the weapon effects)
    int m_param;   // both senders clear it; nothing reads it
    GF_OBJ_HANDLE* m_rightHandle;  // GfMountManager::getOptionRight's
    GF_OBJ_HANDLE* m_leftHandle;   // GfMountManager::getOptionLeft's
};

}  // namespace gf

#endif
