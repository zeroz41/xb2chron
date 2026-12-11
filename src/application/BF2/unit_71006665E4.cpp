// Script VM plugins of this unit (their tables, entries and Regist functions). The entries are static and nothing
// names them: they keep placeholder fn_ names. On Switch 2 the gmk, pt, sys, ui and wait plugins and the thread
// script class that followed fld here are units of their own (unit_7100765770, unit_7100765860, unit_7100766740,
// unit_7100766AA0, unit_7100767590).
#include "vm/yvm2.h"
#include "classes/mm/mtl/Singleton.h"
#include "classes/event/CamManager.h"
#include "classes/event/CharaManager.h"
#include "classes/event/DataManager.h"
#include "classes/event/DebugManager.h"
#include "classes/event/EffectManager.h"
#include "classes/event/Extend.h"
#include "classes/event/FrameManager.h"
#include "classes/event/HideManager.h"
#include "classes/event/LightManager.h"
#include "classes/event/Manager.h"
#include "classes/event/MovieManager.h"
#include "classes/event/ObjectManager.h"
#include "classes/event/ObjectPartyList.h"
#include "classes/event/Param.h"
#include "classes/event/PosAxis.h"
#include "classes/event/ResManager.h"
#include "classes/event/ScriptPlayText.h"
#include "classes/event/SeManager.h"
#include "classes/event/SeamlessManager.h"
#include "classes/event/SkipManager.h"
#include "classes/event/StatusManager.h"
#include "classes/event/TodoManager.h"
#include "classes/event/UIManager.h"
#include "classes/event/VoiceManager.h"
#include "classes/event/VolumeManager.h"
#include "classes/gf/GfBdatChrDr.h"
#include "classes/gf/GfEvent.h"
#include "classes/gf/GfFieldGmkTutorial.h"
#include "classes/gf/GfFieldTime.h"
#include "classes/gf/GfFieldWeather.h"
#include "classes/gf/GfGameCond.h"
#include "classes/gf/GfGameEvent.h"
#include "classes/gf/GfGameFlag.h"
#include "classes/gf/GfGameManager.h"
#include "classes/gf/GfGameMercenaries.h"
#include "classes/gf/GfGameParty.h"
#include "classes/gf/GfGameScene.h"
#include "classes/gf/GfManager.h"
#include "classes/gf/GfMenuFade.h"
#include "classes/gf/GfMenuManager.h"
#include "classes/gf/GfMenuObjBladeCreate.h"
#include "classes/gf/GfMenuObjEnvironmentInfo.h"
#include "classes/gf/GfMenuObjMinimap2.h"
#include "classes/gf/GfMenuObjPartyForm3.h"
#include "classes/gf/GfMenuObjPopup.h"
#include "classes/gf/GfMenuObjQuestLog.h"
#include "classes/gf/GfMenuObjTutorial.h"
#include "classes/gf/GfQuestManager.h"
#include "classes/gf/GfSequentialPlay.h"
#include "classes/gf/GfWeapon.h"
#include "classes/gf/SCOM_ADD_MONEY.h"
#include "classes/gf/SCOM_CURRENT_BLADE.h"
#include "classes/gf/SCOM_PARTY_ADD.h"
#include "classes/gf/SCOM_SET_FLAG.h"
#include "classes/gf/SCOM_SOLO_REX.h"
#include "classes/gf/ScriptCamera.h"
#include "classes/gf/ShipRollPlugin.h"
#include "classes/gmk/GmkBattleChallengePortal.h"
#include "classes/mm/mtl/PtrSingleton.h"
#include "gf/GfDataBlade.h"
#include "gf/GfDataDriver.h"
#include "gf/GfDataHana.h"
#include "gf/GfDataMercenaries.h"
#include "gf/GfGameUtil.h"
#include "gf/GfItemUtil.h"
#include "gf/GfMenuObjUtil.h"
#include "gf/GfPlayFactory.h"
#include "gf/GfReqCommand.h"
#include "gf/ParamReturnTitle.h"
#include "classes/gf/GfMenuObjCampMenu.h"
#include "classes/gf/GfMenuObjTips.h"
#include "mm/Col4.h"
#include "mm/Vec3.h"
#include "mm/mtl/FixStr.h"
#include "mm/mtl/FixedVector.h"
#include "gf/GfDataNpc.h"
#include "gf/GfDataUtil.h"
#include "gf/GfBootUtil.h"
#include "gf/FileStaticVec3.h"   // Switch 2: this unit constructs its two constants

// The plugins' return-value setters. Inferred: the names are not the original's (the original may have spelled
// these out in every function).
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



