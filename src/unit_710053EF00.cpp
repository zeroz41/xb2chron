// Switch 2 only (Mercenaries Plus): gf::GfWaveBattleCamera and its controller (they follow the AI list's unit,
// unit_710053DA00).
#include "classes/gf/unit_710053DA00.h"
#include "classes/gf/GfAllocator.h"

namespace gf {

mm::mtl::RTTI GfWaveBattleCamera::m_rtti("", &fw::Camera::m_rtti, nullptr);

GfWaveBattleCamera::GfWaveBattleCamera(GfAllocator* allocator, GfWaveBattleValueTable* values,
                                       GfWaveBattleObjWatcher* watcher)
    : fw::Camera(fw::CAMERA_PRIO(55)) {
    GfWaveBattleCameraWork* work = new (allocator, 16, MM_NEW_FILE, MM_NEW_LINE) GfWaveBattleCameraWork();
    work->m_ctrl = new (allocator, 16, MM_NEW_FILE, MM_NEW_LINE) GfWaveBattleCameraCtrl(allocator, values, watcher);
    m_work = work;
}

GfWaveBattleCamera::~GfWaveBattleCamera() {
    if (m_work != nullptr) {
        delete m_work;
        m_work = nullptr;
    }
}

void GfWaveBattleCamera::fn_710053F050(const GfWaveBattleCameraShake& shake) { m_work->m_ctrl->fn_710053FEE0(shake); }

void GfWaveBattleCamera::fn_710053F070(bool paused) { m_work->m_paused = paused; }

void GfWaveBattleCamera::fn_710053F080() { m_work->m_ctrl->fn_710053FFA0(); }

void GfWaveBattleCamera::fn_710053F0A0(float value) { m_work->m_ctrl->fn_710053FFB0(value); }

void GfWaveBattleCamera::fn_710053F0C0(float value) { m_work->m_ctrl->fn_710053FFC0(value); }

void GfWaveBattleCamera::onPush() {}

void GfWaveBattleCamera::onPop() {}

void GfWaveBattleCamera::onActivate() {}

void GfWaveBattleCamera::onDeactivate() {}

void GfWaveBattleCamera::update(const fw::UpdateInfo& info) {
    if (!m_work->m_paused) {
        m_work->m_ctrl->fn_710053F3E0(info.m_deltaTime);
    }
    const GfWaveBattleCameraView& view = m_work->m_ctrl->fn_710053FED0();
    setLookAt(view.m_eye, view.m_target, 0.0f);
    float nearClip = view.m_nearClip;
    float farClip = view.m_farClip;
    m_nearClip = nearClip;
    m_farClip = farClip;
    m_fov = view.m_fov;
}

const mm::mtl::RTTI* GfWaveBattleCamera::getRTTI() const { return &m_rtti; }

const char* GfWaveBattleCamera::getName() const { return "CameraController"; }

const GfWaveBattleCameraView& GfWaveBattleCameraCtrl::fn_710053FED0() const { return m_view; }

void GfWaveBattleCameraCtrl::fn_710053FFA0() { m_reset = true; }

void GfWaveBattleCameraCtrl::fn_710053FFB0(float value) { m_inputFront += value; }

void GfWaveBattleCameraCtrl::fn_710053FFC0(float value) { m_inputRight += value; }

}  // namespace gf
