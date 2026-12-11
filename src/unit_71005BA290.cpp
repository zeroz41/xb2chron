// Switch 2 only (Mercenaries Plus): a wave-battle party member's property component (TUnk_E3FD40) and the three
// listeners it hands out (TUnk_E3FD88, TUnk_E3FDB0, TUnk_E3FDE8); see its header. No symbol, RTTI or donor names the
// classes or this unit.
#include "gf/FileStaticVec3.h"  // Switch 2: this unit constructs its two constants ahead of m_rtti
#include "classes/gf/unit_71005BA290.h"
#include "classes/gf/GfComTransform.h"
#include "classes/fw/EffectManager.h"
#include "classes/fw/ReferenceFrame.h"
#include "classes/gf/GfAllocator.h"
#include "classes/navi/NvmshAcObj.h"
#include "gf/GfObjAcc.h"
#include "gf/GfObjUtil.h"
#include "mm/Math.h"
#include "classes/gf/GfBdatChrBlMP.h"
#include "classes/gf/unit_71005519A0.h"
#include "classes/gf/unit_710056B020.h"

namespace gf {

void TUnk_E3FD40::fn_71005BBF80(float duration) {
    if (!(m_state & 0x100)) {
        m_stepTimer.fn_71005C0080(duration);
    }
}

void TUnk_E3FD40::fn_71005BBA70() {
    if (GfTargetProperty* target = m_target.get()) {
        target->m_target = reinterpret_cast<GF_OBJ_HANDLE*>(-1);
    }
    GfGameWaveBattle* battle = GfGameWaveBattle::sys();
    GfWaveBattleObjWatcher* watcher = battle->fn_710054D630();
    GfWaveBattleMenuContexts* menus = battle->fn_710054D6E0();
    watcher->fn_7100558C20(reinterpret_cast<GF_OBJ_HANDLE*>(-1));
    menus->fn_710055FE00(reinterpret_cast<GF_OBJ_HANDLE*>(-1));
}

const fw::Transform* TUnk_E3FD40::fn_71005BBF10() {
    GfObj* obj = GfObjUtil::getObj(m_target->m_target);
    if (obj == nullptr) {
        return nullptr;
    }
    return &obj->findComponent<GfComTransform>(GFCOM_SLOT_TRANSFORM)->m_frame->getWorldTransform();
}

void TUnk_E3FD40::fn_71005BC320(unsigned int id) { m_ids.insert(id); }

float TUnk_E3FD40::fn_71005BC350() const { return m_levels[m_count].m_value; }

const mm::Vec3& TUnk_E3FD40::fn_71005BC370() const { return m_levels[m_count].m_pos; }

const mm::Vec3& TUnk_E3FD40::fn_71005BC390() const { return m_levels[m_count].m_pos2; }

void TUnk_E3FD40::fn_71005BC3F0() {
    if (m_padSlot->m_enabled) {
        return;
    }
    fn_71005BC4B0();
    if (m_padEnable & 0x4) {
        m_padActions |= 0x1;
    }
}

void TUnk_E3FD40::fn_71005BC450() {
    if (m_padSlot->m_enabled) {
        return;
    }
    fn_71005BC4B0();
    if (m_padEnable & 0x8) {
        m_padActions |= 0x20;
    }
}

void TUnk_E3FD40::fn_71005BC4B0() {
    if (m_padSlot->m_enabled) {
        return;
    }
    if (m_navi != nullptr) {
        m_navi->m_flags &= ~2;
    }
    m_markOffset = mm::Vec3::zero;
    m_mark.m_set = false;
}

void TUnk_E3FD40::fn_71005BC4F0(const mm::Vec3& pos) {
    if (m_padSlot->m_enabled) {
        return;
    }
    if (m_navi != nullptr) {
        m_navi->m_flags &= ~2;
    }
    m_markOffset = mm::Vec3::zero;
    m_mark.m_pos = pos;
    m_mark.m_set = true;
}

void TUnk_E3FD40::fn_71005BC6A0() {
    if (m_padSlot->m_enabled) {
        return;
    }
    fn_71005BC4B0();
    if (m_padEnable & 0x40) {
        m_padActions |= 0x80;
    }
}

GAME_VOICE_HANDLE* TUnk_E3FD40::fn_71005BC810(int kind) {
    if (!(m_state & 0x1)) {
        return nullptr;
    }
    return GfGameWaveBattle::sys()->fn_710054D6D0()->fn_7100573F80(this, kind);
}

int TUnk_E3FD40::fn_71005BC950() const {
    float percent = static_cast<float>(m_soundTriggers[0].m_elapsed) / static_cast<float>(m_soundTriggers[0].m_count) * 100.0f;
    return static_cast<int>(mm::clamp(percent, 0.0f, 100.0f));
}

int TUnk_E3FD40::fn_71005BC990() const {
    float percent = static_cast<float>(m_soundTriggers[1].m_elapsed) / static_cast<float>(m_soundTriggers[1].m_count) * 100.0f;
    return static_cast<int>(mm::clamp(percent, 0.0f, 100.0f));
}

void TUnk_E3FD40::fn_71005BCBC0(bool disp) {
    GfObjAcc acc(getObj());
    acc.setDisp(OBJDISP(0x10), disp);
}

void TUnk_E3FD40::fn_71005BCCF0() {
    if (m_subEffects[0] != 0) {
        fw::EffectManager::sys()->remove(m_subEffects[0]);
        m_subEffects[0] = 0;
    }
}

void TUnk_E3FD40::fn_71005BCD30() {
    if (m_subEffects[1] != 0) {
        fw::EffectManager::sys()->remove(m_subEffects[1]);
        m_subEffects[1] = 0;
    }
}

TUnk_E3FD40::~TUnk_E3FD40() {
    if (m_padListener != nullptr) {
        delete m_padListener;
        m_padListener = nullptr;
    }
    if (m_effectListener != nullptr) {
        delete m_effectListener;
        m_effectListener = nullptr;
    }
    if (m_soundListener != nullptr) {
        delete m_soundListener;
        m_soundListener = nullptr;
    }
}

bool TUnk_E3FD40::fn_71005BCD70() const {
    return m_effect != 0;
}

void TUnk_E3FD40::fn_71005BCD80(bool disp) {
    if (m_effect != 0) {
        fw::EffectManager::sys()->setDisp(m_effect, disp);
    }
}

int TUnk_E3FD40::fn_71005BB7A0() const {
    return m_padSlot->m_padNo;
}

bool TUnk_E3FD40::fn_71005BB7B0() const {
    return m_padSlot->m_enabled;
}

void TUnk_E3FD40::fn_71005BB2F0(mm::Vec3& out) {
    fw::ReferenceFrame* frame = m_transform->m_frame.get();
    frame->syncWorldMatrix();
    out.x = frame->m_worldMatrix.m[2][0];
    out.y = frame->m_worldMatrix.m[2][1];
    out.z = frame->m_worldMatrix.m[2][2];
}

const mm::Mat44& TUnk_E3FD40::fn_71005BB340() {
    fw::ReferenceFrame* frame = m_transform->m_frame.get();
    frame->syncWorldMatrix();
    return frame->m_worldMatrix;
}

const fw::Transform& TUnk_E3FD40::fn_71005BB370() {
    return m_boneFrame->getWorldTransform();
}

void TUnk_E3FD40::fn_71005BB3A0(mm::Vec3& out) {
    fw::ReferenceFrame* frame = m_neckFrame.get();
    frame->syncWorldMatrix();
    out.x = frame->m_worldMatrix.m[1][0];
    out.y = frame->m_worldMatrix.m[1][1];
    out.z = frame->m_worldMatrix.m[1][2];
}

void TUnk_E3FD40::fn_71005BC1A0(bool on) {
    if (on && m_count < 2) {
        m_count++;
    } else {
        m_count = 0;
    }
}

unsigned int TUnk_E3FD40::fn_71005BB1B0() const { return m_chrData->m_chrBlMpId; }

int TUnk_E3FD40::fn_71005BB1C0() const { return m_chrData->m_objId; }

unsigned char TUnk_E3FD40::fn_71005BBFA0() const { return m_chrData->m_element; }

unsigned char TUnk_E3FD40::fn_71005BBFB0() const { return m_chrData->m_role; }

float TUnk_E3FD40::fn_71005BBFC0() const { return m_chrData->m_hitCutRate; }

float TUnk_E3FD40::fn_71005BC3B0() const { return GfBdatChrBlMP::sys()->fn_71001F5000(m_chrData->m_chrBlMpId); }

float TUnk_E3FD40::fn_71005BC3D0() const { return GfBdatChrBlMP::sys()->fn_71001F5010(m_chrData->m_chrBlMpId); }

void TUnk_E3FD40::fn_71005BC1D0(bool second) {
    m_moveWork.fn_71005BFE10(m_startTransform, m_chrData->m_role, second);
}

int TUnk_E3FD40::fn_71005BBFD0() const { return m_effectWork->fn_71005519A0(); }

int TUnk_E3FD40::fn_71005BBFE0() const { return m_effectWork->fn_7100551A00(); }

int TUnk_E3FD40::fn_71005BBFF0() const { return m_effectWork->fn_7100551A60(); }

int TUnk_E3FD40::fn_71005BC000() const { return m_effectWork->fn_7100551AC0(); }

int TUnk_E3FD40::fn_71005BC010() const { return m_effectWork->fn_7100551B20(); }

int TUnk_E3FD40::fn_71005BC020() const { return m_effectWork->fn_7100551B80(); }

int TUnk_E3FD40::fn_71005BC030() { return GfGameWaveBattle::sys()->fn_710054D590()->m_partyHp->m_hp; }

float TUnk_E3FD40::fn_71005BC060() {
    GfWaveBattlePartyHp* partyHp = GfGameWaveBattle::sys()->fn_710054D590()->m_partyHp;
    return static_cast<float>(partyHp->m_hp) / static_cast<float>(partyHp->m_hpMax) * 100.0f;
}

float TUnk_E3FD40::fn_71005BC0B0() {
    GfWaveBattlePartyHp* partyHp = GfGameWaveBattle::sys()->fn_710054D590()->m_partyHp;
    return static_cast<float>(partyHp->m_hp) / static_cast<float>(partyHp->m_hpMax);
}

bool TUnk_E3FD40::fn_71005BC0F0() { return GfGameWaveBattle::sys()->fn_710054D590()->m_partyHp->m_hp > 0; }

void TUnk_E3FD40::fn_71005BC130(int hp) {
    GfGameWaveBattle::sys()->fn_710054D590()->m_partyHp->fn_710056B2E0(hp);
    m_padSlot->m_isAvailable = fn_71005BC0F0();
}

mm::mtl::RTTI TUnk_E3FD40::m_rtti("", &GfComProperty::m_rtti, nullptr);

}  // namespace gf
