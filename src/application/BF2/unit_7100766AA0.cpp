// The ui script plugin: its entries, its table and pluginUiRegist. The entries are static and nothing names them:
// they keep placeholder fn_ names (their Switch 1 addresses).
#include "gf/FileStaticVec3.h"   // Switch 2: this unit constructs its two constants
#include "vm/yvm2.h"
#include "plugin/PluginRegist.h"
#include "classes/gf/GfGameScene.h"
#include "classes/gf/GfManager.h"
#include "classes/gf/GfMenuManager.h"
#include "classes/gf/GfMenuObjBladeCreate.h"
#include "classes/gf/GfMenuObjCampMenu.h"
#include "classes/gf/GfMenuObjEnvironmentInfo.h"
#include "classes/gf/GfMenuObjMinimap2.h"
#include "classes/gf/GfMenuObjPartyForm3.h"
#include "classes/gf/GfMenuObjPopup.h"
#include "classes/gf/GfMenuObjQuestLog.h"
#include "classes/gf/GfMenuObjTips.h"
#include "classes/gf/GfMenuObjTutorial.h"
#include "classes/gf/GfSequentialPlay.h"
#include "classes/mm/mtl/PtrSingleton.h"
#include "gf/GfMenuObjUtil.h"
#include "gf/GfPlayFactory.h"

// The plugin's return-value setters. Inferred: the names are not the original's.
static inline void vmRetIntSet(VMThread* pThread, int value) {
    VMData ret;
    ret.type = VMDATA_INT;
    ret.v.i = value;
    vmRetValSet(pThread, &ret);
}

static inline void vmRetBoolSet(VMThread* pThread, bool value) {
    VMData ret;
    ret.type = value ? VMDATA_TRUE : VMDATA_FALSE;
    vmRetValSet(pThread, &ret);
}

// ui.dispCommonUI
static int fn_710066A1DC(VMThread* pThread) {
    int id = vmArgIntGet(1, vmArgPtrGet(pThread, 1));
    vmRetIntSet(pThread, gf::GfPlayFactory::createCommonMessage(id));
    return 1;
}

// ui.isDispCommonUI
static int fn_710066A234(VMThread* pThread) {
    int id = vmArgIntGet(1, vmArgPtrGet(pThread, 1));
    vmRetBoolSet(pThread, gf::GfPlayFactory::isDispCommonMessage(id));
    return 1;
}

// ui.getDispCommonUI
static int fn_710066A290(VMThread* pThread) {
    int id = vmArgIntGet(1, vmArgPtrGet(pThread, 1));
    vmRetIntSet(pThread, gf::GfPlayFactory::getDispCommonMessage(id));
    return 1;
}

// ui.openChapterSave
static int fn_710066A2E8(VMThread* pThread) {
    int id = vmArgOmitChk(pThread, 1) ? 0 : vmArgIntGet(1, vmArgPtrGet(pThread, 1));
    gf::GfPlayFactory::createOpenChapterSave(id);
    return 0;
}

// ui.isCloseChapterSave
static int fn_710066A338(VMThread* pThread) {
    vmRetBoolSet(pThread, !gf::GfPlayFactory::isDispChapterSave());
    return 1;
}

// ui.openChapter
static int fn_710066A380(VMThread* pThread) {
    int id = vmArgIntGet(1, vmArgPtrGet(pThread, 1));
    gf::GfPlayFactory::createOpenChapterUI(id);
    return 0;
}

// ui.openChapterEnd
static int fn_710066A3AC(VMThread* pThread) {
    int id = vmArgIntGet(1, vmArgPtrGet(pThread, 1));
    gf::GfPlayFactory::createOpenChapterEndUI(id);
    return 0;
}

// ui.openZone
static int fn_710066A3D8(VMThread* pThread) {
    int id = vmArgIntGet(1, vmArgPtrGet(pThread, 1));
    gf::GfPlayFactory::createOpenZoneUI(id);
    return 0;
}

// ui.settingPartyFormBeforeBattle
static int fn_710066A404(VMThread* pThread) {
    gf::GfMenuObjPartyForm3::OpenParam param;
    param.m_value = 1;
    gf::GfMenuObjPartyForm3::registOpenParam(param);
    return 0;
}

// ui.openPartyForm
static int fn_710066A430(VMThread* pThread) {
    gf::GfPlayFactory::createOpenMenu(0x24, nullptr);
    return 0;
}

// ui.isOpenPartyForm
static int fn_710066A450(VMThread* pThread) {
    gf::GfSequentialPlay* play = mm::mtl::PtrSingleton<gf::GfSequentialPlay>::sys();
    if (play != nullptr && play->isOpenMenu2(0x24, static_cast<gf::MAINMENU>(0))) {
        vmRetBoolSet(pThread, true);
    } else {
        vmRetBoolSet(pThread, false);
    }
    return 1;
}

// ui.openBladeCreate
static int fn_710066A4B8(VMThread* pThread) {
    gf::GfMenuObjBladeCreate::OpenParam param;
    param.m_value = vmArgIntGet(1, vmArgPtrGet(pThread, 1));
    gf::GfMenuObjBladeCreate::registOpenParam(param);
    gf::GfPlayFactory::createOpenMenu(0xB, nullptr);
    return 0;
}

