#include "classes/gf/unit_71003FF6F0.h"
#include "classes/gf/GfAllocator.h"
#include "classes/gf/GfMenuCallContext.h"
#include "classes/gf/GfMenuObjMainMenu2.h"
#include "classes/gf/GfMenuObjOperationInfo.h"
#include "classes/gf/GfMenuObject.h"
#include "classes/ui/UIEventManager.h"
#include "classes/ui/UIManager.h"
#include "classes/ui/UIObjectAcc.h"
#include "classes/ui/UIObjectNumberPlugin.h"
#include "gf/GfMenuObjUtil.h"
#include "gf/GfMenuSequence.h"
#include "ui/EventData.h"
#include "gf/FileStaticVec3.h"   // Switch 2: these units construct its two constants

namespace gf {

GfMenuObjMnu320Amiibo::GfMenuObjMnu320Amiibo(unsigned int handle)
    : GfMenuObject(handle), m_seq(this), m_callContext(nullptr), m_readNumber(nullptr), m_readGauge(nullptr),
      m_reward(), m_readTime(0.0f), m_amiiboContext(nullptr) {}

GfMenuObjMnu320Amiibo::~GfMenuObjMnu320Amiibo() {
    if (m_callContext != nullptr) {
        m_callContext->release();
        m_callContext = nullptr;
    }
    if (m_amiiboContext != nullptr) {
        m_amiiboContext->release();
        m_amiiboContext = nullptr;
    }
}

void GfMenuObjMnu320Amiibo::initialize() {
    ui::UIObjectAcc acc(m_handle);
    unsigned int main = acc.searchChild("LAY_main");
    MainListener* mainListener = new (getAllocator(ALLOCATOR(0)), GF_NEW_FILE, GF_NEW_LINE, 8) MainListener(this);
    mainListener->addRef();
    ui::UIEventManager::get()->registObjectListener(main, mainListener);
    if (mainListener != nullptr) {
        mainListener->release();
    }
    ReadListener* readListener = new (getAllocator(ALLOCATOR(0)), GF_NEW_FILE, GF_NEW_LINE, 8) ReadListener(this);
    readListener->addRef();
    ui::UIEventManager::get()->registObjectListener(acc.searchChild("LAY_read"), readListener);
    if (readListener != nullptr) {
        readListener->release();
    }
    GfMenuObject::attachExternalCall(0x99, main);
    m_callContext = GfMenuCallContext::create();
    m_amiiboContext = GfMenuCallContext::create();
    m_readNumber = ui::UIObjectNumberPlugin::create(acc.searchChild("TXT_read_num"));
    if (m_readNumber != nullptr) {
        m_readNumber->setMin(0);
        m_readNumber->setMax(100);
    }
    ui::UIObjectAcc gauge(acc.searchChild("IMG_read_gauge"));
    if (gauge.m_object != nullptr) {
        m_readGauge = ui::UIObjectNumberPlugin::create(gauge.m_handle);
        if (m_readGauge != nullptr) {
            m_readGauge->setMin(0);
            m_readGauge->setMax(100);
        }
        gauge.setExtType(1);
    }
    ui::UIObjectAcc arrow(acc.searchChild("IMG_arrow"));
    if (arrow.m_object != nullptr) {
        arrow.startAnimation("wait_loop", false);
    }
    GfMenuObject::initialize();
}

void GfMenuObjMnu320Amiibo::finalize() {
    GfMenuObject::finalize();
}

void GfMenuObjMnu320Amiibo::update(const fw::UpdateInfo& info) {
    m_seq.update(info);
    GfMenuObject::update(info);
}

bool GfMenuObjMnu320Amiibo::fn_71003FFE70(float deltaTime) {
    if (m_callContext == nullptr || m_callContext->isActive()) {
        return false;
    }
    if (!m_callContext->isTerm()) {
        return false;
    }
    ui::UIObjectAcc acc(m_handle, "LAY_main");
    sendEvent(acc.m_handle, 0x101, 0);
    return true;
}

void GfMenuObjMnu320Amiibo::ReadListener::reciveEvent(ui::EventData const& event, unsigned int handle) {
    ui::UIObjectAcc acc(handle);
    switch (event.m_type) {
    case 3:
        if (event.m_param0 == 3) {
            m_owner->m_seq.clear();
            m_owner->m_seq.addJob(&GfMenuObjMnu320Amiibo::fn_71004000C0);
        } else if (event.m_param0 == 4) {
            m_owner->m_seq.clear();
            m_owner->m_seq.addJob(&GfMenuObjMnu320Amiibo::fn_7100400200);
            m_owner->m_seq.addJob(&GfMenuObjMnu320Amiibo::fn_7100400360);
            m_owner->m_seq.addJob(&GfMenuObjMnu320Amiibo::fn_71004003D0);
            m_owner->m_seq.addJob(&GfMenuObjMnu320Amiibo::fn_7100400420);
        }
        break;
    default:
        UIObjectListener::reciveEvent(event, handle);
        break;
    }
}

bool GfMenuObjMnu320Amiibo::fn_7100400420(float deltaTime) {
    if (m_amiiboContext != nullptr && m_amiiboContext->isActive()) {
        return false;
    }
    ui::UIObjectAcc acc(m_handle, "LAY_main");
    sendEvent(acc.m_handle, 0x101, 0);
    return true;
}

}  // namespace gf
