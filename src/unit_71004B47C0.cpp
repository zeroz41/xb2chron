#include "classes/gf/unit_71004B47C0.h"
#include "classes/gf/GfMenuObject.h"
#include "classes/ui/UIObjectAcc.h"
#include "ui/EventData.h"
#include "gf/GfMenuObjUtil.h"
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

GfMenuObjMnu303Fever::GfMenuObjMnu303Fever(unsigned int handle)
    : GfMenuObject(handle), m_animHandle(0), m_buttonState(-1), m_seq(this) {
    ui::UIObjectAcc(m_handle).setDispChild(false, "LAY_main");
}

GfMenuObjMnu303Fever::~GfMenuObjMnu303Fever() {}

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

}  // namespace gf
