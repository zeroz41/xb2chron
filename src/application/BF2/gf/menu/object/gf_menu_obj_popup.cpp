#include "classes/gf/GfMenuObjPopup.h"
#include "classes/gf/GfMenuObjPopup/PopupInfo.h"
#include "classes/gf/GfMenuObjPopup/MainListener.h"
#include "classes/gf/GfMenuManyObjects.h"
#include "classes/gf/GfAllocator.h"
#include "classes/gf/GfDataBdat.h"
#include "classes/gf/GfMenuManager.h"
#include "classes/gf/GfGameManager.h"
#include "classes/ui/UIEventManager.h"
#include "classes/ui/UIManager.h"
#include "classes/ui/UIObjectAcc.h"
#include "gf/GfMenuObjUtil.h"
#include "gf/GfMenuBdat.h"
#include "plugin/Bdat.h"
#include "ui/EventData.h"
#include "ui/UIStr.h"
#include "gf/FileStaticVec3.h"   // Switch 2: these units construct its two constants

namespace gf {

bool GfMenuObjPopup::s_disp;

GfMenuObjPopup::GfMenuObjPopup(unsigned int handle)
    : GfMenuObject(handle), m_open(false), m_giftWait(false), pad_26(false), m_count(0), m_number05_1(nullptr),
      m_number05_2(nullptr), m_number05_3(nullptr), m_number05_4(nullptr), m_number09(nullptr), m_number11(nullptr),
      m_seq(this), m_giftSeq(this) {}

GfMenuObjPopup::~GfMenuObjPopup() {
    if (m_number05_1 != nullptr) {
        m_number05_1->release();
        m_number05_1 = nullptr;
    }
    if (m_number05_2 != nullptr) {
        m_number05_2->release();
        m_number05_2 = nullptr;
    }
    if (m_number05_3 != nullptr) {
        m_number05_3->release();
        m_number05_3 = nullptr;
    }
    if (m_number05_4 != nullptr) {
        m_number05_4->release();
        m_number05_4 = nullptr;
    }
    if (m_number09 != nullptr) {
        m_number09->release();
        m_number09 = nullptr;
    }
    if (m_number11 != nullptr) {
        m_number11->release();
        m_number11 = nullptr;
    }
    GfMenuManyObjects::destroy<PopupInfo>(7);
}

void GfMenuObjPopup::initialize() {
    ui::UIObjectAcc acc(m_handle);
    unsigned int main = acc.searchChild("LAY_main");
#line 130
    MainListener* listener = new (getAllocator(ALLOCATOR(0)), GF_NEW_FILE, GF_NEW_LINE, 8) MainListener(this);
    listener->addRef();
    ui::UIEventManager::get()->registObjectListener(main, listener);
    if (listener != nullptr) {
        listener->release();
    }
    GfMenuObject::attachExternalCall(0x76, main);
    {
    unsigned char* names = GfDataBdat::getFP(BDAT_MNU_MsgPopup);
    unsigned char* labels = GfDataBdat::getFP(BDAT_MNU_MsgPopup);
    unsigned char* text = GfDataBdat::getFP(BDAT_menu_popup_ms);
    unsigned int id05_1 = static_cast<unsigned short>(Bdat::getVal(labels, "name", 7));
    ui::UIObjectAcc text05_1(acc.searchChild("TXT_text@05_1"));
    text05_1.setText(ui::UIStr(text, id05_1));
    unsigned int id05_2 = static_cast<unsigned short>(Bdat::getVal(labels, "name", 8));
    ui::UIObjectAcc text05_2(acc.searchChild("TXT_text@05_2"));
    text05_2.setText(ui::UIStr(text, id05_2));
    unsigned int id05_3 = static_cast<unsigned short>(Bdat::getVal(labels, "name", 9));
    ui::UIObjectAcc text05_3(acc.searchChild("TXT_text@05_3"));
    text05_3.setText(ui::UIStr(text, id05_3));
    unsigned int id05_4 = static_cast<unsigned short>(Bdat::getVal(labels, "name", 10));
    ui::UIObjectAcc text05_4(acc.searchChild("TXT_text@05_4"));
    text05_4.setText(ui::UIStr(text, id05_4));
    unsigned int id09 = static_cast<unsigned short>(Bdat::getVal(names, "name", 4));
    unsigned char* text09 = GfDataBdat::getFP(BDAT_menu_popup_ms);
    ui::UIObjectAcc acc09(acc.searchChild("TXT_text@09"));
    acc09.setText(ui::UIStr(text09, id09));
    unsigned int id11 = static_cast<unsigned short>(Bdat::getVal(names, "name", 3));
    unsigned char* text11 = GfDataBdat::getFP(BDAT_menu_popup_ms);
    ui::UIObjectAcc acc11(acc.searchChild("TXT_text@11"));
    acc11.setText(ui::UIStr(text11, id11));
    }
    m_number05_1 = ui::UIObjectNumberPlugin::create(acc.searchChild("TXT_text@05_1"));
    m_number05_2 = ui::UIObjectNumberPlugin::create(acc.searchChild("TXT_text@05_2"));
    m_number05_3 = ui::UIObjectNumberPlugin::create(acc.searchChild("TXT_text@05_3"));
    m_number05_4 = ui::UIObjectNumberPlugin::create(acc.searchChild("TXT_text@05_4"));
    m_number09 = ui::UIObjectNumberPlugin::create(acc.searchChild("TXT_text@09"));
    m_number11 = ui::UIObjectNumberPlugin::create(acc.searchChild("TXT_text@11"));
    GfMenuObject::initialize();
    GfMenuManyObjects::createQueue<PopupInfo>(7, 64);
}

void GfMenuObjPopup::finalize() {
    GfMenuObject::finalize();
}

void GfMenuObjPopup::update(const fw::UpdateInfo& info) {
    m_seq.update(info);
    m_giftSeq.update(info);
    GfMenuObject::update(info);
}

void GfMenuObjPopup::setFaceIcon(ui::UIObjectAcc& acc, const DataParamAcc& param) {
    acc.setDisp(true);
    int icon = GfMenuObjUtil::getFaceIconID(param);
    if (icon != 0) {
        acc.setImageIndex(GfMenuBdat::getIconImageIndex(icon));
    }
}

void GfMenuObjPopup::setFlagIcon(ui::UIObjectAcc& acc, unsigned int flag) {
    if (!GfMenuObjUtil::isValidExpansion(3) && flag != 0) {
        acc.setDisp(true);
        acc.setAddColor(mm::Col3(0.3f, 0.3f, 0.3f));
        acc.setImageIndex(flag - 1);
    }
}

int GfMenuObjPopup::setFadeOut(unsigned int handle, unsigned int side) {
    int ctrl;
    switch (side) {
    case 0: {
        GfMenuObjUtil::PresetCtrlParam param;
        param.m_preset = 6;
        param.m_out = 1;
        param.m_eventId = 2;
        ctrl = GfMenuObjUtil::startPresetCtrl(handle, param);
        break;
    }
    case 1: {
        GfMenuObjUtil::CtrlParam param;
        param.m_methods = 0x10000000;
        param.m_motionLib = "cmn_fade_motion_lr";
        param.m_motion = "fade_out_l_early";
        param.m_startFlags = 10;
        param.m_eventId = 2;
        param.m_setDefault = true;
        ctrl = GfMenuObjUtil::startCtrl(handle, param, nullptr);
        break;
    }
    case 2: {
        GfMenuObjUtil::CtrlParam param;
        param.m_methods = 0x10000000;
        param.m_motionLib = "cmn_fade_motion_lr";
        param.m_motion = "fade_out_r_early";
        param.m_startFlags = 10;
        param.m_eventId = 2;
        param.m_setDefault = true;
        ctrl = GfMenuObjUtil::startCtrl(handle, param, nullptr);
        break;
    }
    default:
        ctrl = -1;
        break;
    }
    GfMenuObject::hookCtrlEvent(handle, ctrl);
    return ctrl;
}

// out of line in 1.0.0 and on Switch 2 (open and the listener call it), inlined in Switch 1's 3.0.1: the open event
// (0x21) carrying a queued request
void GfMenuObjPopup::sendOpen(unsigned int handle, const PopupInfo& info) {
    ui::EventData event;
    event.m_type = 0x21;
    event.m_params[0] = info.m_param.m_type;
    event.m_params[1] = info.m_param.m_value0;
    event.m_params[2] = info.m_param.m_value1;
    event.m_params[3] = info.m_param.m_value2;
    ui::UIManager::get()->requestObjectEvent(handle, event, 0.0f);
}

bool GfMenuObjPopup::seqGiftOut() {
    ui::UIObjectAcc icon(m_handle, "IMG_gift_icon");
    m_giftSeq.addAnimJob(icon.m_handle, "out");
    m_giftSeq.addJob(&GfMenuObjPopup::seqGiftEnd);
    return true;
}

bool GfMenuObjPopup::seqExecContinue() {
    ui::UIObjectAcc acc(m_handle);
    ui::UIObjectAcc main(acc.searchChild("LAY_main"));
    mm::mtl::Vector<PopupInfo>* queue = GfMenuManyObjects::getQueue<PopupInfo>(7);
    GfMenuManyObjects::get()->m_hold[7] = false;
    if (queue != nullptr && !queue->empty()) {
        PopupInfo info = queue->front();
        sendOpen(main.m_handle, info);
    }
    return true;
}

bool GfMenuObjPopup::seqGiftIn() {
    if (GfMenuManager::isFading()) {
        return false;
    }
    ui::UIObjectAcc icon(m_handle, "IMG_gift_icon");
    GfMenuObjUtil::playSE(0x22);
    m_giftSeq.addAnimJob(icon.m_handle, "in");
    m_giftSeq.addAnimJob(icon.m_handle, "out");
    m_giftSeq.addJob(&GfMenuObjPopup::seqGiftEnd);
    icon.setDisp(true);
    return true;
}

unsigned int GfMenuObjPopup::open(const OpenParam& param) {
    if (GfMenuObjUtil::isMenuObjectFull()) {
        return 0;
    }
    if (param.m_type == 11 && !GfMenuObjUtil::isValidExpansion(3)) {
        return 0;
    }
    unsigned int root = GfMenuObject::getAttachedObject(0x76);
    if (ui::UIObjectAcc(root).m_object == nullptr) {
        return 0;
    }
    if (ui::UIObjectAcc(root).isTerm()) {
        return 0;
    }
    mm::mtl::Vector<PopupInfo>* queue = GfMenuManyObjects::getQueue<PopupInfo>(7);
    size_t count = queue->size();
    if (count != 0 && param.m_type == 9) {
        for (unsigned int i = 0; i < count; ++i) {
            mm::mtl::Vector<PopupInfo>* popups = GfMenuManyObjects::getQueue<PopupInfo>(7);
            if (popups != nullptr && !popups->empty()) {
                const OpenParam& queued = (*popups)[i].m_param;
                if (queued.m_type == 9 && queued.m_value0 == param.m_value0) {
                    return 0;
                }
            }
        }
    }
    const PopupInfo request(root, param);
    PopupInfo info = request;
    GfMenuManyObjects::add<PopupInfo>(7, info, close);
    if (!s_disp && !GfMenuManyObjects::get()->m_hold[7]) {
        sendOpen(root, request);
        s_disp = true;
    }
    return root;
}

void GfMenuObjPopup::close(unsigned int handle) {
    ui::UIObjectAcc root(GfMenuObject::getAttachedObject(0x76));
    if (root.m_object != nullptr && !root.isTerm()) {
        ui::UIObjectAcc popup(handle);
        if (popup.m_object != nullptr && popup.isDuplicate()) {
            ui::EventData event;
            event.m_type = 0x22;
            event.m_param0Short = ui::UIObjectAcc(handle).getDuplicateIndex();
            ui::UIManager::get()->requestObjectEvent(handle, event, 0.0f);
        }
    }
}

void GfMenuObjPopup::closeAll() {
    GfMenuManyObjects::closeAll<PopupInfo>(7, &close);
}

void GfMenuObjPopup::pausePickup() {
    unsigned int root = GfMenuObject::getAttachedObject(0x76);
    if (ui::UIObjectAcc(root).m_object == nullptr) {
        return;
    }
    if (!ui::UIObjectAcc(root).isTerm()) {
        ui::EventData event;
        event.m_type = 0x101;
        ui::UIManager::get()->requestObjectEvent(root, event, 0.0f);
    }
}

void GfMenuObjPopup::continuePickup(unsigned int param) {
    unsigned int root = GfMenuObject::getAttachedObject(0x76);
    if (ui::UIObjectAcc(root).m_object == nullptr) {
        return;
    }
    if (ui::UIObjectAcc(root).isTerm()) {
        return;
    }
    if (!GfGameManager::isEvent(false) && !GfGameManager::isEventWait()) {
        ui::EventData event;
        event.m_type = 0x102;
        event.m_param0 = param;
        ui::UIManager::get()->requestObjectEvent(root, event, 0.0f);
    }
}

// inlined in 3.0.1; the name is not the original's
inline bool GfMenuObjPopup::getParam(unsigned int index, OpenParam& param) {
    mm::mtl::Vector<PopupInfo>* queue = GfMenuManyObjects::getQueue<PopupInfo>(7);
    if (queue != nullptr && !queue->empty()) {
        param = (*queue)[index].m_param;
        return true;
    }
    return false;
}

bool GfMenuObjPopup::remove(const OpenParam& param) {
    unsigned int root = GfMenuObject::getAttachedObject(0x76);
    if (ui::UIObjectAcc(root).m_object == nullptr) {
        return false;
    }
    if (!ui::UIObjectAcc(root).isTerm()) {
        size_t count = GfMenuManyObjects::getQueue<PopupInfo>(7)->size();
        for (unsigned int i = 0; i < count; ++i) {
            OpenParam queued;
            if (getParam(i, queued) && queued == param) {
                GfMenuManyObjects::removeIndex<PopupInfo>(7, i);
                return true;
            }
        }
    }
    return false;
}

bool GfMenuObjPopup::removeBlade(unsigned int value) {
    unsigned int root = GfMenuObject::getAttachedObject(0x76);
    if (ui::UIObjectAcc(root).m_object == nullptr) {
        return false;
    }
    if (!ui::UIObjectAcc(root).isTerm()) {
        size_t count = GfMenuManyObjects::getQueue<PopupInfo>(7)->size();
        if (count != 0) {
            bool removed = false;
            for (unsigned int i = 0; i < count; ++i) {
                OpenParam queued;
                if (getParam(i, queued) && (queued.m_type & ~1u) == 4 && queued.m_value0 == value) {
                    GfMenuManyObjects::removeIndex<PopupInfo>(7, i);
                    removed = true;
                }
            }
            return removed;
        }
    }
    return false;
}

bool GfMenuObjPopup::seqGiftEnd(float deltaTime) {
    m_giftWait = false;
    return true;
}

}  // namespace gf

// the popup queue's remove and the sequence's wait (their callers are not written yet)
template void gf::GfMenuManyObjects::remove<gf::GfMenuObjPopup::PopupInfo>(unsigned int, unsigned int);
template bool gf::GfMenuSequence<gf::GfMenuObjPopup, 8>::wait(float);
