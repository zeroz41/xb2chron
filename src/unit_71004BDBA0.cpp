#include "classes/gf/unit_71004BDBA0.h"
#include "classes/gf/unit_71003B8920.h"
#include "classes/gf/unit_71003B8BF0.h"
#include "classes/gf/unit_71003B63E0.h"
#include "classes/gf/unit_71003B7AA0.h"
#include "classes/gf/GfMenuObject.h"
#include "classes/gf/GfMenuCallContext.h"
#include "classes/gf/GfMenuPosAdapter.h"
#include "classes/gf/GfAllocator.h"
#include "classes/ui/UIEventManager.h"
#include "classes/ui/UIObjectAcc.h"
#include "gf/GfMenuObjUtil.h"
#include "classes/gf/GfGameFlag.h"
#include "ui/EventData.h"

namespace gf {

// the target layout of GfMenuObjMnu313FieldGimmick for an OpenParam::m_kind, nullptr past 2 (its switch is the
// lookup table lbl_7100E3A098; the name is not the original's)
static inline const char* getTargetLayout(unsigned char kind) {
    switch (kind) {
    case 0:
        return "LAY_escort_target";
    case 1:
        return "LAY_locked_target";
    case 2:
        return "LAY_unlockable_target";
    }
    return nullptr;
}

bool GfMenuObjMnu313FieldGimmick::fn_71004BDBA0(GfMenuCallContext* context, const OpenParam& param) {
    const char* name = getTargetLayout(param.m_kind);
    if (name == nullptr) {
        return false;
    }
    ui::UIObjectAcc root(GfMenuObject::getAttachedObject(0x96));
    ui::UIObjectAcc target(root.duplicateChild(name));
    GfMenuPosAdapter::create(target.m_handle, param.m_obj, &param.m_offset)->setPosOffsMode(1);
    GfMenuAdapter* adapter = fn_71003B8920(target.m_handle, 1, param.m_obj, true);
    adapter->setDispFadeMode(0.25f);
    adapter->setDispSuspendMode(true);
    switch (param.m_kind) {
    case 0: {
        unsigned int gauge = target.searchChild("IMG_hp_gauge");
        fn_71003B8920(gauge, 0, param.m_obj, true);
        ui::UIObjectAcc(gauge).setExtType(1);
        break;
    }
    case 2:
        fn_71003B8920(target.searchChild("IMG_face"), 2, param.m_obj, true);
        break;
    }
    ui::EventData event(0x21);
    event.m_param0Short = target.getDuplicateIndex();
    GfMenuObject::sendEvent(root.m_handle, event, 0.0f);
    GfMenuObject::startCallContext(context, 0x96, target.m_handle);
    return true;
}

void GfMenuObjMnu313FieldGimmick::fn_71004BDD30(GfMenuCallContext* context, unsigned char kind) {
    if (context == nullptr || !context->isActive()) {
        return;
    }
    ui::UIObjectAcc root(GfMenuObject::getAttachedObject(0x96));
    if (root.m_object == nullptr || root.isTerm()) {
        return;
    }
    GfMenuObject::nextCallContext(context, 0x96);
    ui::UIObjectAcc target(context->m_handle);
    ui::EventData event(0x22);
    event.m_param0Short = target.getDuplicateIndex();
    event.m_paramShort[1] = kind;
    GfMenuObject::sendEvent(root.m_handle, event, 0.0f);
}

void GfMenuObjMnu313FieldGimmick::fn_71004BDDF0(bool disp) {
    ui::UIObjectAcc(GfMenuObject::getAttachedObject(0x96)).setDisp(disp);
}

GfMenuObjMnu313FieldGimmick::GfMenuObjMnu313FieldGimmick(unsigned int handle) : GfMenuObject(handle) {
    ui::UIObjectAcc acc(m_handle);
    acc.setDispChild(false, "LAY_escort_target");
    acc.setDispChild(false, "LAY_locked_target");
    acc.setDispChild(false, "LAY_unlockable_target");
}

GfMenuObjMnu313FieldGimmick::~GfMenuObjMnu313FieldGimmick() {}

void GfMenuObjMnu313FieldGimmick::initialize() {
    ui::UIObjectAcc acc(m_handle, "LAY_main");
    unsigned int main = acc.m_handle;
    GfMenuObject::attachExternalCall(0x96, main);
    MainListener* listener = new (getAllocator(ALLOCATOR(0)), GF_NEW_FILE, GF_NEW_LINE, 8) MainListener(this);
    listener->addRef();
    ui::UIEventManager::get()->registObjectListener(main, listener);
    if (listener != nullptr) {
        listener->release();
    }
    GfMenuObject::initialize();
}

void GfMenuObjMnu313FieldGimmick::finalize() {
    GfMenuObject::finalize();
}

void GfMenuObjMnu313FieldGimmick::update(const fw::UpdateInfo& info) {
    GfMenuObject::update(info);
}

void GfMenuObjMnu313FieldGimmick::reloadParam() {
    GfMenuObject::reloadParam();
}

void GfMenuObjMnu313FieldGimmick::MainListener::reciveEvent(const ui::EventData& event, unsigned int handle) {
    ui::UIObjectAcc acc(handle);
    switch (event.m_type) {
    case 0x21:
        break;
    case 0x22: {
        const char* name = getTargetLayout(event.m_paramShort[1]);
        if (name != nullptr) {
            ui::UIObjectAcc target(acc.searchDuplicatedChild(name, event.m_param0Short));
            target.setTerm();
            GfMenuObject::termCallContext(target.m_handle);
        }
        break;
    }
    default:
        UIObjectListener::reciveEvent(event, handle);
        break;
    }
}

bool GfMenuObjMnu324HelpHud::fn_71004BE120(GfMenuCallContext* context) {
    if (!GfMenuObjUtil::checkCCStart(context)) {
        return false;
    }
    ui::UIObjectAcc acc(GfMenuObject::getAttachedObject(0x98));
    if (acc.m_object == nullptr || acc.isTerm()) {
        return false;
    }
    ui::EventData event(0x21);
    GfMenuObject::sendEvent(acc.m_handle, event, 0.0f);
    GfMenuObject::startCallContext(context, 0x98, acc.m_handle);
    return true;
}

GfMenuObjMnu324HelpHud::GfMenuObjMnu324HelpHud(unsigned int handle)
    : GfMenuObject(handle), m_seq(this), m_ctrl(-1), m_page(0) {
    ui::UIObjectAcc acc(m_handle);
    acc.setDispChild(false, "LAY_help");
    acc.setDispChild(false, "IMG_help");
}

GfMenuObjMnu324HelpHud::~GfMenuObjMnu324HelpHud() {}

void GfMenuObjMnu324HelpHud::initialize() {
    ui::UIObjectAcc acc(m_handle, "LAY_main");
    unsigned int main = acc.m_handle;
    GfMenuObject::attachExternalCall(0x98, main);
    GfMenuObject::disableInput(main);
    MainListener* listener = new (getAllocator(ALLOCATOR(0)), GF_NEW_FILE, GF_NEW_LINE, 8) MainListener(this);
    listener->addRef();
    ui::UIEventManager::get()->registObjectListener(main, listener);
    if (listener != nullptr) {
        listener->release();
    }
    GfMenuObject::initialize();
}

void GfMenuObjMnu324HelpHud::finalize() {
    GfMenuObject::finalize();
}

void GfMenuObjMnu324HelpHud::update(const fw::UpdateInfo& info) {
    m_seq.update(info);
    GfMenuObject::update(info);
}

void GfMenuObjMnu324HelpHud::reloadParam() {
    GfMenuObject::reloadParam();
}

// GfMenuObjMnu324HelpHud::MainListener::reciveEvent (fn_71004BE480) is not written: its closest candidate (99 words
// off, a tail-merged job store) is kept out of the tree.

bool GfMenuObjMnu324HelpHud::fn_71004BE6D0(float deltaTime) {
    ui::UIObjectAcc image(m_handle, "IMG_help");
    image.setImageIndex(m_page);
    return true;
}

bool GfMenuObjMnu324HelpHud::fn_71004BE730(float deltaTime) {
    ui::UIObjectAcc image(m_handle, "IMG_help");
    return !image.isStreaming();
}

bool GfMenuObjMnu324HelpHud::fn_71004BE790(float deltaTime) {
    ui::UIObjectAcc image(m_handle, "IMG_help");
    GfMenuObjUtil::CtrlParam param;
    param.m_methods = 1;
    param.m_time = 0.1f;
    m_ctrl = GfMenuObjUtil::startCtrl(image.m_handle, param, nullptr);
    return true;
}

bool GfMenuObjMnu324HelpHud::fn_71004BE830(float deltaTime) {
    if (m_ctrl != -1) {
        if (GfMenuObjUtil::isBusyCtrl(m_ctrl)) {
            return false;
        }
        m_ctrl = -1;
    }
    return true;
}

bool GfMenuObjMnu324HelpHud::fn_71004BE880(float deltaTime) {
    ui::UIObjectAcc image(m_handle, "IMG_help");
    GfMenuObjUtil::CtrlParam param;
    param.m_methods = 2;
    param.m_time = 0.1f;
    param.m_startFlags = 2;
    m_ctrl = GfMenuObjUtil::startCtrl(image.m_handle, param, nullptr);
    return true;
}

bool GfMenuObjMnu324HelpHud::fn_71004BE920(float deltaTime) {
    ui::UIObjectAcc acc(GfMenuObject::getAttachedObject(0x98));
    ui::EventData event(0x22);
    GfMenuObject::sendEvent(acc.m_handle, event, 0.0f);
    return true;
}

void GfMenuObjMnu306MissionDetails::finalize() {
    GfMenuObject::finalize();
}

void GfMenuObjMnu306MissionDetails::update(const fw::UpdateInfo& info) {
    GfMenuObject::update(info);
}

void GfMenuObjMnu306MissionDetails::fn_71004BF060(GfMenuCallContext* context) {
    unsigned int handle = GfMenuObject::getAttachedObject(0x8E);
    ui::UIObjectAcc acc(handle);
    if (acc.m_object != nullptr && !acc.isTerm()) {
        GfMenuObject::startCallContext(context, 0x8E, handle);
        ui::EventData event;
        event.m_type = 0x21;
        GfMenuObject::sendEvent(handle, event, 0.0f);
    }
}

void GfMenuObjMnu306MissionDetails::fn_71004BF0F0() {
    unsigned int handle = GfMenuObject::getAttachedObject(0x8E);
    ui::UIObjectAcc acc(handle);
    if (acc.m_object != nullptr && !acc.isTerm()) {
        ui::EventData event;
        event.m_type = 0x22;
        GfMenuObject::sendEvent(handle, event, 0.0f);
    }
}

GfMenuObjMnu306MissionDetails::~GfMenuObjMnu306MissionDetails() {}

bool GfMenuObjMnu304PcStatus::fn_71004C0C70(GfMenuCallContext* context) {
    ui::UIObjectAcc acc(GfMenuObject::getAttachedObject(0x8B));
    ui::EventData event(0x21);
    GfMenuObject::sendEvent(acc.m_handle, event, 0.0f);
    GfMenuObject::startCallContext(context, 0x8B, acc.m_handle);
    return true;
}

void GfMenuObjMnu304PcStatus::fn_71004C0CF0() {
    ui::UIObjectAcc acc(GfMenuObject::getAttachedObject(0x8B));
    if (acc.m_object != nullptr && !acc.isTerm()) {
        ui::EventData event(0x22);
        GfMenuObject::sendEvent(acc.m_handle, event, 0.0f);
    }
}

GfMenuObjMnu304PcStatus::GfMenuObjMnu304PcStatus(unsigned int handle) : GfMenuObject(handle) {
    ui::UIObjectAcc acc(m_handle);
    acc.setDispChild(false, "LAY_main");
}

GfMenuObjMnu304PcStatus::~GfMenuObjMnu304PcStatus() {}

void GfMenuObjMnu304PcStatus::initialize() {
    ui::UIObjectAcc acc(m_handle, "LAY_main");
    unsigned int main = acc.m_handle;
    GfMenuObject::attachExternalCall(0x8B, main);
    MainListener* listener = new (getAllocator(ALLOCATOR(0)), GF_NEW_FILE, GF_NEW_LINE, 8) MainListener(this);
    listener->addRef();
    ui::UIEventManager::get()->registObjectListener(main, listener);
    if (listener != nullptr) {
        listener->release();
    }
    unsigned int base = acc.searchChild("IMG_base");
    if (GfMenuAdapter* adapter = fn_71003B7B00(base, 2, 0, true)) {
        adapter->setNumberInterpolateMode(0.2f);
    }
    {
        ui::UIObjectAcc gauge(base);
        gauge.startAnimation("progress_ctrl", true);
        GfMenuObject::addNumberEventCondition(acc.m_handle, gauge.getName(), 0, 0, 0.2f);
    }
    if (GfMenuAdapter* adapter = fn_71003B7B00(acc.searchChild("TXT_hp_value"), 1, 0, true)) {
        adapter->setNumberInterpolateMode(0.2f);
    }
    GfMenuObject::initialize();
}

void GfMenuObjMnu304PcStatus::finalize() {
    GfMenuObject::finalize();
}

void GfMenuObjMnu304PcStatus::update(const fw::UpdateInfo& info) {
    GfMenuObject::update(info);
}

void GfMenuObjMnu304PcStatus::reloadParam() {
    GfMenuObject::reloadParam();
}

void GfMenuObjMnu304PcStatus::MainListener::reciveEvent(const ui::EventData& event, unsigned int handle) {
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
        break;
    }
    case 0xD:
        if (event.m_param1 == 0) {
            int level = event.m_param0;
            ui::UIObjectAcc(acc.searchChild("IMG_pinch")).startAnimation(level == 1 || level == 2 ? "wait_loop" : "non", false);
        }
        break;
    default:
        UIObjectListener::reciveEvent(event, handle);
        break;
    }
}

