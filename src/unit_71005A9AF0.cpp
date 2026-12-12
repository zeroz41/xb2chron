// Switch 2 only (Mercenaries Plus): GfComBehaviorWaveWeapon, the behavior of a wave-battle weapon object, the wave
// sibling of GfComBehaviorWeapon (its message handlers are that class's). No symbol, RTTI or donor names the class or
// this unit.
#include "gf/FileStaticVec3.h"  // Switch 2: this unit constructs its two constants (its static initializer)
#include "gf/GfObjUtil.h"
#include "gf/MsgObjectForceWeaponMount.h"
#include "classes/gf/GfComAsm.h"
#include "classes/gf/GfComModel.h"
#include "classes/gf/SCOM_OBJ_ALPHA.h"
#include "classes/gf/unit_71005A9AF0.h"
#include "classes/gf/unit_71005BD540.h"
#include "classes/gf/unit_710054C580.h"
#include "anm/AsmAnnotetion.h"
#include "gf/MsgObjectNotifyAsmCallback.h"
#include "mm/mtl/FixStr.h"
#include "mm/mtl/Vector.h"
#include "classes/gf/GfAllocator.h"
#include "classes/gf/GfComBehavior.h"
#include "classes/gf/GfComSlot.h"
#include "classes/gf/GfObj.h"
#include "classes/fw/PointerMap.h"
#include "classes/fw/UpdatableObject.h"
#include "fw/Message.h"
#include "string.h"

namespace gf {

bool GfComBehaviorWaveWeapon::recieveMessage(fw::MessageObject* sender, fw::Message& msg) {
    switch (msg.m_id) {
    case MsgObjectNotifyAsmCallback::ID:
        procMsgObjectNotifyAsmCallback(sender, static_cast<MsgObjectNotifyAsmCallback&>(msg));
        break;
    case MsgObjectForceWeaponMount::ID:
        procMsgObjectOnChangeWeapon(sender, static_cast<MsgObjectForceWeaponMount&>(msg));
        break;
    default:
        return false;
    }
    return true;
}

void GfComBehaviorWaveWeapon::procMsgObjectNotifyAsmCallback(fw::MessageObject* sender,
                                                             MsgObjectNotifyAsmCallback& msg) {
    GfComAsm* asmCom = m_owner->getComponent<GfComAsm>(gf::GFCOM_SLOT_ANIM);
    if (asmCom == nullptr) {
        return;
    }
    const anm::AsmAnnotetion* annotation = msg.m_annotation;
    if (strcmp(annotation->m_name, "weaponTrans") == 0) {
        if (annotation->m_type == 1) {
            m_commands.push_back(annotation->m_text);
        }
    } else if (strcmp(annotation->m_name, "battleStartEnd") == 0 && annotation->m_type == 1) {
        GfFadeInfo info;
        if (GfObjUtil::parseFadeParam(annotation->m_text, &info)) {
            float invFps = 0.0f;
            asmCom->getClipInvFps(asmCom->getStateName(AnimLayer(0)), 0, &invFps);
            float time = info.m_frames * invFps;
            if (info.m_type == 0) {
                SCOM_OBJ_ALPHA::create(getObj()->m_handle, time, 1.0f);
            } else if (info.m_type == 1) {
                SCOM_OBJ_ALPHA::create(getObj()->m_handle, time, 0.0f);
            }
        }
    }
}

void GfComBehaviorWaveWeapon::procMsgObjectOnChangeWeapon(fw::MessageObject* sender, MsgObjectForceWeaponMount& msg) {
    mm::mtl::FixStr<64> state("S_");
    if (const char* motion = GfObjUtil::getMotionResourceName(msg.m_handle)) {
        state += motion + 3;
        state += "_";
    }
    GfComAsm* asmCom = m_owner->getComponent<GfComAsm>(gf::GFCOM_SLOT_ANIM);
    if (asmCom == nullptr) {
        return;
    }
    switch (msg.m_mount) {
    case 0:
    case 2:
    case 4:
        state += "idle";
        break;
    case 1:
    case 3:
        state += "btidle";
        break;
    default:
        return;
    }
    asmCom->setState(state.m_str, AnimLayer(0));
}

GfComBehaviorWaveWeapon::GfComBehaviorWaveWeapon()
    : m_commands(getAllocator(ALLOCATOR(0))), m_asm(nullptr), m_property(nullptr) {}

GfComBehaviorWaveWeapon::~GfComBehaviorWaveWeapon() {}

void GfComBehaviorWaveWeapon::fn_71005AA010() {
    m_asm = m_owner->getComponent<GfComAsm>(gf::GFCOM_SLOT_ANIM);
    m_property = m_owner->getComponent<GfComPropertyWaveWeapon>(gf::GFCOM_SLOT_PROPERTY);
}

void GfComBehaviorWaveWeapon::fn_71005AA0C0() {
    m_property = nullptr;
}

void GfComBehaviorWaveWeapon::update(const fw::UpdateInfo& info) {
    GfGameWaveBattle* battle = GfGameWaveBattle::sys();
    if (battle->fn_710054D360() && battle->fn_710054D590()->m_menuCaller->m_stopped) {
        return;
    }
    for (unsigned int i = 0; i < m_commands.size(); i++) {
        if (!m_asm->execCmd(m_commands[i], AnimLayer(0))) {
            m_asm->getStateName(AnimLayer(0));
        }
    }
    m_commands.clear();
    m_asm->setSpeed(m_property->m_animSpeed, AnimLayer(0));
    m_property->m_fade.fn_71005C0430(info);
    // the model shown as the parent object's asm says (as GfComBehaviorWeapon::update does with the weapon's own);
    // the original tests both components against GfComponent's m_rtti only
    GfComponent* model = m_owner->getComponent<GfComponent>(gf::GFCOM_SLOT_MODEL);
    fw::UpdatableObject* owner = m_owner;
    if (owner == nullptr) {
        return;
    }
    const fw::HandlePtr<fw::UpdatableObject>& parentHandle = owner->m_parent;
    if (parentHandle.m_index == 0 || parentHandle.m_map == nullptr ||
        !parentHandle.m_map->isValid(parentHandle.m_index)) {
        return;
    }
    unsigned int index = parentHandle.m_index;
    fw::PointerMap* map = parentHandle.m_map;
    fw::UpdatableObject* parent = static_cast<fw::UpdatableObject*>(map->getPtr(index));
    GfComponent* anim = parent->getComponent<GfComponent>(gf::GFCOM_SLOT_ANIM);
    if (model != nullptr && anim != nullptr) {
        static_cast<GfComModel*>(model)->fn_71005C75D0(static_cast<GfComAsm*>(anim)->fn_710057CE00());
    }
}

void GfComBehaviorWaveWeapon::changeLayer(unsigned int, unsigned int) {}

mm::mtl::RTTI GfComBehaviorWaveWeapon::m_rtti("", &GfComBehavior::m_rtti, nullptr);

}  // namespace gf