// ui.openOrbMenu
static int fn_710066A500(VMThread* pThread) {
    return 0;
}

// ui.openTutorial
static int fn_710066A508(VMThread* pThread) {
    int id = vmArgIntGet(1, vmArgPtrGet(pThread, 1));
    if (!gf::GfManager::isExecModeThater()) {
        if (vmWkIdxGet(pThread) == 0) {
            gf::GfPlayFactory::createOpenDummyTutorial(id);
            vmWkIdxSet(pThread, 1);
        } else if (!gf::GfMenuManager::isOpenDummyTutorial()) {
            return 0;
        }
        vmWaitModeSet(pThread);
    }
    return 0;
}

// ui.waitCloseFullScreen
static int fn_710066A57C(VMThread* pThread) {
    if (gf::GfMenuObjUtil::isValidExpansion(3)) {
        gf::GfSequentialPlay* play = mm::mtl::PtrSingleton<gf::GfSequentialPlay>::sys();
        if (play != nullptr && play->isOpenMenu2(0x24, static_cast<gf::MAINMENU>(0))) {
            vmWaitModeSet(pThread);
        }
    }
    if (gf::GfMenuManager::isOpenFullScreen()) {
        vmWaitModeSet(pThread);
    }
    return 0;
}

// ui.enableEnvironmentInfo
static int fn_710066A5E0(VMThread* pThread) {
    gf::GfMenuObjEnvironmentInfo::enable();
    return 0;
}

// ui.disableEnvironmentInfo
static int fn_710066A5F8(VMThread* pThread) {
    gf::GfMenuObjEnvironmentInfo::disable();
    return 0;
}

// ui.openMiniGame
static int fn_710066A610(VMThread* pThread) {
    gf::GfPlayFactory::createMiniGame();
    return 0;
}

// ui.openTutorialText
static int fn_710066A628(VMThread* pThread) {
    int index = vmArgIntGet(1, vmArgPtrGet(pThread, 1));
    int text = vmArgIntGet(2, vmArgPtrGet(pThread, 2));
    if (!gf::GfManager::isExecModeThater()) {
        if (vmWkIdxGet(pThread) == 0) {
            gf::GfMenuObjTutorial::TextParam param;
            param.m_text = text;
            gf::GfMenuObjTutorial::openText(index, param);
            vmWkIdxSet(pThread, 1);
        } else if (!gf::GfMenuObjTutorial::isWaiting()) {
            return 0;
        }
        vmWaitModeSet(pThread);
    }
    return 0;
}

// ui.closeTutorialText
static int fn_710066A6C8(VMThread* pThread) {
    int index = vmArgIntGet(1, vmArgPtrGet(pThread, 1));
    if (!gf::GfManager::isExecModeThater()) {
        gf::GfMenuObjTutorial::closeText(index);
    }
    return 0;
}

// ui.nextTutorialText
static int fn_710066A70C(VMThread* pThread) {
    int index = vmArgIntGet(1, vmArgPtrGet(pThread, 1));
    int text = vmArgIntGet(2, vmArgPtrGet(pThread, 2));
    if (!gf::GfManager::isExecModeThater()) {
        if (vmWkIdxGet(pThread) == 0) {
            gf::GfMenuObjTutorial::TextParam param;
            param.m_text = text;
            gf::GfMenuObjTutorial::openText(index, param);
            vmWkIdxSet(pThread, 1);
        } else if (!gf::GfMenuObjTutorial::isWaiting()) {
            return 0;
        }
        vmWaitModeSet(pThread);
    }
    return 0;
}

// ui.openTutorialArrow
static int fn_710066A7AC(VMThread* pThread) {
    int index = vmArgIntGet(1, vmArgPtrGet(pThread, 1));
    int a = vmArgIntGet(2, vmArgPtrGet(pThread, 2));
    int b = vmArgIntGet(3, vmArgPtrGet(pThread, 3));
    int c = vmArgIntGet(4, vmArgPtrGet(pThread, 4));
    if (!gf::GfManager::isExecModeThater()) {
        gf::GfMenuObjTutorial::FocusParam param;
        param.m_value[2] = a;
        param.m_value[0] = b;
        param.m_value[1] = c;
        gf::GfMenuObjTutorial::openFocus(index, param);
    }
    return 0;
}

// ui.closeTutorialArrow
static int fn_710066A868(VMThread* pThread) {
    int id = vmArgIntGet(1, vmArgPtrGet(pThread, 1));
    gf::GfMenuObjTutorial::closeFocus(id);
    return 0;
}

// ui.openTutorialIcon
static int fn_710066A894(VMThread* pThread) {
    int index = vmArgIntGet(1, vmArgPtrGet(pThread, 1));
    int a = vmArgIntGet(2, vmArgPtrGet(pThread, 2));
    int b = vmArgIntGet(3, vmArgPtrGet(pThread, 3));
    if (!gf::GfManager::isExecModeThater()) {
        gf::GfMenuObjTutorial::IconParam param;
        param.m_value[0] = a;
        param.m_value[1] = b;
        gf::GfMenuObjTutorial::openIcon(index, param);
    }
    return 0;
}

