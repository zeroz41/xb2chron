// Switch 2 only: the wave battle player's behavior component (GfComBehaviorWavePlayer, see its header; the name is
// not the original's). Its setup, update, hit and cleanup are not written yet.
#include "gf/FileStaticVec3.h"  // Switch 2: this unit constructs its two constants (its static initializer)
#include "classes/gf/unit_71005A7230.h"
#include "classes/gf/unit_71005B0B00.h"
#include "classes/gf/unit_71005B16C0.h"
#include "classes/gf/unit_71005B1FF0.h"
#include "classes/gf/unit_71005B2AE0.h"
#include "classes/gf/unit_71005B3750.h"
#include "classes/gf/unit_71005B4260.h"
#include "classes/gf/unit_71005B5620.h"
#include "classes/gf/unit_71005BA290.h"
#include "classes/gf/GfAllocator.h"
#include "classes/gf/GfBdatChrBlMP.h"
#include "classes/gf/GfComDynamics.h"
#include "classes/gf/GfComSound.h"
#include "classes/gf/unit_710054C580.h"
#include "classes/gf/unit_71005AA300.h"
#include "classes/gf/unit_71005AB250.h"
#include "classes/gf/EyeBlinkPlugin.h"
#include "classes/gf/FootIkControllerPlugin.h"
#include "classes/gf/FootStepPlugin.h"
#include "classes/gf/LipSyncPlugin.h"
#include "classes/gf/GfObj.h"
#include "mm/mtl/FixStr.h"
#include "classes/gf/unit_71005BD540.h"
#include "classes/gf/unit_71005BF9A0.h"
#include "classes/gf/GfComAsm.h"
#include "classes/gf/GfMountManager.h"
#include "classes/gf/GfWeapon.h"
#include "gf/CallBackCache.h"
#include "gf/GfObjUtil.h"
#include "anm/AsmAnnotetion.h"
#include "classes/gf/unit_71005B5DC0.h"
#include "classes/gf/GfBdatMP.h"
#include "classes/gf/GfComCollider.h"
#include "classes/gf/GfDataBdat.h"
#include "classes/gf/DataParamAcc.h"
#include "gf/GfBdatId.h"
#include "plugin/Bdat.h"
#include "classes/fw/FrameworkMemory.h"
#include "classes/mm/mtl/IAllocator.h"
#include <string.h>