// evt_movie.preload
static int fn_71007624B0(VMThread* pThread) {
    const char* name = vmArgStringGet(1, vmArgPtrGet(pThread, 1));
    if (!mm::mtl::Singleton<event::DebugManager>::getPtr()->isMovieDebug()) {
        mm::mtl::Singleton<event::MovieManager>::getPtr()->preload(name, false);
    }
    return 0;
}

// evt_movie.preloadObj
static int fn_7100762590(VMThread* pThread) {
    const char* name = vmArgStringGet(1, vmArgPtrGet(pThread, 1));
    if (!mm::mtl::Singleton<event::DebugManager>::getPtr()->isMovieDebug()) {
        mm::mtl::Singleton<event::MovieManager>::getPtr()->preload(name, true);
    }
    return 0;
}

// evt_movie.play
static int fn_7100762670(VMThread* pThread) {
    const char* name = vmArgStringGet(1, vmArgPtrGet(pThread, 1));
    if (!mm::mtl::Singleton<event::MovieManager>::getPtr()->isScriptFlag() &&
        !mm::mtl::Singleton<event::MovieManager>::getPtr()->isLoadedAuto(name, false) &&
        !mm::mtl::Singleton<event::SkipManager>::getPtr()->isSkip()) {
        mm::mtl::Singleton<event::FrameManager>::getPtr()->pause(static_cast<event::FrameManager::PAUSE_TYPE>(11), true);
        mm::mtl::Singleton<event::MovieManager>::getPtr()->captureScreen(true);
        mm::mtl::Singleton<event::MovieManager>::getPtr()->setScriptFlag(true);
        vmWaitModeSet(pThread);
        return 0;
    }
    mm::mtl::Singleton<event::MovieManager>::getPtr()->preload(name, false);
    if (!mm::mtl::Singleton<event::MovieManager>::getPtr()->isLoading()) {
        mm::mtl::Singleton<event::MovieManager>::getPtr()->play(name, false, true);
        mm::mtl::Singleton<event::FrameManager>::getPtr()->pause(static_cast<event::FrameManager::PAUSE_TYPE>(11), false);
        mm::mtl::Singleton<event::MovieManager>::getPtr()->captureScreen(false);
        mm::mtl::Singleton<event::MovieManager>::getPtr()->setScriptFlag(false);
        return 0;
    }
    mm::mtl::Singleton<event::FrameManager>::getPtr()->pause(static_cast<event::FrameManager::PAUSE_TYPE>(11), true);
    mm::mtl::Singleton<event::MovieManager>::getPtr()->captureScreen(true);
    vmWaitModeSet(pThread);
    return 0;
}

// evt_movie.playObj
static int fn_7100762B50(VMThread* pThread) {
    const char* name = vmArgStringGet(1, vmArgPtrGet(pThread, 1));
    if (!mm::mtl::Singleton<event::MovieManager>::getPtr()->isScriptFlag() &&
        !mm::mtl::Singleton<event::SkipManager>::getPtr()->isSkip() &&
        !mm::mtl::Singleton<event::MovieManager>::getPtr()->isLoadedAuto(name, false)) {
        mm::mtl::Singleton<event::FrameManager>::getPtr()->pause(static_cast<event::FrameManager::PAUSE_TYPE>(11), true);
        mm::mtl::Singleton<event::MovieManager>::getPtr()->captureScreen(true);
        mm::mtl::Singleton<event::MovieManager>::getPtr()->setScriptFlag(true);
        vmWaitModeSet(pThread);
        return 0;
    }
    mm::mtl::Singleton<event::MovieManager>::getPtr()->preload(name, true);
    if (!mm::mtl::Singleton<event::MovieManager>::getPtr()->isLoading()) {
        mm::mtl::Singleton<event::MovieManager>::getPtr()->play(name, true, true);
        mm::mtl::Singleton<event::FrameManager>::getPtr()->pause(static_cast<event::FrameManager::PAUSE_TYPE>(11), false);
        mm::mtl::Singleton<event::MovieManager>::getPtr()->captureScreen(false);
        mm::mtl::Singleton<event::MovieManager>::getPtr()->setScriptFlag(false);
        return 0;
    }
    mm::mtl::Singleton<event::FrameManager>::getPtr()->pause(static_cast<event::FrameManager::PAUSE_TYPE>(11), true);
    mm::mtl::Singleton<event::MovieManager>::getPtr()->captureScreen(true);
    vmWaitModeSet(pThread);
    return 0;
}

