#include "classes/gf/unit_71004BDBA0.h"
#include "classes/gf/unit_71003B8920.h"
#include "classes/gf/unit_71003B8BF0.h"
#include "classes/gf/GfMenuWaveBattleAdapter.h"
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
#include "gf/GfObjUtil.h"
#include "classes/gf/GfObj.h"
#include "classes/gf/GfComProperty.h"
#include "classes/gf/GfComSlot.h"
#include "classes/gf/unit_71005BA290.h"
#include "mm/mtl/FixStr.h"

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

bool GfMenuObjMnu314PcGauge::fn_71004BF1B0(GfMenuCallContext* context) {
    ui::UIObjectAcc acc(GfMenuObject::getAttachedObject(0x97));
    ui::EventData event;
    event.m_type = 0x21;
    GfMenuObject::sendEvent(acc.m_handle, event, 0.0f);
    GfMenuObject::startCallContext(context, 0x97, acc.m_handle);
    return true;
}

void GfMenuObjMnu314PcGauge::fn_71004BF230() {
    ui::UIObjectAcc acc(GfMenuObject::getAttachedObject(0x97));
    if (acc.m_object != nullptr && !acc.isTerm()) {
        ui::EventData event;
        event.m_type = 0x22;
        GfMenuObject::sendEvent(acc.m_handle, event, 0.0f);
    }
}

void GfMenuObjMnu314PcGauge::fn_71004BF2A0() {
    ui::UIObjectAcc acc(GfMenuObject::getAttachedObject(0x97));
    if (acc.m_object != nullptr && !acc.isTerm()) {
        ui::EventData event;
        event.m_type = 0x100;
        GfMenuObject::sendEvent(acc.m_handle, event, 0.0f);
    }
}

void GfMenuObjMnu314PcGauge::fn_71004BF310() {
    ui::UIObjectAcc acc(GfMenuObject::getAttachedObject(0x97));
    if (acc.m_object != nullptr && !acc.isTerm()) {
        ui::EventData event;
        event.m_type = 0x101;
        GfMenuObject::sendEvent(acc.m_handle, event, 0.0f);
    }
}

GfMenuObjMnu314PcGauge::GfMenuObjMnu314PcGauge(unsigned int handle)
    : GfMenuObject(handle), m_adapters(), m_pcs() {
    ui::UIObjectAcc(m_handle).setDispChild(false, "LAY_main");
    for (int i = 0; i < 6; i++) {
        for (int j = 0; j < 7; j++) {
            m_adapters[i][j] = nullptr;
        }
    }
}

GfMenuObjMnu314PcGauge::~GfMenuObjMnu314PcGauge() {}

