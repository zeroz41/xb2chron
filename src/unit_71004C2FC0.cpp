#include "classes/gf/unit_71004C2FC0.h"
#include "classes/gf/GfAllocator.h"
#include "classes/gf/GfBdatMP.h"
#include "classes/gf/GfGameMercenaries.h"
#include "classes/gf/GfMenuCallContext.h"
#include "classes/gf/GfMenuItemAdapter.h"
#include "classes/gf/GfMenuItemList.h"
#include "classes/gf/GfMenuMissionAdapter.h"
#include "classes/gf/GfMenuObject.h"
#include "classes/gf/GfMenuObjQuestReward.h"
#include "classes/gf/SCOM_ADD_ITEM.h"
#include "classes/gf/unit_710054C580.h"
#include "classes/ui/UIEventManager.h"
#include "classes/ui/UIObjectAcc.h"
#include "gf/GfDataMercenaries.h"
#include "gf/GfMenuObjUtil.h"
#include "gf/GfMenuSequence.h"
#include "mm/mtl/FixStr.h"
#include "ui/EventData.h"
#include "gf/FileStaticVec3.h"   // Switch 2: these units construct its two constants

namespace gf {

GfMenuObjMnu311Result::GfMenuObjMnu311Result(unsigned int handle)
    : GfMenuObject(handle), m_itemList(nullptr), m_seq(this), m_closing(false), m_missionRow(0), m_mission(0),
      m_basePoints(), m_points(), m_amiiboBonus(false), m_callContext(nullptr), m_pointAdapters(),
      m_bonusAdapters() {}

GfMenuObjMnu311Result::~GfMenuObjMnu311Result() {
    if (m_callContext != nullptr) {
        m_callContext->release();
        m_callContext = nullptr;
    }
}

void GfMenuObjMnu311Result::fn_71004C3100(GfMenuCallContext* context, const OpenParam& param) {
    if (!GfMenuObjUtil::checkCCStart(context)) {
        return;
    }
    ui::UIObjectAcc acc(GfMenuObject::getAttachedObject(0x94));
    if (acc.m_object == nullptr || !acc.isSuspend()) {
        return;
    }
    ui::UIObjectAcc reward(acc.searchChild("LAY_reward"));
    {
        ui::EventData event;
        OpenParam* open = new (getAllocator(ALLOCATOR(0)), GF_NEW_FILE, GF_NEW_LINE, 8) OpenParam();
        *open = param;
        event.m_type = 0x101;
        event.m_paramPtr = open;
        GfMenuObject::sendEvent(reward.m_handle, event, 0.0f);
    }
    GfMenuObject::startCallContext(context, 0x94, reward.m_handle);
    ui::EventData openEvent;
    openEvent.m_type = 0x21;
    GfMenuObject::sendEvent(reward.m_handle, openEvent, 0.0f);
}

void GfMenuObjMnu311Result::initialize() {
    ui::UIObjectAcc acc(m_handle, "LAY_main");
    if (acc.m_object == nullptr) {
        return;
    }
    GfMenuObject::attachExternalCall(0x94, acc.m_handle);
    acc.setSuspend(true);
    ui::UIObjectAcc reward(acc.searchChild("LAY_reward"));
    RewardListener* rewardListener =
        new (getAllocator(ALLOCATOR(0)), GF_NEW_FILE, GF_NEW_LINE, 8) RewardListener(this);
    rewardListener->addRef();
    ui::UIEventManager::get()->registObjectListener(reward.m_handle, rewardListener);
    if (rewardListener != nullptr) {
        rewardListener->release();
    }
    ui::UIObjectAcc bonus(acc.searchChild("LAY_reward_bonus@03"));
    BonusListener* bonusListener = new (getAllocator(ALLOCATOR(0)), GF_NEW_FILE, GF_NEW_LINE, 8) BonusListener(this);
    bonusListener->addRef();
    ui::UIEventManager::get()->registObjectListener(bonus.m_handle, bonusListener);
    if (bonusListener != nullptr) {
        bonusListener->release();
    }
    ui::UIObjectAcc point1(reward.searchChild("TXT_reward_point_list_num@01"));
    m_pointAdapters[0] = GfMenuMissionAdapter::create(point1.m_handle, 0x33, 1, false, true);
    ui::UIObjectAcc point2(reward.searchChild("TXT_reward_point_list_num@02"));
    m_pointAdapters[1] = GfMenuMissionAdapter::create(point2.m_handle, 0x33, 1, false, true);
    ui::UIObjectAcc point3(reward.searchChild("TXT_reward_point_list_num@03"));
    m_pointAdapters[2] = GfMenuMissionAdapter::create(point3.m_handle, 0x33, 1, false, true);
    ui::UIObjectAcc bonus1(reward.searchChild("TXT_reward_bonus@01"));
    m_bonusAdapters[0] = GfMenuMissionAdapter::create(bonus1.m_handle, 0x34, 1, false, true);
    ui::UIObjectAcc bonus2(reward.searchChild("TXT_reward_bonus@02"));
    m_bonusAdapters[1] = GfMenuMissionAdapter::create(bonus2.m_handle, 0x34, 1, false, true);
    ui::UIObjectAcc bonus3(reward.searchChild("TXT_reward_bonus@03"));
    m_bonusAdapters[2] = GfMenuMissionAdapter::create(bonus3.m_handle, 0x34, 1, false, true);
    fn_71004C35A0();
    GfMenuObject::initialize();
}

void GfMenuObjMnu311Result::fn_71004C35A0() {
    ui::UIObjectAcc acc(m_handle);
    if (acc.m_object == nullptr) {
        return;
    }
    ui::UIObjectAcc bonus1(acc.searchChild("LAY_reward_bonus@01"));
    ui::UIObjectAcc bonus2(acc.searchChild("LAY_reward_bonus@02"));
    ui::UIObjectAcc bonus3(acc.searchChild("LAY_reward_bonus@03"));
    bonus1.setAlpha(0.0f);
    bonus2.setAlpha(0.0f);
    bonus3.setAlpha(0.0f);
    bonus1.setDisp(false);
    bonus2.setDisp(false);
    bonus3.setDisp(false);
}

void GfMenuObjMnu311Result::finalize() {
    GfMenuObject::finalize();
}

void GfMenuObjMnu311Result::update(const fw::UpdateInfo& info) {
    m_seq.update(info);
    GfMenuObject::update(info);
}

void GfMenuObjMnu311Result::fn_71004C3730() {
    for (int i = 0; i < 3; i++) {
        if (m_pointAdapters[i] != nullptr) {
            m_pointAdapters[i]->setNumberInterpolateMode(0.0f);
            m_pointAdapters[i]->fn_71003BD180(0);
        }
    }
    for (int i = 0; i < 3; i++) {
        if (m_bonusAdapters[i] != nullptr) {
            m_bonusAdapters[i]->fn_71003BD180(0);
        }
    }
}

void GfMenuObjMnu311Result::fn_71004C38D0() {
    for (int i = 0; i < 3; i++) {
        if (m_pointAdapters[i] != nullptr) {
            m_pointAdapters[i]->setNumberInterpolateMode(1.0f);
            m_pointAdapters[i]->fn_71003BD180(m_points[i]);
        }
    }
}

bool GfMenuObjMnu311Result::fn_71004C4480(float deltaTime) {
    if (m_amiiboBonus == true && !GfMenuObjUtil::fn_710052F7D0()) {
        SCOM_ADD_ITEM::create(0x6273, 1);
        m_callContext = GfMenuCallContext::create();
        GfMenuObjSpecialAmiibo::fn_710050B540(m_callContext);
        m_seq.addJob(&GfMenuObjMnu311Result::fn_71004C4590);
    } else {
        m_seq.addJob(&GfMenuObjMnu311Result::fn_71004C4630);
    }
    return true;
}

void GfMenuObjMnu311Result::BonusListener::reciveEvent(ui::EventData const& event, unsigned int handle) {
    ui::UIObjectAcc acc(handle);
    switch (event.m_type) {
    case 3:
        if (event.m_param0 == 1) {
            m_owner->fn_71004C38D0();
        }
        break;
    default:
        UIObjectListener::reciveEvent(event, handle);
        break;
    }
}

bool GfMenuObjMnu311Result::fn_71004C4590(float deltaTime) {
    if (m_callContext != nullptr && m_callContext->isActive()) {
        return false;
    }
    if (m_callContext != nullptr) {
        m_callContext->release();
        m_callContext = nullptr;
    }
    m_seq.addJob(&GfMenuObjMnu311Result::fn_71004C46F0);
    return true;
}

bool GfMenuObjMnu311Result::fn_71004C4630(float deltaTime) {
    GfGameMercenaries::fn_7100367350(m_missionRow, m_points[0], m_points[1], m_points[2], m_points[3],
                                     m_amiiboBonus);
    if (GfDataMercenaries::isEnableOrder(m_mission)) {
        GfGameMercenaries::setMissionFlag(m_mission, 1);
    }
    ui::UIObjectAcc acc(m_handle, "LAY_main");
    ui::UIObjectAcc reward(acc.searchChild("LAY_reward"));
    ui::EventData event;
    event.m_type = 0x102;
    GfMenuObject::sendEvent(reward.m_handle, event, 0.0f);
    return true;
}

bool GfMenuObjMnu311Result::fn_71004C46F0(float deltaTime) {
    m_seq.addJob(&GfMenuObjMnu311Result::fn_71004C4630);
    return true;
}

}  // namespace gf
