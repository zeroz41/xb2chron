#define MM_LIB_FROM_MONOLIB_MM
#include "classes/ml/ErrViewer.h"
#include "classes/ml/DevClock.h"
#include "classes/ml/DevGraph.h"
#include "classes/ml/WorkControl.h"
#include "classes/ml/WorkCpu.h"
#include "ml/MlMem.h"
#include "ml/WorkUtil.h"
#include "mtl/MemManager.h"

namespace ml {

int ErrViewer::s_nHandle;

ErrViewer::ErrViewer()
    : m_state(0),
      m_deniedClock(0),
      m_active(false),
      m_destroyRequest(false),
      m_terminated(false),
      m_errorDisp(false),
      m_homeMenuDenied(false),
      m_ownedMemSize(0),
      m_ownedMem(nullptr) {
    m_cs = new (WorkUtil::getWorkMem(), nullptr, 0) CriticalSection();
    s_nHandle = 0;
    WorkCpu::addBackgroundListener(this);
}

ErrViewer::~ErrViewer() {
    if (m_errorDisp) {
        WorkControl::pause(false, "SYS:ERR");
    }
    WorkCpu::removeBackgroundListener(this);
    if (m_cs != nullptr) {
        delete m_cs;
        m_cs = nullptr;
    }
}

void ErrViewer::upErrViewer() {}

void ErrViewer::standby() {
    ErrViewer* viewer = get();
    if (viewer == nullptr) {
        return;
    }
    switch (viewer->m_state) {
    case 0:
        viewer->setup();
        viewer->m_active = true;
        DevGraph::addOuterRender(fnRender);
        viewer->m_state++;
    case 1:
        viewer->upErrViewer();
        if (viewer->m_destroyRequest) {
            CS lock(*viewer->m_cs);
            for (mm::mtl::FixedList<ERRINFO*, 32>::iterator it = viewer->m_errList.begin(); it != viewer->m_errList.end();
                 ++it) {
                ERRINFO*& info = *it;
                if (info->m_mem != nullptr) {
                    mtl::MemManager::deallocate(info->m_mem, 0, false);
                    info->m_mem = nullptr;
                }
                if (info != nullptr) {
                    delete info;
                    info = nullptr;
                }
            }
            viewer->m_errList.clear();
            viewer->m_state++;
        }
        break;
    case 2:
        DevGraph::removeOuterRender(fnRender);
        viewer->m_active = false;
        viewer->term();
        viewer->m_terminated = true;
        viewer->m_state++;
        break;
    }
    viewer->callbackError(ERR_CALL_STANDBY);
}

void ErrViewer::fnRender() {
    ErrViewer* viewer = get();
    if (viewer != nullptr && ((viewer->m_active && !viewer->m_destroyRequest) || viewer->m_homeMenuDenied)) {
        viewer->callbackError(ERR_CALL_RENDER);
    }
}

void ErrViewer::callbackError(ERR_CALL call) {
    if (!isExistError()) {
        return;
    }
    CS lock(*m_cs);
    ERRINFO* info = *m_errList.begin();
    if (info->m_call == call && info->m_listener != nullptr && !info->m_listener->icbError(info->m_handle) &&
        info->m_dispTimeInit > 0) {
        info->m_dispTime = info->m_dispTimeInit;
    }
}

void ErrViewer::tail() {
    ErrViewer* viewer = get();
    if (viewer == nullptr) {
        return;
    }
    viewer->callbackError(ERR_CALL_TAIL);
    if (viewer->m_homeMenuDenied) {
        float time;
        DevClock::getTimeNow(time, viewer->m_deniedClock);
        if (time >= 3.0f) {
            viewer->m_homeMenuDenied = false;
        }
    }
}

void ErrViewer::update() {
    ErrViewer* viewer = get();
    if (viewer != nullptr) {
        viewer->callbackError(ERR_CALL_UPDATE);
    }
}

ErrViewer* ErrViewer::create() {
    ErrViewer* viewer = get();
    if (viewer == nullptr) {
        viewer = new (MlMem::getProductMem(), nullptr, 0) ErrViewer();
    }
    return viewer;
}

bool ErrViewer::destroy() {
    ErrViewer* viewer = get();
    if (viewer == nullptr) {
        return true;
    }
    if (!viewer->m_destroyRequest) {
        viewer->m_destroyRequest = true;
    }
    if (!viewer->m_terminated) {
        return false;
    }
    delete viewer;
    return true;
}

void ErrViewer::setup() {}

void ErrViewer::term() {
    if (m_ownedMem != nullptr) {
        mtl::MemManager::deallocate(m_ownedMem, 0, false);
        m_ownedMem = nullptr;
    }
}

void ErrViewer::bkgHomeMenu(bool) {}

// Switch 2 has no WorkCpu::isHomeMenuEnable test here
void ErrViewer::bkgHomeMenuDenied() {
    DevClock::getClockNow(m_deniedClock);
    m_homeMenuDenied = true;
}

}  // namespace ml
