#include "classes/ml/WinProc.h"
#include "classes/ml/WinView.h"
#include "classes/ml/ProcDesktop.h"
#include "classes/apps/LauncherApp.h"
#include "ml/WorkUtil.h"
#include "classes/tl/TitleApp.h"
#include "mm/Col4.h"
#include "classes/fw/Framework.h"
#include "classes/fw/Applet.h"
#include "classes/tl/TitleApplet.h"
#include "classes/apps/FrameworkLauncher.h"
#include "classes/fw/FrameworkMemory.h"
#include "classes/ml/Scn.h"
#include "classes/mm/mtl/IAllocator.h"
#include "layer/LayerBase.h"
#include "ml/ScnRenderDrSysParmAcc.h"
#include "classes/layer/LayerManager.h"
#include "classes/ml/WorkCpu.h"
#include "classes/ml/DevSetting.h"
#include "layer/LayerAccManager.h"
#include "layer/LayerAccMemObj.h"
#include <math.h>

namespace tl {


namespace {
// wkStandbyLogin sets the views' initial colour to black once (lbl_7100C232D8; the name is not the original's)
bool s_backColSet;
// wkStandbyLogin hands it to the framework's config (FrameworkConfig::m_flag); TitleApp::execute clears it,
// TitleAppIra::execute sets it (lbl_7100C232D9; the name is not the original's)
bool s_frameworkFlag;
}  // namespace

// 2.0.0's symbols name it
bool TitleApplet::s_bGameTypeIra;

namespace {
// drops what now_loading made: the scene's model texture 0, the memory layer and its buffer (the name is not the
// original's)
inline void releaseLoading(TitleApp* app) {
    ml::ScnRenderDrSysParmAcc acc(mm::mtl::PtrSingleton<ml::Scn>::get()->m_renderDrSys, 0);
    acc.resetModelTexture(0);
    if (app->m_loadLayer != nullptr) {
        app->m_loadLayer->release();
    }
    app->m_loadLayer = nullptr;
    fw::FrameworkMemory::getAllocator(5)->deallocate(app->m_loadBuffer);
    app->m_loadBuffer = nullptr;
}
}  // namespace

bool TitleApp::wkStandbyLogin() {
    if (!s_backColSet) {
        ml::WinView::setInitialBackCol(mm::Col4::black);
        s_backColSet = true;
    }
    now_loading(false);
    apps::SceneBuildInfo info;
    info.m_flags = 0x78;
    fw::FrameworkConfig config;
    config.m_lang = m_language;
    config.m_flag = s_frameworkFlag;
    if (!apps::FrameworkLauncher::create<TitleApplet>(this, info, config, nullptr, nullptr)) {
        return false;
    }
    releaseLoading(this);
    ml::WinView::setInitialBackCol(mm::Col4(0.6f, 0.6f, 0.6f, 1.0f));
    s_backColSet = false;
    return ml::WinProc::wkStandbyLogin();
}

bool TitleApp::wkStandbyLogout() {
    if (!LauncherApp::wkStandbyLogout()) {
        return false;
    }
    ml::WinView::setInitialBackCol(mm::Col4(0.6f, 0.6f, 0.6f, 1.0f));
    return true;
}

// Switch 2 makes the title application for every language here (Switch 1's regional TitleAppEN/CN/TW::execute and
// the Korean entry are gone): the work is unnamed ("", lbl_7100C0A041, where Switch 1 passed m_szTitle) and the
// device's language picks m_language, the two languages Switch 2 added (15, 16) mapped to 6 and 11 like
// fw::LangUtil's folders
void TitleApp::execute() {
    if (mm::mtl::PtrSingleton<TitleApp>::get() == nullptr) {
        TitleApp* app = ml::WorkUtil::createWork<TitleApp>("", mm::mtl::PtrSingleton<ml::ProcDesktop>::get(), false);
        ml::WinView* view = mm::mtl::PtrSingleton<ml::ProcDesktop>::get()->pssGetApplicationView() != nullptr
                                ? mm::mtl::PtrSingleton<ml::ProcDesktop>::get()->pssGetApplicationView()
                                : ml::ProcDesktop::getView();
        app->m_viewWid = view->m_wid;
        s_frameworkFlag = false;
        TitleApplet::s_bGameTypeIra = false;
        ml::LangType lang = ml::DevSetting::getLang();
        if (lang == 15) {
            lang = static_cast<ml::LangType>(6);
        }
        if (lang == 16) {
            lang = static_cast<ml::LangType>(11);
        }
        mm::mtl::PtrSingleton<TitleApp>::get()->m_language = lang;
    }
}

void TitleAppIra::execute() {
    TitleApp::execute();
    s_frameworkFlag = true;
    TitleApplet::s_bGameTypeIra = true;
}

}  // namespace tl
