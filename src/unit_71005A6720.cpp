// Switch 2 only (Mercenaries Plus): GfComBehaviorWaveDefense, the behavior of the object a defense mission guards.
// No symbol, RTTI or donor names the class or this unit.
#include "gf/FileStaticVec3.h"  // Switch 2: this unit constructs its two constants (its static initializer)
#include "classes/gf/unit_71005A6720.h"
#include "classes/gf/unit_710054C580.h"
#include "classes/gf/unit_710054ECC0.h"
#include "classes/gf/unit_71004BDBA0.h"
#include "classes/gf/unit_71005439D0.h"
#include "classes/gf/unit_71005B5620.h"
#include "classes/gf/unit_71005B5DC0.h"
#include "classes/gf/unit_71005B9C90.h"
#include "classes/gf/unit_71005BF9A0.h"
#include "classes/gf/GfBdatMP.h"
#include "classes/gf/GfComSlot.h"
#include "classes/gf/GfComSound.h"
#include "classes/gf/GfObj.h"
#include "classes/gmk/AGmkBase.h"
#include "classes/gmk/TUnk_E47640.h"
#include "classes/fw/FrameworkMemory.h"
#include "classes/mm/mtl/IAllocator.h"
#include "fw/Transform.h"
#include "fw/UpdateInfo.h"
#include "gf/GfPlayFactory.h"
#include "gf/MsgPcFieldNotifyAction.h"
#include "mm/Mat44.h"