// Proposed name, not the original's: the symbols leave it unnamed (lbl_7100B739A8).
static VMPluginFunc s_evtmoviePlugin[] = {
    {"preload", fn_71007624B0},
    {"preloadObj", fn_7100762590},
    {"play", fn_7100762670},
    {"playObj", fn_7100762B50},
    {nullptr, nullptr},
};

void pluginEvtMovRegist() {
    vmPluginRegist("evt_movie", s_evtmoviePlugin);
}

// evt_map.setDisp
static int fn_7100763030(VMThread* pThread) {
    int disp = vmArgBoolGet(1, vmArgPtrGet(pThread, 1));
    mm::mtl::Singleton<event::HideManager>::getPtr()->hideGroup(false);
    int group = mm::mtl::Singleton<event::HideManager>::getPtr()->getGroup();
    if (disp) {
        group &= ~0x100;
    } else {
        group |= 0x100;
    }
    mm::mtl::Singleton<event::HideManager>::getPtr()->defineGroup(event::HideManager::GRP_TYPE(group));
    mm::mtl::Singleton<event::HideManager>::getPtr()->hideGroup(true);
    return 0;
}

// The evt_map plugin's table. Proposed name, not the original's: the symbols leave it unnamed (lbl_7100B739F8).
static VMPluginFunc s_evtmapPlugin[] = {
    {"setDisp", fn_7100763030},
    {nullptr, nullptr},
};

void pluginEvtMapRegist() {
    vmPluginRegist("evt_map", s_evtmapPlugin);
}

// evt_ui.openChapTelop
static int fn_7100763220(VMThread* pThread) {
    int id = vmArgIntGet(1, vmArgPtrGet(pThread, 1));
    if (!mm::mtl::Singleton<event::UIManager>::getPtr()->openChapTelopUI(id)) {
        vmWaitModeSet(pThread);
    }
    return 0;
}

// evt_ui.openAvanTitle
static int fn_71007632E0(VMThread* pThread) {
    int id = vmArgIntGet(1, vmArgPtrGet(pThread, 1));
    mm::mtl::Singleton<event::UIManager>::getPtr()->openAvanTitleUI(id);
    return 0;
}

// evt_ui.closeAvanTitle
static int fn_7100763390(VMThread* pThread) {
    mm::mtl::Singleton<event::UIManager>::getPtr()->closeAvanTitleUI(10);
    return 0;
}

// evt_ui.openZoneTelop
static int fn_7100763420(VMThread* pThread) {
    int id = vmArgIntGet(1, vmArgPtrGet(pThread, 1));
    mm::mtl::Singleton<event::UIManager>::getPtr()->openZoneTelopUI(id);
    return 0;
}

// evt_ui.openOpeningTelopC
static int fn_71007634D0(VMThread* pThread) {
    int id = vmArgIntGet(1, vmArgPtrGet(pThread, 1));
    mm::mtl::Singleton<event::UIManager>::getPtr()->openOpeningTelopUI(event::UIManager::OPTELOP_C, id);
    return 0;
}

// evt_ui.openOpeningTelopLB
static int fn_7100763580(VMThread* pThread) {
    int id = vmArgIntGet(1, vmArgPtrGet(pThread, 1));
    mm::mtl::Singleton<event::UIManager>::getPtr()->openOpeningTelopUI(event::UIManager::OPTELOP_LB, id);
    return 0;
}

// evt_ui.openOpeningTelopRT
static int fn_7100763630(VMThread* pThread) {
    int id = vmArgIntGet(1, vmArgPtrGet(pThread, 1));
    mm::mtl::Singleton<event::UIManager>::getPtr()->openOpeningTelopUI(event::UIManager::OPTELOP_RT, id);
    return 0;
}

// evt_ui.openOpeningTelopLH
static int fn_71007636E0(VMThread* pThread) {
    int id = vmArgIntGet(1, vmArgPtrGet(pThread, 1));
    mm::mtl::Singleton<event::UIManager>::getPtr()->openOpeningTelopUI(event::UIManager::OPTELOP_LH, id);
    return 0;
}

// evt_ui.openOpeningTelopRH
static int fn_7100763790(VMThread* pThread) {
    int id = vmArgIntGet(1, vmArgPtrGet(pThread, 1));
    mm::mtl::Singleton<event::UIManager>::getPtr()->openOpeningTelopUI(event::UIManager::OPTELOP_RH, id);
    return 0;
}

// evt_ui.closeOpeningTelopC
static int fn_7100763840(VMThread* pThread) {
    mm::mtl::Singleton<event::UIManager>::getPtr()->closeOpeningTelopUI(event::UIManager::OPTELOP_C);
    return 0;
}

