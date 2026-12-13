#include "classes/ui/UIManager.h"
#include "classes/ui/UIObjFactory.h"
#include "classes/ui/UIStreamManager.h"
#include "ui/UIUtil.h"
#include "classes/ui/UIManager.h"
#include "fw/Allocator.h"
#include "classes/mm/mtl/IAllocator.h"
#include "classes/ui/UIAnimationManager.h"
#include "classes/ui/UIColorLibrary.h"
#include "classes/ui/UICtrlManager.h"
#include "classes/ui/UIEventManager.h"
#include "classes/ui/UIFontManager.h"
#include "classes/ui/UIInputManager.h"
#include "classes/ui/UILayoutObject.h"
#include "classes/ui/UIMotionLibrary.h"
#include "classes/ui/UIObjFactory.h"
#include "classes/ui/UIObjectNumberPlugin.h"
#include "classes/ui/UIParticleManager.h"
#include "classes/ui/UIResource.h"
#include "classes/ui/UIBuildInfoBdat.h"
#include "classes/ui/UIStreamManager.h"
#include "classes/ui/UITagParser.h"
#include "classes/ui/UITextManager.h"
#include "classes/ui/UITimerManager.h"
#include "classes/ui/UIUioLibrary.h"
#include "classes/ui/UIUpdateCallback.h"
#include "mm/Col4.h"
#include "mm/mtl/FixStr.h"
#include "plugin/Bdat.h"
#include "ui/EventData.h"
#include "ui/UIUtil.h"

