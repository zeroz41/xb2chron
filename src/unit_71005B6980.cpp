// Switch 2 only: the wave-battle enemy property (GfComPropertyWaveEnemy; see its header) and its hop. No symbol, RTTI
// or donor names the classes or this unit.
#include "gf/FileStaticVec3.h"  // Switch 2: this unit constructs its two constants ahead of m_rtti
#include "classes/gf/unit_71005B6980.h"
#include "classes/gf/GfComTransform.h"
#include "classes/gf/GfAllocator.h"
#include "classes/fw/EffectManager.h"
#include "classes/fw/ReferenceFrame.h"
#include "classes/gf/GfObj.h"
#include "gf/GfObjAcc.h"
#include "gf/GfObjUtil.h"
#include "classes/gf/GfObjProperty.h"
#include "classes/gf/GfObjPropertyEnemy.h"
#include "classes/gf/GfBdatChrEnArrangeMP.h"
#include "classes/gf/WaveChrData.h"
#include "classes/gf/GfComEffectCaster.h"
#include "classes/event/CharaEffectPlayer.h"
#include "gf/MsgUnk_1000057.h"
#include <algorithm>
#include "classes/gf/WaveAttrChange.h"
#include "classes/gf/WaveComboBalls.h"
#include "classes/fw/NaviManager.h"
#include "classes/navi/NvmshAcObj.h"
#include "fw/UpdateInfo.h"
#include "mm/Math.h"
#include "unit_710055FFC0.h"

