// Script VM plugins btl_ai, deb, evt, evt_bgm and evt_cam (their tables, entries and Regist functions). The entries are static and nothing names
// them: they keep placeholder fn_ names.
#include "classes/event/UIManager.h"
#include "vm/yvm2.h"
#include "btl/Utility.h"
#include "classes/ai/AiManager.h"
#include "classes/gf/GfGameParty.h"
#include "ml/MTRand.h"
#include "classes/gf/GfDataBdat.h"
#include "plugin/Bdat.h"
#include "classes/event/Manager.h"
#include "classes/event/SetupSceneEndWait.h"
#include "classes/event/FrameManager.h"
#include "classes/mm/mtl/Singleton.h"
#include "classes/event/Param.h"
#include "classes/event/TodoManager.h"
#include "classes/event/BgmManager.h"
#include "classes/event/ScriptCamCut.h"
#include "classes/event/ScriptCamFollowPos.h"
#include "classes/event/ScriptCamFollowTar.h"
#include "classes/event/ScriptCamFov.h"
#include "classes/event/ScriptCamMotion.h"
#include "classes/event/ScriptCamMoveFov.h"
#include "classes/event/ScriptCamMovePos.h"
#include "classes/event/ScriptCamMoveRotZ.h"
#include "classes/event/ScriptCamMoveTar.h"
#include "classes/event/ScriptCamNearfar.h"
#include "classes/event/ScriptCamPos.h"
#include "classes/event/ScriptCamRotZ.h"
#include "classes/event/ScriptCamTar.h"
#include "classes/event/DataManager.h"
#include "classes/event/PosAxis.h"
#include "classes/event/SeamlessManager.h"
#include "classes/event/ScriptCharaAction.h"
#include "classes/event/ScriptCharaFacial.h"
#include "classes/event/ScriptCharaFade.h"
#include "classes/event/ScriptCharaHead.h"
#include "classes/event/ScriptCharaLinerPos.h"
#include "classes/event/ScriptCharaLinerRot.h"
#include "classes/event/ScriptCharaMotion.h"
#include "classes/event/ScriptCharaMotionABC.h"
#include "classes/event/ScriptCharaMount.h"
#include "classes/event/ScriptCharaSetIdle.h"
#include "classes/event/ScriptCharaTalk.h"
#include "classes/event/ScriptCharaTgt.h"
#include "classes/event/ScriptCharaTurnRot.h"
#include "classes/event/ScriptCharaWalkPos.h"
#include "classes/event/ScriptCharaWink.h"
#include "classes/event/ObjectManager.h"
#include "classes/event/ObjectChara.h"
#include "classes/event/CharaObj.h"
#include "gf/GfDataBlade.h"
#include "classes/event/ScriptUtil.h"
#include "classes/event/ObjectList.h"
#include "mm/Vec3.h"
#include "classes/event/SkipManager.h"
#include "classes/event/ScriptEffectAnim.h"
#include "classes/event/ScriptEffectCast.h"
#include "classes/event/ScriptEffectColor.h"
#include "classes/event/ScriptEffectKill.h"
#include "classes/event/ScriptEffectMount.h"
#include "classes/event/ScriptEffectMove.h"
#include "classes/event/ScriptEffectPlay.h"
#include "classes/event/ScriptEffectScale.h"
#include "classes/event/ScriptEffectTurn.h"
#include "classes/event/AttachActorBase.h"
#include "classes/event/EnvManager.h"

// deb.put
static int fn_7100753430(VMThread* pThread) {
    return 0;
}

// deb.dummy
static int fn_7100753440(VMThread* pThread) {
    float value = vmArgFixedGet(1, vmArgPtrGet(pThread, 1));
    int sign, integer, frac;
    splitFixed(value, &sign, &integer, &frac);
    return 0;
}

static VMPluginFunc s_debPlugin[] = {
    {"put", fn_7100753430},
    {"dummy", fn_7100753440},
    {nullptr, nullptr},
};

void pluginDebRegist() {
    vmPluginRegist("deb", s_debPlugin);
}

