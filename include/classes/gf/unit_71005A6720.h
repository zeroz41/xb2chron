#ifndef CLASSES_GF_UNIT_71005A6720_H
#define CLASSES_GF_UNIT_71005A6720_H

#include "classes/gf/GfComBehavior.h"
#include "classes/gf/unit_71005A7230.h"
#include "mm/Vec3.h"

namespace fw { class Message; }
namespace fw { class MessageObject; }
namespace fw { class UpdateInfo; }
namespace gf { class GfComSound; }
namespace gf { class GfComWaveHit; }
namespace gf { class GfMenuCallContext; }
namespace gf { class GfWaveBattleHitShape; }
namespace gf { class MsgPcFieldNotifyAction; }
namespace gf { class TUnk_E3FD08; }

namespace gf {
// Switch 2 only (Mercenaries Plus): the behavior component (0xD0 bytes, table lbl_7100E3EC20, m_rtti lbl_71011B2690
// naming GfComBehavior's as its base) of the object a defense mission guards: bound to a gimmick of kind 0x41
// (gmk::TUnk_E47640), it makes its hit component from the mission's MP_DefenseMission collider columns
// (GfWaveBattleDefense), loses the hits' attack power from its property's counter, and opens the field-gimmick menu
// on it. GfObjFactory (fn_710060E1A0, destroyComponent) makes and cleans it up. No symbol, RTTI or donor names it
// (the class, member and field names are not the original's).
class GfComBehaviorWaveDefense : public ::gf::GfComBehavior, public IWaveHitListener {
public:
    GfComBehaviorWaveDefense();
    virtual const mm::mtl::RTTI* getRTTI() const { return &m_rtti; }  // slot 0
    virtual ~GfComBehaviorWaveDefense();  // slot 1
    virtual bool recieveMessage(fw::MessageObject* sender, fw::Message& msg);  // slot 4
    virtual void update(const fw::UpdateInfo& info);  // slot 5
    virtual unsigned int fn_71005A8CE0() const;  // slot 7 (IWaveHitListener slot 2): 0
    // slot 8 (its slot 3): a hit by an attack it has not taken yet takes the attack's power, scaled by the battle's
    // bonus, from its counter's ObjHP, shows the damage and plays "btl_sys_009"
    virtual void fn_71005A8D00(GfWaveBattleHitShape* shape, GfWaveBattleHitShape* other);
    // the PC's action 0 on it: the bound gimmick is told it was accessed when GfPlayFactory::fn_710038DDE0 takes it
    void procMsgPcFieldNotifyAction(fw::MessageObject* sender, MsgPcFieldNotifyAction& msg);
    // sets up: finds its property, opens its menu and, for its gimmick, finds its sound and makes its hit component
    void fn_71005A6950();
    // opens the field-gimmick menu of its kind (escort 0 for its gimmick, else 2 or 1 by its movers)
    void fn_71005A6A60();
    // makes its hit component (GFCOM_SLOT 5) for the collider shape: box, capsule or sphere of MP_Collider row id
    void fn_71005A6B50(unsigned short id, unsigned short shape, mm::Vec3 offset);
    // cleans up: closes its menu, removes its hit component and forgets its property
    void fn_71005A6D60();
    // closes the field-gimmick menu of its kind
    void fn_71005A6E40();
    // shows its hate ring (GfWaveBattleEffectCtrl::fn_710055CD00) for its watcher id
    void fn_71005A6FC0();
    static mm::mtl::RTTI m_rtti;

    TUnk_E3FD08* m_property;  // 0x88: the object's wave property (GFCOM_SLOT_PROPERTY)
    GfComSound* m_sound;      // 0x90
    GfComWaveHit* m_hit;      // 0x98: the hit component fn_71005A6B50 makes
    GfMenuCallContext* m_menuContext;  // 0xA0
    mm::Vec3 m_hitOffset;     // 0xB0: the collider offset, in the object's space
    int m_menuKind;           // 0xC0: 0 escort, 1, 2, 3 none
};
}  // namespace gf

#endif
