#define MM_LIB_FROM_MONOLIB_MM
#include "mm/mtl/FixedQueue.h"
#include "classes/mm/mtl/PtrSingleton.h"
#include "classes/ml/MsgParam.h"
#include "classes/ml/WorkObj.h"
#include "classes/ml/LibMain.h"
#include "classes/ml/WorkCpu.h"
#include "classes/ml/DevFileTh.h"
#include "ml/WorkRootState.h"
#include "ml/WorkUtil.h"
#include "classes/ml/WorkControl.h"
#include "classes/ml/WorkSystem.h"

namespace ml {

LibMain::LibMain(const char* name, WorkObj* parent) : WorkObj(name, parent, 8) {}

LibMain::~LibMain() {}

bool LibMain::isInitialized() {
    LibMain* main = get();
    if (main == nullptr) {
        return false;
    }
    return main->isLoggedIn();
}

bool LibMain::wkStandbyLogin() {
    if (mm::mtl::PtrSingleton<DevFileTh>::get() != nullptr && DevFileTh::isInitialized() &&
        WorkCpu::isInitialized()) {
        return WorkObj::wkStandbyLogin();
    }
    return false;
}

bool LibMain::wkStandbyLogout() {
    // Switch 2 passes no message (Switch 1: "ログアウトに失敗しました")
    wkCheckTimeout(30000, m_child.size() == 0 && mm::mtl::PtrSingleton<WorkSystem>::get() == nullptr, nullptr);
    if (m_child.size() == 0 && mm::mtl::PtrSingleton<WorkSystem>::get() == nullptr) {
        return WorkObj::wkStandbyLogout();
    }
    return false;
}

LibMain* LibMain::create() {
    WorkControl* parent = mm::mtl::PtrSingleton<WorkControl>::get();
    LibMain* main = new (WorkUtil::getWorkMem(), nullptr, 0) LibMain("", parent);
    WorkRootState::entryWork(main, parent, false);
    return main;
}

}  // namespace ml
