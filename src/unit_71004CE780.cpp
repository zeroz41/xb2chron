#include "classes/gf/unit_71004CE780.h"
#include "classes/gf/GfMenuObjMainMenu2.h"
#include "classes/ui/UIManager.h"
#include "classes/gf/GfMenuObjMercenaryRoot.h"
#include "classes/gf/GfMenuObjOperationInfo.h"
#include "classes/gf/GfMenuObjQuestReward.h"
#include "classes/gf/GfMenuBladeList.h"
#include "classes/gf/GfMenuItemList.h"
#include "classes/gf/GfMenuCallContext.h"
#include "classes/gf/GfMenuFullScreen.h"
#include "classes/gf/GfGameMercenaries.h"
#include "classes/gf/GfMenuManager.h"
#include "classes/gf/GfMenuObjCommonText.h"
#include "classes/gf/GfMenuReference.h"
#include "classes/gf/GfMenuIDList.h"
#include "classes/gf/GfMenuAdapterManager.h"
#include "classes/gf/GfMenuGameAdapter.h"
#include "classes/gf/GfMenuMercenariesAdapter.h"
#include "classes/gf/GfMenuMissionAdapter.h"
#include "classes/gf/GfMenuZoneAdapter.h"
#include "classes/gf/GfGameManager.h"
#include "classes/gf/GfMenuReferenceNumber.h"
#include "classes/gf/GfMenuReferenceQuest.h"
#include "classes/ui/UICtrlRevolveSelect.h"
#include "classes/ui/UISelectObjList.h"
#include "classes/ui/UIObjectAcc.h"
#include "classes/ui/UIEventManager.h"
#include "classes/ui/UICtrlObject.h"
#include "gf/GfDataMercenaries.h"
#include "gf/GfMenuObjUtil.h"
#include "gf/GfMenuTypes.h"
#include "mm/mtl/FixStr.h"
#include "mm/mtl/FixedVector.h"
#include "ui/EventData.h"
#include "gf/FileStaticVec3.h"   // Switch 2: these units construct its two constants

