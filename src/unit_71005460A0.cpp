#include "classes/gf/unit_71005460A0.h"
#include "classes/gf/GfBdatMP.h"
#include "mm/mtl/Delegate.h"
#include "gf/FileStaticVec3.h"   // Switch 2: this unit constructs its two constants
#include "classes/gf/unit_710054C580.h"
#include "classes/gf/GfComAsm.h"
#include "classes/gf/LipSyncPlugin.h"
#include "classes/fw/CameraManager.h"
#include <cmath>
#include "classes/gf/GfFobjManager.h"
#include "classes/fw/EffectManager.h"
#include "gf/GfObjAcc.h"

namespace gf {

GfWaveBattlePad::GfWaveBattlePad(mm::mtl::IAllocator* allocator) : PadRelay(allocator), m_listener(nullptr) {}

GfWaveBattlePad::~GfWaveBattlePad() {}

void GfWaveBattlePad::fn_71005460E0(int padNo, IGfWaveBattlePadListener* listener) {
    m_listener = listener;
    bind(padNo, 5);
    bindAction("attack", this, &GfWaveBattlePad::fn_7100546450);
    bindAction("guard", this, &GfWaveBattlePad::fn_7100546460);
    bindAction("role_arts", this, &GfWaveBattlePad::fn_7100546470);
    bindAction("special_arts", this, &GfWaveBattlePad::fn_7100546480);
    bindAction("field_gimmick", this, &GfWaveBattlePad::fn_7100546490);
    bindAction("fever_time", this, &GfWaveBattlePad::fn_71005464A0);
    bindAction("pause", this, &GfWaveBattlePad::fn_71005464B0);
    bindAction("change_character_l", this, &GfWaveBattlePad::fn_71005464C0);
    bindAction("change_character_r", this, &GfWaveBattlePad::fn_71005464D0);
    bindAction("change_target_l", this, &GfWaveBattlePad::fn_71005464E0);
    bindAction("change_target_r", this, &GfWaveBattlePad::fn_71005464F0);
    bindAction("reset_camera", this, &GfWaveBattlePad::fn_7100546500);
    bindAction("reset_target", this, &GfWaveBattlePad::fn_7100546510);
    bindAction("help", this, &GfWaveBattlePad::fn_7100546520);
    bindAxis("move_front", this, &GfWaveBattlePad::fn_7100546630);
    bindAxis("move_right", this, &GfWaveBattlePad::fn_7100546640);
    bindAxis("camera_front", this, &GfWaveBattlePad::fn_7100546650);
    bindAxis("camera_right", this, &GfWaveBattlePad::fn_7100546660);
}

void GfWaveBattlePad::fn_7100546450() {
    m_listener->onAttack();
}

void GfWaveBattlePad::fn_7100546460() {
    m_listener->onGuard();
}

void GfWaveBattlePad::fn_7100546470() {
    m_listener->onRoleArts();
}

void GfWaveBattlePad::fn_7100546480() {
    m_listener->onSpecialArts();
}

void GfWaveBattlePad::fn_7100546490() {
    m_listener->onFieldGimmick();
}

void GfWaveBattlePad::fn_71005464A0() {
    m_listener->onFeverTime();
}

void GfWaveBattlePad::fn_71005464B0() {
    m_listener->onPause();
}

void GfWaveBattlePad::fn_71005464C0() {
    m_listener->onChangeCharacterL();
}

void GfWaveBattlePad::fn_71005464D0() {
    m_listener->onChangeCharacterR();
}

void GfWaveBattlePad::fn_71005464E0() {
    m_listener->onChangeTargetL();
}

void GfWaveBattlePad::fn_71005464F0() {
    m_listener->onChangeTargetR();
}

void GfWaveBattlePad::fn_7100546500() {
    m_listener->onResetCamera();
}

void GfWaveBattlePad::fn_7100546510() {
    m_listener->onResetTarget();
}

void GfWaveBattlePad::fn_7100546520() {
    m_listener->onHelp();
}

void GfWaveBattlePad::fn_7100546630(float value) {
    m_listener->onMoveFront(value);
}

void GfWaveBattlePad::fn_7100546640(float value) {
    m_listener->onMoveRight(value);
}

void GfWaveBattlePad::fn_7100546650(float value) {
    m_listener->onCameraFront(value);
}

void GfWaveBattlePad::fn_7100546660(float value) {
    m_listener->onCameraRight(value);
}

void GfWaveBattlePad::fn_7100546670() {
    unbind();
    m_listener = nullptr;
}

void GfWaveBattlePad::fn_71005466A0() {
    update();
}

GfWaveBattleArtsScene::GfWaveBattleArtsScene(GfWaveBattleGameSpeed* gameSpeed, GfWaveBattleObjWatcher* watcher,
                                             GfWaveBattleEffectCtrl* effectCtrl,
                                             GfWaveBattleMenuContexts* menuContexts, GfWaveBattleObjListener* listener)
    : m_gameSpeed(gameSpeed), m_watcher(watcher), m_effectCtrl(effectCtrl), m_menuContexts(menuContexts),
      m_listener(listener), m_obj(nullptr), m_comAsm(nullptr), m_lipSync(nullptr), m_camera(nullptr),
      m_browWeight(0.0f), m_eyeWeight(0.0f), m_speedApplied(false), m_active(false), m_withMenu(false) {}

GfWaveBattleArtsScene::~GfWaveBattleArtsScene() {
    if (m_camera) {
        fw::CameraManager::get()->m_layers[0].pop(m_camera, 0.0f);
        m_camera = nullptr;
    }
}

const char* g_waveBattleBrowArts = "S_brow_arts";
const char* g_waveBattleEyeArts = "S_eye_arts";

void GfWaveBattleArtsScene::fn_7100546B60(bool keepMenu) {
    m_speedApplied = false;
    m_active = false;
    GfFobjManager::get()->m_gottenEffect.fn_71002DACE0(true);
    fw::EffectManager::sys()->fn_7100174300(true);
    m_listener->fn_710055AF00(true);
    m_effectCtrl->fn_710055D340(true);
    m_watcher->fn_71005589D0(true);
    m_watcher->fn_7100558820(true);
    m_watcher->fn_71005585F0(true);
    m_watcher->fn_7100558760(true);
    m_watcher->fn_71005587F0(true);
    m_watcher->fn_7100558440(true);
    m_watcher->fn_71005583A0(true);
    if (m_withMenu == true) {
        m_menuContexts->fn_710055F8A0();
    }
    if (!keepMenu) {
        m_menuContexts->fn_710055F730();
    }
    fw::CameraManager::get()->m_layers[0].pop(m_camera, 0.0f);
    m_camera = nullptr;
    GfObjAcc acc(m_obj);
    acc.setCameraFadeDisableForBattle(false);
    m_gameSpeed->fn_710055F250(0);
    m_lipSync->setSpeed(1.0f);
    m_lipSync = nullptr;
    m_comAsm->easeOut(g_waveBattleEyeArts, 0.1f, AnimLayer(3));
    m_comAsm->easeOut(g_waveBattleBrowArts, 0.1f, AnimLayer(5));
    m_obj = nullptr;
    m_comAsm = nullptr;
}

void GfWaveBattleArtsScene::fn_7100546D20(const fw::UpdateInfo& info) {
    if (m_active == true && !m_speedApplied) {
        float speed = info.m_speed;
        if (!(::fabsf(speed) <= 1e-6f) && !(::fabsf(speed - 1.0f) <= 1e-6f)) {
            float scale = 1.0f / speed;
            if (m_browWeight > 0.0f) {
                m_comAsm->easeIn(g_waveBattleBrowArts, 0.1f, AnimLayer(5));
                m_comAsm->setSpeedAdditiveState(g_waveBattleBrowArts, scale, AnimLayer(5));
                m_comAsm->setWeightAdditiveState(g_waveBattleBrowArts, m_browWeight, AnimLayer(5));
            }
            if (m_eyeWeight > 0.0f) {
                m_comAsm->easeIn(g_waveBattleEyeArts, 0.1f, AnimLayer(3));
                m_comAsm->setSpeedAdditiveState(g_waveBattleEyeArts, scale, AnimLayer(3));
                m_comAsm->setWeightAdditiveState(g_waveBattleEyeArts, m_eyeWeight, AnimLayer(3));
            }
            m_lipSync->setSpeed(scale);
            m_speedApplied = true;
        }
    }
}

bool GfWaveBattleArtsScene::fn_7100546E80(GfObj* obj) {
    if (m_menuContexts->fn_710055F8B0()) {
        return false;
    }
    if (m_obj != nullptr) {
        return false;
    }
    m_obj = obj;
    return true;
}

bool GfWaveBattleArtsScene::fn_7100546EE0() {
    GfObj* obj = m_obj;
    if (obj != nullptr) {
        m_obj = nullptr;
    }
    return obj != nullptr;
}

bool GfWaveBattleArtsScene::fn_7100546F00() const {
    return m_camera.get() != nullptr;
}

mm::Vec3 fn_7100547E10(unsigned int id) {
    GfBdatMP* bdat = GfBdatMP::sys();
    mm::Vec3 offset;
    if (id >= bdat->fn_71002379E0() && id < bdat->fn_71002379F0()) {
        offset.x = bdat->fn_7100237A30(id);
        offset.z = bdat->fn_7100237A50(id);
        offset.y = 0.0f;
    }
    return offset;
}

float fn_7100547E90(unsigned int id) {
    GfBdatMP* bdat = GfBdatMP::sys();
    float rot = 0.0f;
    if (id >= bdat->fn_71002379E0() && id < bdat->fn_71002379F0()) {
        rot = bdat->fn_7100237A40(id) * 0.017453292f;
    }
    return rot;
}

}  // namespace gf