namespace gf {

bool GfComBehaviorWaveDefense::recieveMessage(fw::MessageObject* sender, fw::Message& msg) {
    switch (msg.m_id) {
    case MsgPcFieldNotifyAction::ID:
        procMsgPcFieldNotifyAction(sender, static_cast<MsgPcFieldNotifyAction&>(msg));
        return true;
    }
    return false;
}

inline void GfComBehaviorWaveDefense::procMsgPcFieldNotifyAction(fw::MessageObject* sender,
                                                                  MsgPcFieldNotifyAction& msg) {
    if (msg.m_action != 0) {
        return;
    }
    gmk::AGmkBase* gmk = gmk::getBindedGmkInst(getObj()->m_handle);
    if (gmk == nullptr) {
        return;
    }
    gmk->getGmkType();  // asked and not used (GfComBehaviorGmk switches on it here)
    if (GfPlayFactory::fn_710038DDE0(getObj()->m_handle)) {
        gmk->onPlayerAccessed(getObj()->m_handle);
        m_property->m_flags |= 2;
    }
}

GfComBehaviorWaveDefense::GfComBehaviorWaveDefense()
    : m_property(nullptr), m_sound(nullptr), m_hit(nullptr), m_menuContext(nullptr), m_hitOffset(0.0f, 0.0f, 0.0f) {}

GfComBehaviorWaveDefense::~GfComBehaviorWaveDefense() {}

void GfComBehaviorWaveDefense::fn_71005A6950() {
    m_property = getObj()->getComponent<TUnk_E3FD08>(GFCOM_SLOT_PROPERTY);
    fn_71005A6A60();
    gmk::AGmkBase* gmk = gmk::getBindedGmkInst(getObj()->m_handle);
    if (gmk->getGmkType() == gmk::TUnk_E47640::TYPE) {
        m_sound = getObj()->getComponent<GfComSound>(GFCOM_SLOT_SOUND);
        GfWaveBattleDefense* defense = GfGameWaveBattle::sys()->fn_710054D590()->m_objective->m_defense;
        if (defense != nullptr) {
            fn_71005A6B50(defense->m_colliderId, defense->m_colliderShape, defense->m_colliderOffset);
        }
    }
}

void GfComBehaviorWaveDefense::fn_71005A6A60() {
    gmk::AGmkBase* gmk = gmk::getBindedGmkInst(getObj()->m_handle);
    m_menuKind = 3;
    if (gmk->getGmkType() == gmk::TUnk_E47640::TYPE) {
        m_menuKind = 0;
        GfGameWaveBattle::sys()->fn_710054D6E0()->fn_710055F990(getObj()->m_handle, m_menuContext);
        return;
    }
    m_property->fn_71005B9F00();
    int moverCount = m_property->m_movers.size();
    if (moverCount != 0) {
        m_menuKind = 1;
        GfGameWaveBattle::sys()->fn_710054D6E0()->fn_710055FA80(getObj()->m_handle, m_menuContext);
    } else {
        m_menuKind = 2;
        GfGameWaveBattle::sys()->fn_710054D6E0()->fn_710055FA00(getObj()->m_handle, m_menuContext);
    }
}

void GfComBehaviorWaveDefense::fn_71005A6B50(unsigned short id, unsigned short shape, mm::Vec3 offset) {
    GfObj* obj = getObj();
    GfBdatMP* bdat = GfBdatMP::sys();
    if (shape == 0) {
        GfComWaveHitBox* box = new (fw::FrameworkMemory::getAllocator(5), 16, MM_NEW_FILE, MM_NEW_LINE) GfComWaveHitBox();
        obj->registComponentLocal(5, box);  // the hit component's slot (GfComSlot names none)
        box->fn_71005B5EB0(mm::Vec3(bdat->fn_7100237A60(id), bdat->fn_7100237A70(id), bdat->fn_7100237A80(id)));
        m_hit = box;
    } else if (shape == 1) {
        GfComWaveHitCapsule* capsule =
            new (fw::FrameworkMemory::getAllocator(5), 16, MM_NEW_FILE, MM_NEW_LINE) GfComWaveHitCapsule();
        obj->registComponentLocal(5, capsule);
        capsule->fn_71005B61D0(bdat->fn_7100237A90(id));
        capsule->fn_71005B6200(bdat->fn_7100237AA0(id));
        m_hit = capsule;
    } else if (shape == 2) {
        GfComWaveHitSphere* sphere =
            new (fw::FrameworkMemory::getAllocator(5), 16, MM_NEW_FILE, MM_NEW_LINE) GfComWaveHitSphere();
        obj->registComponentLocal(5, sphere);
        sphere->fn_71005B6500(bdat->fn_7100237AB0(id));
        m_hit = sphere;
    }
    m_hit->fn_71005B5DB0(static_cast<IWaveHitListener*>(this));
    m_hit->fn_71005B5DA0(1);
    m_hit->fn_71005B5CC0(true);
    m_hit->fn_71005B5C50(true);
    m_hitOffset = offset;
}

void GfComBehaviorWaveDefense::fn_71005A6D60() {
    fn_71005A6E40();
    if (m_hit != nullptr) {
        GfObj* obj = getObj();
        if (GfGameWaveBattle::sys()->fn_710054D590()->m_objective->m_defense->m_colliderShape <= 2) {
            obj->removeComponentLocal(5);
        }
        m_hit = nullptr;
    }
    m_property = nullptr;
}

void GfComBehaviorWaveDefense::fn_71005A6E40() {
    switch (m_menuKind) {
    case 0:
        GfGameWaveBattle::sys()->fn_710054D6E0()->fn_710055FB00(m_menuContext);
        break;
    case 1:
        GfGameWaveBattle::sys()->fn_710054D6E0()->fn_710055FBC0(m_menuContext);
        break;
    case 2:
        GfGameWaveBattle::sys()->fn_710054D6E0()->fn_710055FB60(m_menuContext);
        break;
    }
}

void GfComBehaviorWaveDefense::update(const fw::UpdateInfo& info) {
    if (m_hit != nullptr) {
        fw::Transform transform;
        transform.rotation = m_property->m_initTransform.rotation;
        const mm::Mat44& world = m_property->fn_71005BA060();
        // all three before the stores (the original loads the matrix's z column ahead of them)
        float x =
            m_hitOffset.x * world.m[0][0] + m_hitOffset.y * world.m[1][0] + m_hitOffset.z * world.m[2][0] + world.m[3][0];
        float y =
            m_hitOffset.x * world.m[0][1] + m_hitOffset.y * world.m[1][1] + m_hitOffset.z * world.m[2][1] + world.m[3][1];
        float z =
            m_hitOffset.x * world.m[0][2] + m_hitOffset.y * world.m[1][2] + m_hitOffset.z * world.m[2][2] + world.m[3][2];
        transform.position.x = x;
        transform.position.y = y;
        transform.position.z = z;
        m_hit->fn_71005B5EF0(transform);
    }
    fn_71005A6FC0();
    m_property->fn_71005BA0C0(info.m_deltaTime);
}

void GfComBehaviorWaveDefense::fn_71005A6FC0() {
    GfGameWaveBattle* battle = GfGameWaveBattle::sys();
    int id = battle->fn_710054D630()->fn_7100556E20(m_property->getObj()->m_handle);
    if (id >= 0) {
        mm::Vec3 pos = m_property->m_initTransform.position;
        pos.y += m_property->m_rateB;
        mm::Vec3 dir;
        m_property->fn_71005BA010(dir);
        battle->fn_710054D590()->m_effectCtrl->fn_710055CD00(id, pos, dir);
    }
}

unsigned int GfComBehaviorWaveDefense::fn_71005A8CE0() const {
    return 0;
}

void GfComBehaviorWaveDefense::fn_71005A8D00(GfWaveBattleHitShape* shape, GfWaveBattleHitShape* other) {
    unsigned int id = static_cast<IWaveHitListener*>(other->m_user)->fn_71005A8CE0();
    TUnk_E3FF08* counter = m_property->m_counter;
    if (counter->fn_71005BFB00(id)) {
        return;
    }
    counter->fn_71005BFC20(id);
    GfGameWaveBattle* battle = GfGameWaveBattle::sys();
    GfWaveBattleParty* party = battle->fn_710054D590();
    GfWaveBattleAttackInfo* info = nullptr;
    if (party->m_attackTable->fn_710054F6E0(id, info)) {
        int power = info->m_attackPower;
        int damage = party->m_bonus->fn_710055A660() * power;
        counter->m_restNum -= damage;
        const mm::Vec3& pos = m_property->m_initTransform.position;
        unsigned char side = info->m_side;
        battle->fn_710054D6E0()->fn_710055FE70(damage, side, pos, false, false, false, false);
        m_sound->playSe("btl_sys_009", 0.3f, mm::Vec3::zero, true);
    }
}

mm::mtl::RTTI GfComBehaviorWaveDefense::m_rtti("", &GfComBehavior::m_rtti, nullptr);

}  // namespace gf
