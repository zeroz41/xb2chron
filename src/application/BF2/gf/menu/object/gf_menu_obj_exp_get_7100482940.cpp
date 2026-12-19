#include "classes/gf/GfMenuManyObjects.h"
#include "classes/gf/GfMenuObjPartyStatus2.h"
#include "classes/gf/GfMenuObjExpGet.h"
#include "classes/gf/gf_menu_obj_exp_get.h"
#include "classes/gf/GfMenuObjExpGet/ExpGetInfo.h"
#include "classes/gf/GfMenuObjExpGet/ListListener.h"
#include "classes/gf/GfMenuObjExpGet.h"
#include "classes/gf/GfMenuObjExpGet/ExpGetInfo.h"
#include "classes/gf/GfMenuObjExpGet/ListListener.h"
#include "classes/gf/GfMenuManyObjects.h"
#include "classes/gf/GfMenuObjPartyStatus2.h"
#include "classes/gf/GfMenuPosAdapter.h"
#include "classes/gf/GfDataBdat.h"
#include "gf/GfMenuObjUtil.h"
#include "gf/GfMenuBdat.h"
#include "gf/MenuOffset.h"
#include "gf/GfDataParty.h"
#include "gf/GfObjAcc.h"
#include "plugin/Bdat.h"
#include "mm/mtl/FixedQueue.h"
#include "ui/EventData.h"
#include "ui/UIUtil.h"
#include "classes/gf/GfMenuObject.h"
#include "classes/gf/GfAllocator.h"
#include "classes/ui/UIEventManager.h"
#include "classes/ui/UIObjectAcc.h"
#include "classes/gf/GfManager.h"
#include "classes/gf/GfMenuObjMainMenu2.h"
#include "classes/gf/GfMenuObjOperationInfo.h"
#include "classes/ui/UICtrlCursorSelect.h"
#include "classes/ui/UISelectObjList.h"
#include "mm/mtl/FixStr.h"
#include "ui/UIStr.h"
#include "gf/FileStaticVec3.h"   // Switch 2: these units construct its two constants

namespace gf {
namespace {

ExpGetPluginInfo s_plugins[] = {
    {"LAY_exp_move", "IMG_exp_bg", 0x1e},
    {"LAY_sp_move", "IMG_sp_bg", 0x1e},
    {"LAY_wp_move", "IMG_wp_bg", 0x1e},
};

}}