namespace gf {

GfMenuObjMnu308MercenaryPlusTop::GfMenuObjMnu308MercenaryPlusTop(unsigned int handle)
    : GfMenuObject(handle), m_zoneList(nullptr), m_missionList(nullptr), m_bladeList(nullptr), m_bladeList2(nullptr), m_zoneSelect(nullptr), m_zoneRevolve(nullptr),
      m_revolveStep(1.0f), m_flagIcons(nullptr), m_noticeIcons(nullptr), m_missionSelect(nullptr), m_reserved(), m_zoneNumber(),
      m_rewardNumber(), m_quest(), m_callContext(nullptr), m_seq(this), m_jobStarted(false), m_exitHandle(0),
      m_callContext2(nullptr), m_canClose(true), m_formOpened(false), m_mapJumped(false), m_rewardItems(), m_bladeList3() {
    m_zoneNumber = GfMenuReferenceNumber::create();
    m_rewardNumber = GfMenuReferenceNumber::create();
    m_quest = GfMenuReferenceQuest::create();
    m_callContext = GfMenuCallContext::create();
    m_callContext2 = GfMenuCallContext::create();
}

GfMenuObjMnu308MercenaryPlusTop::~GfMenuObjMnu308MercenaryPlusTop() {
    if (m_callContext2 != nullptr) {
        m_callContext2->release();
        m_callContext2 = nullptr;
    }
    if (m_callContext != nullptr) {
        m_callContext->release();
        m_callContext = nullptr;
    }
    m_quest = nullptr;
    m_rewardNumber = nullptr;
    m_zoneNumber = nullptr;
    if (m_missionSelect != nullptr) {
        m_missionSelect->release();
        m_missionSelect = nullptr;
    }
    if (m_noticeIcons != nullptr) {
        m_noticeIcons->release();
        m_noticeIcons = nullptr;
    }
    if (m_flagIcons != nullptr) {
        m_flagIcons->release();
        m_flagIcons = nullptr;
    }
    if (m_zoneRevolve != nullptr) {
        m_zoneRevolve->release();
        m_zoneRevolve = nullptr;
    }
    if (m_zoneSelect != nullptr) {
        m_zoneSelect->release();
        m_zoneSelect = nullptr;
    }
    if (m_missionList != nullptr) {
        m_missionList->release();
        m_missionList = nullptr;
    }
    if (m_zoneList != nullptr) {
        m_zoneList->release();
        m_zoneList = nullptr;
    }
    if (m_bladeList != nullptr) {
        m_bladeList->release();
        m_bladeList = nullptr;
    }
    if (m_bladeList2 != nullptr) {
        m_bladeList2->release();
        m_bladeList2 = nullptr;
    }
    m_rewardItems.reset();
    m_bladeList3.reset();
}

void GfMenuObjMnu308MercenaryPlusTop::updateMissionList() {
    unsigned int zone = m_zoneNumber->m_value;
    ui::UIListInfoBase::SetupParam param;
    param.m_pageRowSize = m_missionSelect->getSize();
    param.m_pageScroll = true;
    m_missionList->fn_71003EF840(param, zone);
    GfMenuObjUtil::MissionInfo info;
    unsigned int i = 0;
    bool onlyOne = false;
    bool other = false;
    for (; i < m_missionList->getSize(); i++) {
        if (GfMenuObjUtil::getMissionInfo(m_missionList->getContents(i).m_id, info) && (info.m_flags & 1)) {
            if (GfDataMercenaries::isOrderOnlyOne(m_missionList->getContents(i).m_id)) {
                onlyOne = true;
            } else {
                other = true;
            }
        }
    }
    ui::UIObjectAcc notice(m_handle, "LAY_zone_notice");
    notice.setDisp(other || onlyOne);
    if (notice.isDisp()) {
        notice.setDispChild(other, "IMG_zone_notice_icon@01");
        if (other) {
            m_noticeIcons->addObject(notice.searchChild("IMG_zone_notice_icon@01"));
        }
        notice.setDispChild(onlyOne, "IMG_zone_notice_icon@02");
        if (onlyOne) {
            m_noticeIcons->addObject(notice.searchChild("IMG_zone_notice_icon@02"));
        }
        mm::Rect<short> center;
        mm::Rect<short> range;
        notice.getLayoutRect("mnu090_mercenary_icon_categorie", center);
        notice.getLayoutRect("mnu090_mercenary_icon_categorie_range", range);
        GfMenuObjUtil::placeObjectH(m_noticeIcons, mm::Pnt<short>(center.x + center.w / 2, center.y + center.h / 2),
                                    range.x - center.x);
        m_noticeIcons->clear();
    }
}

void GfMenuObjMnu308MercenaryPlusTop::finalize() {
    GfMenuObject::finalize();
}

void GfMenuObjMnu308MercenaryPlusTop::update(const fw::UpdateInfo& info) {
    m_seq.update(info);
    GfMenuObject::update(info);
}

void GfMenuObjMnu308MercenaryPlusTop::setDispUnitReady(unsigned int handle, unsigned int index) {
    ui::UIObjectAcc acc(handle);
    unsigned int no = index + 1;
    mm::mtl::FixStr<32> name;
    name.format("TXT_zone_unit_name@%02d", no);
    ui::UIObjectAcc(acc.searchChild(name.m_str)).setAlpha(0.0f);
    name.format("TXT_zone_unit_ready@%02d", no);
    acc.setDispChild(true, name.m_str);
    name.format("TXT_zone_unit_mission_name@%02d", no);
    ui::UIObjectAcc(acc.searchChild(name.m_str)).setAlpha(0.0f);
    name.format("TXT_zone_unit_mission_time@%02d", no);
    ui::UIObjectAcc(acc.searchChild(name.m_str)).setAlpha(0.0f);
    name.format("IMG_zone_unit_base@%02d", no);
    GfMenuObjUtil::setChildAddColor(acc.m_handle, name.m_str, "mer_unit_empty");
    name.format("TXT_zone_unit_mission_inf@%02d", no);
    ui::UIObjectAcc(acc.m_handle, name.m_str).setAlpha(0.0f);
}

void GfMenuObjMnu308MercenaryPlusTop::setDispUnitProgress(unsigned int handle, unsigned int index) {
    ui::UIObjectAcc acc(handle);
    unsigned int no = index + 1;
    mm::mtl::FixStr<32> name;
    name.format("TXT_zone_unit_name@%02d", no);
    GfMenuObjUtil::setColDefault(acc.searchChild(name.m_str));
    ui::UIObjectAcc(acc.searchChild(name.m_str)).setAlpha(1.0f);
    name.format("TXT_zone_unit_ready@%02d", no);
    acc.setDispChild(false, name.m_str);
    name.format("TXT_zone_unit_mission_name@%02d", no);
    GfMenuObjUtil::setColDefault(acc.searchChild(name.m_str));
    ui::UIObjectAcc(acc.searchChild(name.m_str)).setAlpha(1.0f);
    name.format("TXT_zone_unit_mission_time@%02d", no);
    GfMenuObjUtil::setColDefault(acc.searchChild(name.m_str));
    name.format("IMG_zone_unit_base@%02d", no);
    GfMenuObjUtil::setColDefault(acc.searchChild(name.m_str));
    name.format("TXT_zone_unit_mission_inf@%02d", no);
    ui::UIObjectAcc(acc.m_handle, name.m_str).setAlpha(1.0f);
}

void GfMenuObjMnu308MercenaryPlusTop::setDispUnitReturn(unsigned int handle, unsigned int index) {
    ui::UIObjectAcc acc(handle);
    unsigned int no = index + 1;
    mm::mtl::FixStr<32> name;
    name.format("TXT_zone_unit_name@%02d", no);
    GfMenuObjUtil::setColMulandAdd(acc.searchChild(name.m_str), "txt_disable");
    ui::UIObjectAcc(acc.searchChild(name.m_str)).setAlpha(0.5f);
    name.format("TXT_zone_unit_ready@%02d", no);
    acc.setDispChild(false, name.m_str);
    name.format("TXT_zone_unit_mission_name@%02d", no);
    GfMenuObjUtil::setColMulandAdd(acc.searchChild(name.m_str), "txt_disable");
    ui::UIObjectAcc(acc.searchChild(name.m_str)).setAlpha(0.5f);
    name.format("TXT_zone_unit_mission_time@%02d", no);
    GfMenuObjUtil::setColMulandAdd(acc.searchChild(name.m_str), "txt_disable");
    name.format("IMG_zone_unit_base@%02d", no);
    GfMenuObjUtil::setChildAddColor(acc.m_handle, name.m_str, "black");
    name.format("TXT_zone_unit_mission_inf@%02d", no);
    ui::UIObjectAcc(acc.m_handle, name.m_str).setAlpha(0.0f);
}

void GfMenuObjMnu308MercenaryPlusTop::MainListener::reciveEvent(ui::EventData const& event, unsigned int handle) {
    ui::UIObjectAcc acc(handle);
    switch (event.m_type) {
    case 1: {
        GfMenuObjUtil::PresetCtrlParam param;
        param.m_preset = 6;
        param.m_out = 0;
        GfMenuObjUtil::startPresetCtrl(acc.m_handle, param);
        break;
    }
    case 2:
    case 0x22: {
        if (m_owner->m_canClose) {
            GfMenuObjUtil::PresetCtrlParam param;
            param.m_out = 1;
            param.m_preset = 6;
            param.m_startFlag1 = true;
            GfMenuObjUtil::startPresetCtrl(acc.m_handle, param);
        } else {
            acc.setTerm();
        }
        break;
    }
    case 0x24: {
        GfMenuObject::disableInput(acc.searchChild("LAY_zone"));
        GfMenuObjUtil::PresetCtrlParam param;
        param.m_preset = 6;
        param.m_out = 1;
        param.m_eventId = 2;
        GfMenuObjUtil::startPresetCtrl(acc.m_handle, param);
        m_owner->m_canClose = false;
        break;
    }
    default:
        UIObjectListener::reciveEvent(event, handle);
        break;
    }
}

// fn_71004D1F50 (Switch 2; the twin's seqCanNotOrder has the same shape)
bool GfMenuObjMnu308MercenaryPlusTop::seqMapJump(float deltaTime) {
    if (!m_jobStarted) {
        GfMenuManager::openCommonWindow(0x146);
        m_jobStarted = true;
        return false;
    }
    if (GfMenuManager::isOpenCommonWindow()) {
        return false;
    }
    unsigned short result = GfMenuManager::getCommonWindowResult();
    switch (result) {
    case 0:
        if (m_exitHandle != 0) {
            GfMenuObjMainMenu2::execMapJump();
            m_mapJumped = true;
            ui::EventData event;
            event.m_type = 2;
            GfMenuObject::sendEvent(m_exitHandle, event, 0.0f);
        }
        break;
    case 1:
        GfMenuObject::enableFSInput(0);
        break;
    }
    m_exitHandle = 0;
    m_jobStarted = false;
    return true;
}

bool GfMenuObjMnu308MercenaryPlusTop::seqExit(float deltaTime) {
    if (m_exitHandle != 0) {
        ui::EventData event;
        event.m_type = 0x100;
        GfMenuObject::sendEvent(m_exitHandle, event, 0.0f);
        m_exitHandle = 0;
    }
    return true;
}

}  // namespace gf
