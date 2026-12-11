#include "classes/gf/unit_71004B47C0.h"
#include "classes/gf/GfMenuObject.h"
#include "classes/ui/UIObjectAcc.h"
#include "ui/EventData.h"
#include "gf/GfMenuObjUtil.h"
#include "classes/gf/unit_71003B63E0.h"
#include "classes/gf/GfAllocator.h"
#include "classes/ui/UIEventManager.h"
#include "gf/FileStaticVec3.h"   // Switch 2: this unit constructs its two constants

namespace gf {

bool GfMenuObjMnu303Fever::fn_71004B47C0(GfMenuCallContext* context) {
    ui::UIObjectAcc acc(GfMenuObject::getAttachedObject(0x8A));
    ui::EventData event;
    event.m_type = 0x21;
    GfMenuObject::sendEvent(acc.m_handle, event, 0.0f);
    GfMenuObject::startCallContext(context, 0x8A, acc.m_handle);
    return true;
}

void GfMenuObjMnu303Fever::fn_71004B4840() {
    ui::UIObjectAcc acc(GfMenuObject::getAttachedObject(0x8A));
    if (acc.m_object != nullptr && !acc.isTerm()) {
        ui::EventData event;
        event.m_type = 0x22;
        GfMenuObject::sendEvent(acc.m_handle, event, 0.0f);
    }
}

void GfMenuObjMnu303Fever::fn_71004B48B0() {
    ui::UIObjectAcc acc(GfMenuObject::getAttachedObject(0x8A));
    if (acc.m_object != nullptr && !acc.isTerm()) {
        ui::EventData event;
        event.m_type = 0x101;
        GfMenuObject::sendEvent(acc.m_handle, event, 0.0f);
    }
}

GfMenuObjMnu303Fever::GfMenuObjMnu303Fever(unsigned int handle)
    : GfMenuObject(handle), m_animHandle(0), m_buttonState(-1), m_seq(this) {
    ui::UIObjectAcc(m_handle).setDispChild(false, "LAY_main");
}

GfMenuObjMnu303Fever::~GfMenuObjMnu303Fever() {}

void GfMenuObjMnu303Fever::initialize() {
    ui::UIObjectAcc acc(m_handle, "LAY_main");
    unsigned int main = acc.m_handle;
    GfMenuObject::attachExternalCall(0x8A, main);
    MainListener* listener = new (getAllocator(ALLOCATOR(0)), GF_NEW_FILE, GF_NEW_LINE, 8) MainListener(this);
    listener->addRef();
    ui::UIEventManager::get()->registObjectListener(main, listener);
    if (listener != nullptr) {
        listener->release();
    }
    unsigned int gauge = acc.searchChild("IMG_gauge");
    fn_71003B6480(gauge, 9, true, [this](int state) { fn_71004B4FF0(state); });
    fn_71003B6480(gauge, 10, true, [this](int) {
        {
            ui::UIObjectAcc bg(m_handle, "IMG_bg");
            bg.startAnimation("out", false);
            m_animHandle = bg.m_handle;
        }
        m_seq.clear();
        m_seq.addJob(&GfMenuObjMnu303Fever::fn_71004B5110);
        m_seq.addJob(&GfMenuObjMnu303Fever::fn_71004B5180);
    });
    ui::UIObjectAcc(gauge).startAnimation("progress_ctrl", true);
    ui::UIObjectAcc(acc.searchChild("LAY_bg")).setDisp(false);
    ui::UIObjectAcc(acc.searchChild("LAY_button")).setDisp(false);
    GfMenuObject::initialize();
}

void GfMenuObjMnu303Fever::finalize() {
    GfMenuObject::finalize();
}

void GfMenuObjMnu303Fever::update(const fw::UpdateInfo& info) {
    m_seq.update(info);
    GfMenuObject::update(info);
}

void GfMenuObjMnu303Fever::reloadParam() {
    GfMenuObject::reloadParam();
}

void GfMenuObjMnu303Fever::MainListener::reciveEvent(const ui::EventData& event, unsigned int handle) {
    ui::UIObjectAcc acc(handle);
    switch (event.m_type) {
    case 0x21: {
        acc.setDisp(true);
        GfMenuObjUtil::CtrlParam param;
        param.m_methods = 0x10000000;
        param.m_motionLib = "cmn_fade_motion_up_down"; param.m_motion = "fade_in_down";
        param.m_setDefault = true;
        param.m_startFlags = 8;
        GfMenuObjUtil::startCtrl(acc.m_handle, param, nullptr);
        m_state.m_open = 1;
        break;
    }
    case 0x22: {
        GfMenuObjUtil::CtrlParam param;
        param.m_methods = 0x10000000;
        param.m_motionLib = "cmn_fade_motion_up_down"; param.m_motion = "fade_out_down";
        param.m_setDefault = true;
        param.m_startFlags = 10;
        GfMenuObjUtil::startCtrl(acc.m_handle, param, nullptr);
        GfMenuObject::termCallContext(acc.m_handle);
        m_state.m_open = 0;
        break;
    }
    case 0x101:
        if (m_state.m_open == 1) {
            m_owner->fn_71004B4E70();
        }
        break;
    default:
        ui::UIObjectListener::reciveEvent(event, handle);
        break;
    }
}

void GfMenuObjMnu303Fever::fn_71004B4E70() {
    ui::UIObjectAcc(m_handle, "LAY_bg").setDisp(true);
    ui::UIObjectAcc bg(m_handle, "IMG_bg");
    m_seq.clear();
    m_seq.addAnimJob(bg.m_handle, "in");
    m_seq.addAnimJob(bg.m_handle, "wait_loop");
}

void GfMenuObjMnu303Fever::fn_71004B4FF0(int state) {
    if (m_buttonState != state) {
        m_buttonState = state;
        ui::UIObjectAcc button(m_handle, "LAY_button");
        if (state != 0) {
            button.setDisp(true);
            GfMenuObjUtil::CtrlParam param;
            param.m_methods = 0x10000000;
            param.m_motionLib = "cmn_fade_motion_up_down"; param.m_motion = "fade_in_down";
            param.m_setDefault = true;
            param.m_startFlags = 8;
            GfMenuObjUtil::startCtrl(button.m_handle, param, nullptr);
        } else {
            GfMenuObjUtil::CtrlParam param;
            param.m_methods = 0x10000000;
            param.m_motionLib = "cmn_fade_motion_up_down"; param.m_motion = "fade_out_down";
            param.m_setDefault = true;
            param.m_startFlags = 10;
            GfMenuObjUtil::startCtrl(button.m_handle, param, nullptr);
        }
    }
}

bool GfMenuObjMnu303Fever::fn_71004B5110(float deltaTime) {
    if (m_animHandle == 0) {
        return true;
    }
    ui::UIObjectAcc bg(m_animHandle);
    bool playing = bg.isPlayingAnimation();
    if (!playing) {
        m_animHandle = 0;
    }
    return !playing;
}

bool GfMenuObjMnu303Fever::fn_71004B5180(float deltaTime) {
    ui::UIObjectAcc(m_handle, "LAY_bg").setDisp(false);
    ui::UIObjectAcc(m_handle, "IMG_bg").startAnimation("non", false);
    return true;
}

}  // namespace gf