namespace gf {

// 2.0.0's symbols name it
mm::mtl::FixedQueue<GfMenuObjExpGet::OpenParam, 64> GfMenuObjExpGet::s_queue;

GfMenuObjExTips::GfMenuObjExTips(unsigned int handle)
    : GfMenuObject(handle), m_topList(nullptr), m_topCursor(nullptr), m_topIndex(0), m_pageCount(0), m_animNo(0),
      m_openHandle(0), m_isAdvertize(false) {}

GfMenuObjExTips::~GfMenuObjExTips() {
    if (m_topCursor != nullptr) {
        m_topCursor->release();
        m_topCursor = nullptr;
    }
    if (m_topList != nullptr) {
        m_topList->release();
        m_topList = nullptr;
    }
    g_menuExTipsMode = false;
}

bool fn_7100482A60(GfMenuCallContext* context) {
    ui::UIObjectAcc acc(GfMenuObject::getAttachedObject(0x9A));
    if (acc.m_object == nullptr) {
        return false;
    }
    GfMenuObject::startCallContext(context, 0x9A, acc.m_handle);
    return true;
}

void GfMenuObjExTips::initialize() {
    ui::UIObjectAcc acc(m_handle);
    m_isAdvertize = GfManager::isExecModeAdvertize();
    if (m_isAdvertize && g_menuExTipsMode == true) {
        unsigned int title = acc.searchChild("LAY_title");
        unsigned int index = acc.searchChild("LAY_title_index");
        {
            TitleListener* listener = new (getAllocator(ALLOCATOR(0)), GF_NEW_FILE, GF_NEW_LINE, 8) TitleListener(this);
            listener->addRef();
            ui::UIEventManager::get()->registObjectListener(title, listener);
            if (listener != nullptr) {
                listener->release();
            }
        }
        {
            TitleIndexListener* listener =
                new (getAllocator(ALLOCATOR(0)), GF_NEW_FILE, GF_NEW_LINE, 8) TitleIndexListener(this);
            listener->addRef();
            ui::UIEventManager::get()->registObjectListener(index, listener);
            if (listener != nullptr) {
                listener->release();
            }
        }
        GfMenuObject::attachExternalCall(0x9A, title);
        ui::UIObjectAcc(acc.searchChild("LAY_body")).setDisp(false);
    } else {
        unsigned int body = acc.searchChild("LAY_body");
        unsigned int top = acc.searchChild("LAY_top");
        unsigned int page = acc.searchChild("LAY_page");
        {
            BodyListener* listener = new (getAllocator(ALLOCATOR(0)), GF_NEW_FILE, GF_NEW_LINE, 8) BodyListener(this);
            listener->addRef();
            ui::UIEventManager::get()->registObjectListener(body, listener);
            if (listener != nullptr) {
                listener->release();
            }
        }
        {
            TopListener* listener = new (getAllocator(ALLOCATOR(0)), GF_NEW_FILE, GF_NEW_LINE, 8) TopListener(this);
            listener->addRef();
            ui::UIEventManager::get()->registObjectListener(top, listener);
            if (listener != nullptr) {
                listener->release();
            }
        }
        {
            PageListener* listener = new (getAllocator(ALLOCATOR(0)), GF_NEW_FILE, GF_NEW_LINE, 8) PageListener(this);
            listener->addRef();
            ui::UIEventManager::get()->registObjectListener(page, listener);
            if (listener != nullptr) {
                listener->release();
            }
        }
        GfMenuObject::attachExternalCall(0x9A, body);
        ui::UIObjectAcc bodyAcc(body);
        {
            ui::UIObjectAcc topAcc(top);
            {
                ui::UISelectObjList::CreateParam create;
                create.m_allocator = getAllocator(ALLOCATOR(0));
                m_topList = ui::UISelectObjList::create(create);
            }
            m_topList->pickupObject(bodyAcc.m_handle, "LAY_top_item@%02d", 1);
            {
                ui::UICtrlCursorSelect::CursorSetting setting;
                setting.setType(0);
                setting.m_dockType = 0;
                m_topCursor = ui::UICtrlCursorSelect::create(bodyAcc.searchChild("LAY_top_list_cursor"), setting, m_topList);
            }
            m_topCursor->setDisp(false);
            m_pageCount = Bdat::getIdCount(GfDataBdat::getFP(BDAT_MNU_ExTipsPage));
        }
        ui::UIObjectAcc pageAcc(page);
        pageAcc.setDisp(false);
        ui::UIObjectAcc(acc.searchChild("LAY_title")).setDisp(false);
    }
    GfMenuObject::initialize();
}

void GfMenuObjExTips::finalize() {
    GfMenuObject::finalize();
}

void GfMenuObjExTips::update(const fw::UpdateInfo& info) {
    GfMenuObject::update(info);
}

void GfMenuObjExTips::fn_7100482FD0(int out, unsigned int anim) {
    mm::mtl::FixStr<32> name;
    if (out == 0) {
        name.format("in%02d", anim);
    } else if (out == 1) {
        name.format("out%02d", anim);
    }
    ui::UIObjectAcc acc(m_handle);
    ui::UIObjectAcc body(acc.searchChild("LAY_body"));
    ui::UIObjectAcc(body.searchChild("IMG_content")).startAnimation(name.m_str, false);
}

void GfMenuObjExTips::fn_71004830A0(int out) {
    mm::mtl::FixStr<32> name;
    if (out == 0) {
        name.format("in");
    } else if (out == 1) {
        name.format("out");
    }
    ui::UIObjectAcc acc(m_handle);
    ui::UIObjectAcc title(acc.searchChild("LAY_title"));
    ui::UIObjectAcc(title.searchChild("IMG_title_content")).startAnimation(name.m_str, false);
}

void GfMenuObjExTips::BodyListener::reciveEvent(const ui::EventData& event, unsigned int handle) {
    ui::UIObjectAcc acc(handle);
    switch (event.m_type) {
    case 1:
        acc.setDisp(false);
        GfMenuObjUtil::setCommonFadeIn(acc.m_handle, 1, 0);
        m_owner->fn_7100482FD0(0, 1);
        GfMenuObject::sendOpenEvent(acc.searchChild("LAY_top"), 0, 0.0f);
        break;
    case 2:
        acc.setDisp(false);
        if (m_owner->m_openHandle != 0) {
            GfMenuObject::disableInput(m_owner->m_openHandle);
            GfMenuObjOperationInfo::remove(m_owner->m_openHandle, 0, 0, 0);
            m_owner->m_openHandle = 0;
        }
        GfMenuObjUtil::setCommonFadeOut(acc.m_handle, 2, 0);
        break;
    case 3:
        switch (event.m_param0) {
        case 1:
            GfMenuObject::enableInput(acc.m_handle);
            if (m_owner->m_isAdvertize == true) {
                GfMenuObjOperationInfo::open(acc.getParentHandle(), 0, 0, 0);
                GfMenuObjOperationInfo::setGuideDisp(false);
            } else {
                GfMenuObjOperationInfo::add(acc.m_handle, 0, 0, 0);
            }
            break;
        case 2:
            if (!m_owner->m_isAdvertize) {
                GfMenuObjMainMenu2::openMainMenu();
            }
            acc.setTerm();
            break;
        }
        break;
    default:
        ui::UIObjectListener::reciveEvent(event, handle);
        break;
    }
}

void GfMenuObjExTips::TopListener::reciveEvent(const ui::EventData& event, unsigned int handle) {
    ui::UIObjectAcc acc(handle);
    switch (event.m_type) {
    case 1:
        acc.setDisp(false);
        GfMenuObject::disableInput(1);  // the original passes 1, not the handle (as GfMenuObjAnnounce's)
        break;
    case 3:
        switch (event.m_param0) {
        case 1:
            GfMenuObject::enableInput(acc.m_handle);
            GfMenuObjOperationInfo::add(acc.m_handle, 0, 0, 0);
            GfMenuObject::resetInputSelection(acc.m_handle);
            GfMenuObject::setupInputSelection(acc.m_handle, m_owner->m_topIndex, m_owner->m_pageCount);
            ui::UIObjectAcc(acc.m_handle, "IMG_top_list_cursor").startAnimationFromIndex(1, false);
            break;
        case 2:
            GfMenuObject::sendOpenEvent(acc.searchSibiling("LAY_page"), 0, 0.0f);
            break;
        }
        break;
    case 6: {
        int index = event.m_param0;
        int prev = event.m_param1;
        if (index != -1) {
            m_owner->m_topIndex = index;
            m_owner->m_topCursor->setIndex(index);
            m_owner->m_topCursor->setDisp(true);
            mm::mtl::FixStr<32> name;
            if (prev != -1) {
                name.format("TXT_top_item@%02d", prev + 1);
                ui::UIObjectAcc item(acc.m_handle, name.m_str);
                GfMenuObjUtil::setColDefault(item.m_handle);
            }
            name.format("TXT_top_item@%02d", index + 1);
            ui::UIObjectAcc item(acc.m_handle, name.m_str);
            GfMenuObjUtil::setColMulandAdd(item.m_handle, "txt_main_select");
        }
        if (prev != -1 && index != prev) {
            GfMenuObjUtil::playSECommonCursor();
        }
        break;
    }
    case 8:
        switch (event.m_param1) {
        case 1: {
            int index = event.m_param0;
            if (index != -1) {
                GfMenuObjMainMenu2::setSystemKeyEnable(false);
                GfMenuObject::disableInput(acc.m_handle);
                GfMenuObjOperationInfo::remove(acc.m_handle, 0, 0, 0);
                m_owner->m_topIndex = index;
                m_owner->m_animNo = static_cast<unsigned short>(
                    Bdat::getVal(GfDataBdat::getFP(BDAT_MNU_ExTipsPage), "anim_no", m_owner->m_topIndex + 1));
                m_owner->fn_7100482FD0(0, m_owner->m_animNo);
                GfMenuObject::sendCloseEvent(acc.m_handle, 0, 0.0f);
                GfMenuObjUtil::playSECommonDecide();
            }
            break;
        }
        case 2:
            if (m_owner->m_isAdvertize == true) {
                GfMenuObject::disableInput(acc.m_handle);
                GfMenuObjOperationInfo::close();
                GfMenuObject::closeFSLayer(acc.m_handle, false, false);
            } else {
                GfMenuObject::returnFSSubLayer(m_owner);
            }
            GfMenuObjUtil::playSECommonCancel();
            break;
        }
        break;
    case 0x21:
        GfMenuObjUtil::setCommonFadeIn(acc.m_handle, 1, 1);
        m_owner->m_openHandle = acc.m_handle;
        break;
    case 0x22: {
        mm::mtl::FixStr<32> name;
        for (unsigned int i = 0; i < m_owner->m_pageCount; i++) {
            name.format("TXT_top_item@%02d", i + 1);
            ui::UIObjectAcc item(acc.m_handle, name.m_str);
            GfMenuObjUtil::setColDefault(item.m_handle);
        }
        GfMenuObjUtil::setCommonFadeOut(acc.m_handle, 2, 1);
        m_owner->m_topCursor->setDisp(false);
        break;
    }
    default:
        ui::UIObjectListener::reciveEvent(event, handle);
        break;
    }
}

void GfMenuObjExTips::PageListener::reciveEvent(const ui::EventData& event, unsigned int handle) {
    ui::UIObjectAcc acc(handle);
    switch (event.m_type) {
    case 1:
        acc.setDisp(false);
        GfMenuObject::disableInput(1);  // the original passes 1, not the handle (as GfMenuObjAnnounce's)
        break;
    case 3:
        switch (event.m_param0) {
        case 1:
            GfMenuObject::enableInput(acc.m_handle);
            GfMenuObjOperationInfo::add(acc.m_handle, 0, 0, 0);
            break;
        case 2:
            GfMenuObject::sendOpenEvent(acc.searchSibiling("LAY_top"), 0, 0.0f);
            break;
        }
        break;
    case 8:
        if (event.m_param1 == 2) {
            GfMenuObject::disableInput(acc.m_handle);
            GfMenuObjOperationInfo::remove(acc.m_handle, 0, 0, 0);
            m_owner->m_animNo = static_cast<unsigned short>(
                Bdat::getVal(GfDataBdat::getFP(BDAT_MNU_ExTipsPage), "anim_no", m_owner->m_topIndex + 1));
            m_owner->fn_7100482FD0(1, m_owner->m_animNo);
            GfMenuObject::sendCloseEvent(acc.m_handle, 0, 0.0f);
            GfMenuObjUtil::playSECommonCancel();
        }
        break;
    case 0x21: {
        int index = m_owner->m_topIndex;
        unsigned char* page = GfDataBdat::getFP(BDAT_MNU_ExTipsPage);
        unsigned char* text = GfDataBdat::getFP(BDAT_menu_extips_ms);
        unsigned short title = Bdat::getVal(page, "title", index + 1);
        unsigned short summary = Bdat::getVal(page, "summary", index + 1);
        ui::UIObjectAcc(acc.m_handle, "TXT_page_index").setText(ui::UIStr(text, title));
        ui::UIObjectAcc(acc.m_handle, "TXT_page_summary").setText(ui::UIStr(text, summary));
        GfMenuObjUtil::setCommonFadeIn(acc.m_handle, 1, 1);
        m_owner->m_openHandle = acc.m_handle;
        break;
    }
    case 0x22:
        GfMenuObjUtil::setCommonFadeOut(acc.m_handle, 2, 1);
        break;
    default:
        ui::UIObjectListener::reciveEvent(event, handle);
        break;
    }
}

// the title's open (event 1): fades in its content, then slides in its index and explanation (the name is not the
// original's: the original inlines it, its controls' locals taking the frame's first slots)
static void startTitleOpenCtrls(ui::UIObjectAcc& acc) {
    unsigned int content = acc.searchChild("LAY_title_content");
    if (content != 0) {
        GfMenuObjUtil::CtrlParam param;
        param.m_methods = 1;
        param.m_time = GfMenuObjUtil::getPresetCtrlTime(6);
        param.m_eventId = 0;
        param.m_delay = 0.2666f;
        GfMenuObjUtil::startCtrl(content, param, nullptr);
    }
    unsigned int index = acc.searchChild("LAY_title_index");
    if (index != 0) {
        GfMenuObjUtil::CtrlParam param;
        param.m_methods = 0x10000000;
        param.m_motionLib = "cmn_fade_motion_lr";
        param.m_motion = "fade_in_l_early";
        param.m_delay = 0.4f;
        param.m_eventId = 1;
        param.m_setDefault = true;
        GfMenuObjUtil::startCtrl(index, param, nullptr);
    }
    unsigned int explanation = acc.searchChild("LAY_title_explanation");
    if (explanation != 0) {
        GfMenuObjUtil::CtrlParam param;
        param.m_methods = 0x10000000;
        param.m_motionLib = "cmn_fade_motion_lr";
        param.m_motion = "fade_in_l_early";
        param.m_delay = 0.2666f;
        param.m_setDefault = true;
        GfMenuObjUtil::startCtrl(explanation, param, nullptr);
    }
}

void GfMenuObjExTips::TitleListener::reciveEvent(const ui::EventData& event, unsigned int handle) {
    ui::UIObjectAcc acc(handle);
    switch (event.m_type) {
    case 1: {
        acc.setDisp(true);
        startTitleOpenCtrls(acc);
        m_owner->fn_71004830A0(0);
        break;
    }
    case 2:
        acc.setDisp(false);
        GfMenuObject::disableInput(acc.m_handle);
        GfMenuObjUtil::setCommonFadeOut(acc.m_handle, 2, 0);
        break;
    case 3:
        if (event.m_param0 == 2) {
            GfMenuObject::termCallContext(acc.m_handle);
            acc.setTerm();
        }
        break;
    case 8:
        if (event.m_param1 == 1) {
            GfMenuObject::disableInput(acc.m_handle);
            GfMenuObjOperationInfo::close();
            GfMenuObject::closeFSLayer(acc.m_handle, false, false);
            GfMenuObject::sendCloseEvent(acc.m_handle, 0, 0.0f);
            GfMenuObjUtil::playSECommonDecide();
        }
        break;
    case 0x22:
        GfMenuObjUtil::setCommonFadeOut(acc.m_handle, 2, 0);
        break;
    default:
        ui::UIObjectListener::reciveEvent(event, handle);
        break;
    }
}

void GfMenuObjExTips::TitleIndexListener::reciveEvent(const ui::EventData& event, unsigned int handle) {
    ui::UIObjectAcc acc(handle);
    if (event.m_type == 3) {
        if (event.m_param0 == 1) {
            GfMenuObject::enableInput(acc.getParentHandle());
            GfMenuObjOperationInfo::open(acc.getParentHandle(), 0, 0, 0);
            GfMenuObjOperationInfo::setGuideDisp(false);
        }
    } else {
        ui::UIObjectListener::reciveEvent(event, handle);
    }
}

}

extern template void gf::GfMenuManyObjects::remove<gf::GfMenuObjExpGet::ExpGetInfo>(unsigned int, unsigned int);