void GfMenuObjMnu314PcGauge::initialize() {
    ui::UIObjectAcc acc(m_handle, "LAY_main");
    unsigned int main = acc.m_handle;
    GfMenuObject::attachExternalCall(0x97, main);
    MainListener* listener = new (getAllocator(ALLOCATOR(0)), GF_NEW_FILE, GF_NEW_LINE, 8) MainListener(this);
    listener->addRef();
    ui::UIEventManager::get()->registObjectListener(main, listener);
    if (listener != nullptr) {
        listener->release();
    }
    for (int i = 0; i < 6; i++) {
        GF_OBJ_HANDLE* none = reinterpret_cast<GF_OBJ_HANDLE*>(-1);
        PcParts& parts = m_pcs[i];
        GfMenuAdapter** adapters = m_adapters[i];
        int no = i + 1;
        mm::mtl::FixStr<32> name;
        int count = 0;
        if (GfMenuAdapter* adapter = fn_71003B8DB0(acc.searchChild(name.format("LAY_empty@%02d", no).m_str), 1, none, true)) {
            adapters[count++] = adapter;
        }
        unsigned int pcHandle = acc.searchChild(name.format("LAY_pc@%02d", no).m_str);
        if (GfMenuAdapter* adapter = fn_71003B8DB0(pcHandle, 0, none, true)) {
            adapters[count++] = adapter;
        }
        ui::UIObjectAcc pc(pcHandle);
        parts.m_roleButton.setup(pc.searchChild(name.format("LAY_role_btn@%02d", no).m_str), false, false,
                                 [](GF_OBJ_HANDLE* obj) -> bool {
            if (GfObj* object = GfObjUtil::getObj(obj)) {
                if (TUnk_E3FD40* member = object->getComponent<TUnk_E3FD40>(GFCOM_SLOT_PROPERTY)) {
                    if (member->m_soundTriggers[0].m_ready == true) {
                        return member->fn_71005BB7B0();
                    }
                }
            }
            return false;
        });
        parts.m_special.setup(pc.searchChild(name.format("LAY_special@%02d", no).m_str), false, false,
                              [](GF_OBJ_HANDLE* obj) -> bool {
            if (GfObj* object = GfObjUtil::getObj(obj)) {
                if (TUnk_E3FD40* member = object->getComponent<TUnk_E3FD40>(GFCOM_SLOT_PROPERTY)) {
                    if (member->m_soundTriggers[1].m_ready == true) {
                        return !member->fn_71005BB7B0();
                    }
                }
            }
            return false;
        });
        parts.m_specialButton.setup(pc.searchChild(name.format("LAY_special_btn@%02d", no).m_str), false, false,
                                    [](GF_OBJ_HANDLE* obj) -> bool {
            if (GfObj* object = GfObjUtil::getObj(obj)) {
                if (TUnk_E3FD40* member = object->getComponent<TUnk_E3FD40>(GFCOM_SLOT_PROPERTY)) {
                    if (member->m_soundTriggers[1].m_ready == true) {
                        return member->fn_71005BB7B0();
                    }
                }
            }
            return false;
        });
        unsigned int statusHandle = pc.searchChild(name.format("LAY_status@%02d", no).m_str);
        parts.m_status.setup(statusHandle, true, true, [](GF_OBJ_HANDLE* obj) -> bool {
            if (GfObj* object = GfObjUtil::getObj(obj)) {
                if (TUnk_E3FD40* member = object->getComponent<TUnk_E3FD40>(GFCOM_SLOT_PROPERTY)) {
                    return member->fn_71005BB7B0();
                }
            }
            return false;
        });
        ui::UIObjectAcc status(statusHandle);
        if (GfMenuAdapter* adapter = fn_71003B8DB0(status.searchChild(name.format("IMG_face_icon@%02d", no).m_str), 4, none, true)) {
            adapters[count++] = adapter;
        }
        if (GfMenuAdapter* adapter = fn_71003B8DB0(status.searchChild(name.format("IMG_elem_icon@%02d", no).m_str), 3, none, true)) {
            adapters[count++] = adapter;
        }
        if (GfMenuAdapter* adapter = fn_71003B8DB0(status.searchChild(name.format("IMG_role_icon@%02d", no).m_str), 5, none, true)) {
            adapters[count++] = adapter;
        }
        unsigned int gauge = status.searchChild(name.format("IMG_role_gauge@%02d", no).m_str);
        if (GfMenuAdapter* adapter = fn_71003B8DB0(gauge, 6, none, true)) {
            ui::UIObjectAcc anim(gauge);
            anim.startAnimation("progress_ctrl", true);
            adapters[count++] = adapter;
        }
        gauge = status.searchChild(name.format("IMG_special_gauge@%02d", no).m_str);
        if (GfMenuAdapter* adapter = fn_71003B8DB0(gauge, 7, none, true)) {
            ui::UIObjectAcc anim(gauge);
            anim.startAnimation("progress_ctrl", true);
            adapters[count++] = adapter;
        }
    }
    GfMenuObject::initialize();
}

void GfMenuObjMnu314PcGauge::finalize() {
    GfMenuObject::finalize();
}

// GfMenuObjMnu314PcGauge::update (fn_71004BFD40) is not written: its closest candidate (the four parts' update in a
// loop over m_pcs) differs only in where the last part's erase of its first job is placed (the original stores the
// size 0 at the loop latch). DispItem's jobs fn_71004C09B0 and fn_71004C0A90 are not written either (the 0.1 s time
// is stored after the 0x80000 methods in the original). fn_71004C0380 and fn_71004C0570 call slot 3 of an adapter
// class (table lbl_7100E31EA8) that no header declares yet.
void GfMenuObjMnu314PcGauge::reloadParam() {
    GfMenuObject::reloadParam();
}

void GfMenuObjMnu314PcGauge::MainListener::reciveEvent(const ui::EventData& event, unsigned int handle) {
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
    case 0x100:
        m_owner->fn_71004C0380();
        break;
    case 0x101:
        m_owner->fn_71004C0570();
        break;
    default:
        UIObjectListener::reciveEvent(event, handle);
        break;
    }
}

GfMenuObjMnu314PcGauge::DispItem::DispItem() : m_seq(this) {}

GfMenuObjMnu314PcGauge::DispItem::~DispItem() {}

bool GfMenuObjMnu314PcGauge::DispItem::fn_71004C0A40(float deltaTime) {
    if (m_ctrl != -1) {
        if (GfMenuObjUtil::isBusyCtrl(m_ctrl)) {
            return false;
        }
        m_ctrl = -1;
    }
    return true;
}

bool GfMenuObjMnu314PcGauge::DispItem::fn_71004C0B10(float deltaTime) {
    GfMenuObjUtil::CtrlParam param;
    param.m_methods = 0x10000000;
    param.m_motionLib = "cmn_fade_motion_up_down"; param.m_motion = "fade_in_down";
    param.m_setDefault = true;
    m_ctrl = GfMenuObjUtil::startCtrl(m_handle, param, nullptr);
    return true;
}

bool GfMenuObjMnu314PcGauge::DispItem::fn_71004C0BA0(float deltaTime) {
    GfMenuObjUtil::CtrlParam param;
    param.m_methods = 0x10000000;
    param.m_motionLib = "cmn_fade_motion_up_down"; param.m_motion = "fade_out_down";
    param.m_setDefault = true;
    param.m_startFlags = 10;
    m_ctrl = GfMenuObjUtil::startCtrl(m_handle, param, nullptr);
    return true;
}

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