namespace gf {

GfComBehaviorWavePlayer::GfComBehaviorWavePlayer()
    : m_asm(nullptr), m_dynamics(nullptr), m_property(nullptr), m_sound(nullptr), m_menuContext(nullptr),
      m_hit(nullptr), m_coliObject(nullptr), m_value(0), m_rate(0.0f), m_time(0.0f), m_paramA(0.0f), m_paramB(0.0f),
      m_paramC(0.0f), m_offset(mm::Vec3::zero), m_hfsm(getAllocator(ALLOCATOR(0))) {}

GfComBehaviorWavePlayer::~GfComBehaviorWavePlayer() {}

void GfComBehaviorWavePlayer::fn_71005A7430() {
    m_asm = m_owner->getComponent<GfComAsm>(GFCOM_SLOT_ANIM);
    m_dynamics = m_owner->getComponent<GfComDynamics>(GFCOM_SLOT_DYNAMICS);
    m_property = m_owner->getComponent<TUnk_E3FD40>(GFCOM_SLOT_PROPERTY);
    m_sound = m_owner->getComponent<GfComSound>(GFCOM_SLOT_SOUND);
    m_coliObject = m_owner->getComponent<GfComCollider>(GFCOM_SLOT_COLLIDER)->getColiObject(0);
    GfComAsm* asmCom = m_asm;
    asmCom->m_callbacks[0].name = "system";
    asmCom->m_callbacks[0].delegate.set(static_cast<GfComBehavior*>(this), &GfComBehavior::callbackAnim);
    DataParamAcc acc(m_property->getObj()->m_handle);
    int weaponType = acc.getWeaponType(-1, false);
    m_asm->setVariable("V_weaponselect", weaponType);
    unsigned char* fp = GfDataBdat::getFP(BDAT_MP_Common);
    m_value = static_cast<unsigned short>(Bdat::getValCheck(fp, "Value", 48, 2));
    m_rate = static_cast<unsigned short>(Bdat::getValCheck(fp, "Value", 47, 2)) * 0.01f;
    m_paramA = static_cast<unsigned short>(Bdat::getValCheck(fp, "Value", 27, 2)) * 0.01f;
    m_paramB = static_cast<unsigned short>(Bdat::getValCheck(fp, "Value", 43, 2)) * 0.01f;
    m_paramC = static_cast<unsigned short>(Bdat::getValCheck(fp, "Value", 35, 2)) * 0.01f;
    unsigned int chrId = m_property->fn_71005BB1B0();
    int offsetId = GfBdatChrBlMP::sys()->fn_71001F4DA0(chrId);
    GfGameWaveBattle::sys()->fn_710054D6E0()->fn_710055FC20(getObj()->m_handle, offsetId, m_menuContext);
    fn_71005A7730();
    fn_71005A7900();
    m_hfsm.setState(0);
}

void GfComBehaviorWavePlayer::fn_71005A7730() {
    m_pluginManager.beginSetup(*this, 6);
    m_pluginManager.setCreator(0, &FootStepPlugin::create, true);
    m_pluginManager.setCreator(1, &EyeBlinkPlugin::create, true);
    m_pluginManager.setCreator(2, &LipSyncPlugin::create, true);
    m_pluginManager.setCreator(3, &FootIkControllerPlugin::create, true);
    m_pluginManager.setCreator(4, &WavePlayerTargetIKPlugin::create, true);
    m_pluginManager.setCreator(5, &WavePlayerAccessPlugin::create, true);
    m_pluginManager.endSetup();
    if (LipSyncPlugin* lipSync = getPlugin<LipSyncPlugin>(2)) {
        lipSync->setActivate(true);
    }
    if (WavePlayerTargetIKPlugin* targetIK = getPlugin<WavePlayerTargetIKPlugin>(4)) {
        targetIK->setActivate(true);
    }
    if (WavePlayerAccessPlugin* access = getPlugin<WavePlayerAccessPlugin>(5)) {
        access->setActivate(true);
    }
}

void GfComBehaviorWavePlayer::fn_71005A7900() {
    m_hfsm.beginSetup(this, 19, 3);
    m_hfsm.registerState<PlayerStateField>(0, -1);
    m_hfsm.registerState<PlayerStatePutAwayWeapon>(1, 0);
    m_hfsm.registerState<PlayerStateBattle>(2, -1);
    m_hfsm.registerState<PlayerStateReadyWeapon>(3, 2);
    m_hfsm.registerState<PlayerStateIdle>(4, 2);
    m_hfsm.registerState<PlayerStateMove>(5, 2);
    m_hfsm.registerState<PlayerStateAttack>(6, 2);
    m_hfsm.registerState<PlayerStateGuard>(7, 2);
    m_hfsm.registerState<PlayerStateFeverTimeDirection>(8, 2);
    m_hfsm.registerState<PlayerStateFieldGimmick>(9, 2);
    m_hfsm.registerState<PlayerStateRoleArts>(10, 2);
    m_hfsm.registerState<PlayerStateSpecialArts>(11, 2);
    m_hfsm.registerState<PlayerStateSpecialArtsDirection>(12, 11);
    m_hfsm.registerState<PlayerStateSpecialArtsAttack>(13, 11);
    m_hfsm.registerState<PlayerStateBlowAway>(14, 2);
    m_hfsm.registerState<PlayerStateDown>(15, 2);
    m_hfsm.registerState<PlayerStateWakeUp>(16, 2);
    m_hfsm.registerState<PlayerStateDead>(17, 2);
    m_hfsm.registerState<PlayerStateDeadEnd>(18, 2);
    m_hfsm.endSetup();
}

void GfComBehaviorWavePlayer::fn_71005A7D00() {
    m_hfsm.cleanup();
    m_pluginManager.cleanup();
    GfGameWaveBattle::sys()->fn_710054D6E0()->fn_710055FC90(m_menuContext);
    fn_71005A7DB0();
    m_dynamics->m_updater.m_timeScale = 1.0f;
    m_dynamics->m_forceHighLevel = false;
    m_asm = nullptr;
    m_dynamics = nullptr;
    m_property = nullptr;
    m_sound = nullptr;
}

void GfComBehaviorWavePlayer::fn_71005A7DB0() {
    if (m_hit != nullptr) {
        GfObj* obj = getObj();
        if (GfBdatChrBlMP::sys()->fn_71001F4CF0(m_property->fn_71005BB1B0()) <= 2) {
            obj->removeComponentLocal(5);  // the hit component's slot (GfComSlot names none)
        }
        m_hit = nullptr;
    }
}

unsigned int GfComBehaviorWavePlayer::fn_71005A8080() const {
    return m_hfsm.m_pState->m_stateID;
}

void GfComBehaviorWavePlayer::fn_71005A8090(unsigned int id, unsigned char attribute, float volume) {
    if (id == 0) {
        return;
    }
    mm::mtl::FixStr<32> name;
    name.format("btl_sys_%03d", id);
    int saved = m_sound->getAttributeVariable();
    m_sound->setAttributeVariable(attribute);
    m_sound->playSe(name.m_str, volume, mm::Vec3::zero, true);
    m_sound->setAttributeVariable(saved);
}

// "volumeFade": the fade the annotation's text gives (in for type 0), over its frames at the current state's clip
// rate, started on the wave weapon property of each object the player's weapon holds (alpha and volume)
void GfComBehaviorWavePlayer::procAnimCallback(GfComAsm* com, const CallBackCache& cache) {
    if (m_property == nullptr || strcmp(cache.m_event->m_name, "volumeFade") != 0) {
        return;
    }
    GfWeapon* weapon = GfMountManager::getGfWeapon(m_property->getObj()->m_handle, GFATTACH(0));
    if (weapon == nullptr) {
        return;
    }
    GfFadeInfo info;
    if (!GfObjUtil::parseFadeParam(cache.m_event->m_text, &info)) {
        return;
    }
    float invFps = 0.0f;
    com->getClipInvFps(com->getStateName(AnimLayer(0)), 0, &invFps);
    float time = info.m_frames * invFps;
    for (int i = 0; i < 10; i++) {
        GfObj* obj = GfObjUtil::getObj(weapon->getObjHandles()[i]);
        if (obj == nullptr) {
            continue;
        }
        GfComPropertyWaveWeapon* property = obj->getComponent<GfComPropertyWaveWeapon>(GFCOM_SLOT_PROPERTY);
        if (property != nullptr) {
            bool in = info.m_type == 0;
            int kind = m_property->fn_71005BBFA0();
            property->m_fade.fn_71005C0640(time, in, kind);
            property->m_fade.fn_71005C06E0(time, in, kind);
        }
    }
}

unsigned int GfComBehaviorWavePlayer::fn_71005A8CE0() const {
    return 0;
}

mm::mtl::RTTI GfComBehaviorWavePlayer::m_rtti("", &GfComBehavior::m_rtti, nullptr);

}  // namespace gf
