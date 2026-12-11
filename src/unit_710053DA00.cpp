// The tail of gf::GfWaveBattleAiData (0x710053DA00-0x710053DE50), gf::GfWaveBattleAiList, then gf::GfWaveBattleCamera
// and its controller (from 0x710053EF00).
#include "classes/gf/unit_710053DA00.h"
#include "classes/gf/unit_710053D8D0.h"
#include "classes/gf/GfAllocator.h"
#include "classes/gf/GfDataBdat.h"
#include "classes/gf/GfObjManager.h"
#include "classes/gf/GfScriptManager.h"
#include "fw/Transform.h"
#include "gf/GfBdatId.h"
#include "gf/GfObjAcc.h"
#include "ml/MTRand.h"
#include "plugin/Bdat.h"
#include "unit_7100568D60.h"

namespace gf {

static GF_OBJ_HANDLE* const INVALID_HANDLE = reinterpret_cast<GF_OBJ_HANDLE*>(-1);

// GfWaveBattleAiData::getHandleTarget() as the original inlines it: under the current splits that
// member is in unit_710053D8D0, so this unit spells it out (split lead in NOTES).
static inline GF_OBJ_HANDLE* targetOf(GF_OBJ_HANDLE* handle) {
    if (handle == INVALID_HANDLE) {
        return INVALID_HANDLE;
    }
    return fn_7100568DA0(fn_7100568E50(handle));
}

bool GfWaveBattleAiData::isValid() const { return !m_invalid && m_handle != INVALID_HANDLE; }

int GfWaveBattleAiData::getParam(int index) const { return m_params[index]; }

void GfWaveBattleAiData::setParam(int index, int value) { m_params[index] = value; }

void GfWaveBattleAiData::setFrameCount(float count) { m_frameCount = count; }

bool GfWaveBattleAiData::isFrameCountEnd() const { return m_frameCount <= 0.0f; }

float GfWaveBattleAiData::getRadius() const { return getRadius(m_handle); }

float GfWaveBattleAiData::getRadiusTarget() const { return getRadius(targetOf(m_handle)); }

inline const mm::Vec3& GfWaveBattleAiData::getPosition(GF_OBJ_HANDLE* handle) const {
    if (m_handle != INVALID_HANDLE) {
        GfObjAcc acc(handle);
        if (acc.m_obj != nullptr) {
            return acc.getWorldTransform().position;
        }
    }
    return mm::Vec3::zero;
}

const mm::Vec3& GfWaveBattleAiData::getPosition() const { return getPosition(m_handle); }

const mm::Vec3& GfWaveBattleAiData::getPositionTarget() const { return getPosition(targetOf(m_handle)); }

GfWaveBattleAiList::GfWaveBattleAiList() {
    GfObjManager::addListener(this, static_cast<IGfObjListener::OBJEVT>(0));
}

GfWaveBattleAiList::ScriptTable::ScriptTable() {
    for (int i = 0; i < SCRIPT_COUNT; i++) {
        m_scripts[i].m_index = -1;
        m_scripts[i].m_id = -1;
        m_scripts[i].m_users = 0;
        m_scripts[i].m_state = Empty;
    }
}

GfWaveBattleAiList::~GfWaveBattleAiList() {
    GfObjManager::removeListener(this);
    fn_710053DFC0();
}

void GfWaveBattleAiList::fn_710053DFC0() {
    for (DataList::iterator it = m_dataList.begin(); it != m_dataList.end();) {
        GfWaveBattleAiData*& data = *it;
        int slot = fn_710053E900(data->getId());
        if (slot >= 0) {
            Script& script = m_scriptTable.m_scripts[slot];
            if (--script.m_users <= 0) {
                script.m_users = 0;
                script.m_state = PendingDestroy;
            }
        }
        if (data) {
            delete data;
            data = nullptr;
        }
        it = m_dataList.erase(it);
    }
    for (int i = 0; i < SCRIPT_COUNT; i++) {
        m_scriptTable.m_scripts[i].fn_710053E330();
    }
    fn_710053E7F0();
}

void GfWaveBattleAiList::fn_710053E1E0(const fw::UpdateInfo& info) {
    for (DataList::iterator it = m_dataList.begin(); it != m_dataList.end(); ++it) {
        (*it)->update(info);
    }
    for (int i = 0; i < SCRIPT_COUNT; i++) {
        m_scriptTable.m_scripts[i].fn_710053E330();
    }
}

void GfWaveBattleAiList::Script::fn_710053E330() {
    switch (m_state) {
    case PendingLoad:
        if (GfScriptManager::get() != nullptr) {
            GfScriptManager::loadScript(FIRST_SCRIPT_ID + m_index,
                                        reinterpret_cast<const char*>(Bdat::getValCheck(
                                            GfDataBdat::getFP(BDAT_MP_Ai), "Script", m_id, 7)));
            m_state = Loading;
        }
        break;
    case Loading:
        if (GfScriptManager::get() != nullptr) {
            unsigned int scriptId = FIRST_SCRIPT_ID + m_index;
            if (GfScriptManager::isScriptLoaded(scriptId)) {
                if (!GfScriptManager::isScriptActive(scriptId)) {
                    GfScriptManager::startScript(scriptId);
                }
                m_state = Active;
            }
        }
        break;
    case PendingDestroy:
        if (GfScriptManager::get() != nullptr) {
            GfScriptManager::destroyScript(FIRST_SCRIPT_ID + m_index);
            m_index = -1;
            m_id = -1;
            m_users = 0;
            m_state = Empty;
        }
        break;
    case PendingReload:
        if (GfScriptManager::get() != nullptr) {
            unsigned int scriptId = FIRST_SCRIPT_ID + m_index;
            if (GfScriptManager::isScriptLoaded(scriptId)) {
                GfScriptManager::destroyScript(scriptId);
                m_state = PendingLoad;
            }
        }
        break;
    default:
        break;
    }
}

void GfWaveBattleAiList::fn_710053E5A0(GF_OBJ_HANDLE* handle) {
    for (DataList::iterator it = m_dataList.begin(); it != m_dataList.end();) {
        GfWaveBattleAiData*& data = *it;
        if (data->getHandle() == handle) {
            int slot = fn_710053E900(data->getId());
            if (slot >= 0) {
                Script& script = m_scriptTable.m_scripts[slot];
                if (--script.m_users <= 0) {
                    script.m_users = 0;
                    script.m_state = PendingDestroy;
                }
            }
            if (data) {
                delete data;
                data = nullptr;
            }
            it = m_dataList.erase(it);
        } else {
            ++it;
        }
    }
}

GfWaveBattleAiData* GfWaveBattleAiList::fn_710053E6E0(int id, int index) {
    GfWaveBattleAiData* result = nullptr;
    int count = 0;
    for (DataList::iterator it = m_dataList.begin(); it != m_dataList.end(); ++it) {
        GfWaveBattleAiData* data = *it;
        if (data->getId() == id) {
            if (count == index) {
                result = data;
                break;
            }
            count++;
        }
    }
    return result;
}

int GfWaveBattleAiList::fn_710053E780(int id) {
    int count = 0;
    for (DataList::iterator it = m_dataList.begin(); it != m_dataList.end(); ++it) {
        if ((*it)->getId() == id) {
            count++;
        }
    }
    return count;
}

void GfWaveBattleAiList::fn_710053E7F0() {
    for (int i = 0; i < SCRIPT_COUNT; i++) {
        m_scriptTable.m_scripts[i].m_index = -1;
        m_scriptTable.m_scripts[i].m_id = -1;
        m_scriptTable.m_scripts[i].m_users = 0;
        m_scriptTable.m_scripts[i].m_state = Empty;
    }
}

int GfWaveBattleAiList::fn_710053E900(int id) {
    for (int i = 0; i < SCRIPT_COUNT; i++) {
        if (m_scriptTable.m_scripts[i].m_id == id) {
            return i;
        }
    }
    return -1;
}

int GfWaveBattleAiList::fn_710053EB80() {
    for (int i = 0; i < SCRIPT_COUNT; i++) {
        if (m_scriptTable.m_scripts[i].m_state == Empty) {
            return i;
        }
    }
    return -1;
}

// event 3: the object is going (the event's name is not known)
void GfWaveBattleAiList::listenerGfObj(OBJEVT evt, GF_OBJ_HANDLE* handle, unsigned int) {
    if (evt == static_cast<IGfObjListener::OBJEVT>(3)) {
        fn_710053E5A0(handle);
    }
}

// GfWaveBattleCamera (from 0x710053EF00; split lead: its own translation unit)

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