// evt.init
static int fn_71007534B0(VMThread* pThread) {
    const char* name = vmArgStringGet(1, vmArgPtrGet(pThread, 1));
    if (!mm::mtl::PtrSingleton<event::Manager>::sys()->init(name)) {
        vmWaitModeSet(pThread);
    }
    return 0;
}

// evt.setupScene
static int fn_7100753510(VMThread* pThread) {
    const char* name = vmArgStringGet(1, vmArgPtrGet(pThread, 1));
    if (!mm::mtl::PtrSingleton<event::Manager>::sys()->setupScene(name)) {
        vmWaitModeSet(pThread);
    }
    return 0;
}

// evt.setupSceneEnd
// Switch 2: a few scenes hold the end of setup for a number of frames first (the original's table: its three
// entries are lbl_7100E4DE08, lbl_7100E4DE18 and lbl_7100E4DE28; the names are not the original's).
static const event::SetupSceneEndWait s_setupSceneEndWait[] = {
    {"bf11630100", 30},
    {"bf11640100", 210},
    {"qst200220", 30},
};

static int fn_7100753570(VMThread* pThread) {
    switch (vmWkIdxGet(pThread)) {
    case 0: {
        const event::SetupSceneEndWait* wait = nullptr;
        event::Manager* manager = mm::mtl::PtrSingleton<event::Manager>::sys();
        for (int i = 0; i < 3; i++) {
            if (strcmp(manager->m_eventName.m_str, s_setupSceneEndWait[i].m_eventName) == 0) {
                wait = &s_setupSceneEndWait[i];
                break;
            }
        }
        if (wait != nullptr && wait->m_frames > 0) {
            *reinterpret_cast<int*>(vmWkGet(pThread, 0)) = wait->m_frames;
            vmWkIdxSet(pThread, 1);
            vmWaitModeSet(pThread);
            return 0;
        }
        break;
    }
    case 1:
        if (--*reinterpret_cast<int*>(vmWkGet(pThread, 0)) > 0) {
            vmWaitModeSet(pThread);
            return 0;
        }
        break;
    }
    vmWkIdxSet(pThread, 2);
    if (!mm::mtl::PtrSingleton<event::Manager>::sys()->setupSceneEnd()) {
        vmWaitModeSet(pThread);
    }
    return 0;
}

// evt.startScene
static int fn_71007536A0(VMThread* pThread) {
    const char* name = vmArgStringGet(1, vmArgPtrGet(pThread, 1));
    int no = vmArgOmitChk(pThread, 2) ? 1 : vmArgIntGet(2, vmArgPtrGet(pThread, 2));
    if (!mm::mtl::PtrSingleton<event::Manager>::sys()->startScene(name, no)) {
        vmWaitModeSet(pThread);
    }
    return 0;
}

// evt.startPage
static int fn_7100753740(VMThread* pThread) {
    const char* name = vmArgStringGet(1, vmArgPtrGet(pThread, 1));
    float frame = vmArgOmitChk(pThread, 2) ? 0.0f : vmArgIntGet(2, vmArgPtrGet(pThread, 2));
    int no = vmArgOmitChk(pThread, 3) ? 1 : vmArgIntGet(3, vmArgPtrGet(pThread, 3));
    if (!mm::mtl::PtrSingleton<event::Manager>::sys()->startPage(name, no, frame)) {
        vmWaitModeSet(pThread);
    }
    return 0;
}

// evt.endScene
static int fn_7100753820(VMThread* pThread) {
    if (!mm::mtl::PtrSingleton<event::Manager>::sys()->endScene()) {
        vmWaitModeSet(pThread);
    }
    return 0;
}

// evt.end
static int fn_7100753860(VMThread* pThread) {
    if (!mm::mtl::PtrSingleton<event::Manager>::sys()->end()) {
        vmWaitModeSet(pThread);
    }
    return 0;
}

// evt.wait
static int fn_71007538A0(VMThread* pThread) {
    int frame = vmArgIntGet(1, vmArgPtrGet(pThread, 1));
    mm::mtl::Singleton<event::FrameManager>::getPtr()->setSkipAbleFrame(frame);
    if (mm::mtl::Singleton<event::FrameManager>::getPtr()->getFrame() < frame) {
        if (mm::mtl::Singleton<event::FrameManager>::getPtr()->getFrame() < mm::mtl::Singleton<event::FrameManager>::getPtr()->getMaxFrame()) {
            vmWaitModeSet(pThread);
        }
    }
    return 0;
}

