// Switch 2 only: the wave-battle enemy property (GfComPropertyWaveEnemy; see its header) and its hop. No symbol, RTTI
// or donor names the classes or this unit.
#include "classes/gf/unit_71005B6980.h"
#include "classes/gf/GfComTransform.h"
#include "classes/gf/GfAllocator.h"
#include "classes/fw/EffectManager.h"
#include "classes/fw/ReferenceFrame.h"
#include "classes/gf/GfObj.h"
#include "gf/GfObjAcc.h"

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

const mm::Vec3& GfComPropertyWaveEnemy::fn_71005B7DE0() {
    return m_transform->m_frame->getWorldTransform().position;
}

const mm::Vec3& GfComPropertyWaveEnemy::fn_71005B7E10() {
    return m_transform->m_frame->getWorldTransform().position;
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

void GfComPropertyWaveEnemy::fn_71005B9380() {
    if (m_effect != 0) {
        fw::EffectManager::sys()->dead(m_effect);
        m_effect = 0;
    }
}

void GfComPropertyWaveEnemy::fn_71005B9500() {
    if (m_subEffect != 0) {
        fw::EffectManager::sys()->remove(m_subEffect);
        m_subEffect = 0;
    }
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

void GfComPropertyWaveEnemy::fn_71005B9930(int hp) {
    m_hp = hp;
}

mm::mtl::RTTI GfComPropertyWaveEnemy::m_rtti("", &GfComProperty::m_rtti, nullptr);

}  // namespace gf
