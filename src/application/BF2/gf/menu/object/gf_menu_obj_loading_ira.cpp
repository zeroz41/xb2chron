#include "classes/gf/GfMenuObjLoadingIra.h"
#include "ui/EventData.h"
#include "gf/GfMenuObjUtil.h"
#include "classes/gf/GfMenuObject.h"
#include "classes/gf/GfAllocator.h"
#include "classes/ui/UIEventManager.h"
#include "classes/ui/UIObjectAcc.h"
#ifdef XC2_SW2
#include "gf/FileStaticVec3.h"   // Switch 2: these units construct its two constants
#endif

namespace gf {

GfMenuObjLoadingIra::GfMenuObjLoadingIra(unsigned int handle) : GfMenuObject(handle), m_dispCount(0) {}

GfMenuObjLoadingIra::~GfMenuObjLoadingIra() {
    ;  // the original body has a statement the build compiles away; an empty one would drop the table store
}

void GfMenuObjLoadingIra::initialize() {
    {
        ui::UIObjectAcc acc(m_handle, "LAY_loading");
#line 53
        LoadingListener* listener = new (getAllocator(ALLOCATOR(0)), GF_NEW_FILE, GF_NEW_LINE, 8) LoadingListener(this);
        listener->addRef();
        ui::UIEventManager::get()->registObjectListener(acc.m_handle, listener);
        if (listener != nullptr) {
            listener->release();
        }
    }
    {
        ui::UIObjectAcc acc(m_handle, "LAY_saving");
#line 58
        LoadingListener* listener = new (getAllocator(ALLOCATOR(0)), GF_NEW_FILE, GF_NEW_LINE, 8) LoadingListener(this);
        listener->addRef();
        ui::UIEventManager::get()->registObjectListener(acc.m_handle, listener);
        if (listener != nullptr) {
            listener->release();
        }
    }
    GfMenuObject::attachExternalCall(GF_MENU_ID(0xA5), m_handle);
    GfMenuObject::initialize();
}

void GfMenuObjLoadingIra::finalize() {
    GfMenuObject::finalize();
}

void GfMenuObjLoadingIra::update(GF_MENU_UPDATE_INFO) {
    GfMenuObject::update(GF_MENU_UPDATE_ARG);
}

void GfMenuObjLoadingIra::LoadingListener::reciveEvent(const ui::EventData& event, unsigned int handle) {
    ui::UIObjectAcc acc(handle);
    switch (event.m_type) {
    case 1:
        acc.setDisp(false);
        break;
    case 0x21: {
        if (m_owner->m_dispCount++ > 0) {
            break;
        }
        float time = event.m_param0 * (1.0f / 30.0f);
        if (time == 0.0f) {
            acc.setDisp(true);
            break;
        }
        GfMenuObjUtil::CtrlParam param;
        param.m_methods = 1;
        param.m_time = time;
        GfMenuObjUtil::startCtrl(acc.m_handle, param, nullptr);
        break;
    }
    case 0x22: {
        if (--m_owner->m_dispCount > 0) {
            break;
        }
        m_owner->m_dispCount = 0;
        float time = event.m_param0 * (1.0f / 30.0f);
        if (time == 0.0f) {
            acc.setDisp(false);
            break;
        }
        GfMenuObjUtil::CtrlParam param;
        param.m_methods = 2;
        param.m_time = time;
        GfMenuObjUtil::startCtrl(acc.m_handle, param, nullptr);
        break;
    }
    default:
        UIObjectListener::reciveEvent(event, handle);
        break;
    }
}

void GfMenuObjLoadingIra::dispLoading(bool open, unsigned short frames) {
    ui::UIObjectAcc acc(GfMenuObject::getAttachedObject(GF_MENU_ID(0xA5)));
    if (acc.m_object != nullptr && !acc.isTerm()) {
        ui::EventData event;
        event.m_type = open ? 0x21 : 0x22;
        event.m_param0 = frames;
        GfMenuObject::sendEvent(acc.searchChild("LAY_loading"), event, 0.0f);
    }
}

void GfMenuObjLoadingIra::dispSaving(bool open, unsigned short frames) {
    ui::UIObjectAcc acc(GfMenuObject::getAttachedObject(GF_MENU_ID(0xA5)));
    if (acc.m_object != nullptr && !acc.isTerm()) {
        ui::EventData event;
        event.m_type = open ? 0x21 : 0x22;
        event.m_param0 = frames;
        GfMenuObject::sendEvent(acc.searchChild("LAY_saving"), event, 0.0f);
    }
}

}  // namespace gf