// evt.print
static int fn_7100753AB0(VMThread* pThread) {
    vmArgStringGet(1, vmArgPtrGet(pThread, 1));
    return 0;
}

// evt.beginJP
static int fn_7100753AE0(VMThread* pThread) {
    mm::mtl::PtrSingleton<event::Manager>::sys()->setLanguageMode(true, event::Manager::LANGUAGE_MODE_JP);
    return 0;
}

// evt.endJP
static int fn_7100753B10(VMThread* pThread) {
    mm::mtl::PtrSingleton<event::Manager>::sys()->setLanguageMode(false, event::Manager::LANGUAGE_MODE_NONE);
    return 0;
}

// evt.beginUS
static int fn_7100753B40(VMThread* pThread) {
    mm::mtl::PtrSingleton<event::Manager>::sys()->setLanguageMode(true, event::Manager::LANGUAGE_MODE_US);
    return 0;
}

// evt.endUS
static int fn_7100753B70(VMThread* pThread) {
    mm::mtl::PtrSingleton<event::Manager>::sys()->setLanguageMode(false, event::Manager::LANGUAGE_MODE_NONE);
    return 0;
}

// Proposed name, not the original's: the symbols leave it unnamed (lbl_7100B72F18).
static VMPluginFunc s_evtPlugin[] = {
    {"init", fn_71007534B0},
    {"setupScene", fn_7100753510},
    {"setupSceneEnd", fn_7100753570},
    {"startScene", fn_71007536A0},
    {"startPage", fn_7100753740},
    {"endScene", fn_7100753820},
    {"end", fn_7100753860},
    {"wait", fn_71007538A0},
    {"print", fn_7100753AB0},
    {"beginJP", fn_7100753AE0},
    {"endJP", fn_7100753B10},
    {"beginUS", fn_7100753B40},
    {"endUS", fn_7100753B70},
    {nullptr, nullptr},
};

void pluginEvtRegist() {
    vmPluginRegist("evt", s_evtPlugin);
}

// evt_bgm.play
static int fn_7100753BC0(VMThread* pThread) {
    const char* name = vmArgStringGet(1, vmArgPtrGet(pThread, 1));
    int a2 = vmArgIntGet(2, vmArgPtrGet(pThread, 2));
    float a3 = vmArgOmitChk(pThread, 3) ? 1.0f : (float)vmArgIntGet(3, vmArgPtrGet(pThread, 3)) * 0.01f;
    float a4 = vmArgOmitChk(pThread, 4) ? 0.0f : (float)vmArgIntGet(4, vmArgPtrGet(pThread, 4));
    float a5 = vmArgOmitChk(pThread, 5) ? 0.0f : (float)vmArgIntGet(5, vmArgPtrGet(pThread, 5));
    float a6 = vmArgOmitChk(pThread, 6) ? 0.0f : (float)vmArgIntGet(6, vmArgPtrGet(pThread, 6));
    float a7 = vmArgOmitChk(pThread, 7) ? 0.0f : (float)vmArgIntGet(7, vmArgPtrGet(pThread, 7));
    float a8 = vmArgOmitChk(pThread, 8) ? 0.0f : (float)vmArgIntGet(8, vmArgPtrGet(pThread, 8));
    int a9 = vmArgOmitChk(pThread, 9) ? 0 : vmArgBoolGet(9, vmArgPtrGet(pThread, 9));
    float a10 = vmArgOmitChk(pThread, 10) ? 0.0f : (float)vmArgIntGet(10, vmArgPtrGet(pThread, 10));
    mm::mtl::Singleton<event::BgmManager>::getPtr()->play(name, a2, a3, a4, a5, a6, a7, a8, a9, a10);
    return 0;
}

// evt_bgm.changeVolume
static int fn_7100753EE0(VMThread* pThread) {
    int a1 = vmArgIntGet(1, vmArgPtrGet(pThread, 1));
    int a2 = vmArgIntGet(2, vmArgPtrGet(pThread, 2));
    mm::mtl::Singleton<event::BgmManager>::getPtr()->changeVolume(a1 * 0.01f, a2);
    return 0;
}

