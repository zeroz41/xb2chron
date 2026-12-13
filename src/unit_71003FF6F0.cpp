#include "classes/gf/unit_71003FF6F0.h"
#include "classes/gf/GfAllocator.h"
#include "classes/gf/GfMenuCallContext.h"
#include "classes/gf/GfMenuItemList.h"
#include "classes/gf/GfMenuObjCommonText.h"
#include "classes/gf/GfMenuObjMainMenu2.h"
#include "classes/gf/GfMenuObjOperationInfo.h"
#include "classes/gf/GfMenuObject.h"
#include "classes/gf/GfMenuObjQuestReward.h"
#include "classes/gf/GfWeapon.h"
#include "classes/gf/SCOM_ADD_ETHER.h"
#include "classes/gf/SCOM_ADD_ITEM.h"
#include "classes/ui/UIEventManager.h"
#include "classes/ui/UIManager.h"
#include "classes/ui/UIObjectAcc.h"
#include "classes/ui/UIObjectNumberPlugin.h"
#include "classes/ui/UITagParser.h"
#include "gf/GfMenuObjUtil.h"
#include "gf/GfMenuSequence.h"
#include "ui/EventData.h"
#include "ui/UIStr.h"
#include "plugin/Bdat.h"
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

void GfMenuObjMnu320Amiibo::MainListener::reciveEvent(ui::EventData const& event, unsigned int handle) {
    ui::UIObjectAcc acc(handle);
    switch (event.m_type) {
    case 1: {
        GfMenuObjOperationInfo::add(handle, 0, 0, 0);
        GfMenuObjMainMenu2::setSubIndexText(0x20);
        GfMenuObjOperationInfo::setGuideText(0x4A, 0);
        setFadeIn(handle, 1);
        break;
    }
    case 3:
        if (event.m_param0 == 1) {
            m_owner->startRead();
        } else if (event.m_param0 == 2) {
            GfMenuObject::returnFSSubLayer(m_owner);
        }
        break;
    case 8:
        if (event.m_paramShort[2] == 2) {
            m_owner->m_seq.clear();
            GfMenuObjUtil::playSECommonFromInput(event.m_param1);
            sendEvent(handle, 0x22, 0);
        }
        break;
    case 0x22: {
        if (m_owner->m_callContext != nullptr && m_owner->m_callContext->isActive()) {
            break;
        }
        GfMenuObjOperationInfo::remove(handle, 0, 0, 0);
        GfMenuObjMainMenu2::setCloseKeyEnable(false);
        setFadeOut(handle, 2);
        break;
    }
    case 0x101:
        GfMenuObjMainMenu2::setCloseKeyEnable(true);
        GfMenuObject::enableInput(handle);
        m_owner->startRead();
        break;
    case 0x102:
        m_owner->m_seq.clear();
        m_owner->m_seq.addJob(&GfMenuObjMnu320Amiibo::fn_71003FFE70);
        // fall through: the base listener sees the close too
    default:
        UIObjectListener::reciveEvent(event, handle);
        break;
    }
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

bool GfMenuObjMnu320Amiibo::fn_71004000C0(float deltaTime) {
    float time = m_readTime += deltaTime;
    float rate = time;
    if (time > 1.0f) {
        ui::UIObjectAcc acc(m_handle, "LAY_main");
        setFadeOut(acc.searchChild("LAY_read"), 4);
        rate = 1.0f;
    }
    int number = rate * 100.0f;
    if (m_readNumber != nullptr) {
        m_readNumber->setNumber(number);
    }
    if (m_readGauge != nullptr) {
        m_readGauge->setNumber(number);
    }
    return time > 1.0f;
}

bool GfMenuObjMnu320Amiibo::fn_7100400200(float deltaTime) {
    bool found = fn_71004006E0(m_reward);
    if (found) {
        switch (m_reward.m_kind) {
        case 1:
            fn_7100400A10(0x758, m_reward.m_values[0]);
            break;
        case 2:
            fn_7100400A10(0x759, m_reward.m_values[1]);
            break;
        case 3:
            fn_7100400A10(0x75A, m_reward.m_values[2]);
            break;
        case 4:
            fn_7100400A10(0x75B, m_reward.m_values[3]);
            break;
        case 5: {
            ui::UIListInfoBase::SetupParam param;
            GfMenuItemList items;
            items.setup(getAllocator(ALLOCATOR(0)), param);
            MenuItemInfo info;
            for (LotItem item : m_reward.m_items) {
                info.m_type = GfDataItem::getItemType(item.m_item);
                info.m_id = item.m_item;
                info.m_count = item.m_num;
                items.addItem(info, false);
            }
            GfMenuObjCommonText::openGetItem(m_callContext, &items);
            break;
        }
        }
    }
    return found;
}

bool GfMenuObjMnu320Amiibo::fn_7100400360(float deltaTime) {
    if (m_callContext == nullptr || m_callContext->isActive()) {
        return false;
    }
    if (!m_callContext->isTerm()) {
        return false;
    }
    fn_7100400AE0(m_reward);
    return true;
}

bool GfMenuObjMnu320Amiibo::fn_71004003D0(float deltaTime) {
    if (!GfMenuObjUtil::fn_710052F7D0()) {
        int special = util::fn_7100660380();
        if (special == 2 || special == 3) {
            SCOM_ADD_ITEM::create(0x6273, 1);
            GfMenuObjSpecialAmiibo::fn_710050B540(m_amiiboContext);
        }
    }
    return true;
}

bool GfMenuObjMnu320Amiibo::fn_7100400420(float deltaTime) {
    if (m_amiiboContext != nullptr && m_amiiboContext->isActive()) {
        return false;
    }
    ui::UIObjectAcc acc(m_handle, "LAY_main");
    sendEvent(acc.m_handle, 0x101, 0);
    return true;
}

inline void GfMenuObjMnu320Amiibo::showError(unsigned int error) {
    m_seq.clear();
    GfMenuObjCommonText::openError(m_callContext, error, 0);
    ui::UIObjectAcc acc(m_handle, "LAY_main");
    sendEvent(acc.m_handle, 0x102, 0);
}

bool GfMenuObjMnu320Amiibo::fn_71004004C0(float deltaTime) {
    int state = util::fn_71006602D0();
    if (state != 0) {
        if (state == 2) {
            m_readTime = 0.0f;
            if (m_readNumber != nullptr) {
                m_readNumber->setNumber(0);
            }
            if (m_readGauge != nullptr) {
                m_readGauge->setNumber(0);
            }
            util::fn_7100660340();
            ui::UIObjectAcc acc(m_handle, "LAY_main");
            GfMenuObject::disableInput(acc.m_handle);
            GfMenuObjMainMenu2::setCloseKeyEnable(false);
            setFadeIn(acc.searchChild("LAY_read"), 3);
            GfMenuObjUtil::playSE(0x3A);
        } else if (state == 1) {
            int reason = util::fn_7100660B90();
            // why: the original tests the reason as the negation of "neither 3 nor 4" (cmn #2; b.hs); == 3 || == 4
            // compiles to sub #3; cmp #1
            if (!(reason != 3 && reason != 4)) {
                ui::UIObjectAcc acc(m_handle);
                sendEvent(acc.searchChild("LAY_main"), 0x22, 0);
            } else {
                if (!util::fn_7100660C20()) {
                    showError(0x1A);
                    util::fn_7100660340();
                } else {
                    util::fn_7100660340();
                    ui::UIObjectAcc acc(m_handle, "LAY_main");
                    sendEvent(acc.m_handle, 0x101, 0);
                }
            }
        }
    }
    return state != 0;
}

void GfMenuObjMnu320Amiibo::fn_7100400A10(unsigned int message, int value) {
    unsigned char* fp = Bdat::getFP("menu_ms");
    if (fp == nullptr) {
        return;
    }
    const char* name = reinterpret_cast<const char*>(Bdat::getVal(fp, "name", message));
    if (name == nullptr || name[0] == '\0') {
        return;
    }
    ui::UITagParser::get()->parse(name);
    const char* format = ui::UITagParser::get()->getResult();
    if (format == nullptr) {
        return;
    }
    mm::mtl::FixStr<64> text;
    text.format(format, value);
    ui::UIStr str;
    str.setupAllocated(text.m_str);
    GfMenuObjCommonText::fn_710045DCE0(m_callContext, str);
}

void GfMenuObjMnu320Amiibo::fn_7100400AE0(const Reward& reward) {
    switch (reward.m_kind) {
    case 1:
        fn_710033CC60(reward.m_values[0]);
        break;
    case 2:
        fn_710033DA40(reward.m_values[1]);
        break;
    case 3:
        fn_710033DDC0(reward.m_values[2]);
        break;
    case 4:
        SCOM_ADD_ETHER::create(reward.m_values[3]);
        break;
    case 5:
        for (const LotItem& item : reward.m_items) {
            SCOM_ADD_ITEM::create(item.m_item, item.m_num);
        }
        break;
    }
}

}  // namespace gf
