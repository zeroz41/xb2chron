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

namespace gf {

GfComBehaviorWavePlayer::GfComBehaviorWavePlayer()
    : m_asm(nullptr), m_dynamics(nullptr), m_property(nullptr), m_sound(nullptr), m_menuContext(nullptr),
      m_hit(nullptr), m_colliderData(nullptr), m_value(0), m_rate(0.0f), m_time(0.0f), m_paramA(0.0f), m_paramB(0.0f),
      m_paramC(0.0f), m_offset(mm::Vec3::zero), m_hfsm(getAllocator(ALLOCATOR(0))) {}

GfComBehaviorWavePlayer::~GfComBehaviorWavePlayer() {}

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

unsigned int GfComBehaviorWavePlayer::fn_71005A8CE0() const {
    return 0;
}

mm::mtl::RTTI GfComBehaviorWavePlayer::m_rtti("", &GfComBehavior::m_rtti, nullptr);

}  // namespace gf