// ui.closeTutorialIcon
static int fn_710066A928(VMThread* pThread) {
    int id = vmArgIntGet(1, vmArgPtrGet(pThread, 1));
    gf::GfMenuObjTutorial::closeIcon(id);
    return 0;
}

// ui.closeTutorial
static int fn_710066A954(VMThread* pThread) {
    gf::GfMenuObjTutorial::closeAll();
    return 0;
}

// ui.openPopup
static int fn_710066A96C(VMThread* pThread) {
    int id = vmArgIntGet(1, vmArgPtrGet(pThread, 1));
    gf::GfMenuObjPopup::OpenParam param = {10, static_cast<unsigned int>(id), 0, 0};
    gf::GfMenuObjPopup::open(param);
    return 0;
}

// ui.startTutorial
static int fn_710066A9B0(VMThread* pThread) {
    if (!gf::GfManager::isExecModeThater()) {
        if (vmWkIdxGet(pThread) == 0) {
            gf::GfMenuObjTutorial::start();
            vmWkIdxSet(pThread, 1);
            vmWaitModeSet(pThread);
        } else if (gf::GfMenuObjTutorial::isWaiting()) {
            vmWaitModeSet(pThread);
        }
    }
    if (gf::GfGameScene* scene = mm::mtl::PtrSingleton<gf::GfGameScene>::sys()) {
        scene->eventTutorialSequence();
    }
    return 0;
}

// ui.enableMinimap
static int fn_710066AA1C(VMThread* pThread) {
    gf::GfMenuObjMinimap2::enable();
    return 0;
}

// ui.disableMinimap
static int fn_710066AA34(VMThread* pThread) {
    gf::GfMenuObjMinimap2::disable();
    return 0;
}

// ui.lockQuestLogOpen
static int fn_710066AA4C(VMThread* pThread) {
    gf::GfMenuObjQuestLog::lockLogOpen();
    return 0;
}

// ui.unlockQuestLogOpen
static int fn_710066AA64(VMThread* pThread) {
    gf::GfMenuObjQuestLog::unlockLogOpen();
    return 0;
}

// ui.getTutorialStartID
static int fn_710066AA7C(VMThread* pThread) {
    vmRetIntSet(pThread, gf::GfMenuManager::getTutotialStartID());
    return 1;
}

// ui.unlockTips
static int fn_710066AAC0(VMThread* pThread) {
    int id = vmArgIntGet(1, vmArgPtrGet(pThread, 1));
    gf::GfMenuObjTips::unlockTips(id);
    return 0;
}

// ui.setCampTalkNew
static int fn_710066AAEC(VMThread* pThread) {
    gf::GfMenuObjCampMenu::setCampTalkNew();
    return 0;
}

// The ui plugin's table. Proposed name, not the original's: the symbols leave it unnamed (lbl_7100E8BF00).
static VMPluginFunc s_uiPlugin[] = {
    {"dispCommonUI", fn_710066A1DC},
    {"isDispCommonUI", fn_710066A234},
    {"getDispCommonUI", fn_710066A290},
    {"openChapterSave", fn_710066A2E8},
    {"isCloseChapterSave", fn_710066A338},
    {"openChapter", fn_710066A380},
    {"openChapterEnd", fn_710066A3AC},
    {"openZone", fn_710066A3D8},
    {"settingPartyFormBeforeBattle", fn_710066A404},
    {"openPartyForm", fn_710066A430},
    {"isOpenPartyForm", fn_710066A450},
    {"openBladeCreate", fn_710066A4B8},
    {"openOrbMenu", fn_710066A500},
    {"openTutorial", fn_710066A508},
    {"waitCloseFullScreen", fn_710066A57C},
    {"enableEnvironmentInfo", fn_710066A5E0},
    {"disableEnvironmentInfo", fn_710066A5F8},
    {"openMiniGame", fn_710066A610},
    {"openTutorialText", fn_710066A628},
    {"closeTutorialText", fn_710066A6C8},
    {"nextTutorialText", fn_710066A70C},
    {"openTutorialArrow", fn_710066A7AC},
    {"closeTutorialArrow", fn_710066A868},
    {"openTutorialIcon", fn_710066A894},
    {"closeTutorialIcon", fn_710066A928},
    {"closeTutorial", fn_710066A954},
    {"openPopup", fn_710066A96C},
    {"startTutorial", fn_710066A9B0},
    {"enableMinimap", fn_710066AA1C},
    {"disableMinimap", fn_710066AA34},
    {"lockQuestLogOpen", fn_710066AA4C},
    {"unlockQuestLogOpen", fn_710066AA64},
    {"getTutorialStartID", fn_710066AA7C},
    {"unlockTips", fn_710066AAC0},
    {"setCampTalkNew", fn_710066AAEC},
    {nullptr, nullptr},
};

void pluginUiRegist() {
    vmPluginRegist("ui", s_uiPlugin);
}