namespace gf {

static GF_OBJ_HANDLE* const INVALID_HANDLE = reinterpret_cast<GF_OBJ_HANDLE*>(-1);

// fn_71005B6980 (WaveHop's step) is in wip/: not identical, and it belongs to the TU before this one (fn_71005B89A0
// tail-calls it uninlined: its one caller)

// fn_71005B6A30 (WaveHop's start) and the constructor fn_71005B6A90 are in wip/: scheduling near-misses

void WaveHop::fn_71005B6A60(float ground) {
    if (m_active && m_ground < ground) {
        m_height += ground - m_ground;
    }
    m_ground = ground;
}

GfComPropertyWaveEnemy::~GfComPropertyWaveEnemy() {}

void GfComPropertyWaveEnemy::fn_71005B7C70(bool on) {
    GfObjAcc acc(getObj());
    acc.setDisp(OBJDISP(0x10), on);
}

void GfComPropertyWaveEnemy::fn_71005B7CC0() {
    m_flags &= ~0x1;
    m_flags &= ~0x80000;
    if (m_comboBalls != nullptr) {
        delete m_comboBalls;
        m_comboBalls = nullptr;
    }
    if (m_attrChange != nullptr) {
        delete m_attrChange;
        m_attrChange = nullptr;
    }
    fw::NaviManager::sys()->releaseObject(m_navi);
    m_navi = nullptr;
}

void GfComPropertyWaveEnemy::fn_71005B7D40() {
    if ((m_chrData->m_kind || m_chrData->m_effectKind == 1) && m_effect == 0) {
        m_effect = fw::EffectManager::sys()->create("cmn_000_011", nullptr, true);
        getObj()->getComponent<GfComEffectCaster>(GFCOM_SLOT_EFFECT_CASTER)->setCaster(m_effect);
    }
}

const mm::Vec3& GfComPropertyWaveEnemy::fn_71005B7DE0() {
    return m_transform->m_frame->getWorldTransform().position;
}

const fw::Transform& GfComPropertyWaveEnemy::fn_71005B7E10() {
    return m_transform->m_frame->getWorldTransform();
}

void GfComPropertyWaveEnemy::fn_71005B7E40(const mm::Vec3& position) {
    m_transform->m_frame->getWorldTransformForWrite().position = position;
}

const mm::Quat& GfComPropertyWaveEnemy::fn_71005B7E80() {
    return m_transform->m_frame->getWorldTransform().rotation;
}

void GfComPropertyWaveEnemy::fn_71005B7EB0(const mm::Quat& rotation) {
    m_transform->m_frame->getWorldTransformForWrite().rotation = rotation;
}

void GfComPropertyWaveEnemy::fn_71005B7EE0(mm::Vec3& out) {
    fw::ReferenceFrame* frame = m_transform->m_frame.get();
    frame->syncWorldMatrix();
    out.x = frame->m_worldMatrix.m[2][0];
    out.y = frame->m_worldMatrix.m[2][1];
    out.z = frame->m_worldMatrix.m[2][2];
}

const mm::Mat44& GfComPropertyWaveEnemy::fn_71005B7F30() {
    fw::ReferenceFrame* frame = m_transform->m_frame.get();
    frame->syncWorldMatrix();
    return frame->m_worldMatrix;
}

mm::mtl::IntrusivePtr<fw::ReferenceFrame>& GfComPropertyWaveEnemy::fn_71005B7F60() {
    return m_transform->getFrame();
}

const mm::Vec3& GfComPropertyWaveEnemy::fn_71005B7F80() {
    return m_boneFrame->getWorldTransform().position;
}

const mm::Vec3& GfComPropertyWaveEnemy::fn_71005B7FB0() {
    return m_subBoneFrame->getWorldTransform().position;
}

bool GfComPropertyWaveEnemy::fn_71005B8060(mm::Vec3& out) const {
    if (m_navi != nullptr && (m_navi->m_flags & 2) && m_navi->m_state == 1) {
        out = m_navi->getMoveVec();
        return true;
    }
    if (m_navGoal.m_set == true) {
        out = m_navGoal.m_pos;
        return true;
    }
    return false;
}

bool GfComPropertyWaveEnemy::fn_71005B8530(mm::Vec3& out) const {
    GfObj* obj = GfObjUtil::getObj(m_followTarget);
    if (obj != nullptr) {
        fw::ReferenceFrame* frame = obj->getComponent<GfComTransform>(GFCOM_SLOT_TRANSFORM)->m_frame.get();
        out = frame->getWorldTransform().position + m_followOffset;
    }
    return obj != nullptr;
}

const mm::Vec3* GfComPropertyWaveEnemy::fn_71005B86B0() const {
    GfObj* obj = GfObjUtil::getObj(m_target->m_target);
    if (obj == nullptr) {
        return nullptr;
    }
    fw::ReferenceFrame* frame = obj->getComponent<GfComTransform>(GFCOM_SLOT_TRANSFORM)->m_frame.get();
    return &frame->getWorldTransform().position;
}

float GfComPropertyWaveEnemy::fn_71005B8720() const {
    int hpMax = m_chrData->m_hpMax;
    float hp = m_hp;
    float max = hpMax;
    if (hpMax <= 0) {
        return 0.0f;
    }
    if (hp >= max) {
        return 100.0f;
    }
    return hp / max * 100.0f;
}

int GfComPropertyWaveEnemy::fn_71005B8770() const {
    return m_chrData->m_level;
}

int GfComPropertyWaveEnemy::fn_71005B8780() const {
    return m_chrData->m_hpMax;
}

unsigned char GfComPropertyWaveEnemy::fn_71005B8790() const {
    if (m_attrChange->m_active == 1 && m_attrChange->m_attr < 9) {
        return m_attrChange->m_attr;
    }
    return m_chrData->m_attr;
}

int GfComPropertyWaveEnemy::fn_71005B87C0() const {
    return m_chrData->m_defenseA;
}

int GfComPropertyWaveEnemy::fn_71005B87D0() const {
    return m_chrData->m_defenseB;
}

float GfComPropertyWaveEnemy::fn_71005B87E0() const {
    return m_chrData->m_resist;
}

bool GfComPropertyWaveEnemy::fn_71005B8800() const {
    if (m_chrData->m_kind && m_master != nullptr) {
        return m_master->fn_71005B8800();
    }
    return m_hp > 0;
}

bool GfComPropertyWaveEnemy::fn_71005B8830(float time) {
    return m_attrChange->fn_71005BF560(time, true);
}

bool GfComPropertyWaveEnemy::fn_71005B8840() const {
    return m_attrChange->m_active;
}

unsigned char GfComPropertyWaveEnemy::fn_71005B8850() const {
    return m_attrChange->m_artsUsed;
}

void GfComPropertyWaveEnemy::fn_71005B8860(const fw::UpdateInfo& info) {
    m_attrChange->fn_71005BF480(info.m_deltaTime);
}

float GfComPropertyWaveEnemy::fn_71005B8870() const {
    float percent = m_comboBalls->fn_71005BDC60() * 100.0f;
    return percent < 0.0f ? 0.0f : (percent > 100.0f ? 100.0f : percent);
}

unsigned int GfComPropertyWaveEnemy::fn_71005B88B0() {
    return m_comboBalls->fn_71005BD940();
}

unsigned char GfComPropertyWaveEnemy::fn_71005B88C0() const {
    return m_comboBalls->fn_71005BDAC0();
}

int GfComPropertyWaveEnemy::fn_71005B88D0(unsigned char attr, unsigned char* out) {
    return m_comboBalls->fn_71005BDE00(attr, out);
}

void GfComPropertyWaveEnemy::fn_71005B88E0(const fw::UpdateInfo& info) {
    m_comboBalls->fn_71005BD7C0(info);
}

int GfComPropertyWaveEnemy::fn_71005B88F0() const {
    int percent = static_cast<float>(m_trunk.m_last) / static_cast<float>(m_trunk.m_max) * 100.0f;
    return mm::clamp(percent, 0, 100);
}

int GfComPropertyWaveEnemy::fn_71005B8930() const {
    float rate = 0.0f;
    switch (m_gaugeKind) {
    case 1:
        rate = 1.0f - m_trunk.m_value / m_trunk.m_rate;
        break;
    case 2:
        rate = m_gaugeA;
        break;
    case 3:
        rate = m_gaugeB;
        break;
    }
    int percent = rate * 100.0f;
    return mm::clamp(percent, 0, 100);
}

void GfComPropertyWaveEnemy::fn_71005B89A0(float dt) {
    m_hop.m_paused = (m_flags & 0x60) != 0;
    m_hop.fn_71005B6980(dt);
}

float GfComPropertyWaveEnemy::fn_71005B89C0() const {
    return m_actParams.m_entries[m_actIndex].m_value;
}

const mm::Vec3& GfComPropertyWaveEnemy::fn_71005B89E0() const {
    return m_actParams.m_entries[m_actIndex].m_offsetA;
}

const mm::Vec3& GfComPropertyWaveEnemy::fn_71005B8A00() const {
    return m_actParams.m_entries[m_actIndex].m_offsetB;
}

void GfComPropertyWaveEnemy::fn_71005B8E80(unsigned int id) {
    m_ids.insert(id);
}

unsigned int GfComPropertyWaveEnemy::fn_71005B8EC0(unsigned char attr) const {
    GfObjPropertyEnemy* enemy = GfObjUtil::getProperty(getObj()->m_handle)->getEnemy();
    for (unsigned long i = 0; i < enemy->m_resAttrList.size(); i++) {
        if (enemy->m_resAttrList[i] == attr) {
            return i;
        }
    }
    return 0;
}

bool GfComPropertyWaveEnemy::fn_71005B8F30() const {
    GfObjPropertyEnemy* enemy = GfObjUtil::getProperty(getObj()->m_handle)->getEnemy();
    int count = enemy->m_resAttrList.size();  // an int: the original tests the size's low word only
    return count != 0;
}

void GfComPropertyWaveEnemy::fn_71005B9380() {
    if (m_effect != 0) {
        fw::EffectManager::sys()->dead(m_effect);
        m_effect = 0;
    }
}

void GfComPropertyWaveEnemy::fn_71005B93C0() {
    if (m_chrData->m_kind == true && m_kizunaLine == 0) {
        m_kizunaLine = fw::EffectManager::sys()->createKizunaLine();
        fn_71005B9440();
    }
}

void GfComPropertyWaveEnemy::fn_71005B9440() {
    if (m_kizunaLine != 0) {
        fw::EffectManager::sys()->updateKizunaLine(m_kizunaLine, m_linkPosition, m_master->m_linkPosition, 6);
    }
}

void GfComPropertyWaveEnemy::fn_71005B9470() {
    if (m_kizunaLine != 0) {
        fw::EffectManager::sys()->destroyKizunaLine(m_kizunaLine);
        m_kizunaLine = 0;
    }
}

void GfComPropertyWaveEnemy::fn_71005B94B0() {
    if (m_subEffect == 0) {
        m_subEffect = fw::EffectManager::sys()->create("cmn_000_024", nullptr, true);
    }
}

void GfComPropertyWaveEnemy::fn_71005B9500() {
    if (m_subEffect != 0) {
        fw::EffectManager::sys()->remove(m_subEffect);
        m_subEffect = 0;
    }
}

void GfComPropertyWaveEnemy::fn_71005B9540() {
    if (m_subEffect != 0) {
        float rate = m_chrData->m_effectRate * 0.01f;
        fn_7100561C90(m_chrData->m_effectScale * rate, &m_subEffect, this, nullptr, nullptr, nullptr);
    }
}

void GfComPropertyWaveEnemy::fn_71005B9590(bool show) {
    m_comboBalls->fn_71005BE0A0(show);
}

void GfComPropertyWaveEnemy::fn_71005B95A0(bool disp) {
    if (m_effect != 0) {
        fw::EffectManager::sys()->setDisp(m_effect, disp);
    }
}

void GfComPropertyWaveEnemy::fn_71005B95D0(bool disp) {
    if (m_subEffect != 0) {
        fw::EffectManager::sys()->setDisp(m_subEffect, disp);
    }
}

unsigned int GfComPropertyWaveEnemy::fn_71005B9600() const {
    return GfBdatChrEnArrangeMP::sys()->fn_7100201140(m_chrData->m_arrangeId);
}

void GfComPropertyWaveEnemy::fn_71005B9930(int hp) {
    m_hp = hp;
}

void GfComPropertyWaveEnemy::fn_71005B9940(int index) {
    if (m_navi != nullptr) {
        m_navi->m_flags &= ~2;
    }
    WaveEnemyArts::Entry& entry = m_arts.fn_71005BF3B0(index).fn_71005BF3C0();
    m_actIndex = entry.m_actNo - 1;
    m_artsId = entry.m_id;
    m_navGoal.m_set = false;
    m_attrChange->fn_71005BF890(entry.m_id);
    m_flags |= 0x10;
}

void GfComPropertyWaveEnemy::fn_71005B99C0() {
    if (m_navi != nullptr) {
        m_navi->m_flags &= ~2;
    }
    m_flags |= 0x20000;
}

void GfComPropertyWaveEnemy::fn_71005B99F0() {
    if (m_navi != nullptr) {
        m_navi->m_flags &= ~2;
    }
    m_navGoal.m_set = false;
}

void GfComPropertyWaveEnemy::fn_71005B9A10(const mm::Vec3& position) {
    if (m_navi != nullptr) {
        m_navi->m_flags &= ~2;
    }
    m_navGoal.m_pos = position;
    m_navGoal.m_set = true;
}

mm::mtl::RTTI GfComPropertyWaveEnemy::m_rtti("", &GfComProperty::m_rtti, nullptr);

}  // namespace gf