bool GfMenuObjMnu312PcTarget::fn_71004C11C0(GfMenuCallContext* context, const OpenParam& param) {
    ui::UIObjectAcc root(GfMenuObject::getAttachedObject(0x95));
    ui::UIObjectAcc icon(root.duplicateChild("LAY_icon"));
    GfMenuPosAdapter::create(icon.m_handle, param.m_obj, &param.m_offset)->setPosOffsMode(1);
    GfMenuAdapter* adapter = fn_71003B8DB0(icon.searchChild("LAY_player_1"), 2, param.m_obj, true);
    adapter->setDispFadeMode(0.25f);
    adapter->setDispSuspendMode(true);
    ui::EventData event(0x21);
    event.m_param0Short = icon.getDuplicateIndex();
    GfMenuObject::sendEvent(root.m_handle, event, 0.0f);
    GfMenuObject::startCallContext(context, 0x95, icon.m_handle);
    return true;
}

void GfMenuObjMnu312PcTarget::fn_71004C12C0(GfMenuCallContext* context) {
    if (context == nullptr || !context->isActive()) {
        return;
    }
    ui::UIObjectAcc root(GfMenuObject::getAttachedObject(0x95));
    if (root.m_object == nullptr || root.isTerm()) {
        return;
    }
    GfMenuObject::nextCallContext(context, 0x95);
    ui::UIObjectAcc icon(context->m_handle);
    ui::EventData event(0x22);
    event.m_param0Short = icon.getDuplicateIndex();
    GfMenuObject::sendEvent(root.m_handle, event, 0.0f);
}

