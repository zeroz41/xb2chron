#include "classes/gf/GfMenuObjPartyForm3.h"
#include "classes/gf/GfMenuObjPartyForm3/BGListener.h"
#include "classes/gf/GfMenuObjPartyForm3/DriverSelectListener.h"
#include "classes/gf/GfMenuObjPartyForm3/MainListener.h"
#include "classes/gf/GfAllocator.h"
#include "classes/gf/GfGameCond.h"
#include "classes/gf/GfMenuCallContext.h"
#include "classes/gf/GfMenuDriverList.h"
#include "classes/gf/GfMenuReferenceNumber.h"
#include "classes/gf/GfWeapon.h"
#include "classes/ui/UIEventManager.h"
#include "gf/GfPartySelect.h"
#include "mm/mtl/FixedVector.h"
#include "ui/EventData.h"
#include "classes/gf/GfMenuFullScreen.h"
#include "classes/gf/GfMenuObjCommonText.h"
#include "classes/gf/GfMenuObjMainMenu2.h"
#include "classes/gf/GfMenuObjOperationInfo.h"
#include "classes/gf/GfMenuObjPartyStatus.h"
#include "classes/ui/UIObjectAcc.h"
#include "gf/GfMenuObjUtil.h"
#include "gf/GfMenuTypes.h"
#include "mm/mtl/Delegate.h"
#include "gf/GfGameUtil.h"
#ifdef XC2_SW2
#include "gf/FileStaticVec3.h"   // Switch 2: these units construct its two constants
#endif

