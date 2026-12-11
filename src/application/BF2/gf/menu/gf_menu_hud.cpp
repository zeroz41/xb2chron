#include "classes/gf/GfMenuHUD.h"
#include "classes/gf/GfAllocator.h"
#include "classes/gf/GfGameManager.h"
#include "classes/gf/GfMenuAdapterManager.h"
#include "classes/ui/UIManager.h"
#include "plugin/Bdat.h"
#include "ui/UIUtil.h"

namespace gf {

GfMenuHUD::GfMenuHUD(const GfSetupParam& param) : m_initialized(false), m_sceneId(0), m_nextSceneId(0), m_layerType(0) {
    initialize(param);
}

void GfMenuHUD::initialize(const GfSetupParam& param) {
    m_initialized = true;
    finalize();
    if (ui::UIUtil::isEnableExpType(3) && GfGameManager::isGameTypeIra()) {
        m_layerType = 3;
    }
    m_system.set(this, &GfMenuHUD::systemStart);
    unsigned char* fp = ui::UIUtil::getLayerBdat(m_layerType);
    if (fp != nullptr) {
        for (int i = 0; i < Bdat::getIdCount(fp); i++) {
            int id = Bdat::getIdTop(fp) + i;
            unsigned char group = Bdat::getVal(fp, "group", id);
            if (group < 3 || group == 4) {
                ui::UIManager::sys()->createLayer(id);
            }
        }
    }
    if (m_layerType == 0 && ui::UIUtil::isEnableExpType(1)) {
        addExpansionLayer(1);
    }
}

GfMenuHUD::~GfMenuHUD() {}

void GfMenuHUD::build(const GfSetupParam& param) {
#line 75
    new (getAllocator(ALLOCATOR(1)), GF_NEW_FILE, GF_NEW_LINE, 8) GfMenuHUD(param);
}

void GfMenuHUD::destroy() {
    GfMenuHUD* hud = get();
    hud->finalize();
    delete hud;
}

bool GfMenuHUD::isInitialized() {
    return get()->m_initialized;
}

void GfMenuHUD::postUpdate(const fw::UpdateInfo& info) {
    GfMenuHUD* hud = get();
    if (hud != nullptr && hud->m_initialized) {
        if (hud->m_system.isValid()) {
            hud->m_system();
        }
        if (hud->m_scene.isValid()) {
            hud->m_scene();
        }
    }
}

void GfMenuHUD::reciveUIEvent(const ui::EventData& event, unsigned int handle) {}

void GfMenuHUD::systemStart() {
    m_system.set(this, &GfMenuHUD::systemWait);
}

void GfMenuHUD::addExpansionLayer(unsigned int type) {
    unsigned char* fp = ui::UIUtil::getLayerBdat(type);
    if (fp == nullptr) {
        return;
    }
    GfMenuAdapterManager::cleanup();
    for (int i = 0; i < Bdat::getIdCount(fp); i++) {
        int id = Bdat::getIdTop(fp) + i;
        unsigned char group = Bdat::getVal(fp, "group", id);
        if (group < 3 || group == 4) {
            ui::UIManager::sys()->createLayerEx(fp, id, true);
        }
    }
}

void GfMenuHUD::systemWait() {
    m_system.set(this, &GfMenuHUD::systemUpdate);
}

void GfMenuHUD::systemUpdate() {}

void GfMenuHUD::systemSwitchExpLayer() {
    for (WaitObject* it = m_waitObjects.begin(); it != m_waitObjects.end(); ++it) {
        if (ui::UIManager::sys()->searchObject(it->m_name, it->m_group) != 0) {
            return;
        }
    }
    m_waitObjects.clear();
    addExpansionLayer(m_layerType);
    m_system.set(this, &GfMenuHUD::systemUpdate);
}

void GfMenuHUD::switchExpansionLayer(unsigned int type) {
    GfMenuHUD* hud = get();
    if (hud->m_layerType == type || !ui::UIUtil::isEnableExpType(type)) {
        return;
    }
    unsigned char* oldFp = ui::UIUtil::getLayerBdat(hud->m_layerType);
    if (oldFp == nullptr) {
        return;
    }
    unsigned char* newFp = ui::UIUtil::getLayerBdat(type);
    if (newFp == nullptr) {
        return;
    }
    hud->m_waitObjects.clear();
    // the old layers' objects
    for (int i = 0; i < Bdat::getIdCount(oldFp); i++) {
        int id = Bdat::getIdTop(oldFp) + i;
        unsigned char group = Bdat::getVal(oldFp, "group", id);
        if (group < 3 || group == 4) {
            // the columns after "group" come in pairs: a sheet's object and its priority
            int sheets = (Bdat::getMemberSize(oldFp) - 1) / 2;
            mm::mtl::FixStr<32> column;
            for (int sheet = 0; sheet < sheets; sheet++) {
                column.format("sheet%02d", sheet + 1);
                if (Bdat::getMember(oldFp, column.m_str) == nullptr) {
                    continue;
                }
                const char* name = reinterpret_cast<const char*>(Bdat::getVal(oldFp, column.m_str, id));
                if (name != nullptr && *name != '\0') {
                    WaitObject object = {name, group};
                    hud->m_waitObjects.push_back(object);
                }
            }
        }
    }
    // the new layers' objects
    mm::mtl::FixedVector<WaitObject, 128> newObjects;
    for (int i = 0; i < Bdat::getIdCount(newFp); i++) {
        int id = Bdat::getIdTop(newFp) + i;
        unsigned char group = Bdat::getVal(newFp, "group", id);
        if (group < 3 || group == 4) {
            // the columns after "group" come in pairs: a sheet's object and its priority
            int sheets = (Bdat::getMemberSize(newFp) - 1) / 2;
            mm::mtl::FixStr<32> column;
            for (int sheet = 0; sheet < sheets; sheet++) {
                column.format("sheet%02d", sheet + 1);
                if (Bdat::getMember(newFp, column.m_str) == nullptr) {
                    continue;
                }
                const char* name = reinterpret_cast<const char*>(Bdat::getVal(newFp, column.m_str, id));
                if (name != nullptr && *name != '\0') {
                    WaitObject object = {name, group};
                    newObjects.push_back(object);
                }
            }
        }
    }
    // the old layers' objects the new layers keep stay up, unless the UI cannot replace them
    for (WaitObject* it = hud->m_waitObjects.begin(); it != hud->m_waitObjects.end();) {
        bool erased = false;
        for (WaitObject* other = newObjects.begin(); other != newObjects.end(); ++other) {
            if (strcmp(it->m_name, other->m_name) == 0 && !ui::UIUtil::canUIOReplace(it->m_name)) {
                it = hud->m_waitObjects.erase(it);
                erased = true;
                break;
            }
        }
        if (!erased) {
            ++it;
        }
    }
    for (WaitObject* it = hud->m_waitObjects.begin(); it != hud->m_waitObjects.end(); ++it) {
        ui::UIManager::sys()->terminateObject(it->m_name, it->m_group, true);
    }
    if (hud->m_waitObjects.empty()) {
        addExpansionLayer(type);
    } else {
        hud->m_system.set(hud, &GfMenuHUD::systemSwitchExpLayer);
    }
    hud->m_layerType = type;
}

}  // namespace gf