// evt_ui.closeOpeningTelopLB
static int fn_71007638D0(VMThread* pThread) {
    mm::mtl::Singleton<event::UIManager>::getPtr()->closeOpeningTelopUI(event::UIManager::OPTELOP_LB);
    return 0;
}

// evt_ui.closeOpeningTelopRT
static int fn_7100763960(VMThread* pThread) {
    mm::mtl::Singleton<event::UIManager>::getPtr()->closeOpeningTelopUI(event::UIManager::OPTELOP_RT);
    return 0;
}

// evt_ui.closeOpeningTelopLH
static int fn_71007639F0(VMThread* pThread) {
    mm::mtl::Singleton<event::UIManager>::getPtr()->closeOpeningTelopUI(event::UIManager::OPTELOP_LH);
    return 0;
}

// evt_ui.closeOpeningTelopRH
static int fn_7100763A80(VMThread* pThread) {
    mm::mtl::Singleton<event::UIManager>::getPtr()->closeOpeningTelopUI(event::UIManager::OPTELOP_RH);
    return 0;
}

// evt_ui.startStaffroll
static int fn_7100763B10(VMThread* pThread) {
    float speed = vmArgFixedGet(1, vmArgPtrGet(pThread, 1));
    int type = vmArgIntGet(2, vmArgPtrGet(pThread, 2));
    mm::mtl::Singleton<event::UIManager>::getPtr()->startStaffrollUI(speed, type);
    return 0;
}

// evt_ui.endStaffroll
static int fn_7100763BF0(VMThread* pThread) {
    mm::mtl::Singleton<event::UIManager>::getPtr()->endStaffroll();
    return 0;
}

// evt_ui.openHomuraHikari
static int fn_7100763C80(VMThread* pThread) {
    if (!gf::GfManager::isExecModeThater()) {
        if (!mm::mtl::Singleton<event::UIManager>::getPtr()->openHomuraHikariUI()) {
            vmWaitModeSet(pThread);
        }
    }
    return 0;
}

// evt_ui.openMiniGame
static int fn_7100763D20(VMThread* pThread) {
    if (!mm::mtl::Singleton<event::UIManager>::getPtr()->openMinigame()) {
        vmWaitModeSet(pThread);
    }
    return 0;
}

// evt_ui.openHitonowa
static int fn_7100763DC0(VMThread* pThread) {
    int id0 = vmArgIntGet(1, vmArgPtrGet(pThread, 1));
    int param = vmArgIntGet(2, vmArgPtrGet(pThread, 2));
    int flag = vmArgBoolGet(3, vmArgPtrGet(pThread, 3));
    int id1 = vmArgIntGet(4, vmArgPtrGet(pThread, 4));
    int id2 = vmArgIntGet(5, vmArgPtrGet(pThread, 5));
    mm::mtl::FixedVector<int, 3> ids;
    if (id0 > 0) {
        ids.push_back(id0);
    }
    if (id1 > 0) {
        ids.push_back(id1);
    }
    if (id2 > 0) {
        ids.push_back(id2);
    }
    if (!mm::mtl::Singleton<event::UIManager>::getPtr()->openHitonowaUI(ids, param, flag != 0)) {
        vmWaitModeSet(pThread);
    }
    return 0;
}

// The evt_ui plugin's table. Proposed name, not the original's: the symbols leave it unnamed (lbl_7100B73A18).
static VMPluginFunc s_evtuiPlugin[] = {
    {"openChapTelop", fn_7100763220},
    {"openAvanTitle", fn_71007632E0},
    {"closeAvanTitle", fn_7100763390},
    {"openZoneTelop", fn_7100763420},
    {"openOpeningTelopC", fn_71007634D0},
    {"openOpeningTelopLB", fn_7100763580},
    {"openOpeningTelopRT", fn_7100763630},
    {"openOpeningTelopLH", fn_71007636E0},
    {"openOpeningTelopRH", fn_7100763790},
    {"closeOpeningTelopC", fn_7100763840},
    {"closeOpeningTelopLB", fn_71007638D0},
    {"closeOpeningTelopRT", fn_7100763960},
    {"closeOpeningTelopLH", fn_71007639F0},
    {"closeOpeningTelopRH", fn_7100763A80},
    {"startStaffroll", fn_7100763B10},
    {"endStaffroll", fn_7100763BF0},
    {"openHomuraHikari", fn_7100763C80},
    {"openMiniGame", fn_7100763D20},
    {"openHitonowa", fn_7100763DC0},
    {nullptr, nullptr},
};