namespace gf {

GfMenuObjPartyForm3::GfMenuObjPartyForm3(unsigned int handle)
    : GfMenuObject(handle),
      m_driverList(nullptr),
      m_openType(0),
      m_partyCount(0),
      m_standbyCount(0),
      m_select(0),
      m_moveIndex(-1),
      m_moving(false),
      m_seq(this),
      m_announceContext(nullptr),
      m_canRemoveAdd(true),
      pad_319(false) {
    for (unsigned long i = 0; i < 7; ++i) {
        m_numbers[i] = nullptr;
    }
}

GfMenuObjPartyForm3::~GfMenuObjPartyForm3() {
    for (mm::mtl::IntrusivePtr<GfMenuReferenceNumber>* it = m_numbers.begin(); it != m_numbers.end(); ++it) {
        *it = nullptr;
    }
    if (m_driverList != nullptr) {
        m_driverList->release();
        m_driverList = nullptr;
    }
    if (m_announceContext != nullptr) {
        m_announceContext->release();
        m_announceContext = nullptr;
    }
}

void GfMenuObjPartyForm3::registOpenParam(const OpenParam& openParam) {
    GfMenuTypes::Param param;
    param.m_halves.m_type = openParam.m_value;
    GfMenuFullScreen::registLayerParam(GfMenuObject::getMenuLayerID(0x24), param);
}

void GfMenuObjPartyForm3::initialize() {
    m_canRemoveAdd = !GfGameCond::isGameCond(0xA70);
    {
        GfMenuTypes::Param param;
        if (GfMenuObject::getFSLayerParam(m_fsLayer, param)) {
            m_openType = param.m_halves.m_type;
            GfMenuObject::removeFSLayerParam(m_fsLayer);
        }
    }
    ui::UIObjectAcc acc(m_handle);
    unsigned int main = acc.searchChild("LAY_main");
#line 181
    MainListener* mainListener = new (getAllocator(ALLOCATOR(0)), GF_NEW_FILE, GF_NEW_LINE, 8) MainListener(this);
    mainListener->addRef();
    ui::UIEventManager::get()->registObjectListener(main, mainListener);
    if (mainListener != nullptr) {
        mainListener->release();
    }
    GfMenuObject::attachExternalCall(0x62, main);
    unsigned int bg = acc.searchChild("LAY_bg");
#line 187
    BGListener* bgListener = new (getAllocator(ALLOCATOR(0)), GF_NEW_FILE, GF_NEW_LINE, 8) BGListener(this);
    bgListener->addRef();
    ui::UIEventManager::get()->registObjectListener(bg, bgListener);
    if (bgListener != nullptr) {
        bgListener->release();
    }
    unsigned int select = acc.searchChild("LAY_dr_select");
    DriverSelectListener* selectListener =
#line 191
        new (getAllocator(ALLOCATOR(0)), GF_NEW_FILE, GF_NEW_LINE, 8) DriverSelectListener(this);
    selectListener->addRef();
    ui::UIEventManager::get()->registObjectListener(select, selectListener);
    if (selectListener != nullptr) {
        selectListener->release();
    }
    m_driverList = GfMenuDriverList::create();
    m_partyCount = 0;
    m_standbyCount = 0;
    {
        mm::mtl::FixedVector<unsigned short, 32> list;
        GfPartySelect::getDriverList(list, GfPartySelect::LIST_TYPE(0), 0);
        m_partyCount = list.size();
        list.clear();
        GfPartySelect::getDriverList(list, GfPartySelect::LIST_TYPE(1), 0);
        m_standbyCount = list.size();
        GfMenuDriverList::PartySetup setup;
        setup.m_skipUnused = false;
        setup.m_convertDriver = false;
        setup.m_selectFlag = false;
        setup.m_type = 2;
        m_driverList->setupFromParty(setup);
    }
    if (m_driverList->getSize() == 1) {
        m_canRemoveAdd = false;
    }
    for (unsigned long i = 0; i < 7; ++i) {
        m_numbers[i] = GfMenuReferenceNumber::create();
        m_numbers[i]->m_value = 3;
    }
    GfMenuObject::disableInput(acc.searchChild("LAY_dr_select"));
    if (GfMenuObjUtil::isValidExpansion(3)) {
        ui::UIObjectAcc(m_handle, "LAY_guest@01").setDisp(GfGameUtil::isEnableIraSatahiko());
        ui::UIObjectAcc(m_handle, "LAY_guest@02").setDisp(GfGameUtil::isEnableIraMilto());
        if (!GfMenuObjUtil::getMenuCondition(0x2F)) {
            m_canRemoveAdd = false;
        }
    }
    GfMenuObject::initialize();
}

void GfMenuObjPartyForm3::finalize() {
    GfMenuObject::finalize();
}

void GfMenuObjPartyForm3::update(GF_MENU_UPDATE_INFO) {
    m_seq.update(GF_MENU_UPDATE_ARG);
    GfMenuObject::update(GF_MENU_UPDATE_ARG);
}

void GfMenuObjPartyForm3::MainListener::reciveEvent(const ui::EventData& event, unsigned int handle) {
    ui::UIObjectAcc acc(handle);
    ui::UIObjectAcc owner(m_owner->m_handle);
    switch (event.m_type) {
    case 1: {
        m_owner->m_seq.clear();
        if (m_owner->m_openType == 0) {
            GfMenuObjOperationInfo::add(owner.searchChild("LAY_dr_select"), 0, 0, 0);
            m_owner->refreshRemoveAddOperation(owner.searchChild("LAY_dr_select"), 0);
            acc.setDispChild(false, "LAY_index");
            GfMenuObjMainMenu2::setSubIndexText(4);
            GfMenuObjMainMenu2::cancelEnableMainMenu(false);
            GfMenuObjOperationInfo::setGuideText(0xB, 0);
        } else {
            GfMenuObjOperationInfo::open(owner.searchChild("LAY_dr_select"), 0, 0, 0);
            m_owner->refreshRemoveAddOperation(owner.searchChild("LAY_dr_select"), 0);
            m_owner->m_seq.addJob(&GfMenuObjPartyForm3::seqAnnounceChange);
            GfMenuObjOperationInfo::setGuideText(0xB, 2);
        }
        if (GfMenuObjUtil::isValidExpansion(3)) {
            GfMenuObjOperationInfo::setActionEnable(owner.searchChild("LAY_dr_select"), 10, m_owner->m_openType != 0);
            if (m_owner->m_openType != 0) {
                GfMenuObjMainMenu2::setSubIndexText(4);
                GfMenuObjOperationInfo::setGuideText(0xB, 0);
                GfMenuObjMainMenu2::lockCloseKey(true);
            }
        }
        GfMenuObject::hookCtrlEvent(handle, GfMenuObjUtil::setCommonFadeIn(handle, 1, 0));
        break;
    }
    case 2:
        if (m_owner->m_moving) {
            mm::mtl::FixedVector<unsigned short, 32> party;
            for (unsigned int i = 0; i < 3; i++) {
                party.push_back(i < m_owner->m_partyCount ? m_owner->m_driverList->getContents(i).m_driver : 0);
            }
            for (unsigned int i = m_owner->m_partyCount;
                 i < static_cast<unsigned int>(m_owner->m_driverList->getSize()); i++) {
                party.push_back(m_owner->m_driverList->getContents(i).m_driver);
            }
            GfMenuObjPartyStatus::memberChange(1, party[0]);
            GfMenuObjPartyStatus::memberChange(2, party[1]);
            GfMenuObjPartyStatus::memberChange(3, party[2]);
            GfMenuObjUtil::setupPartyDriver(party);
        }
        if (!GfMenuObjUtil::isValidExpansion(3) && m_owner->m_openType != 0) {
            GfMenuObjOperationInfo::close();
        } else {
            GfMenuObjOperationInfo::remove(owner.searchChild("LAY_dr_select"), 0, 0, 0);
        }
        GfMenuObject::hookCtrlEvent(handle, GfMenuObjUtil::setCommonFadeOut(handle, 2, 0));
        break;
    case 3:
        if (event.m_param0 == 2) {
            acc.setTerm();
        } else if (event.m_param0 == 1) {
            m_owner->m_seq.addJob(&GfMenuObjPartyForm3::seqWaitOpenEnd);
        }
        break;
    case 0x21:
        acc.setDisp(true);
        break;
    case 0x22:
        acc.setDisp(false);
        break;
    default:
        ui::UIObjectListener::reciveEvent(event, handle);
        break;
    }
}

void GfMenuObjPartyForm3::refreshRemoveAddOperation(unsigned int handle, int count) {
    if (m_moveIndex >= 0) {
        return;
    }
    unsigned int partyCount = m_partyCount;
    if (m_canRemoveAdd) {
        if (partyCount > static_cast<unsigned int>(count)) {
            if (partyCount <= 1) {
                GfMenuObjOperationInfo::setActionEnable(handle, 9, false);
            } else {
                GfMenuObjOperationInfo::setActionEnable(handle, 9, true);
                GfMenuObjOperationInfo::changeText(handle, 9, false);
            }
            return;
        }
    } else if (partyCount > static_cast<unsigned int>(count)) {
        GfMenuObjOperationInfo::setActionEnable(handle, 9, false);
        return;
    }
    if (partyCount >= 3) {
        GfMenuObjOperationInfo::setActionEnable(handle, 9, false);
    } else {
        GfMenuObjOperationInfo::setActionEnable(handle, 9, true);
        GfMenuObjOperationInfo::changeText(handle, 9, true);
    }
}

bool GfMenuObjPartyForm3::seqAnnounceChange(GF_MENU_SEQ_DELTA) {
    if (GfMenuObjUtil::isValidExpansion(3) && m_openType == 2) {
        return true;
    }
    if (m_announceContext != nullptr) {
        return m_announceContext->isTerm();
    }
    m_announceContext = GfMenuCallContext::create();
    GfMenuObjCommonText::open(m_announceContext, 13, 0);
    return false;
}

bool GfMenuObjPartyForm3::seqWaitOpenEnd(GF_MENU_SEQ_DELTA) {
    ui::UIObjectAcc acc(m_handle, "LAY_dr_select");
    GfMenuObject::enableInput(acc.m_handle);
    if (GfMenuObjUtil::isValidExpansion(3)) {
        GfMenuObjMainMenu2::setCloseKeyEnable(true);
    }
    return true;
}

void GfMenuObjPartyForm3::BGListener::reciveEvent(const ui::EventData& event, unsigned int handle) {
    ui::UIObjectAcc acc(handle);
    ui::UIObjectAcc owner(m_owner->m_handle);
    switch (event.m_type) {
    case 1:
        break;
    default:
        ui::UIObjectListener::reciveEvent(event, handle);
        break;
    }
}
}  // namespace gf

#ifdef XC2_SW2
template bool mm::mtl::Delegate<bool(float)>::memberFuncInvoker<gf::GfMenuObjPartyForm3>(const mm::mtl::Delegate<bool(float)>*, float);
#else
template bool mm::mtl::Delegate<bool()>::memberFuncInvoker<gf::GfMenuObjPartyForm3>(const mm::mtl::Delegate<bool()>*);
#endif

// instantiated for gf::GfMenuObjPartyForm3::DriverSelectListener::reciveEvent (not written yet)
template void ui::UIListInfo<gf::MenuDriverInfo>::swapContents(unsigned int, unsigned int);
template mm::mtl::Vector<gf::MenuDriverInfo>::iterator mm::mtl::Vector<gf::MenuDriverInfo>::insert(gf::MenuDriverInfo*, gf::MenuDriverInfo const&);

namespace gf {

}  // namespace gf
