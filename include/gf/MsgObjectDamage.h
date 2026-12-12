#ifndef GF_MSGOBJECTDAMAGE_H
#define GF_MSGOBJECTDAMAGE_H

#include "fw/Message.h"

namespace gf { class GF_OBJ_HANDLE; }
namespace mm { class Vec3; }

namespace gf {

// damage to an object (GfComProperty::procMsgObjectDamage takes it), built on the stack by
// StateUtil::applyDamage and FallDamagePlugin::onDeactivate
class MsgObjectDamage : public ::fw::Message {
public:
    static const unsigned int ID = 0x1000036, CATEGORY = 0x40;  // Switch 2's (fw/Message.h)
    MsgObjectDamage(unsigned int damage, int type)
        : fw::Message(ID, CATEGORY), m_damage(damage), m_dispDamage(damage), m_type(type), m_pos(nullptr),
          m_attacker(reinterpret_cast<gf::GF_OBJ_HANDLE*>(-1)), m_attackFlags(), pad_29(), m_battleStartType(), m_battleStartParam(),
          m_battleStartReserved(), m_isBattleTrigger(), m_showDamage(true), pad_30(), pad_31(),
          m_fallHeight(0.0f), m_isProcessed(false) {}

    unsigned int m_damage;      // taken from the hit points
    unsigned int m_dispDamage;  // the number procMsgObjectDamage pops up
    // what dealt it: procMsgObjectDamage maps it to the dead type it notifies (1, a fall, to 3; 4 kills outright)
    int m_type;
    const mm::Vec3* m_pos;         // where the number pops up (none: at the object)
    gf::GF_OBJ_HANDLE* m_attacker;  // who dealt it (-1: the sender)
    // attack flags, read by procMsgObjectDamage; GfGameScene::BattleAchievement::addDamage counts a damage with
    // flag 2 once more (the name is not the original's)
    unsigned char m_attackFlags;
    unsigned char pad_29[0x1];  // the dead message, read by procMsgObjectDamage
    // the battle a damage starts: StateField::recieveMessage hands both to MsgPcBattleStart (the names are not the
    // original's)
    unsigned char m_battleStartType;
    unsigned char m_battleStartParam;
    unsigned char m_battleStartReserved[0x2];  // the name is not the original's
    bool m_isBattleTrigger;  // the name is not the original's
    bool m_showDamage;          // procMsgObjectDamage pops the number up while it is set
    // procMsgObjectDamage's switches, two separate bytes (DeadColCheckPlugin::update clears them apart): no hit-point
    // loss (0x30), no death notice (0x31)
    unsigned char pad_30[0x1];
    unsigned char pad_31[0x1];
    float m_fallHeight;         // FallDamagePlugin::onDeactivate's: the height of the fall that dealt it
    bool m_isProcessed;         // procMsgObjectDamage sets it once it has taken the damage
};

}  // namespace gf

#endif