void pluginEvtUiRegist() {
    vmPluginRegist("evt_ui", s_evtuiPlugin);
}

// evt_voice.play
static int fn_7100763F70(VMThread* pThread) {
    const char* name = vmArgStringGet(1, vmArgPtrGet(pThread, 1));
    mm::mtl::Singleton<event::VoiceManager>::getPtr()->playOneshot(name, 1.0f);
    return 0;
}

// The evt_voice plugin's table. Proposed name, not the original's: the symbols leave it unnamed (lbl_7100B73B58).
static VMPluginFunc s_evtvoicePlugin[] = {
    {"play", fn_7100763F70},
    {nullptr, nullptr},
};

void pluginEvtVoiceRegist() {
    vmPluginRegist("evt_voice", s_evtvoicePlugin);
}

// evt_vol.changeBgmCategory
static int fn_7100764040(VMThread* pThread) {
    int volume = vmArgIntGet(1, vmArgPtrGet(pThread, 1));
    int frame = vmArgIntGet(2, vmArgPtrGet(pThread, 2));
    mm::mtl::Singleton<event::VolumeManager>::getPtr()->changeCategoryVolume(event::VolumeManager::CATE(0),
                                                                             volume * 0.01f, frame);
    return 0;
}

// evt_vol.changeFldCategory
static int fn_7100764110(VMThread* pThread) {
    int volume = vmArgIntGet(1, vmArgPtrGet(pThread, 1));
    int frame = vmArgIntGet(2, vmArgPtrGet(pThread, 2));
    mm::mtl::Singleton<event::VolumeManager>::getPtr()->changeCategoryVolume(event::VolumeManager::CATE(3),
                                                                             volume * 0.01f, frame);
    return 0;
}

// evt_vol.changeGmkCategory
static int fn_71007641E0(VMThread* pThread) {
    int volume = vmArgIntGet(1, vmArgPtrGet(pThread, 1));
    int frame = vmArgIntGet(2, vmArgPtrGet(pThread, 2));
    mm::mtl::Singleton<event::VolumeManager>::getPtr()->changeCategoryVolume(event::VolumeManager::CATE(4),
                                                                             volume * 0.01f, frame);
    return 0;
}

// evt_vol.changeEnvCategory
static int fn_71007642B0(VMThread* pThread) {
    int volume = vmArgIntGet(1, vmArgPtrGet(pThread, 1));
    int frame = vmArgIntGet(2, vmArgPtrGet(pThread, 2));
    mm::mtl::Singleton<event::VolumeManager>::getPtr()->changeCategoryVolume(event::VolumeManager::CATE(5),
                                                                             volume * 0.01f, frame);
    return 0;
}

// evt_vol.changeWeaCategory
static int fn_7100764380(VMThread* pThread) {
    int volume = vmArgIntGet(1, vmArgPtrGet(pThread, 1));
    int frame = vmArgIntGet(2, vmArgPtrGet(pThread, 2));
    mm::mtl::Singleton<event::VolumeManager>::getPtr()->changeCategoryVolume(event::VolumeManager::CATE(6),
                                                                             volume * 0.01f, frame);
    return 0;
}

// evt_vol.changeEvtSeCategory
static int fn_7100764450(VMThread* pThread) {
    int volume = vmArgIntGet(1, vmArgPtrGet(pThread, 1));
    int frame = vmArgIntGet(2, vmArgPtrGet(pThread, 2));
    mm::mtl::Singleton<event::VolumeManager>::getPtr()->changeCategoryVolume(event::VolumeManager::CATE(9),
                                                                             volume * 0.01f, frame);
    return 0;
}

// evt_vol.changeEvtCsCategory
static int fn_7100764520(VMThread* pThread) {
    int volume = vmArgIntGet(1, vmArgPtrGet(pThread, 1));
    int frame = vmArgIntGet(2, vmArgPtrGet(pThread, 2));
    mm::mtl::Singleton<event::VolumeManager>::getPtr()->changeCategoryVolume(event::VolumeManager::CATE(7),
                                                                             volume * 0.01f, frame);
    return 0;
}

// evt_vol.resetBgmCategory
static int fn_71007645F0(VMThread* pThread) {
    int frame = vmArgIntGet(1, vmArgPtrGet(pThread, 1));
    mm::mtl::Singleton<event::VolumeManager>::getPtr()->resetCategoryVolume(event::VolumeManager::CATE(0), frame);
    return 0;
}

// evt_vol.resetFldCategory
static int fn_7100764690(VMThread* pThread) {
    int frame = vmArgIntGet(1, vmArgPtrGet(pThread, 1));
    mm::mtl::Singleton<event::VolumeManager>::getPtr()->resetCategoryVolume(event::VolumeManager::CATE(3), frame);
    return 0;
}

