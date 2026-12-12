#include "gf/GfMenuFlag.h"
#include "classes/gf/GfMenuFullScreen.h"
#include "classes/gf/GfMenuFullScreen.h"
#include "classes/gf/GfAllocator.h"
#include "classes/gf/GfManager.h"
#include "classes/gf/GfGameManager.h"
#include "classes/gf/GfMenuFade.h"
#include "classes/gf/GfMenuManager.h"
#include "classes/gf/GfMenuObjCommonText.h"
#include "classes/gf/GfMenuObjOperationInfo.h"
#include "classes/ui/UIInputManager.h"
#include "classes/ui/UIManager.h"
#include "ml/ScnRenderDrSysParmAcc.h"
#include "mm/Col4.h"
#include "ui/EventData.h"
#include "ui/UIUtil.h"
#include "classes/gf/GfGameFlag.h"
#include "gf/FileStaticVec3.h"   // Switch 2: these units construct its two constants

namespace gf {

namespace {
// the ui layer of each screen (getScreenLayerID's; 1.0.0's convScreenIDToLayerID reads it too)
// Proposed name, not the original's: the symbols leave it unnamed (lbl_7100C31560; Switch 2 adds a ninth screen)
const unsigned int s_screenLayerIDs[9] = {0, 9, 2, 4, 7, 11, 3, 26, 79};
}  // namespace

void GfMenuFlag::set1(int id, unsigned int value) {
    if (id < 100) {
        GfGameFlag::setLocal(1, id + 39474, value);
    }
}

unsigned int GfMenuFlag::get1(int id) {
    if (id < 100) {
        return GfGameFlag::getLocal(1, id + 39474);
    }
    return 0;
}

void GfMenuFlag::set4(int id, unsigned int value) {
    if (id < 100) {
        GfGameFlag::setLocal(4, id + 534, value);
    }
}

unsigned int GfMenuFlag::get4(int id) {
    if (id < 100) {
        return GfGameFlag::getLocal(4, id + 534);
    }
    return 0;
}

GfMenuFullScreen::~GfMenuFullScreen() {}

GfMenuFullScreen::GfMenuFullScreen(const GfSetupParam& param)
    : m_initialized(false), m_screen(0), m_nextScreen(0), m_layers(), m_pushHistory(true), m_switching(false),
      m_fadeInTime(0), m_fadeOutTime(0), m_inputBorder(0), m_enableEvent(true), m_fadeOut(true), m_fadeIn(true),
      m_nextLayer(0), m_waitFrames(0), m_sub(), m_inputSwitcher(8) {
    m_initialized = true;
}

void GfMenuFullScreen::build(const GfSetupParam& param) {
#line 89
    GfMenuFullScreen* screen = new (getAllocator(ALLOCATOR(1)), GF_NEW_FILE, GF_NEW_LINE, 8) GfMenuFullScreen(param);
    screen->initialize(param);
    screen->resetLayer(0);
    screen->resetLayer(1);
    screen->resetLayer(2);
    screen->resetLayer(3);
}

void GfMenuFullScreen::destroy() {
    GfMenuFullScreen* screen = get();
    screen->finalize();
    delete screen;
}

bool GfMenuFullScreen::isInitialized() {
    return get()->m_initialized;
}

void GfMenuFullScreen::postUpdate(const fw::UpdateInfo& info) {
    GfMenuFullScreen* screen = get();
    if (screen != nullptr && screen->m_initialized) {
        if (screen->m_switchSeq.isValid()) {
            screen->m_switchSeq();
        }
        if (screen->m_subSeq.isValid()) {
            screen->m_subSeq();
        }
    }
}

// reciveUIEvent is not here yet (the closest candidate is a few words off)

void GfMenuFullScreen::close(bool fadeOut, bool fadeIn) {
    GfMenuFullScreen* screen = get();
    if (isDisp()) {
        screen->m_nextScreen = 0;
        screen->m_switchSeq.set(screen, &GfMenuFullScreen::switchLayerStart);
        GfMenuObjCommonText::close();
        screen->m_fadeOut = fadeOut;
        screen->m_fadeIn = fadeIn;
    }
}

void GfMenuFullScreen::switchLayerStart() {
    ui::UIInputManager* input = ui::UIInputManager::get();
    if (input != nullptr) {
        input->m_minimumLayerHandle = ui::UIUtil::getGroupPriority(4);
    }
    for (int i = 0; i < 4; ++i) {
        if (m_layers[i].m_id != 0) {
            ui::UIManager::get()->terminateLayer(m_layers[i].m_id, false);
        }
    }
    if (m_fadeOut) {
        if (m_fadeOutTime == 0) {
            GfMenuFade::setFade(2, GfGameManager::isGameTypeIra() ? 15 : 5, mm::Col4::black);
        } else {
            GfMenuFade::setFade(2, m_fadeOutTime, mm::Col4::black);
            m_fadeOutTime = 0;
        }
    }
    m_fadeOut = true;
    m_switchSeq.set(this, &GfMenuFullScreen::switchLayerWaitFadeOut);
}

// subLayerStart is not here yet (the closest candidate is a few words off)

// open is not here yet (the closest candidate is a few words off)

bool GfMenuFullScreen::isOpen() {
    GfMenuFullScreen* screen = get();
    if (screen == nullptr || !screen->m_initialized) {
        return false;
    }
    if (screen->m_nextLayer != 0) {
        return true;
    }
    return screen->m_screen != 0;
}

bool GfMenuFullScreen::isSwitching() {
    GfMenuFullScreen* screen = get();
    if (screen == nullptr) {
        return false;
    }
    if (!screen->m_initialized) {
        return false;
    }
    return screen->m_switching;
}

unsigned int GfMenuFullScreen::getScreenLayerID(unsigned int screen) {
    if (screen > 8) {
        return 0;
    }
    return s_screenLayerIDs[screen];
}

bool GfMenuFullScreen::setInputObject(unsigned int index, unsigned int handle) {
    GfMenuFullScreen* screen = get();
    if (screen != nullptr) {
        return screen->m_inputSwitcher.setInputObject(index, handle);
    }
    return false;
}

unsigned int GfMenuFullScreen::getInputObject(unsigned int index) {
    GfMenuFullScreen* screen = get();
    if (screen != nullptr) {
        return screen->m_inputSwitcher.getInputObject(index);
    }
    return 0;
}

void GfMenuFullScreen::enableInput(unsigned int index) {
    GfMenuFullScreen* screen = get();
    if (screen != nullptr) {
        screen->m_inputSwitcher.enable(index);
    }
}

void GfMenuFullScreen::disableInput() {
    GfMenuFullScreen* screen = get();
    if (screen != nullptr) {
        screen->m_inputSwitcher.disable();
    }
}

void GfMenuFullScreen::registLayerParam(unsigned int layer, const GfMenuTypes::Param& param) {
    GfMenuFullScreen* screen = get();
    if (screen != nullptr) {
        for (LayerParam* it = screen->m_layerParams.begin(); it != screen->m_layerParams.end(); ++it) {
            if (it->m_layer == layer) {
                it->m_param = param;
                return;
            }
        }
        if (screen->m_layerParams.size() != screen->m_layerParams.capacity()) {
            LayerParam entry = {layer, param};
            screen->m_layerParams.push_back(entry);
        }
    }
}

// getLayerParam is not here yet (the closest candidate is a few words off)

// removeLayerParam is not here yet (the closest candidate is a few words off)

void GfMenuFullScreen::removeLayerParam(unsigned int layer) {
    if (layer != 0) {
        GfMenuFullScreen* screen = get();
        if (screen != nullptr) {
            for (LayerParam* it = screen->m_layerParams.begin(); it != screen->m_layerParams.end(); ++it) {
                if (it->m_layer == layer) {
                    screen->m_layerParams.erase(it);
                    return;
                }
            }
        }
    }
}

void GfMenuFullScreen::registLayerObject(unsigned int layer, unsigned int handle) {
    if (layer != 0) {
        GfMenuFullScreen* screen = get();
        if (screen != nullptr) {
            for (int i = 0; i < 4; ++i) {
                if (screen->m_layers[i].m_id == layer) {
                    screen->m_layers[i].m_object = handle;
                    return;
                }
            }
        }
    }
}

void GfMenuFullScreen::setShadowLayer(unsigned int layer, bool shadow) {
    if (layer != 0) {
        GfMenuFullScreen* screen = get();
        if (screen != nullptr) {
            for (int i = 0; i < 4; ++i) {
                if (screen->m_layers[i].m_id == layer) {
                    screen->m_layers[i].m_shadow = shadow;
                    return;
                }
            }
        }
    }
}

// getLayerGroup is not here yet (the closest candidate is a few words off)

void GfMenuFullScreen::switchLayerWaitFadeOut() {
    if (GfMenuManager::isFading()) {
        return;
    }
    ml::ScnRenderDrSysParmAcc acc;
    if (m_nextScreen == 0) {
        acc.setViewRenderSkip(0, false);
    } else if (GfManager::isExecModeScenarioGame()) {
        acc.setViewRenderSkip(0, true);
    }
    for (int i = 0; i < 4; ++i) {
        if (m_layers[i].m_id != 0) {
            ui::UIManager::get()->releaseLayer(m_layers[i].m_id);
        }
    }
    m_switchSeq.set(this, &GfMenuFullScreen::switchLayerWaitRelease);
    m_inputSwitcher.clearInputObject();
}

void GfMenuFullScreen::switchLayerWaitRelease() {
    for (int i = 0; i < 4; ++i) {
        if (m_layers[i].m_id != 0) {
            return;
        }
    }
    m_switchSeq.set(this, &GfMenuFullScreen::switchLayerOpenScreen);
}

void GfMenuFullScreen::switchLayerOpenScreen() {
    if (m_nextScreen == 0) {
        GfMenuObjOperationInfo::close();
        GfMenuObjCommonText::close();
        resetLayer(0);
        resetLayer(1);
        resetLayer(2);
        resetLayer(3);
        m_layerParams.clear();
    } else {
        unsigned short id = m_nextLayer;
        if (id != 0) {
            ui::UIManager::get()->createLayer(id);
            m_layers[0].m_id = id;
        }
    }
    m_waitFrames = 2;
    m_switchSeq.set(this, &GfMenuFullScreen::switchLayerWaitScreen);
}

void GfMenuFullScreen::switchLayerWaitScreen() {
    if (ui::UIManager::get()->isLoading()) {
        return;
    }
    if (--m_waitFrames != 0) {
        return;
    }
    if (m_fadeIn) {
        unsigned int time = m_fadeInTime;
        if (time == 0) {
            time = GfGameManager::isGameTypeIra() ? 15 : 5;
        }
        GfMenuFade::setFade(2, time, mm::Col4(0.0f, 0.0f, 0.0f, 0.0f));
    }
    m_fadeIn = true;
    if (m_nextScreen != 0) {
        m_switchSeq.set(this, &GfMenuFullScreen::switchLayerWaitFadeIn);
    } else {
        m_screen = m_nextScreen;
        m_nextScreen = 0;
        m_nextLayer = 0;
        m_switchSeq.m_invoker = nullptr;
        ui::UIInputManager* input = ui::UIInputManager::get();
        if (input != nullptr) {
            input->m_minimumLayerHandle = 0;
        }
        bool idle = !m_switchSeq.isValid() && !m_subSeq.isValid();
        if (idle) {
            m_switching = false;
        }
        m_pushHistory = true;
    }
}

void GfMenuFullScreen::switchLayerWaitFadeIn() {
    if (GfMenuManager::isFading()) {
        return;
    }
    m_screen = m_nextScreen;
    m_nextScreen = 0;
    m_nextLayer = 0;
    m_switchSeq.m_invoker = nullptr;
    ui::UIInputManager* input = ui::UIInputManager::get();
    if (input != nullptr) {
        if (m_inputBorder == 0) {
            input->m_minimumLayerHandle = ui::UIUtil::getGroupPriority(3);
        } else {
            input->m_minimumLayerHandle = m_inputBorder;
            m_inputBorder = 0;
        }
    }
    if (!m_switchSeq.isValid() && !m_subSeq.isValid()) {
        m_switching = false;
    }
    m_pushHistory = true;
}

void GfMenuFullScreen::subLayerWaitRelease() {
    for (unsigned short i = m_sub.m_group; i < 4; ++i) {
        if (m_layers[i].m_id != 0) {
            return;
        }
    }
    m_subSeq.set(this, &GfMenuFullScreen::subLayerCreate);
}

void GfMenuFullScreen::subLayerCreate() {
    unsigned int layer = m_sub.m_layer;
    unsigned short group = m_sub.m_group;
    if (layer != 0) {
        unsigned short id = layer;
        if (id != 0 && group <= 4) {
            Layer& info = m_layers[group];
            ui::UIManager::get()->createLayer(id);
            info.m_id = id;
        }
    } else {
        resetLayer(group);
    }
    m_subSeq.set(this, &GfMenuFullScreen::subLayerWaitOpen);
}

void GfMenuFullScreen::subLayerWaitOpen() {
    if (ui::UIManager::get()->isLoading()) {
        return;
    }
    if (m_sub.m_layer == 0) {
        unsigned long group = m_sub.m_group;
        if (group != 0) {
            unsigned int index = group - 1;
            unsigned int object = m_layers[index].m_object;
            if (object != 0) {
                ui::EventData event;
                event.m_type = 0x43;
                event.m_param0 = group;
                ui::UIManager::get()->requestObjectEvent(object, event, 0.0f);
            }
        }
    }
    m_subSeq.m_invoker = nullptr;
    m_sub.m_layer = 0;
    m_sub.m_group = 0;
    ui::UIInputManager* input = ui::UIInputManager::get();
    if (input != nullptr) {
        if (m_inputBorder == 0) {
            input->m_minimumLayerHandle = ui::UIUtil::getGroupPriority(3);
        } else {
            input->m_minimumLayerHandle = m_inputBorder;
            m_inputBorder = 0;
        }
    }
    if (!m_switchSeq.isValid() && !m_subSeq.isValid()) {
        m_switching = false;
    }
    m_pushHistory = true;
}

}  // namespace gf