void GfMenuObjMnu312PcTarget::fn_71004C1370(bool disp) {
    ui::UIObjectAcc(GfMenuObject::getAttachedObject(0x95)).setDisp(disp);
}

GfMenuObjMnu312PcTarget::GfMenuObjMnu312PcTarget(unsigned int handle) : GfMenuObject(handle) {
    ui::UIObjectAcc acc(m_handle);
    acc.setDispChild(false, "LAY_icon");
}

GfMenuObjMnu312PcTarget::~GfMenuObjMnu312PcTarget() {}

void GfMenuObjMnu312PcTarget::initialize() {
    ui::UIObjectAcc acc(m_handle, "LAY_main");
    unsigned int main = acc.m_handle;
    GfMenuObject::attachExternalCall(0x95, main);
    MainListener* listener = new (getAllocator(ALLOCATOR(0)), GF_NEW_FILE, GF_NEW_LINE, 8) MainListener(this);
    listener->addRef();
    ui::UIEventManager::get()->registObjectListener(main, listener);
    if (listener != nullptr) {
        listener->release();
    }
    GfMenuObject::initialize();
}

void GfMenuObjMnu312PcTarget::finalize() {
    GfMenuObject::finalize();
}

void GfMenuObjMnu312PcTarget::update(const fw::UpdateInfo& info) {
    GfMenuObject::update(info);
}

void GfMenuObjMnu312PcTarget::reloadParam() {
    GfMenuObject::reloadParam();
}

void GfMenuObjMnu312PcTarget::MainListener::reciveEvent(const ui::EventData& event, unsigned int handle) {
    ui::UIObjectAcc acc(handle);
    switch (event.m_type) {
    case 0x21:
        break;
    case 0x22: {
        ui::UIObjectAcc icon(acc.searchDuplicatedChild("LAY_icon", event.m_param0Short));
        icon.setTerm();
        GfMenuObject::termCallContext(icon.m_handle);
        break;
    }
    default:
        UIObjectListener::reciveEvent(event, handle);
        break;
    }
}

}  // namespace gf