// evt_vol.resetGmkCategory
static int fn_7100764730(VMThread* pThread) {
    int frame = vmArgIntGet(1, vmArgPtrGet(pThread, 1));
    mm::mtl::Singleton<event::VolumeManager>::getPtr()->resetCategoryVolume(event::VolumeManager::CATE(4), frame);
    return 0;
}

// evt_vol.resetEnvCategory
static int fn_71007647D0(VMThread* pThread) {
    int frame = vmArgIntGet(1, vmArgPtrGet(pThread, 1));
    mm::mtl::Singleton<event::VolumeManager>::getPtr()->resetCategoryVolume(event::VolumeManager::CATE(5), frame);
    return 0;
}

// evt_vol.resetWeaCategory
static int fn_7100764870(VMThread* pThread) {
    int frame = vmArgIntGet(1, vmArgPtrGet(pThread, 1));
    mm::mtl::Singleton<event::VolumeManager>::getPtr()->resetCategoryVolume(event::VolumeManager::CATE(6), frame);
    return 0;
}

// evt_vol.resetEvtSeCategory
static int fn_7100764910(VMThread* pThread) {
    int frame = vmArgIntGet(1, vmArgPtrGet(pThread, 1));
    mm::mtl::Singleton<event::VolumeManager>::getPtr()->resetCategoryVolume(event::VolumeManager::CATE(9), frame);
    return 0;
}

// evt_vol.resetEvtCsCategory
static int fn_71007649B0(VMThread* pThread) {
    int frame = vmArgIntGet(1, vmArgPtrGet(pThread, 1));
    mm::mtl::Singleton<event::VolumeManager>::getPtr()->resetCategoryVolume(event::VolumeManager::CATE(7), frame);
    return 0;
}

// The evt_vol plugin's table. Proposed name, not the original's: the symbols leave it unnamed (lbl_7100B73B78).
static VMPluginFunc s_evtvolPlugin[] = {
    {"changeBgmCategory", fn_7100764040},
    {"changeFldCategory", fn_7100764110},
    {"changeGmkCategory", fn_71007641E0},
    {"changeEnvCategory", fn_71007642B0},
    {"changeWeaCategory", fn_7100764380},
    {"changeEvtSeCategory", fn_7100764450},
    {"changeEvtCsCategory", fn_7100764520},
    {"resetBgmCategory", fn_71007645F0},
    {"resetFldCategory", fn_7100764690},
    {"resetGmkCategory", fn_7100764730},
    {"resetEnvCategory", fn_71007647D0},
    {"resetWeaCategory", fn_7100764870},
    {"resetEvtSeCategory", fn_7100764910},
    {"resetEvtCsCategory", fn_71007649B0},
    {nullptr, nullptr},
};

void pluginEvtVolRegist() {
    vmPluginRegist("evt_vol", s_evtvolPlugin);
}

// fld.getScenario
static int fn_7100764A70(VMThread* pThread) {
    vmRetIntSet(pThread, gf::GfDataUtil::getScenarioFlag());
    return 1;
}

// fld.setScenario
static int fn_7100764AC0(VMThread* pThread) {
    int value = vmArgIntGet(1, vmArgPtrGet(pThread, 1));
    gf::SCOM_SET_FLAG::create(16, 1, value);
    return 0;
}

// fld.getTime
static int fn_7100764B00(VMThread* pThread) {
    int hour = 0;
    if (mm::mtl::PtrSingleton<gf::GfFieldTime>::sys() != nullptr) {
        hour = mm::mtl::PtrSingleton<gf::GfFieldTime>::sys()->getHour();
    }
    vmRetIntSet(pThread, hour);
    return 1;
}

// fld.setTime
static int fn_7100764B60(VMThread* pThread) {
    int hour = vmArgIntGet(1, vmArgPtrGet(pThread, 1));
    int min = vmArgIntGet(2, vmArgPtrGet(pThread, 2));
    if (mm::mtl::PtrSingleton<gf::GfFieldTime>::sys() != nullptr) {
        mm::mtl::PtrSingleton<gf::GfFieldTime>::sys()->setTime(hour, min);
    }
    return 0;
}

// fld.stopTime
static int fn_7100764BD0(VMThread* pThread) {
    int stop = vmArgOmitChk(pThread, 1) ? 0 : vmArgBoolGet(1, vmArgPtrGet(pThread, 1));
    if (mm::mtl::PtrSingleton<gf::GfFieldTime>::sys() != nullptr) {
        mm::mtl::PtrSingleton<gf::GfFieldTime>::sys()->setFieldScriptTimeStop(stop != 0);
    }
    return 0;
}