// Proposed name, not the original's: the symbols leave it unnamed (lbl_7100B72FF8).
static VMPluginFunc s_evtbgmPlugin[] = {
    {"play", fn_7100753BC0},
    {"changeVolume", fn_7100753EE0},
    {nullptr, nullptr},
};

void pluginEvtBgmRegist() {
    vmPluginRegist("evt_bgm", s_evtbgmPlugin);
}

// evt_cam.playMotion
static int fn_7100753FD0(VMThread* pThread) {
    const char* a1 = vmArgStringGet(1, vmArgPtrGet(pThread, 1));
    float a2 = vmArgOmitChk(pThread, 2) ? 0.0f : vmArgIntGet(2, vmArgPtrGet(pThread, 2)) * 0.001f;
    float a3 = vmArgOmitChk(pThread, 3) ? 0.0f : vmArgIntGet(3, vmArgPtrGet(pThread, 3)) * 0.001f;
    float a4 = vmArgOmitChk(pThread, 4) ? 0.0f : vmArgIntGet(4, vmArgPtrGet(pThread, 4)) * 0.001f;
    event::Param param;
    param.val(0).setStr(a1);
    param.val(1).setF32(a2);
    param.val(2).setF32(a3);
    param.val(3).setF32(a4);
    mm::mtl::Singleton<event::TodoManager>::getPtr()->add(&event::ScriptCamMotion::exec, param);
    return 0;
}

// evt_cam.setPos
static int fn_7100754240(VMThread* pThread) {
    int a1 = vmArgIntGet(1, vmArgPtrGet(pThread, 1));
    int a2 = vmArgIntGet(2, vmArgPtrGet(pThread, 2));
    int a3 = vmArgIntGet(3, vmArgPtrGet(pThread, 3));
    int a4 = vmArgIntGet(4, vmArgPtrGet(pThread, 4));
    event::Param param;
    param.val(0).setS32(a1);
    param.val(1).setF32(a2 * 0.001f);
    param.val(2).setF32(a3 * 0.001f);
    param.val(3).setF32(a4 * 0.001f);
    param.val(4).setS32(1);
    mm::mtl::Singleton<event::TodoManager>::getPtr()->add(&event::ScriptCamPos::exec, param);
    return 0;
}

// evt_cam.movePos
static int fn_7100754450(VMThread* pThread) {
    int a1 = vmArgIntGet(1, vmArgPtrGet(pThread, 1));
    int a2 = vmArgIntGet(2, vmArgPtrGet(pThread, 2));
    int a3 = vmArgIntGet(3, vmArgPtrGet(pThread, 3));
    int a4 = vmArgIntGet(4, vmArgPtrGet(pThread, 4));
    int a5 = vmArgIntGet(5, vmArgPtrGet(pThread, 5));
    int a6 = vmArgOmitChk(pThread, 6) ? 1 : vmArgIntGet(6, vmArgPtrGet(pThread, 6));
    event::Param param;
    param.val(0).setS32(a1);
    param.val(1).setF32(a2 * 0.001f);
    param.val(2).setF32(a3 * 0.001f);
    param.val(3).setF32(a4 * 0.001f);
    param.val(4).setF32(a5);
    param.val(5).setS32(a6);
    mm::mtl::Singleton<event::TodoManager>::getPtr()->add(&event::ScriptCamMovePos::exec, param);
    return 0;
}

// evt_cam.setTar
static int fn_71007546C0(VMThread* pThread) {
    int a1 = vmArgIntGet(1, vmArgPtrGet(pThread, 1));
    int a2 = vmArgIntGet(2, vmArgPtrGet(pThread, 2));
    int a3 = vmArgIntGet(3, vmArgPtrGet(pThread, 3));
    int a4 = vmArgIntGet(4, vmArgPtrGet(pThread, 4));
    event::Param param;
    param.val(0).setS32(a1);
    if (mm::mtl::Singleton<event::DataManager>::getPtr()->checkRadianTar(a1)) {
        param.val(1).setF32((float)a2 * 0.001f * 0.017453292f);
        param.val(2).setF32((float)a3 * 0.001f * 0.017453292f);
        param.val(3).setF32((float)a4 * 0.001f * 0.017453292f);
    } else {
        param.val(1).setF32((float)a2 * 0.001f);
        param.val(2).setF32((float)a3 * 0.001f);
        param.val(3).setF32((float)a4 * 0.001f);
    }
    param.val(4).setS32(1);
    mm::mtl::Singleton<event::TodoManager>::getPtr()->add(&event::ScriptCamTar::exec, param);
    return 0;
}

