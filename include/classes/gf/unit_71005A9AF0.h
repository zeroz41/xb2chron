#ifndef CLASSES_GF_UNIT_71005A9AF0_H
#define CLASSES_GF_UNIT_71005A9AF0_H

#include "mm/mtl/RTTI.h"
#include "mm/mtl/Vector.h"
#include "classes/gf/GfComBehavior.h"

namespace fw { class Message; }
namespace fw { class MessageObject; }
namespace fw { class UpdateInfo; }
namespace gf { class GfComAsm; }
namespace gf { class GfComPropertyWaveWeapon; }
namespace gf { class MsgObjectForceWeaponMount; }
namespace gf { class MsgObjectNotifyAsmCallback; }

namespace gf {
// Switch 2 only (Mercenaries Plus): the behavior component (0xB0 bytes, table lbl_7100E3ED30, m_rtti lbl_71011B2710
// naming GfComBehavior's as its base) of a wave-battle weapon object: GfComBehaviorWeapon's messages and command
// queue (the same "weaponTrans"/"battleStartEnd" annotations and "idle"/"btidle" states), plus the object's asm
// component and wave weapon property cached by fn_71005AA010 (GfObjFactory's builder fn_710061C860 calls it after the
// constructor; fn_7100621AE0 forgets the property with fn_71005AA0C0). Its update waits while the wave battle's menu
// stops time, and takes its animation speed and fades from the property. Switch 2 keeps no class names (its m_rtti
// names ""); no symbol or donor names it (the class name is not the original's: the wave sibling of
// GfComBehaviorWeapon, as GfComPropertyWaveWeapon is its property's).
class GfComBehaviorWaveWeapon : public ::gf::GfComBehavior {
public:
    GfComBehaviorWaveWeapon();
    virtual const mm::mtl::RTTI* getRTTI() const { return &m_rtti; }  // slot 0
    virtual ~GfComBehaviorWaveWeapon();  // slot 1
    virtual void changeLayer(unsigned int, unsigned int);  // slot 3
    virtual bool recieveMessage(fw::MessageObject*, fw::Message&);  // slot 4
    virtual void update(fw::UpdateInfo const&);  // slot 5
    void procMsgObjectNotifyAsmCallback(fw::MessageObject* sender, MsgObjectNotifyAsmCallback& msg);
    void procMsgObjectOnChangeWeapon(fw::MessageObject* sender, MsgObjectForceWeaponMount& msg);
    // caches the owner's asm component (GFCOM_SLOT_ANIM) and wave weapon property (GFCOM_SLOT_PROPERTY), none for
    // another kind
    void fn_71005AA010();
    // forgets the property
    void fn_71005AA0C0();
    static mm::mtl::RTTI m_rtti;

    // (the names below are not the original's)
    // the "weaponTrans" annotations' commands, executed on the asm component by the next update (as
    // GfComBehaviorWeapon's)
    mm::mtl::Vector<const char*> m_commands;
    GfComAsm* m_asm;                     // 0xA0: fn_71005AA010's
    GfComPropertyWaveWeapon* m_property;  // 0xA8: fn_71005AA010's
};
}  // namespace gf

#endif