namespace ui {

#line 50
UIManager::UIManager(const UIPadRead* padRead, mtl::ALLOC_HANDLE handle)
    : m_groups(), m_layers(), m_mode(1), m_padRead(padRead), m_updateCallback(nullptr), m_resource(nullptr) {
    UIUtil::initLayerLib();
    UIUtil::setupAllocator(handle);
#line 54
    new (fw::Allocator::getProcAllocator(), 16, MM_NEW_FILE, MM_NEW_LINE) UIFontManager();
    new (fw::Allocator::getProcAllocator(), 16, MM_NEW_FILE, MM_NEW_LINE) UITextManager();
    new (fw::Allocator::getProcAllocator(), 16, MM_NEW_FILE, MM_NEW_LINE) UIObjFactory();
    new (fw::Allocator::getProcAllocator(), 16, MM_NEW_FILE, MM_NEW_LINE) UIEventManager();
    new (fw::Allocator::getProcAllocator(), 16, MM_NEW_FILE, MM_NEW_LINE) UIInputManager();
    new (fw::Allocator::getProcAllocator(), 16, MM_NEW_FILE, MM_NEW_LINE) UICtrlManager();
    new (fw::Allocator::getProcAllocator(), 16, MM_NEW_FILE, MM_NEW_LINE) UITimerManager();
    new (fw::Allocator::getProcAllocator(), 16, MM_NEW_FILE, MM_NEW_LINE) UIAnimationManager();
    new (fw::Allocator::getProcAllocator(), 16, MM_NEW_FILE, MM_NEW_LINE) UIColorLibrary();
    new (fw::Allocator::getProcAllocator(), 16, MM_NEW_FILE, MM_NEW_LINE) UIMotionLibrary();
    new (fw::Allocator::getProcAllocator(), 16, MM_NEW_FILE, MM_NEW_LINE) UIUioLibrary();
    new (fw::Allocator::getProcAllocator(), 16, MM_NEW_FILE, MM_NEW_LINE) UIStreamManager(UIUtil::getResourceAllocator());
    new (fw::Allocator::getProcAllocator(), 16, MM_NEW_FILE, MM_NEW_LINE) UIParticleManager();
    new (fw::Allocator::getProcAllocator(), 16, MM_NEW_FILE, MM_NEW_LINE) UITagParser(UIUtil::getProgAllocator());
    resetData();
    m_groups[0].setup(4);
    m_groups[0].suspend(false);
    m_groups[1].setup(4);
    m_groups[1].suspend(false);
    m_groups[2].setup(32);
    m_groups[2].suspend(false);
    m_groups[3].setup(4);
    m_groups[3].suspend(false);
    m_groups[4].setup(32);
    m_groups[4].suspend(false);
    m_groups[5].setup(4);
    m_groups[5].suspend(false);
    m_groups[6].setup(4);
    m_groups[6].suspend(false);
    m_groups[7].setup(4);
    m_groups[7].suspend(false);
}

void UIManager::resetData() {
    UIUtil::initBdatFP();
    if (UIColorLibrary::get() == nullptr) {
#line 282
        new (UIUtil::getProgAllocator(), 16, MM_NEW_FILE, MM_NEW_LINE) UIColorLibrary();
    }
    unsigned char* fp = UIUtil::getBdatFP(12);
    if (fp != nullptr) {
        for (int i = 0; i < Bdat::getIdCount(fp); ++i) {
            int id = Bdat::getIdTop(fp) + i;
            const char* name = reinterpret_cast<const char*>(Bdat::getVal(fp, "name", id));
            if (name != nullptr && *name != '\0') {
                // the components are bytes (0-255)
                mm::Col4 color;
                unsigned int r = (unsigned char)Bdat::getVal(fp, "col_r", id);
                color.r = r / 255.0f;
                unsigned int g = (unsigned char)Bdat::getVal(fp, "col_g", id);
                color.g = g / 255.0f;
                unsigned int b = (unsigned char)Bdat::getVal(fp, "col_b", id);
                color.b = b / 255.0f;
                color.a = 1.0f;
                UIColorLibrary::get()->add(name, color);
            }
        }
    }
    UIMotionLibrary::get()->reset();
    fp = UIUtil::getBdatFP(14);
    if (fp != nullptr) {
        for (int i = 0; i < Bdat::getIdCount(fp); ++i) {
            const char* file = reinterpret_cast<const char*>(Bdat::getVal(fp, "file", i + 1));
            UIMotionLibrary::get()->add(file);
        }
    }
    UIUioLibrary::get()->reset();
    fp = UIUtil::getBdatFP(15);
    if (fp != nullptr) {
        for (int id = Bdat::getIdTop(fp); id <= Bdat::getIdEnd(fp); ++id) {
            const char* file = reinterpret_cast<const char*>(Bdat::getVal(fp, "file", id));
            UIUioLibrary::get()->add(file);
        }
    }
}

UIManager::~UIManager() {
    // Switch 2 releases its resource before cleaning the groups
    if (m_resource != nullptr) {
        m_resource->release();
        m_resource = nullptr;
    }
    for (int i = 0; i < 8; ++i) {
        m_groups[i].clean();
    }
    delete UITagParser::get();
    delete UIParticleManager::get();
    delete UIStreamManager::get();
    delete UIColorLibrary::get();
    delete UIAnimationManager::get();
    delete UITimerManager::get();
    delete UIInputManager::get();
    delete UICtrlManager::get();
    delete UIMotionLibrary::get();
    delete UIUioLibrary::get();
    delete UIEventManager::get();
    delete UIObjFactory::get();
    delete UITextManager::get();
    delete UIFontManager::get();
    UIUtil::termLayerLib();
}

void UIManager::update(const fw::UpdateInfo& info) {
    UIFontManager::get()->update(info);
    if (UIFontManager::get()->isLoading()) {
        return;
    }
    UIObjFactory::get()->update(info);
    UIMotionLibrary::get()->update(info);
    UIInputManager::get()->update(info);
    UIUioLibrary::get()->update(info);
    UITimerManager::get()->update(info);
    UIStreamManager::get()->update(info);
    UIAnimationManager::get()->update(info);
    UIEventManager::get()->update(info);
    UICtrlManager::get()->update(info);
    UIParticleManager::get()->update(info);
    if (m_updateCallback != nullptr) {
        m_updateCallback->beginUpdate(info);
    }
    for (int i = 0; i < 8; ++i) {
        m_groups[i].updateObject(info);
    }
    if (m_updateCallback != nullptr) {
        m_updateCallback->endUpdate(info);
    }
    if (!UIObjFactory::get()->isLoading()) {
        for (LayerInfo* it = m_layers.begin(); it != m_layers.end();) {
            if (m_groups[it->m_group].isActiveLayer(it->m_id)) {
                ++it;
            } else {
                UIEventManager::EventInfo event;
                event.m_handle = 0;
                event.m_data.m_type = 4;
                event.m_data.m_param0 = it->m_id;
                UIEventManager::get()->pushGameEvent(event);
                it = m_layers.erase(it);
            }
        }
    }
    if (m_updateCallback != nullptr) {
        m_updateCallback->beginApply();
    }
    for (int i = 0; i < 8; ++i) {
        m_groups[i].applyObject();
    }
    if (m_updateCallback != nullptr) {
        m_updateCallback->endApply();
    }
}

void UIManager::terminate() {
    for (int i = 0; i < 8; ++i) {
        m_groups[i].terminateObjectAll(true);
    }
}

// Switch 2 hands the base layers straight to createLayerEx and combines an expansion's check with its result
bool UIManager::createLayer(unsigned int id) {
    if (id < 100) {
        return createLayerEx(UIUtil::getLayerBdat(0), id, false);
    }
    bool enabled = UIUtil::isEnableExpType(id / 100);
    bool created = false;
    if (enabled) {
        created = createLayerEx(UIUtil::getLayerBdat(id / 100), id, false);
    }
    return enabled && created;
}

unsigned int UIManager::searchObject(const char* name, unsigned short group) {
    if (name != nullptr && group < 8 && *name != '\0') {
        return m_groups[group].searchObject(name);
    }
    return 0;
}

void UIManager::terminateLayer(unsigned int id, bool release) {
    if (id < 100) {
        terminateLayerEx(UIUtil::getBdatFP(6), id, release);
    } else if (UIUtil::isEnableExpType(id / 100)) {
        terminateLayerEx(UIUtil::getLayerBdat(id / 100), id, release);
    }
}

void UIManager::terminateLayerEx(unsigned char* bdat, unsigned int id, bool release) {
    if (!isLayerCreated(id) || bdat == nullptr) {
        return;
    }
    unsigned char group = (unsigned char)Bdat::getVal(bdat, "group", id);
    // the columns after "group" come in pairs: a sheet's object and its priority
    int sheets = (Bdat::getMemberSize(bdat) - 1) / 2;
    mm::mtl::FixStr<32> column;
    for (unsigned int i = 0; i < sheets; ++i) {
        column.format("sheet%02d", i + 1);
        const char* name = reinterpret_cast<const char*>(Bdat::getVal(bdat, column.m_str, id));
        if (name != nullptr && *name != '\0' && m_groups[group].isAssignedLayer(name, id)) {
            m_groups[group].terminateObject(name, release);
        }
    }
}

void UIManager::releaseLayer(unsigned int id) {
    unsigned char* bdat;
    if (id < 100) {
        bdat = UIUtil::getBdatFP(6);
    } else {
        if (!UIUtil::isEnableExpType(id / 100)) {
            return;
        }
        bdat = UIUtil::getLayerBdat(id / 100);
    }
    releaseLayerEx(bdat, id);
}

void UIManager::releaseLayerEx(unsigned char* bdat, unsigned int id) {
    if (!isLayerCreated(id) || bdat == nullptr) {
        return;
    }
    unsigned char group = (unsigned char)Bdat::getVal(bdat, "group", id);
    // the columns after "group" come in pairs: a sheet's object and its priority
    int sheets = (Bdat::getMemberSize(bdat) - 1) / 2;
    mm::mtl::FixStr<32> column;
    for (unsigned int i = 0; i < sheets; ++i) {
        column.format("sheet%02d", i + 1);
        const char* name = reinterpret_cast<const char*>(Bdat::getVal(bdat, column.m_str, id));
        if (name != nullptr && *name != '\0') {
            m_groups[group].releaseObject(name);
        }
    }
}

bool UIManager::preloadLayer(unsigned int id) {
    unsigned char* bdat = UIUtil::getBdatFP(6);
    if (bdat == nullptr) {
        return false;
    }
    Bdat::getVal(bdat, "group", id);
    // the columns after "group" come in pairs: a sheet's object and its priority
    int sheets = (Bdat::getMemberSize(bdat) - 1) / 2;
    mm::mtl::FixStr<32> column;
    for (unsigned int i = 0; i < sheets; ++i) {
        column.format("sheet%02d", i + 1);
        if (Bdat::getMember(bdat, column.m_str) == nullptr) {
            continue;
        }
        const char* name = reinterpret_cast<const char*>(Bdat::getVal(bdat, column.m_str, id));
        if (name != nullptr && *name != '\0') {
            UIObjFactory::get()->registPreloadResource(1, name);
        }
    }
    return true;
}

void UIManager::clearPreload() {
    UIObjFactory::get()->clearPreloadResource();
}

void UIManager::terminateObject(const char* name, unsigned char group, bool release) {
    if (name != nullptr && group < 8 && *name != '\0') {
        m_groups[group].terminateObject(name, release);
    }
}

bool UIManager::fn_7100787F90(const char* name) {
    UIResource* resource = new (fw::Allocator::getProcAllocator(), 16, MM_NEW_FILE, MM_NEW_LINE)
        UIResource(name, UIUtil::getResourceAllocator());
    if (m_resource != nullptr) {
        m_resource->release();
        m_resource = nullptr;
    }
    resource->addRef();
    UIBuildInfoBdat info(name);
    resource->load(&info, UIUtil::getResourceAllocator());
    bool valid = resource->isValid();
    if (valid) {
        m_resource = resource;
    } else {
        resource->release();
    }
    return valid;
}

void UIManager::fn_71007880A0() {
    if (m_resource != nullptr) {
        m_resource->release();
        m_resource = nullptr;
    }
}

void UIManager::requestObjectEvent(unsigned int handle, const EventData& event, float delay) {
    if (UIUtil::isValid(handle)) {
        UIEventManager::EventInfo info;
        info.m_handle = handle;
        info.m_data = event;  // Switch 2 copies the event front to back
        info.m_delay = delay;
        UIEventManager::get()->pushObjectEvent(info);
    }
}

void UIManager::requestGameEvent(unsigned int handle, const EventData& event) {
    if (UIUtil::isValid(handle)) {
        UIEventManager::EventInfo info;
        info.m_handle = handle;
        info.m_data = event;  // Switch 2 copies the event front to back
        UIEventManager::get()->pushGameEvent(info);
    }
}

void UIManager::setGameEventLisenter(UIGameListener* listener) {
    UIEventManager::get()->setGameListener(listener);
}

void UIManager::setUpdateCallback(UIUpdateCallback* callback) {
    m_updateCallback = callback;
}

void UIManager::registObjectTimer(unsigned int handle, unsigned short id, unsigned long time, bool loop) {
    UITimerManager::get()->registTimer(handle, id, time, loop);
}

void UIManager::releaseObjectTimer(unsigned int handle) {
    unsigned int timer = UITimerManager::get()->getTimerHandle(handle);
    if (timer != 0) {
        UITimerManager::get()->releaseTimer(timer);
    }
}

void UIManager::setDisp(unsigned short group, bool disp) {
    if (group < 8) {
        m_groups[group].disp(disp);
    }
}

bool UIManager::isLoading() const {
    return UIObjFactory::get()->isLoading();
}

void UIManager::reloadText() {
    UIObjectNumberPlugin::refreshMoneySeparetor();
    UITextManager::get()->reloadAll();
    for (int i = 0; i < 8; ++i) {
        m_groups[i].reloadText();
    }
}

bool UIManager::isTerminated() const {
    for (int i = 0; i < 8; ++i) {
        if (m_groups[i].hasObject()) {
            return false;
        }
    }
    return true;
}

}  // namespace ui