// evt_cam.moveTar
static int fn_71007549A0(VMThread* pThread) {
    int a1 = vmArgIntGet(1, vmArgPtrGet(pThread, 1));
    int a2 = vmArgIntGet(2, vmArgPtrGet(pThread, 2));
    int a3 = vmArgIntGet(3, vmArgPtrGet(pThread, 3));
    int a4 = vmArgIntGet(4, vmArgPtrGet(pThread, 4));
    int a5 = vmArgIntGet(5, vmArgPtrGet(pThread, 5));
    int a6 = vmArgOmitChk(pThread, 6) ? 1 : vmArgIntGet(6, vmArgPtrGet(pThread, 6));
    event::Param param;
    param.val(0).setS32(a1);
    if (mm::mtl::Singleton<event::DataManager>::getPtr()->checkRadianTar(a1)) {
        param.val(1).setF32((float)a2 * 0.001f * 0.017453292f);
        param.val(2).setF32((float)a3 * 0.001f * 0.017453292f);
        param.val(3).setF32((float)a4 * 0.001f * 0.017453292f);
    } else {
        param.val(1).setF32((float)a2 * 0.001f);
        param.val(2).setF32((float)a3 * 0.001f);
        param.val(3).setF32((float)a4 * 0.001f);
    }
    param.val(4).setF32(a5);
    param.val(5).setS32(a6);
    mm::mtl::Singleton<event::TodoManager>::getPtr()->add(&event::ScriptCamMoveTar::exec, param);
    return 0;
}

// evt_cam.setFov
static int fn_7100754CE0(VMThread* pThread) {
    int a1 = vmArgIntGet(1, vmArgPtrGet(pThread, 1));
    event::Param param;
    param.val(0).setF32(a1 * 0.001f);
    param.val(1).setS32(1);
    mm::mtl::Singleton<event::TodoManager>::getPtr()->add(&event::ScriptCamFov::exec, param);
    return 0;
}

// evt_cam.moveFov
static int fn_7100754E40(VMThread* pThread) {
    int a1 = vmArgIntGet(1, vmArgPtrGet(pThread, 1));
    int a2 = vmArgIntGet(2, vmArgPtrGet(pThread, 2));
    int a3 = vmArgOmitChk(pThread, 3) ? 1 : vmArgIntGet(3, vmArgPtrGet(pThread, 3));
    event::Param param;
    param.val(0).setF32(a1 * 0.001f);
    param.val(1).setF32(a2);
    param.val(2).setS32(a3);
    mm::mtl::Singleton<event::TodoManager>::getPtr()->add(&event::ScriptCamMoveFov::exec, param);
    return 0;
}

// evt_cam.setRotZ
static int fn_7100755010(VMThread* pThread) {
    int a1 = vmArgIntGet(1, vmArgPtrGet(pThread, 1));
    event::Param param;
    param.val(0).setF32(a1 * 0.001f);
    param.val(1).setS32(1);
    mm::mtl::Singleton<event::TodoManager>::getPtr()->add(&event::ScriptCamRotZ::exec, param);
    return 0;
}

// evt_cam.moveRotZ
static int fn_7100755170(VMThread* pThread) {
    int a1 = vmArgIntGet(1, vmArgPtrGet(pThread, 1));
    int a2 = vmArgIntGet(2, vmArgPtrGet(pThread, 2));
    int a3 = vmArgOmitChk(pThread, 3) ? 1 : vmArgIntGet(3, vmArgPtrGet(pThread, 3));
    event::Param param;
    param.val(0).setF32(a1 * 0.001f);
    param.val(1).setF32(a2);
    param.val(2).setS32(a3);
    mm::mtl::Singleton<event::TodoManager>::getPtr()->add(&event::ScriptCamMoveRotZ::exec, param);
    return 0;
}

