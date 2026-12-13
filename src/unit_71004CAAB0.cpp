#include "gf/FileStaticVec3.h"
#include "classes/gf/unit_71004CAAB0.h"
#include "classes/gf/unit_710054C580.h"
#include "classes/gf/GfMenuWaveBattleAdapter.h"
#include "classes/gf/GfAllocator.h"
#include "classes/gf/GfMenuAdapterManager.h"
#include "classes/gf/GfMenuReferenceAdapter.h"
#include "classes/gf/GfMenuReferenceNumber.h"
#include "classes/gf/GfMenuMissionAdapter.h"
#include "classes/gf/GfMenuIDList.h"
#include "classes/gf/GfDataBdat.h"
#include "classes/gf/GfGameFlag.h"
#include "gf/GfBdatId.h"
#include "plugin/Bdat.h"
#include "classes/ui/UIEventManager.h"
#include "classes/ui/UIObjectAcc.h"
#include "gf/GfMenuObjUtil.h"
#include "ui/EventData.h"
#include "ui/UIStr.h"
#include "mm/mtl/FixStr.h"

namespace gf {

bool GfMenuObjMnu307Telop::fn_71004CAAB0(GfMenuCallContext* context) {
    return fn_71004CAAC0(context, 0, 1, 0);
}

bool GfMenuObjMnu307Telop::fn_71004CAAC0(GfMenuCallContext* context, int channel, int type, unsigned int value) {
    if (!GfMenuObjUtil::checkCCStart(context)) {
        return false;
    }
    unsigned int id = 0x8F;
    if (channel == 1) {
        id = 0x90;
    }
    if (channel == 2) {
        id = 0x91;
    }
    ui::UIObjectAcc acc(GfMenuObject::getAttachedObject(id));
    if (acc.m_object == nullptr || acc.isTerm()) {
        return false;
    }
    ui::EventData event;
    event.m_type = 0x21;
    event.m_param0 = channel;
    event.m_param1 = type;
    event.m_param2 = value;
    GfMenuObject::sendEvent(acc.m_handle, event, 0.0f);
    GfMenuObject::startCallContext(context, id, acc.m_handle);
    return true;
}

bool GfMenuObjMnu307Telop::fn_71004CABA0(GfMenuCallContext* context, unsigned int wave) {
    return fn_71004CAAC0(context, 0, 2, wave);
}

bool GfMenuObjMnu307Telop::fn_71004CABB0(GfMenuCallContext* context) {
    return fn_71004CAAC0(context, 0, 3, 0);
}

bool GfMenuObjMnu307Telop::fn_71004CABC0(GfMenuCallContext* context) {
    return fn_71004CAAC0(context, 0, 4, 0);
}

bool GfMenuObjMnu307Telop::fn_71004CABD0(GfMenuCallContext* context) {
    return fn_71004CAAC0(context, 0, 5, 0);
}

bool GfMenuObjMnu307Telop::fn_71004CABE0(GfMenuCallContext* context) {
    return fn_71004CAAC0(context, 1, 6, 0);
}

bool GfMenuObjMnu307Telop::fn_71004CABF0(GfMenuCallContext* context) {
    return fn_71004CAAC0(context, 2, 7, 0);
}

GfMenuObjMnu307Telop::GfMenuObjMnu307Telop(unsigned int handle) : GfMenuObject(handle), m_number(GfMenuReferenceNumber::create()) {
    m_channels[0].m_channel = 0;
    m_channels[1].m_channel = 1;
    m_channels[2].m_channel = 2;
    fn_71004CACC0();
}

void GfMenuObjMnu307Telop::fn_71004CACC0() {
    ui::UIObjectAcc acc(m_handle);
    acc.setDispChild(false, "LAY_start");
    acc.setDispChild(false, "LAY_start_title");
    acc.setDispChild(false, "LAY_start_bch");
    acc.setDispChild(false, "LAY_wave");
    acc.setDispChild(false, "LAY_wave_title");
    acc.setDispChild(false, "LAY_result");
    acc.setDispChild(false, "LAY_success_title");
    acc.setDispChild(false, "LAY_failed_title");
    acc.setDispChild(false, "LAY_timeup_title");
    acc.setDispChild(false, "LAY_excellent");
    acc.setDispChild(false, "LAY_fevertime");
}

GfMenuObjMnu307Telop::~GfMenuObjMnu307Telop() {
    m_number = nullptr;
}

void GfMenuObjMnu307Telop::initialize() {
    ui::UIObjectAcc main(m_handle, "LAY_main");
    {
        unsigned int start = main.searchChild("LAY_start");
        GfMenuObject::attachExternalCall(0x8F, start);
        MainListener* listener = new (getAllocator(ALLOCATOR(0)), GF_NEW_FILE, GF_NEW_LINE, 8) MainListener(this);
        listener->addRef();
        ui::UIEventManager::get()->registObjectListener(start, listener);
        if (listener != nullptr) {
            listener->release();
        }
    }
    {
        unsigned int excellent = main.searchChild("LAY_excellent");
        GfMenuObject::attachExternalCall(0x90, excellent);
        MainListener* listener = new (getAllocator(ALLOCATOR(0)), GF_NEW_FILE, GF_NEW_LINE, 8) MainListener(this);
        listener->addRef();
        ui::UIEventManager::get()->registObjectListener(excellent, listener);
        if (listener != nullptr) {
            listener->release();
        }
    }
    {
        unsigned int fevertime = main.searchChild("LAY_fevertime");
        GfMenuObject::attachExternalCall(0x91, fevertime);
        MainListener* listener = new (getAllocator(ALLOCATOR(0)), GF_NEW_FILE, GF_NEW_LINE, 8) MainListener(this);
        listener->addRef();
        ui::UIEventManager::get()->registObjectListener(fevertime, listener);
        if (listener != nullptr) {
            listener->release();
        }
    }
    GfMenuAdapterManager::beginCategory(5);
    GfMenuReferenceAdapter::create(main.searchChild("TXT_wave_title"), m_number, false);
    GfMenuReferenceAdapter::create(main.searchChild("TXT_wave_title_shadow"), m_number, false);
    GfMenuAdapterManager::endCategory();
    GfMenuObject::initialize();
}

void GfMenuObjMnu307Telop::finalize() {
    GfMenuObject::finalize();
}

void GfMenuObjMnu307Telop::update(const fw::UpdateInfo& info) {
    for (int i = 0; i < 3; i++) {
        m_channels[i].m_seq.update(info);
    }
    GfMenuObject::update(info);
}

void GfMenuObjMnu307Telop::reloadParam() {
    GfMenuObject::reloadParam();
}

void GfMenuObjMnu307Telop::Channel::fn_71004CB460(int type, int value, unsigned int handle) {
    m_type = type;
    m_value = value;
    m_handle = handle;
    switch (type) {
    case 1:
        m_seq.addJob(&Channel::fn_71004CB7D0);
        m_seq.addJob(&Channel::fn_71004CB900);
        m_seq.addJob(&Channel::fn_71004CB9A0);
        m_seq.addJob(&Channel::fn_71004CB900);
        m_seq.addJob(&Channel::fn_71004CBB00);
        m_seq.addJob(&Channel::fn_71004CB900);
        m_seq.addJob(&Channel::fn_71004CBC10);
        m_seq.addJob(&Channel::fn_71004CBC60);
        break;
    case 2:
        m_seq.addJob(&Channel::fn_71004CBCF0);
        m_seq.addJob(&Channel::fn_71004CB900);
        m_seq.addJob(&Channel::fn_71004CBE30);
        m_seq.addJob(&Channel::fn_71004CB900);
        m_seq.addJob(&Channel::fn_71004CBF40);
        m_seq.addJob(&Channel::fn_71004CBC60);
        break;
    case 3:
        m_seq.addJob(&Channel::fn_71004CBF90);
        m_seq.addJob(&Channel::fn_71004CB900);
        m_seq.addJob(&Channel::fn_71004CC0C0);
        m_seq.addJob(&Channel::fn_71004CB900);
        m_seq.addJob(&Channel::fn_71004CC1D0);
        m_seq.addJob(&Channel::fn_71004CBC60);
        break;
    case 4:
        m_seq.addJob(&Channel::fn_71004CC220);
        m_seq.addJob(&Channel::fn_71004CB900);
        m_seq.addJob(&Channel::fn_71004CC350);
        m_seq.addJob(&Channel::fn_71004CB900);
        m_seq.addJob(&Channel::fn_71004CC1D0);
        m_seq.addJob(&Channel::fn_71004CBC60);
        break;
    case 5:
        m_seq.addJob(&Channel::fn_71004CC460);
        m_seq.addJob(&Channel::fn_71004CB900);
        m_seq.addJob(&Channel::fn_71004CC590);
        m_seq.addJob(&Channel::fn_71004CB900);
        m_seq.addJob(&Channel::fn_71004CC1D0);
        m_seq.addJob(&Channel::fn_71004CBC60);
        break;
    case 6:
        m_seq.addJob(&Channel::fn_71004CC6A0);
        m_seq.addJob(&Channel::fn_71004CB900);
        m_seq.addJob(&Channel::fn_71004CC820);
        m_seq.addJob(&Channel::fn_71004CC830);
        m_seq.addJob(&Channel::fn_71004CC850);
        m_seq.addJob(&Channel::fn_71004CB900);
        m_seq.addJob(&Channel::fn_71004CC900);
        m_seq.addJob(&Channel::fn_71004CBC60);
        break;
    case 7:
        m_seq.addJob(&Channel::fn_71004CC950);
        m_seq.addJob(&Channel::fn_71004CB900);
        m_seq.addJob(&Channel::fn_71004CC820);
        m_seq.addJob(&Channel::fn_71004CC830);
        m_seq.addJob(&Channel::fn_71004CCAD0);
        m_seq.addJob(&Channel::fn_71004CB900);
        m_seq.addJob(&Channel::fn_71004CCB80);
        m_seq.addJob(&Channel::fn_71004CBC60);
        break;
    }
}

GfMenuObjMnu307Telop::Channel::Channel()
    : m_channel(0), m_type(0), m_value(0), m_handle(0), m_animHandle(0), m_ctrl(-1), m_waitTime(0.0f), m_seq(this) {}

GfMenuObjMnu307Telop::Channel::~Channel() {}

bool GfMenuObjMnu307Telop::Channel::fn_71004CB7D0(float deltaTime) {
    ui::UIObjectAcc start(m_handle, "LAY_start");
    start.setDisp(true);
    {
        ui::UIObjectAcc base(start.m_handle, "IMG_start_base");
        base.startAnimation("start_battlechallenge", false);
        m_animHandle = base.m_handle;
    }
    {
        ui::UIObjectAcc title(start.m_handle, "LAY_start_title");
        title.setDisp(true);
        GfMenuObjUtil::CtrlParam param;
        param.m_methods = 0x10000000;
        param.m_motionLib = "cmn_fade_motion_zoom";
        param.m_motion = "fade_in";
        param.m_startFlags = 8;
        param.m_setDefault = true;
        m_ctrl = GfMenuObjUtil::startCtrl(title.m_handle, param, nullptr);
    }
    GfGameWaveBattle::sys()->fn_710054D6B0()->fn_710056F260(1);
    return true;
}

bool GfMenuObjMnu307Telop::Channel::fn_71004CB900(float deltaTime) {
    bool busy = false;
    if (m_animHandle != 0) {
        ui::UIObjectAcc anim(m_animHandle);
        if (anim.isPlayingAnimation()) {
            busy = true;
        } else {
            m_animHandle = 0;
        }
    }
    if (m_ctrl != -1) {
        if (GfMenuObjUtil::isBusyCtrl(m_ctrl)) {
            busy = true;
        } else {
            m_ctrl = -1;
        }
    }
    return !busy;
}

bool GfMenuObjMnu307Telop::Channel::fn_71004CB9A0(float deltaTime) {
    ui::UIObjectAcc start(m_handle, "LAY_start");
    start.setDisp(true);
    {
        ui::UIObjectAcc base(start.m_handle, "IMG_start_base");
        base.startAnimation("start_start", false);
        m_animHandle = base.m_handle;
    }
    {
        ui::UIObjectAcc title(start.m_handle, "LAY_start_title");
        title.setDisp(false);
    }
    {
        ui::UIObjectAcc bch(start.m_handle, "LAY_start_bch");
        bch.setDisp(true);
        GfMenuObjUtil::CtrlParam param;
        param.m_methods = 0x10000000;
        param.m_motionLib = "cmn_fade_motion_zoom_2";
        param.m_motion = "fade_in";
        param.m_startFlags = 8;
        param.m_setDefault = true;
        m_ctrl = GfMenuObjUtil::startCtrl(bch.m_handle, param, nullptr);
    }
    GfGameWaveBattle::sys()->fn_710054D6B0()->fn_710056F260(2);
    return true;
}

bool GfMenuObjMnu307Telop::Channel::fn_71004CBB00(float deltaTime) {
    ui::UIObjectAcc start(m_handle, "LAY_start");
    start.setDisp(true);
    {
        ui::UIObjectAcc base(start.m_handle, "IMG_start_base");
        base.startAnimation("end", false);
        m_animHandle = base.m_handle;
    }
    {
        ui::UIObjectAcc bch(start.m_handle, "LAY_start_bch");
        GfMenuObjUtil::CtrlParam param;
        param.m_methods = 0x10000000;
        param.m_motionLib = "cmn_fade_motion_zoom";
        param.m_motion = "fade_out";
        param.m_startFlags = 10;
        param.m_setDefault = true;
        m_ctrl = GfMenuObjUtil::startCtrl(bch.m_handle, param, nullptr);
    }
    return true;
}

bool GfMenuObjMnu307Telop::Channel::fn_71004CBC10(float deltaTime) {
    ui::UIObjectAcc(m_handle, "LAY_start").setDisp(false);
    return true;
}

bool GfMenuObjMnu307Telop::Channel::fn_71004CBC60(float deltaTime) {
    unsigned int id = 0x8F;
    if (m_channel == 1) {
        id = 0x90;
    }
    if (m_channel == 2) {
        id = 0x91;
    }
    ui::UIObjectAcc acc(GfMenuObject::getAttachedObject(id));
    ui::EventData event;
    event.m_type = 0x22;
    event.m_param0 = m_channel;
    event.m_param1 = m_type;
    GfMenuObject::sendEvent(acc.m_handle, event, 0.0f);
    return true;
}

bool GfMenuObjMnu307Telop::Channel::fn_71004CBE30(float deltaTime) {
    ui::UIObjectAcc wave(m_handle, "LAY_wave");
    wave.setDisp(true);
    {
        ui::UIObjectAcc base(wave.m_handle, "IMG_wave_base");
        base.startAnimation("end", false);
        m_animHandle = base.m_handle;
    }
    {
        ui::UIObjectAcc title(wave.m_handle, "LAY_wave_title");
        GfMenuObjUtil::CtrlParam param;
        param.m_methods = 2;
        param.m_time = GfMenuObjUtil::getCtrlMotionTime("cmn_fade_motion_lr", "fade_in_l");
        param.m_startFlags = 10;
        param.m_setDefault = true;
        m_ctrl = GfMenuObjUtil::startCtrl(title.m_handle, param, nullptr);
    }
    return true;
}

bool GfMenuObjMnu307Telop::Channel::fn_71004CBF40(float deltaTime) {
    ui::UIObjectAcc(m_handle, "LAY_wave").setDisp(false);
    return true;
}

bool GfMenuObjMnu307Telop::Channel::fn_71004CBF90(float deltaTime) {
    ui::UIObjectAcc result(m_handle, "LAY_result");
    result.setDisp(true);
    {
        ui::UIObjectAcc base(result.m_handle, "IMG_result_base");
        base.startAnimation("start_success", false);
        m_animHandle = base.m_handle;
    }
    {
        ui::UIObjectAcc title(result.m_handle, "LAY_success_title");
        title.setDisp(true);
        GfMenuObjUtil::CtrlParam param;
        param.m_methods = 0x10000000;
        param.m_motionLib = "cmn_fade_motion_lr";
        param.m_motion = "fade_in_l";
        param.m_startFlags = 8;
        param.m_setDefault = true;
        m_ctrl = GfMenuObjUtil::startCtrl(title.m_handle, param, nullptr);
    }
    GfGameWaveBattle::sys()->fn_710054D6B0()->fn_710056F260(0x1E);
    return true;
}

bool GfMenuObjMnu307Telop::Channel::fn_71004CC0C0(float deltaTime) {
    ui::UIObjectAcc result(m_handle, "LAY_result");
    result.setDisp(true);
    {
        ui::UIObjectAcc base(result.m_handle, "IMG_result_base");
        base.startAnimation("end_success", false);
        m_animHandle = base.m_handle;
    }
    {
        ui::UIObjectAcc title(result.m_handle, "LAY_success_title");
        GfMenuObjUtil::CtrlParam param;
        param.m_methods = 2;
        param.m_time = GfMenuObjUtil::getCtrlMotionTime("cmn_fade_motion_lr", "fade_in_l");
        param.m_startFlags = 10;
        param.m_setDefault = true;
        m_ctrl = GfMenuObjUtil::startCtrl(title.m_handle, param, nullptr);
    }
    return true;
}

bool GfMenuObjMnu307Telop::Channel::fn_71004CC1D0(float deltaTime) {
    ui::UIObjectAcc(m_handle, "LAY_result").setDisp(false);
    return true;
}

bool GfMenuObjMnu307Telop::Channel::fn_71004CC220(float deltaTime) {
    ui::UIObjectAcc result(m_handle, "LAY_result");
    result.setDisp(true);
    {
        ui::UIObjectAcc base(result.m_handle, "IMG_result_base");
        base.startAnimation("start_failed", false);
        m_animHandle = base.m_handle;
    }
    {
        ui::UIObjectAcc title(result.m_handle, "LAY_failed_title");
        title.setDisp(true);
        GfMenuObjUtil::CtrlParam param;
        param.m_methods = 0x10000000;
        param.m_motionLib = "cmn_fade_motion_lr";
        param.m_motion = "fade_in_l";
        param.m_startFlags = 8;
        param.m_setDefault = true;
        m_ctrl = GfMenuObjUtil::startCtrl(title.m_handle, param, nullptr);
    }
    GfGameWaveBattle::sys()->fn_710054D6B0()->fn_710056F260(0x1F);
    return true;
}

bool GfMenuObjMnu307Telop::Channel::fn_71004CC350(float deltaTime) {
    ui::UIObjectAcc result(m_handle, "LAY_result");
    result.setDisp(true);
    {
        ui::UIObjectAcc base(result.m_handle, "IMG_result_base");
        base.startAnimation("end_failed", false);
        m_animHandle = base.m_handle;
    }
    {
        ui::UIObjectAcc title(result.m_handle, "LAY_failed_title");
        GfMenuObjUtil::CtrlParam param;
        param.m_methods = 2;
        param.m_time = GfMenuObjUtil::getCtrlMotionTime("cmn_fade_motion_lr", "fade_in_l");
        param.m_startFlags = 10;
        param.m_setDefault = true;
        m_ctrl = GfMenuObjUtil::startCtrl(title.m_handle, param, nullptr);
    }
    return true;
}

bool GfMenuObjMnu307Telop::Channel::fn_71004CC460(float deltaTime) {
    ui::UIObjectAcc result(m_handle, "LAY_result");
    result.setDisp(true);
    {
        ui::UIObjectAcc base(result.m_handle, "IMG_result_base");
        base.startAnimation("start_failed", false);
        m_animHandle = base.m_handle;
    }
    {
        ui::UIObjectAcc title(result.m_handle, "LAY_timeup_title");
        title.setDisp(true);
        GfMenuObjUtil::CtrlParam param;
        param.m_methods = 0x10000000;
        param.m_motionLib = "cmn_fade_motion_lr";
        param.m_motion = "fade_in_l";
        param.m_startFlags = 8;
        param.m_setDefault = true;
        m_ctrl = GfMenuObjUtil::startCtrl(title.m_handle, param, nullptr);
    }
    GfGameWaveBattle::sys()->fn_710054D6B0()->fn_710056F260(0x20);
    return true;
}

bool GfMenuObjMnu307Telop::Channel::fn_71004CC590(float deltaTime) {
    ui::UIObjectAcc result(m_handle, "LAY_result");
    result.setDisp(true);
    {
        ui::UIObjectAcc base(result.m_handle, "IMG_result_base");
        base.startAnimation("end_failed", false);
        m_animHandle = base.m_handle;
    }
    {
        ui::UIObjectAcc title(result.m_handle, "LAY_timeup_title");
        GfMenuObjUtil::CtrlParam param;
        param.m_methods = 2;
        param.m_time = GfMenuObjUtil::getCtrlMotionTime("cmn_fade_motion_lr", "fade_in_l");
        param.m_startFlags = 10;
        param.m_setDefault = true;
        m_ctrl = GfMenuObjUtil::startCtrl(title.m_handle, param, nullptr);
    }
    return true;
}

bool GfMenuObjMnu307Telop::Channel::fn_71004CC6A0(float deltaTime) {
    ui::UIObjectAcc excellent(m_handle, "LAY_excellent");
    ui::UIObjectAcc text(m_handle, "LAY_excellent_text");
    excellent.setDisp(true);
    text.setDisp(true);
    {
        ui::UIObjectAcc txt(excellent.m_handle, "TXT_excellent");
        ui::UIObjectAcc shadow(excellent.m_handle, "TXT_excellent_shadow");
        txt.setTextFacePattern("element01");
        txt.setAddColor("txt_bch_result_exc_add");
        GfMenuObjUtil::setColMulandAdd(shadow.m_handle, "txt_bch_result_exc");
    }
    {
        GfMenuObjUtil::CtrlParam param;
        param.m_methods = 0x10000000;
        param.m_motionLib = "cmn_fade_motion_zoom_2";
        param.m_motion = "fade_in";
        param.m_startFlags = 8;
        param.m_setDefault = true;
        m_ctrl = GfMenuObjUtil::startCtrl(text.m_handle, param, nullptr);
    }
    ui::UIObjectAcc(excellent.m_handle, "IMG_excellent_eff").startAnimation("start", false);
    return true;
}

bool GfMenuObjMnu307Telop::Channel::fn_71004CC820(float deltaTime) {
    m_waitTime = 1.0f;
    return true;
}

bool GfMenuObjMnu307Telop::Channel::fn_71004CC830(float deltaTime) {
    m_waitTime -= deltaTime;
    return m_waitTime <= 0.0f;
}

bool GfMenuObjMnu307Telop::Channel::fn_71004CC850(float deltaTime) {
    ui::UIObjectAcc text(m_handle, "LAY_excellent_text");
    GfMenuObjUtil::CtrlParam param;
    param.m_methods = 0x10000000;
    param.m_motionLib = "cmn_fade_motion_zoom";
    param.m_motion = "fade_out";
    param.m_setDefault = true;
    param.m_startFlags = 10;
    m_ctrl = GfMenuObjUtil::startCtrl(text.m_handle, param, nullptr);
    return true;
}

bool GfMenuObjMnu307Telop::Channel::fn_71004CC900(float deltaTime) {
    ui::UIObjectAcc(m_handle, "LAY_excellent").setDisp(false);
    return true;
}

bool GfMenuObjMnu307Telop::Channel::fn_71004CC950(float deltaTime) {
    ui::UIObjectAcc fevertime(m_handle, "LAY_fevertime");
    ui::UIObjectAcc text(m_handle, "LAY_fevertime_text");
    fevertime.setDisp(true);
    text.setDisp(true);
    {
        ui::UIObjectAcc txt(fevertime.m_handle, "TXT_fevertime");
        ui::UIObjectAcc shadow(fevertime.m_handle, "TXT_fevertime_shadow");
        txt.setTextFacePattern("element01");
        txt.setAddColor("txt_bch_result_exc_add");
        GfMenuObjUtil::setColMulandAdd(shadow.m_handle, "txt_bch_result_exc");
    }
    {
        GfMenuObjUtil::CtrlParam param;
        param.m_methods = 0x10000000;
        param.m_motionLib = "cmn_fade_motion_zoom_2";
        param.m_motion = "fade_in";
        param.m_startFlags = 8;
        param.m_setDefault = true;
        m_ctrl = GfMenuObjUtil::startCtrl(text.m_handle, param, nullptr);
    }
    ui::UIObjectAcc(fevertime.m_handle, "IMG_fevertime_eff").startAnimation("start", false);
    return true;
}

bool GfMenuObjMnu307Telop::Channel::fn_71004CCAD0(float deltaTime) {
    ui::UIObjectAcc text(m_handle, "LAY_fevertime_text");
    GfMenuObjUtil::CtrlParam param;
    param.m_methods = 0x10000000;
    param.m_motionLib = "cmn_fade_motion_zoom";
    param.m_motion = "fade_out";
    param.m_setDefault = true;
    param.m_startFlags = 10;
    m_ctrl = GfMenuObjUtil::startCtrl(text.m_handle, param, nullptr);
    return true;
}

bool GfMenuObjMnu307Telop::Channel::fn_71004CCB80(float deltaTime) {
    ui::UIObjectAcc(m_handle, "LAY_fevertime").setDisp(false);
    return true;
}

GfMenuObjMnu302Time::GfMenuObjMnu302Time(unsigned int handle) : GfMenuObject(handle) {
    ui::UIObjectAcc acc(m_handle);
    acc.setDispChild(false, "LAY_time");
}

void GfMenuObjMnu302Time::initialize() {
    ui::UIObjectAcc main(m_handle, "LAY_main");
    GfMenuObject::attachExternalCall(0x89, main.m_handle);
    {
        ui::UIObjectAcc time(m_handle, "LAY_time");
        {
            TimeListener* listener = new (getAllocator(ALLOCATOR(0)), GF_NEW_FILE, GF_NEW_LINE, 8) TimeListener(this);
            listener->addRef();
            ui::UIEventManager::get()->registObjectListener(time.m_handle, listener);
            if (listener != nullptr) {
                listener->release();
            }
        }
        GfMenuWaveBattleAdapter::create(time.searchChild("TXT_time"), 0x12, true, nullptr);
        GfMenuWaveBattleAdapter::create(time.searchChild("TXT_time_shadow"), 0x12, true, nullptr);
    }
    GfMenuObject::initialize();
    fn_71004CCE20();
}

void GfMenuObjMnu302Time::fn_71004CCE20() {
    ui::UIObjectAcc acc(GfMenuObject::getAttachedObject(0x89));
    if (acc.m_object != nullptr && !acc.isTerm()) {
        if (unsigned int time = acc.searchChild("LAY_time")) {
            ui::EventData event;
            event.m_type = 0x102;
            GfMenuObject::sendEvent(time, event, 0.0f);
        }
    }
}

void GfMenuObjMnu302Time::finalize() {
    GfMenuObject::finalize();
}

void GfMenuObjMnu302Time::update(const fw::UpdateInfo& info) {
    GfMenuObject::update(info);
}

void GfMenuObjMnu302Time::fn_71004CCEC0() {
    ui::UIObjectAcc acc(GfMenuObject::getAttachedObject(0x89));
    if (acc.m_object != nullptr && !acc.isTerm()) {
        if (unsigned int time = acc.searchChild("LAY_time")) {
            ui::EventData event;
            event.m_type = 0x21;
            GfMenuObject::sendEvent(time, event, 0.0f);
        }
    }
}

void GfMenuObjMnu302Time::fn_71004CCF40() {
    ui::UIObjectAcc acc(GfMenuObject::getAttachedObject(0x89));
    if (acc.m_object != nullptr && !acc.isTerm()) {
        if (unsigned int time = acc.searchChild("LAY_time")) {
            ui::EventData event;
            event.m_type = 0x22;
            GfMenuObject::sendEvent(time, event, 0.0f);
        }
    }
}

void GfMenuObjMnu302Time::fn_71004CCFC0() {
    ui::UIObjectAcc acc(GfMenuObject::getAttachedObject(0x89));
    if (acc.m_object != nullptr && !acc.isTerm()) {
        if (unsigned int time = acc.searchChild("LAY_time")) {
            ui::EventData event;
            event.m_type = 0x101;
            GfMenuObject::sendEvent(time, event, 0.0f);
        }
    }
}

void GfMenuObjMnu302Time::TimeListener::reciveEvent(const ui::EventData& event, unsigned int handle) {
    ui::UIObjectAcc acc(handle);
    switch (event.m_type) {
    case 1:
        acc.setDisp(false);
        acc.setSuspend(true);
        m_open = 0;
        m_ctrl = -1;
        m_closePending = 0;
        m_first = 1;
        break;
    case 3:
        if (event.m_param0 == 2 && m_open == 0) {
            acc.setSuspend(true);
        }
        break;
    case 0x21:
        if (m_open != 1) {
            GfMenuObjUtil::CtrlParam param;
            param.m_methods = 0x10000000;
            param.m_motionLib = "cmn_fade_motion_lr";
            param.m_motion = "fade_in_l";
            param.m_setDefault = true;
            param.m_startFlags = 4;
            param.m_slot = m_ctrl;
            param.m_eventId = 1;
            int ctrl = GfMenuObjUtil::startCtrl(acc.m_handle, param, nullptr);
            if (ctrl != -1) {
                m_open = 1;
                m_ctrl = ctrl;
            }
            m_closePending = 0;
            acc.setSuspend(false);
            m_first = 0;
        } else if (m_closePending != 0) {
            m_closePending = 0;
        }
        break;
    case 0x22:
        if (m_open != 0) {
            GfMenuObjUtil::CtrlParam param;
            param.m_methods = 0x10000000;
            param.m_motionLib = "cmn_fade_motion_lr";
            param.m_motion = "fade_out_l";
            param.m_setDefault = true;
            param.m_startFlags = 0xE;
            param.m_slot = m_ctrl;
            param.m_eventId = 2;
            int ctrl = GfMenuObjUtil::startCtrl(acc.m_handle, param, nullptr);
            if (ctrl != -1) {
                m_open = 0;
                m_ctrl = ctrl;
            }
            m_closePending = 0;
        }
        break;
    case 0x101: {
        GfMenuObjUtil::CtrlParam param;
        param.m_methods = 0x2000000;
        param.m_color = GfMenuObjUtil::getPresetColor("tgt_cursor_lv01");
        param.m_reserve = true;
        param.m_curve = 3;
        param.m_startFlags = 8;
        param.m_time = 1.0f;
        GfMenuObjUtil::startCtrl(acc.searchChild("LAY_time_info"), param, nullptr);
        break;
    }
    case 0x102: {
        ui::UIObjectAcc info(acc.m_handle, "LAY_time_info");
        GfMenuObjUtil::stopCtrl(GfMenuObjUtil::getCtrlID(info.m_handle));
        m_first = 1;
        break;
    }
    default:
        UIObjectListener::reciveEvent(event, handle);
        break;
    }
}

GfMenuObjMnu323Tips::GfMenuObjMnu323Tips(unsigned int handle)
    : GfMenuObject(handle), m_tipsId(), m_page(), m_idList(nullptr), m_fromList(false) {
    m_tipsId = GfMenuReferenceNumber::create();
    m_page = GfMenuReferenceNumber::create();
    m_idList = GfMenuIDList::create();
}

GfMenuObjMnu323Tips::~GfMenuObjMnu323Tips() {
    if (m_idList != nullptr) {
        m_idList->release();
        m_idList = nullptr;
    }
    m_tipsId = nullptr;
    m_page = nullptr;
}

void GfMenuObjMnu323Tips::initialize() {
    ui::UIObjectAcc acc(m_handle);
    unsigned int mainHandle = acc.searchChild("LAY_main");
    ui::UIObjectAcc main(mainHandle);
    main.setSuspend(true);
    GfMenuObject::attachExternalCall(GF_MENU_ID(0x9C), mainHandle);
    if (ui::UIObjectAcc(mainHandle).m_object != nullptr) {
        {
            SubListener* listener = new (getAllocator(ALLOCATOR(0)), GF_NEW_FILE, GF_NEW_LINE, 8) SubListener(this);
            listener->addRef();
            ui::UIEventManager::get()->registObjectListener(main.searchChild("LAY_sub"), listener);
            if (listener != nullptr) {
                listener->release();
            }
        }
        {
            ListListener* listener = new (getAllocator(ALLOCATOR(0)), GF_NEW_FILE, GF_NEW_LINE, 8) ListListener(this);
            listener->addRef();
            ui::UIEventManager::get()->registObjectListener(main.searchChild("LAY_list"), listener);
            if (listener != nullptr) {
                listener->release();
            }
        }
    }
    fn_71003B9850(main.searchChild("TXT_title"), 0, m_tipsId, m_page, false);
    fn_71003B9850(main.searchChild("TXT_mes"), 1, m_tipsId, m_page, false);
    fn_71003B9850(main.searchChild("TXT_page"), 2, m_tipsId, m_page, false);
    fn_71003B9850(main.searchChild("IMG_thumb"), 3, m_tipsId, m_page, true);
    ui::UIObjectAcc list(main.searchChild("LAY_list"));
    ui::UIListInfoBase::SetupParam setup;
    setup.m_pageRowSize = list.countChild("LAY_list_item@%02d", 1);
    setup.m_pageScroll = true;
    m_idList->setup(getAllocator(ALLOCATOR(0)), setup);
    GfMenuObjUtil::createVScrollBarPlugin(list.searchChild("IMG_list_scroll_bar"), m_idList, "IMG_list_scroll_base",
                                          true);
    GfMenuObject::initialize();
}

void GfMenuObjMnu323Tips::finalize() {
    GfMenuObject::finalize();
}

void GfMenuObjMnu323Tips::update(const fw::UpdateInfo& info) {
    GfMenuObject::update(info);
}

void GfMenuObjMnu323Tips::fn_71004CE3A0() {
    ui::UIObjectAcc list(m_handle, "LAY_list");
    mm::mtl::FixStr<32> name;
    for (unsigned int i = 0; i < m_idList->getPageRowSize(); i++) {
        unsigned int id = m_idList->getContents(m_idList->getPageIndex(i)).m_id;
        bool exists = id != 0;
        name.format("LAY_list_item@%02d", i + 1);
        ui::UIObjectAcc item(list.m_handle, name.m_str);
        item.setDisp(exists);
        if (exists) {
            unsigned char* fp = GfDataBdat::getFP(BDAT_mnu_tutorial_ug);
            if (fp == nullptr) {
                break;
            }
            unsigned char* message = GfDataBdat::getFP(BDAT_menu_tutorial_ug_ms);
            if (message == nullptr) {
                break;
            }
            name.format("TXT_list_item_text@%02d", i + 1);
            ui::UIObjectAcc text(item.m_handle, name.m_str);
            ui::UIStr str(message, (unsigned short)Bdat::getVal(fp, "title", id));
            text.setText(str);
        }
        name.format("IMG_list_item_cursor@%02d", i + 1);
        item.setDispChild(i == m_idList->getIndex(false) - m_idList->getRowOffset(), name.m_str);
    }
}

void GfMenuObjMnu323Tips::fn_71004CE5A0(GfMenuCallContext* context, unsigned int id) {
    if (id < 1 || id >= 30) {
        return;
    }
    if (GfGameFlag::getLocal(1, id + 0xE045) != 0) {
        return;
    }
    GfGameFlag::setLocal(1, id + 0xE045, 1);
    unsigned int handle = GfMenuObject::getAttachedObject(GF_MENU_ID(0x9C));
    ui::UIObjectAcc acc(handle);
    if (acc.m_object != nullptr && !acc.isTerm()) {
        GfMenuObject::startCallContext(context, GF_MENU_ID(0x9C), handle);
        ui::EventData event;
        event.m_type = 0x21;
        event.m_param0 = id;
        GfMenuObject::sendEvent(acc.searchChild("LAY_sub"), event, 0.0f);
    }
}

void GfMenuObjMnu323Tips::fn_71004CE680(GfMenuCallContext* context) {
    unsigned int handle = GfMenuObject::getAttachedObject(GF_MENU_ID(0x9C));
    ui::UIObjectAcc acc(handle);
    if (acc.m_object != nullptr && !acc.isTerm()) {
        GfMenuObject::startCallContext(context, GF_MENU_ID(0x9C), handle);
        ui::EventData event;
        event.m_type = 0x21;
        GfMenuObject::sendEvent(acc.searchChild("LAY_list"), event, 0.0f);
    }
}

}  // namespace gf
