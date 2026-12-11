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
static int fn_7100766AC0(VMThread* pThread) {
    int id = vmArgIntGet(1, vmArgPtrGet(pThread, 1));
    vmRetIntSet(pThread, gf::GfPlayFactory::createCommonMessage(id));
    return 1;
}

// ui.isDispCommonUI
static int fn_7100766B20(VMThread* pThread) {
    int id = vmArgIntGet(1, vmArgPtrGet(pThread, 1));
    vmRetBoolSet(pThread, gf::GfPlayFactory::isDispCommonMessage(id));
    return 1;
}

// ui.getDispCommonUI
static int fn_7100766B80(VMThread* pThread) {
    int id = vmArgIntGet(1, vmArgPtrGet(pThread, 1));
    vmRetIntSet(pThread, gf::GfPlayFactory::getDispCommonMessage(id));
    return 1;
}

// ui.openChapterSave
static int fn_7100766BE0(VMThread* pThread) {
    int id = vmArgOmitChk(pThread, 1) ? 0 : vmArgIntGet(1, vmArgPtrGet(pThread, 1));
    gf::GfPlayFactory::createOpenChapterSave(id);
    return 0;
}

// ui.isCloseChapterSave
static int fn_7100766C50(VMThread* pThread) {
    vmRetBoolSet(pThread, !gf::GfPlayFactory::isDispChapterSave());
    return 1;
}

// ui.openChapter
static int fn_7100766CA0(VMThread* pThread) {
    int id = vmArgIntGet(1, vmArgPtrGet(pThread, 1));
    gf::GfPlayFactory::createOpenChapterUI(id);
    return 0;
}

// ui.openChapterEnd
static int fn_7100766CD0(VMThread* pThread) {
    int id = vmArgIntGet(1, vmArgPtrGet(pThread, 1));
    gf::GfPlayFactory::createOpenChapterEndUI(id);
    return 0;
}

// ui.openZone
static int fn_7100766D00(VMThread* pThread) {
    int id = vmArgIntGet(1, vmArgPtrGet(pThread, 1));
    gf::GfPlayFactory::createOpenZoneUI(id);
    return 0;
}

// ui.settingPartyFormBeforeBattle
static int fn_7100766D30(VMThread* pThread) {
    gf::GfMenuObjPartyForm3::OpenParam param;
    param.m_value = 1;
    gf::GfMenuObjPartyForm3::registOpenParam(param);
    return 0;
}

// ui.openPartyForm
static int fn_7100766D60(VMThread* pThread) {
    gf::GfPlayFactory::createOpenMenu(0x24, nullptr);
    return 0;
}

// ui.isOpenPartyForm
static int fn_7100766D90(VMThread* pThread) {
    gf::GfSequentialPlay* play = mm::mtl::PtrSingleton<gf::GfSequentialPlay>::sys();
    if (play != nullptr && play->isOpenMenu2(0x24, static_cast<gf::MAINMENU>(0))) {
        vmRetBoolSet(pThread, true);
    } else {
        vmRetBoolSet(pThread, false);
    }
    return 1;
}

// ui.openBladeCreate
static int fn_7100766E00(VMThread* pThread) {
    gf::GfMenuObjBladeCreate::OpenParam param;
    param.m_value = vmArgIntGet(1, vmArgPtrGet(pThread, 1));
    gf::GfMenuObjBladeCreate::registOpenParam(param);
    gf::GfPlayFactory::createOpenMenu(0xB, nullptr);
    return 0;
}

// ui.openOrbMenu
static int fn_7100766E50(VMThread* pThread) {
    return 0;
}