// evt_cam.setNearfar
static int fn_7100755340(VMThread* pThread) {
    int a1 = vmArgIntGet(1, vmArgPtrGet(pThread, 1));
    event::Param param;
    param.val(0).setS32(a1);
    mm::mtl::Singleton<event::TodoManager>::getPtr()->add(&event::ScriptCamNearfar::exec, param);
    return 0;
}

// evt_cam.setCut
static int fn_7100755480(VMThread* pThread) {
    const char* a1 = vmArgStringGet(1, vmArgPtrGet(pThread, 1));
    event::Param param;
    param.val(0).setStr(a1);
    mm::mtl::Singleton<event::TodoManager>::getPtr()->add(&event::ScriptCamCut::exec, param);
    return 0;
}

// evt_cam.followPos
static int fn_71007555C0(VMThread* pThread) {
    int a1 = vmArgBoolGet(1, vmArgPtrGet(pThread, 1));
    event::Param param;
    param.val(0).setBool(a1 != 0);
    mm::mtl::Singleton<event::TodoManager>::getPtr()->add(&event::ScriptCamFollowPos::exec, param);
    return 0;
}

// evt_cam.followTar
static int fn_7100755700(VMThread* pThread) {
    int a1 = vmArgBoolGet(1, vmArgPtrGet(pThread, 1));
    event::Param param;
    param.val(0).setBool(a1 != 0);
    mm::mtl::Singleton<event::TodoManager>::getPtr()->add(&event::ScriptCamFollowTar::exec, param);
    return 0;
}

// evt_cam.setSeamlessReadPos
static int fn_7100755840(VMThread* pThread) {
    int frame = vmArgIntGet(1, vmArgPtrGet(pThread, 1));
    int x = vmArgIntGet(2, vmArgPtrGet(pThread, 2));
    int y = vmArgIntGet(3, vmArgPtrGet(pThread, 3));
    int z = vmArgIntGet(4, vmArgPtrGet(pThread, 4));
    event::PosAxis pos(2, x * 0.001f, y * 0.001f, z * 0.001f);
    mm::mtl::Singleton<event::SeamlessManager>::getPtr()->addSeamPoint(frame, pos);
    return 0;
}

// evt_cam.setSeamlessReadAxis
static int fn_7100755980(VMThread* pThread) {
    int frame = vmArgIntGet(1, vmArgPtrGet(pThread, 1));
    unsigned int type = vmArgIntGet(2, vmArgPtrGet(pThread, 2));
    int x = vmArgIntGet(3, vmArgPtrGet(pThread, 3));
    int y = vmArgIntGet(4, vmArgPtrGet(pThread, 4));
    int z = vmArgIntGet(5, vmArgPtrGet(pThread, 5));
    event::PosAxis pos(type, x * 0.001f, y * 0.001f, z * 0.001f);
    mm::mtl::Singleton<event::SeamlessManager>::getPtr()->addSeamPoint(frame, pos);
    return 0;
}

// Proposed name, not the original's: the symbols leave it unnamed (lbl_7100B73028).
static VMPluginFunc s_evtcamPlugin[] = {
    {"playMotion", fn_7100753FD0},
    {"setPos", fn_7100754240},
    {"movePos", fn_7100754450},
    {"setTar", fn_71007546C0},
    {"moveTar", fn_71007549A0},
    {"setFov", fn_7100754CE0},
    {"moveFov", fn_7100754E40},
    {"setRotZ", fn_7100755010},
    {"moveRotZ", fn_7100755170},
    {"setNearfar", fn_7100755340},
    {"setCut", fn_7100755480},
    {"followPos", fn_71007555C0},
    {"followTar", fn_7100755700},
    {"setSeamlessReadPos", fn_7100755840},
    {"setSeamlessReadAxis", fn_7100755980},
    {nullptr, nullptr},
};

void pluginEvtCamRegist() {
    vmPluginRegist("evt_cam", s_evtcamPlugin);
}
