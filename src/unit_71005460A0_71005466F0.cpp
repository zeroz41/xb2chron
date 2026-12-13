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

}