// ui.openTutorial
static int fn_7100766E60(VMThread* pThread) {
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
static int fn_7100766EF0(VMThread* pThread) {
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
static int fn_7100766F60(VMThread* pThread) {
    gf::GfMenuObjEnvironmentInfo::enable();
    return 0;
}

// ui.disableEnvironmentInfo
static int fn_7100766F80(VMThread* pThread) {
    gf::GfMenuObjEnvironmentInfo::disable();
    return 0;
}

// ui.openMiniGame
static int fn_7100766FA0(VMThread* pThread) {
    gf::GfPlayFactory::createMiniGame();
    return 0;
}

// ui.openTutorialText
static int fn_7100766FC0(VMThread* pThread) {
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
static int fn_7100767080(VMThread* pThread) {
    int index = vmArgIntGet(1, vmArgPtrGet(pThread, 1));
    if (!gf::GfManager::isExecModeThater()) {
        gf::GfMenuObjTutorial::closeText(index);
    }
    return 0;
}

// ui.nextTutorialText
static int fn_71007670D0(VMThread* pThread) {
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
static int fn_7100767190(VMThread* pThread) {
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
static int fn_7100767250(VMThread* pThread) {
    int id = vmArgIntGet(1, vmArgPtrGet(pThread, 1));
    gf::GfMenuObjTutorial::closeFocus(id);
    return 0;
}

// ui.openTutorialIcon
static int fn_7100767280(VMThread* pThread) {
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
static int fn_7100767320(VMThread* pThread) {
    int id = vmArgIntGet(1, vmArgPtrGet(pThread, 1));
    gf::GfMenuObjTutorial::closeIcon(id);
    return 0;
}

// ui.closeTutorial
static int fn_7100767350(VMThread* pThread) {
    gf::GfMenuObjTutorial::closeAll();
    return 0;
}

// ui.openPopup
static int fn_7100767370(VMThread* pThread) {
    int id = vmArgIntGet(1, vmArgPtrGet(pThread, 1));
    gf::GfMenuObjPopup::OpenParam param = {10, static_cast<unsigned int>(id), 0, 0};
    gf::GfMenuObjPopup::open(param);
    return 0;
}

// ui.startTutorial
static int fn_71007673C0(VMThread* pThread) {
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
static int fn_7100767430(VMThread* pThread) {
    gf::GfMenuObjMinimap2::enable();
    return 0;
}

// ui.disableMinimap
static int fn_7100767450(VMThread* pThread) {
    gf::GfMenuObjMinimap2::disable();
    return 0;
}

// ui.lockQuestLogOpen
static int fn_7100767470(VMThread* pThread) {
    gf::GfMenuObjQuestLog::lockLogOpen();
    return 0;
}

// ui.unlockQuestLogOpen
static int fn_7100767490(VMThread* pThread) {
    gf::GfMenuObjQuestLog::unlockLogOpen();
    return 0;
}

// ui.getTutorialStartID
static int fn_71007674B0(VMThread* pThread) {
    vmRetIntSet(pThread, gf::GfMenuManager::getTutotialStartID());
    return 1;
}

// ui.unlockTips
static int fn_7100767500(VMThread* pThread) {
    int id = vmArgIntGet(1, vmArgPtrGet(pThread, 1));
    gf::GfMenuObjTips::unlockTips(id);
    return 0;
}

// ui.setCampTalkNew
static int fn_7100767530(VMThread* pThread) {
    gf::GfMenuObjCampMenu::setCampTalkNew();
    return 0;
}

// The ui plugin's table. Proposed name, not the original's: the symbols leave it unnamed (lbl_7100E8BF00).
static VMPluginFunc s_uiPlugin[] = {
    {"dispCommonUI", fn_7100766AC0},
    {"isDispCommonUI", fn_7100766B20},
    {"getDispCommonUI", fn_7100766B80},
    {"openChapterSave", fn_7100766BE0},
    {"isCloseChapterSave", fn_7100766C50},
    {"openChapter", fn_7100766CA0},
    {"openChapterEnd", fn_7100766CD0},
    {"openZone", fn_7100766D00},
    {"settingPartyFormBeforeBattle", fn_7100766D30},
    {"openPartyForm", fn_7100766D60},
    {"isOpenPartyForm", fn_7100766D90},
    {"openBladeCreate", fn_7100766E00},
    {"openOrbMenu", fn_7100766E50},
    {"openTutorial", fn_7100766E60},
    {"waitCloseFullScreen", fn_7100766EF0},
    {"enableEnvironmentInfo", fn_7100766F60},
    {"disableEnvironmentInfo", fn_7100766F80},
    {"openMiniGame", fn_7100766FA0},
    {"openTutorialText", fn_7100766FC0},
    {"closeTutorialText", fn_7100767080},
    {"nextTutorialText", fn_71007670D0},
    {"openTutorialArrow", fn_7100767190},
    {"closeTutorialArrow", fn_7100767250},
    {"openTutorialIcon", fn_7100767280},
    {"closeTutorialIcon", fn_7100767320},
    {"closeTutorial", fn_7100767350},
    {"openPopup", fn_7100767370},
    {"startTutorial", fn_71007673C0},
    {"enableMinimap", fn_7100767430},
    {"disableMinimap", fn_7100767450},
    {"lockQuestLogOpen", fn_7100767470},
    {"unlockQuestLogOpen", fn_7100767490},
    {"getTutorialStartID", fn_71007674B0},
    {"unlockTips", fn_7100767500},
    {"setCampTalkNew", fn_7100767530},
    {nullptr, nullptr},
};

void pluginUiRegist() {
    vmPluginRegist("ui", s_uiPlugin);
}
