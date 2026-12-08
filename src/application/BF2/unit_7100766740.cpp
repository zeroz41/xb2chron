// The sys script plugin: its entries, its table and pluginSysRegist. The entries are static and nothing names them:
// they keep placeholder fn_ names (their Switch 1 addresses).
#include "gf/FileStaticVec3.h"   // Switch 2: this unit constructs its two constants
#include "vm/yvm2.h"
#include "plugin/PluginRegist.h"
#include "classes/gf/GfGameEvent.h"
#include "classes/gf/GfGameManager.h"
#include "classes/gf/GfManager.h"
#include "classes/gf/GfMenuFade.h"
#include "gf/GfBootUtil.h"
#include "gf/GfPlayFactory.h"
#include "gf/ParamReturnTitle.h"
#include "mm/Col4.h"

// The plugin's return-value setter. Inferred: the name is not the original's.
static inline void vmRetIntSet(VMThread* pThread, int value) {
    VMData ret;
    ret.type = VMDATA_INT;
    ret.v.i = value;
    vmRetValSet(pThread, &ret);
}

// sys.getStartId
static int fn_7100669F18(VMThread* pThread) {
    vmRetIntSet(pThread, gf::GfGameEvent::getAfterEventStartID());
    return 1;
}

// sys.playEvent
static int fn_7100669F5C(VMThread* pThread) {
    int id = vmArgIntGet(1, vmArgPtrGet(pThread, 1));
    if (!gf::GfManager::isExecModeThater()) {
        gf::GfPlayFactory::createOneEvent(id);
    }
    return 0;
}

// sys.reserveEvent
static int fn_7100669FA0(VMThread* pThread) {
    const char* name = vmArgStringGet(1, vmArgPtrGet(pThread, 1));
    if (!gf::GfManager::isExecModeThater()) {
        gf::GfPlayFactory::createReserveEvent(name);
    }
    return 0;
}

// sys.returnTitle
static int fn_7100669FE4(VMThread* pThread) {
    gf::ParamReturnTitle param = {};
    param.m_gameClear = true;
    gf::GfPlayFactory::createReturnTitle(param);
    return 0;
}

// sys.fadeClear
static int fn_710066A014(VMThread* pThread) {
    int time = vmArgIntGet(1, vmArgPtrGet(pThread, 1));
    gf::GfMenuFade::setFade(0, time, mm::Col4::zero);
    gf::GfMenuFade::setFade(1, time, mm::Col4::zero);
    gf::GfMenuFade::setFade(2, time, mm::Col4::zero);
    return 0;
}

// sys.getGameType
static int fn_710066A080(VMThread* pThread) {
    vmRetIntSet(pThread, gf::GfGameManager::isGameTypeIra());
    return 1;
}

// sys.getBootType
static int fn_710066A0C8(VMThread* pThread) {
    vmRetIntSet(pThread, gf::GfBootUtil::getBootType());
    return 1;
}

// sys.autoSave
static int fn_710066A10C(VMThread* pThread) {
    gf::GfGameManager::reqestEventAutoSave();
    return 0;
}

// sys.fadeIn
static int fn_710066A124(VMThread* pThread) {
    int time = vmArgIntGet(1, vmArgPtrGet(pThread, 1));
    gf::GfMenuFade::setFade(1, time, mm::Col4::black);
    return 0;
}

// sys.playTutorial
static int fn_710066A160(VMThread* pThread) {
    const char* name = vmArgStringGet(1, vmArgPtrGet(pThread, 1));
    int id = vmArgIntGet(2, vmArgPtrGet(pThread, 2));
    if (!gf::GfManager::isExecModeThater()) {
        gf::GfPlayFactory::createTutorialScript(name, id);
    }
    return 0;
}

// The sys plugin's table. Proposed name, not the original's: the symbols leave it unnamed (lbl_7100E8BE50).
static VMPluginFunc s_sysPlugin[] = {
    {"getStartId", fn_7100669F18},
    {"playEvent", fn_7100669F5C},
    {"reserveEvent", fn_7100669FA0},
    {"returnTitle", fn_7100669FE4},
    {"fadeClear", fn_710066A014},
    {"getGameType", fn_710066A080},
    {"getBootType", fn_710066A0C8},
    {"autoSave", fn_710066A10C},
    {"fadeIn", fn_710066A124},
    {"playTutorial", fn_710066A160},
    {nullptr, nullptr},
};

void pluginSysRegist() {
    vmPluginRegist("sys", s_sysPlugin);
}