// fld.setWeather
static int fn_7100764C50(VMThread* pThread) {
    int type = vmArgOmitChk(pThread, 1) ? 0 : vmArgIntGet(1, vmArgPtrGet(pThread, 1));
    bool flag = vmArgOmitChk(pThread, 2) ? false : vmArgBoolGet(2, vmArgPtrGet(pThread, 2)) != 0;
    gf::GfFieldWeather::setWeather(static_cast<gf::WEATYPE>(type), flag);
    return 0;
}

// fld.setFlag1
static int fn_7100764CF0(VMThread* pThread) {
    int index = vmArgIntGet(1, vmArgPtrGet(pThread, 1));
    int value = vmArgIntGet(2, vmArgPtrGet(pThread, 2));
    gf::SCOM_SET_FLAG::create(1, index, value);
    return 0;
}

// fld.getFlag1
static int fn_7100764D60(VMThread* pThread) {
    int index = vmArgIntGet(1, vmArgPtrGet(pThread, 1));
    vmRetIntSet(pThread, gf::GfGameFlag::getLocal(1, index));
    return 1;
}

// fld.setFlag2
static int fn_7100764DD0(VMThread* pThread) {
    int index = vmArgIntGet(1, vmArgPtrGet(pThread, 1));
    int value = vmArgIntGet(2, vmArgPtrGet(pThread, 2));
    gf::SCOM_SET_FLAG::create(2, index, value);
    return 0;
}

// fld.getFlag2
static int fn_7100764E40(VMThread* pThread) {
    int index = vmArgIntGet(1, vmArgPtrGet(pThread, 1));
    vmRetIntSet(pThread, gf::GfGameFlag::getLocal(2, index));
    return 1;
}

// fld.setFlag4
static int fn_7100764EB0(VMThread* pThread) {
    int index = vmArgIntGet(1, vmArgPtrGet(pThread, 1));
    int value = vmArgIntGet(2, vmArgPtrGet(pThread, 2));
    gf::SCOM_SET_FLAG::create(4, index, value);
    return 0;
}

// fld.getFlag4
static int fn_7100764F20(VMThread* pThread) {
    int index = vmArgIntGet(1, vmArgPtrGet(pThread, 1));
    vmRetIntSet(pThread, gf::GfGameFlag::getLocal(4, index));
    return 1;
}

// fld.setFlag8
static int fn_7100764F90(VMThread* pThread) {
    int index = vmArgIntGet(1, vmArgPtrGet(pThread, 1));
    int value = vmArgIntGet(2, vmArgPtrGet(pThread, 2));
    gf::SCOM_SET_FLAG::create(8, index, value);
    return 0;
}

// fld.getFlag8
static int fn_7100765000(VMThread* pThread) {
    int index = vmArgIntGet(1, vmArgPtrGet(pThread, 1));
    vmRetIntSet(pThread, gf::GfGameFlag::getLocal(8, index));
    return 1;
}

// fld.setFlag16
static int fn_7100765070(VMThread* pThread) {
    int index = vmArgIntGet(1, vmArgPtrGet(pThread, 1));
    int value = vmArgIntGet(2, vmArgPtrGet(pThread, 2));
    gf::SCOM_SET_FLAG::create(16, index, value);
    return 0;
}

// fld.getFlag16
static int fn_71007650E0(VMThread* pThread) {
    int index = vmArgIntGet(1, vmArgPtrGet(pThread, 1));
    vmRetIntSet(pThread, gf::GfGameFlag::getLocal(16, index));
    return 1;
}

// fld.startScript
static int fn_7100765150(VMThread* pThread) {
    const char* name = vmArgStringGet(1, vmArgPtrGet(pThread, 1));
    gf::GfReqCommand::reqStartScript(0, name, true);
    return 0;
}

// fld.addMoney
static int fn_7100765190(VMThread* pThread) {
    int money = vmArgIntGet(1, vmArgPtrGet(pThread, 1));
    gf::SCOM_ADD_MONEY::create(money);
    return 0;
}

// fld.addItem
static int fn_71007651C0(VMThread* pThread) {
    // the first argument is read and not used
    vmArgIntGet(1, vmArgPtrGet(pThread, 1));
    int item = vmArgIntGet(2, vmArgPtrGet(pThread, 2));
    int count = vmArgIntGet(3, vmArgPtrGet(pThread, 3));
    gf::GfItemUtil::addItemBox(item, count);
    return 0;
}

