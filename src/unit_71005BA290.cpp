// Switch 2 only (Mercenaries Plus): a wave-battle party member's property component (TUnk_E3FD40) and the three
// listeners it hands out (TUnk_E3FD88, TUnk_E3FDB0, TUnk_E3FDE8); see its header. No symbol, RTTI or donor names the
// classes or this unit.
#include "gf/FileStaticVec3.h"  // Switch 2: this unit constructs its two constants ahead of m_rtti
#include "classes/gf/unit_71005BA290.h"
#include "classes/gf/GfComTransform.h"
#include "classes/fw/EffectManager.h"
#include "classes/fw/ReferenceFrame.h"
#include "classes/gf/GfAllocator.h"

namespace gf {

void TUnk_E3FD40::fn_71005BBF80(float duration) {
    if (!(m_state & 0x100)) {
        m_stepTimer.fn_71005C0080(duration);
    }
}

float TUnk_E3FD40::fn_71005BC350() const { return m_levels[m_count].m_value; }

const mm::Vec3& TUnk_E3FD40::fn_71005BC370() const { return m_levels[m_count].m_pos; }

const mm::Vec3& TUnk_E3FD40::fn_71005BC390() const { return m_levels[m_count].m_pos2; }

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

mm::mtl::RTTI TUnk_E3FD40::m_rtti("", &GfComProperty::m_rtti, nullptr);

}  // namespace gf