// fld.isGameCond
static int fn_7100765240(VMThread* pThread) {
    int cond = vmArgIntGet(1, vmArgPtrGet(pThread, 1));
    vmRetBoolSet(pThread, gf::GfGameCond::isGameCond(cond));
    return 1;
}

// fld.setCamShip
static int fn_71007652A0(VMThread* pThread) {
    int roll = vmArgBoolGet(1, vmArgPtrGet(pThread, 1));
    int pitch = vmArgBoolGet(2, vmArgPtrGet(pThread, 2));
    gf::ShipRollPlugin::setEnable(roll == 1, pitch == 1);
    return 0;
}

// fld.startCam
static int fn_7100765310(VMThread* pThread) {
    float x = vmArgFixedGet(1, vmArgPtrGet(pThread, 1));
    float y = vmArgFixedGet(2, vmArgPtrGet(pThread, 2));
    float z = vmArgFixedGet(3, vmArgPtrGet(pThread, 3));
    float rotX = vmArgFixedGet(4, vmArgPtrGet(pThread, 4));
    float rotY = vmArgFixedGet(5, vmArgPtrGet(pThread, 5));
    int frames = vmArgIntGet(6, vmArgPtrGet(pThread, 6));
    mm::mtl::Singleton<gf::ScriptCamera>::getPtr()->start(mm::Vec3(x, y, z), mm::Vec3(rotX, rotY, 0.0f),
                                                       static_cast<float>(frames));
    return 0;
}

// fld.endCam
static int fn_7100765490(VMThread* pThread) {
    int frames = vmArgIntGet(1, vmArgPtrGet(pThread, 1));
    mm::mtl::Singleton<gf::ScriptCamera>::getPtr()->end(static_cast<float>(frames));
    return 0;
}

// fld.moveCam
static int fn_7100765540(VMThread* pThread) {
    float x = vmArgFixedGet(1, vmArgPtrGet(pThread, 1));
    float y = vmArgFixedGet(2, vmArgPtrGet(pThread, 2));
    float z = vmArgFixedGet(3, vmArgPtrGet(pThread, 3));
    float rotX = vmArgFixedGet(4, vmArgPtrGet(pThread, 4));
    float rotY = vmArgFixedGet(5, vmArgPtrGet(pThread, 5));
    int frames = vmArgIntGet(6, vmArgPtrGet(pThread, 6));
    mm::mtl::Singleton<gf::ScriptCamera>::getPtr()->move(mm::Vec3(x, y, z), mm::Vec3(rotX, rotY, 0.0f),
                                                       static_cast<float>(frames));
    return 0;
}

// fld.setNpcMeet
static int fn_71007656C0(VMThread* pThread) {
    int id = vmArgIntGet(1, vmArgPtrGet(pThread, 1));
    bool before = gf::GfDataNpc::isHitonowaMeetsFlag(id);
    gf::GfDataNpc::setHitonowaMeetsFlag(id, true);
    if (before != gf::GfDataNpc::isHitonowaMeetsFlag(id)) {
        gf::GfMenuManager::requestNpcEntry(id);
    }
    return 0;
}

// The fld plugin's table. Proposed name, not the original's: the symbols leave it unnamed (lbl_7100B73C68).
static VMPluginFunc s_fldPlugin[] = {
    {"getScenario", fn_7100764A70},
    {"setScenario", fn_7100764AC0},
    {"getTime", fn_7100764B00},
    {"setTime", fn_7100764B60},
    {"stopTime", fn_7100764BD0},
    {"setWeather", fn_7100764C50},
    {"setFlag1", fn_7100764CF0},
    {"getFlag1", fn_7100764D60},
    {"setFlag2", fn_7100764DD0},
    {"getFlag2", fn_7100764E40},
    {"setFlag4", fn_7100764EB0},
    {"getFlag4", fn_7100764F20},
    {"setFlag8", fn_7100764F90},
    {"getFlag8", fn_7100765000},
    {"setFlag16", fn_7100765070},
    {"getFlag16", fn_71007650E0},
    {"startScript", fn_7100765150},
    {"addMoney", fn_7100765190},
    {"addItem", fn_71007651C0},
    {"isGameCond", fn_7100765240},
    {"setCamShip", fn_71007652A0},
    {"startCam", fn_7100765310},
    {"endCam", fn_7100765490},
    {"moveCam", fn_7100765540},
    {"setNpcMeet", fn_71007656C0},
    {nullptr, nullptr},
};

void pluginFldRegist() {
    vmPluginRegist("fld", s_fldPlugin);
}
