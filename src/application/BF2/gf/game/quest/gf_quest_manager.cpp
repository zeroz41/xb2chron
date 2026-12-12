#include "classes/gf/GfQuestManager.h"
#include "classes/gf/GfQuestTarget.h"
#include "classes/gf/GfGameMercenaries.h"
#include "gf/GfDataQuest.h"
#include "gf/GfQuestTask.h"
#include "gf/GfQuestUtil.h"
#include "gf/GfGameUtil.h"
#include "classes/gf/GfQuestManager.h"
#include "classes/gf/GfQuestEvent.h"
#include "classes/gf/GfQuestTarget.h"
#include "classes/gf/GfAllocator.h"
#include "classes/gf/GfBdatQuest.h"
#include "classes/gf/IQuestEvent.h"
#include "classes/gf/SCOM_BATTLE_TASK_RESET.h"
#include "classes/gf/SCOM_REFRESH_COMPASS.h"
#include "classes/gf/GfGameMercenaries.h"
#include "gf/GfDataQuest.h"
#include "gf/GfQuestInfo.h"
#include "gf/GfQuestTask.h"
#include "gf/GfQuestUtil.h"
#include "gf/GfGameUtil.h"
#include "gf/GfPlayFactory.h"
#include "gf/QuestChangeParam.h"
#include "gf/QuestCompleteChildParam.h"
#include "gf/QuestCompleteParam.h"
#include "gf/QuestOrderParam.h"
#include "gf/QuestStateParam.h"
#include "gf/QuestTaskParam.h"
#include "gf/AchievQuest.h"
#include "classes/gf/GfGameCond.h"
#include "classes/gf/GfGameManager.h"
#include "classes/gf/SCOM_ACHIEV_INC.h"
#include <algorithm>
#include "gf/FileStaticVec3.h"   // Switch 2: these units construct its two constants

namespace gf {

inline void GfQuestManager::initialize(const GfSetupParam& param) {
    s_pThis = this;
    s_bdat = GfBdatQuest::get();
#line 317
    s_event = new (getAllocator(ALLOCATOR(1)), GF_NEW_FILE, GF_NEW_LINE, 8) GfQuestEvent;
#line 321
    s_target = new (getAllocator(ALLOCATOR(1)), GF_NEW_FILE, GF_NEW_LINE, 8) GfQuestTarget;
    GfQuestUtil::clearOrderParentQuest();
    m_requestRefreshQuestTaskState = false;
    m_requestOrderAchievementQuest = false;
    m_requestOrderQuest = false;
    m_active = true;
}

GfQuestManager::GfQuestManager(const GfSetupParam& param) : m_active(false) {
    initialize(param);
}

GfQuestManager::~GfQuestManager() {
    s_pThis = nullptr;
}

void GfQuestManager::build(const GfSetupParam& param) {
#line 101
    new (getAllocator(ALLOCATOR(1)), GF_NEW_FILE, GF_NEW_LINE, 8) GfQuestManager(param);
}

void GfQuestManager::destroy() {
    GfQuestManager* questMgr = get();
    questMgr->destroyEvent();
    if (s_target != nullptr) {
        delete s_target;
        s_target = nullptr;
    }
    if (s_event != nullptr) {
        delete s_event;
        s_event = nullptr;
    }
    s_bdat = nullptr;
    questMgr->m_active = false;
    delete questMgr;
}

void GfQuestManager::setupGame() {
    if (s_pThis == nullptr) {
        return;
    }
    s_pThis->m_orderQuest.clear();
    s_pThis->m_orderAchievementQuest.clear();
    s_pThis->m_completeQuest.clear();
    s_pThis->pad_2F9A8.clear();
    s_pThis->pad_3E418.clear();
    s_pThis->m_reduceHpQuest.clear();
    s_pThis->m_linkQuest.clear();
    s_pThis->refreshOrderQuestList();
    s_pThis->destroyEvent();
    s_pThis->m_lastOrder = QuestID();
    GfQuestTask::initializeParams();
}

void GfQuestManager::destroyEvent() {
    while (!m_eventParams.empty()) {
        delete m_eventParams.front();
        m_eventParams.pop_front();
    }
}

void GfQuestManager::addEvent(IQuestEvent* event) {
    if (GfQuestManager* questMgr = get()) {
        questMgr->m_events.push_back(event);
    }
}

void GfQuestManager::removeEvent(IQuestEvent* event) {
    if (GfQuestManager* questMgr = get()) {
        questMgr->m_events.erase(::mm::mtl::find(questMgr->m_events.begin(), questMgr->m_events.end(), event));
    }
}

::mm::mtl::FixedQueue<QuestData, 15000>* GfQuestManager::getOrderAchievementQuest() {
    return &get()->m_orderAchievementQuest;
}

::mm::mtl::FixedQueue<QuestData, 8000>* GfQuestManager::getOrderQuest() {
    return &get()->m_orderQuest;
}

void GfQuestManager::update(const fw::UpdateInfo& info) {
    if (GfQuestManager* questMgr = get()) {
        questMgr->updateOrderQuest();
        updateCurrentTaskCondition();
        if (GfQuestTarget::get() != nullptr) {
            GfQuestTarget::get()->update(info);
        }
    }
}


void GfQuestManager::setupAchievementTaskCheck() {
    for (QuestData& data : m_orderAchievementQuest) {
        if (::mm::mtl::find(pad_2F9A8.begin(), pad_2F9A8.end(), data) == pad_2F9A8.end()) {
            pad_2F9A8.push_back(data);
        }
    }
}

void GfQuestManager::refreshQuestTaskState() {
    QuestID id = getProgressCurrentQuest(QTYPE(0));
    if (!id.empty()) {
        ::std::for_each(s_pThis->m_events.begin(), s_pThis->m_events.end(),
                        [id](IQuestEvent* event) { event->qevLoadTaskState(id.m_id); });
    }
}

void GfQuestManager::cancelCondition(QuestID id) {
    unsigned int condition = QuestListAcc::get()->getListCancelCondition(id);
    if (condition == 0 || GfGameCond::isGameCond(condition)) {
        return;
    }
    QuestID quest = GfDataQuest::getListNextQuestA(id);
    while (!quest.empty()) {
        if (GfQuestInfo::getState(quest) != 0) {
            resetQuest(quest);
        }
        if (GfQuestInfo::getState(GfDataQuest::getListNextQuestA(quest)) != 0) {
            quest = GfDataQuest::getListNextQuestA(quest);
        } else {
            quest = GfDataQuest::getListNextQuestB(quest);
        }
    }
    resetQuest(id);
    GfQuestUtil::removeOrderParentQuest(id);
    requestRefreshQuestTaskState();
}

void GfQuestManager::requestRefreshQuestTaskState() {
    if (s_pThis != nullptr) {
        s_pThis->m_requestRefreshQuestTaskState = true;
    }
}

void GfQuestManager::eventCompleteChildQuest(QuestID id) {
    if (!id.empty()) {
        GfQuestManager* questMgr = s_pThis;
        if (static_cast<int>(questMgr->m_eventParams.size()) < 256) {
#line 1854
            QuestParam* param = new (getAllocator(ALLOCATOR(0)), GF_NEW_FILE, GF_NEW_LINE, 8) QuestCompleteChildParam(id);
            questMgr->m_eventParams.push_back(param);
        }
    }
}

void GfQuestManager::setCompleteQuest(QuestID id, QuestID next, QSTATE state) {
    if (!next.empty()) {
        setCompleteState(id, next, state);
    }
    GfQuestUtil::questCompleteItem(id);
    removeOrder(id);
    if (GfGameMercenaries::isQuestMission(id)) {
        return;
    }
    // the original keeps the reward in the frame slot an inlined callee's local gets (above next): a helper whose
    // name is unknown, written as a local lambda
    [](QuestID quest) {
        GfQuestReward reward;
        if (getRewardItem(reward, quest, false)) {
            if (quest.m_achieveId != 0) {
                if (AchievQuest* achiev = GfDataQuest::getAchievQuest(quest)) {
                    reward.m_trustBlade = achiev->m_blade;
                }
            }
            GfQuestUtil::execReward(reward);
            GfGameManager::reqestCraftPopupForIra();
        }
    }(next);
}

QuestID GfQuestManager::getCurrentQuest(QTYPE type) {
    if (type == 1) {
        return GfDataQuest::getScenario();
    } else if (type == 0) {
        QuestID select = GfDataQuest::getSelect();
        return select.empty() ? GfDataQuest::getScenario() : select;
    } else {
        QuestID select = GfDataQuest::getSelect();
        if (GfDataQuest::getListQuestCategory(select) == static_cast<unsigned int>(type)) {
            return select;
        }
    }
    return QuestID();
}

void GfQuestManager::setCurrentQuestScenario(QuestID id) {
    QuestID before = getCurrentQuest(QTYPE(0));
    GfDataQuest::setScenario(id);
    GfDataQuest::setSelect(QuestID());
    if (!id.empty()) {
        GfQuestUtil::addOrderParentQuest(id);
    }
    eventChangeCurrentQuest(before, id);
}

void GfQuestManager::setCompleteState(QuestID id, QuestID next, QSTATE state) {
    QuestID parent = GfDataQuest::getListPRTQuestID(next);
    if (!parent.empty()) {
        GfQuestInfo::setState(parent, state);
        eventCompleteQuest(parent, state);
    }
    s_pThis->pad_2E160.push_back(id);
    unsigned int category = GfDataQuest::getListQuestCategory(id);
    if (category != 1 && id.m_achieveId == 0) {
        SCOM_ACHIEV_INC::addTotalCount(1, 1);
        SCOM_ACHIEV_INC::create(1, 1, 0);
    }
}

bool GfQuestManager::getRewardItem(GfQuestReward& reward, QuestID id, bool flag) {
    QuestListAcc* acc = QuestListAcc::get();
    if (id.empty() && id.m_achieveId == 0) {
        id = getPrevCompleteQuest();
    }
    QuestID quest = GfDataQuest::getListPRTQuestID(id);
    if (quest.empty()) {
        quest = id;
    }
    unsigned int set;
    if (!GfQuestInfo::isQuestFin(quest)) {
        set = acc->getListRewardSetA(quest);
        if (set == 0) {
            set = acc->getListRewardSetB(quest);
        }
    } else {
        set = GfQuestInfo::getState(quest) == 2 ? acc->getListRewardSetA(quest) : 0;
        if (GfQuestInfo::getState(quest) == 3) {
            set = acc->getListRewardSetB(quest);
        }
    }
    return GfQuestUtil::getReward(reward, set, flag);
}

QuestID GfQuestManager::getProgressCurrentQuest(QTYPE type) {
    QuestID id = GfQuestInfo::getProgressQuest(getCurrentQuest(type));
    if (id.empty()) {
        return QuestID();
    }
    return id;
}

QuestID GfQuestManager::getPrevCompleteQuest() {
    if (!s_pThis->m_completeQuest.empty()) {
        return s_pThis->m_completeQuest.back();
    }
    return QuestID();
}

void GfQuestManager::setCurrentQuestSelect(QuestID id) {
    QuestListAcc* acc = s_bdat->m_questListAcc;
    QuestID before = getCurrentQuest(QTYPE(0));
    GfDataQuest::setSelect(id);
    if (!id.empty()) {
        if (acc->getListVisible(id)) {
            GfQuestUtil::addOrderParentQuest(id);
        }
    } else {
        QuestID parent = GfQuestUtil::getLastOrderParentQuest();
        if (!parent.empty() && GfDataQuest::getListQuestCategory(parent) != 1 && !(parent == before)) {
            id = parent;
            GfDataQuest::setSelect(id);
        }
    }
    eventChangeCurrentQuest(before, id);
}

void GfQuestManager::resetBattleTaskForPlayerDead() {
    if (GfQuestManager* questMgr = get()) {
        for (QuestData& data : questMgr->m_orderQuest) {
            GfQuestTask::resetBattleTaskForPlayerDead(data.m_id);
        }
        for (QuestData& data : questMgr->m_orderAchievementQuest) {
            GfQuestTask::resetBattleTaskForPlayerDead(data.m_id);
        }
    }
}

void GfQuestManager::setCurrentQuestForScenario() {
    QuestID id = GfQuestUtil::getLastOrderCategoryQuest(QTYPE(1));
    if (!id.empty()) {
        setCurrentQuest(id);
    }
}

void GfQuestManager::eventCheckTask(QuestID id) {
    GfQuestTask::updateQuestTask(id);
}

bool GfQuestManager::openOrder(QuestID id, bool notify) {
    if (!GfQuestInfo::isParent(id)) {
        QuestID parent = GfQuestInfo::getParentQuest(id);
        if (parent.empty()) {
            return false;
        }
        id = parent;
    }
    if (GfQuestInfo::isQuestOrder(id)) {
        return false;
    }
    if (GfQuestInfo::isQuestFin(id)) {
        return false;
    }
    if (!s_pThis->setOrder(id)) {
        return false;
    }
    if (GfQuestInfo::isDispUI(id)) {
        GfPlayFactory::createQuestUIOrder(id, notify, true);
    }
    return true;
}

bool GfQuestManager::setOrder(QuestID id) {
    if (GfQuestInfo::isQuestOrder(id)) {
        return false;
    }
    if (GfQuestInfo::isQuestFin(id)) {
        return false;
    }
    if (GfDataQuest::getListNextQuestA(id).empty()) {
        return false;
    }
    orderQuest(id);
    return true;
}

void GfQuestManager::orderQuest(QuestID id) {
    if (s_pThis != nullptr) {
        s_pThis->acceptOrder(id);
        QuestID next = GfDataQuest::getListNextQuestA(id);
        if (!next.empty()) {
            s_pThis->acceptOrder(next);
        }
        eventOrderQuest(id);
    }
}

void GfQuestManager::eventOrderQuest(QuestID id) {
    if (!id.empty()) {
        GfQuestManager* questMgr = s_pThis;
        if (static_cast<int>(questMgr->m_eventParams.size()) < 256) {
#line 1800
            QuestParam* param = new (getAllocator(ALLOCATOR(0)), GF_NEW_FILE, GF_NEW_LINE, 8) QuestOrderParam(id);
            questMgr->m_eventParams.push_back(param);
        }
    }
}

bool GfQuestManager::compEntryQuest::operator()(const QuestData& data) const {
    int category = GfDataQuest::getListQuestCategory(m_id);
    int other = GfDataQuest::getListQuestCategory(data.m_id);
    if (category < other) {
        return true;
    }
    if (category == 6) {
        if (m_id.m_achieveId != 0 && data.m_id.m_achieveId == 0) {
            return true;
        }
        if (m_id.m_achieveId == 0 && data.m_id.m_achieveId != 0) {
            return false;
        }
        AchievQuest* quest = GfDataQuest::getAchievQuest(m_id);
        AchievQuest* otherQuest = GfDataQuest::getAchievQuest(data.m_id);
        if (quest != nullptr && otherQuest != nullptr) {
            if (otherQuest->m_line != 9 && quest->m_line == 9) {
                return true;
            }
            return quest->m_level < otherQuest->m_level;
        }
    }
    return m_id.m_id < data.m_id.m_id;
}

void GfQuestManager::reqistLinkQuest(QuestID id) {
    if (id.m_achieveId != 0) {
        return;
    }
    QuestID link = QuestListAcc::get()->getListLinkedQuestID(id);
    if (link.empty()) {
        return;
    }
    for (::mm::mtl::FixedVector<QuestID, 16>& quests : m_linkQuest) {
        if (quests[0] == link) {
            quests.push_back(id);
            return;
        }
    }
    ::mm::mtl::FixedVector<QuestID, 16> quests;
    quests.push_back(link);
    quests.push_back(id);
    m_linkQuest.push_back(quests);
}


void GfQuestManager::entryOrderAchievQuest(QuestID id) {
    if (GfQuestInfo::isParent(id)) {
        return;
    }
    s_pThis->addEntryQuest(id);
}

void GfQuestManager::setupParallelTaskCheck() {
    for (QuestData& data : m_orderQuest) {
        const QuestID& id = data.m_id;
        if (::mm::mtl::find(pad_3E418.begin(), pad_3E418.end(), id) == pad_3E418.end()) {
            pad_3E418.push_back(id);
        }
    }
}

unsigned int GfQuestManager::getOrderQuestMaxWithAchievement() {
    if (s_pThis != nullptr) {
        return s_pThis->m_orderQuest.size() + s_pThis->m_orderAchievementQuest.size();
    }
    return 0;
}

unsigned int GfQuestManager::getOrderQuestMax() {
    if (s_pThis != nullptr) {
        return s_pThis->m_orderQuest.size();
    }
    return 0;
}

QuestID GfQuestManager::getOrderQuest(unsigned int index) {
    GfQuestManager* questMgr = s_pThis;
    if (questMgr == nullptr || questMgr->m_orderQuest.size() <= index) {
        return QuestID();
    }
    return questMgr->m_orderQuest[index].m_id;
}

unsigned int GfQuestManager::getReduceHpQuestMax() {
    if (s_pThis != nullptr) {
        return s_pThis->m_reduceHpQuest.size();
    }
    return 0;
}

QuestID GfQuestManager::getReduceHpQuest(unsigned int index) {
    if (s_pThis != nullptr) {
        return s_pThis->m_reduceHpQuest[index];
    }
    return QuestID();
}

QuestID GfQuestManager::getLastOrder() {
    return s_pThis->m_lastOrder;
}

void GfQuestManager::eventCompleteQuest(QuestID id, QSTATE state) {
    if (!id.empty()) {
        GfQuestManager* questMgr = s_pThis;
        if (static_cast<int>(questMgr->m_eventParams.size()) < 256) {
#line 1810
            QuestParam* param = new (getAllocator(ALLOCATOR(0)), GF_NEW_FILE, GF_NEW_LINE, 8) QuestCompleteParam(id, state);
            questMgr->m_eventParams.push_back(param);
        }
    }
}

void GfQuestManager::eventChangeQuestState(QuestID id, QSTATE before, QSTATE after) {
    if (!id.empty() && after != before) {
        GfQuestManager* questMgr = s_pThis;
        if (static_cast<int>(questMgr->m_eventParams.size()) < 256) {
#line 1833
            QuestParam* param =
                new (getAllocator(ALLOCATOR(0)), GF_NEW_FILE, GF_NEW_LINE, 8) QuestStateParam(id, before, after);
            questMgr->m_eventParams.push_back(param);
        }
    }
}

void GfQuestManager::eventChangeTaskState(const QuestTaskParam& task) {
    GfQuestManager* questMgr = s_pThis;
    if (static_cast<int>(questMgr->m_eventParams.size()) < 256) {
#line 1843
        QuestParam* param = new (getAllocator(ALLOCATOR(0)), GF_NEW_FILE, GF_NEW_LINE, 8)
            QuestTaskParam(task.m_questId, task.m_task, task.m_state);
        questMgr->m_eventParams.push_back(param);
    }
}

void GfQuestManager::eventChangeCurrentQuest(QuestID before, QuestID after) {
    if (!(after == before)) {
        GfQuestManager* questMgr = s_pThis;
        if (static_cast<int>(questMgr->m_eventParams.size()) < 256) {
#line 1865
            QuestParam* param = new (getAllocator(ALLOCATOR(0)), GF_NEW_FILE, GF_NEW_LINE, 8) QuestChangeParam(before, after);
            questMgr->m_eventParams.push_back(param);
        }
    }
}

void GfQuestManager::eventAchievementCount(QuestID id) {
    GfQuestManager* questMgr = s_pThis;
    if (static_cast<int>(questMgr->m_eventParams.size()) < 256) {
#line 1873
        QuestParam* param = new (getAllocator(ALLOCATOR(0)), GF_NEW_FILE, GF_NEW_LINE, 8) QuestOrderParam(id);
        questMgr->m_eventParams.push_back(param);
    }
}

void GfQuestManager::eventCheckTaskAll() {
    if (s_pThis != nullptr) {
        QuestID id = GfDataQuest::getSelect();
        if (!id.empty()) {
            GfQuestTask::updateQuestTask(id);
        }
        id = GfDataQuest::getScenario();
        if (!id.empty()) {
            GfQuestTask::updateQuestTask(id);
        }
        if (s_pThis != nullptr) {
            s_pThis->setupParallelTaskCheck();
        }
        SCOM_REFRESH_COMPASS::create();
        s_pThis->setupAchievementTaskCheck();
        GfGameMercenaries::updateMissionAutoStart();
    }
}

void GfQuestManager::gevReloadBdat(RELOAD_BDAT type, unsigned int) {
    if (type == 1) {
        s_pThis->refreshOrderQuestList();
        GfQuestTask::refreshTaskCounters();
    }
}

void GfQuestManager::addCompleteQuest(QuestID id) {
    if (s_pThis->m_completeQuest.full()) {
        s_pThis->m_completeQuest.pop();
    }
    s_pThis->m_completeQuest.push_back(id);
}

void GfQuestManager::requestOrderAchievementQuestForce() {
    if (GfQuestManager* questMgr = get()) {
        questMgr->m_requestOrderAchievementQuest = true;
    }
}

void GfQuestManager::requestOrderQuestForce() {
    if (GfQuestManager* questMgr = get()) {
        questMgr->m_requestOrderQuest = true;
        questMgr->setupParallelTaskCheck();
    }
}

QuestID GfQuestManager::getOrderQuestWithAchievement(unsigned int index) {
    if (s_pThis == nullptr) {
        return QuestID();
    }
    unsigned long size = s_pThis->m_orderQuest.size();
    if (index < size) {
        return s_pThis->m_orderQuest[index].m_id;
    }
    return s_pThis->m_orderAchievementQuest[index - size].m_id;
}

QuestID GfQuestManager::getOrderQuestId(unsigned int purposeId) {
    QuestListAcc* acc = QuestListAcc::get();
    const GfQuestManager* mgr = static_cast<const GfQuestManager*>(s_pThis);
    for (::mm::mtl::FixedQueue<QuestData, 8000>::const_iterator it = mgr->m_orderQuest.begin();
         it != mgr->m_orderQuest.end(); ++it) {
        if (acc->getListPurposeID((*it).m_id) == purposeId) {
            return (*it).m_id;
        }
    }
    for (::mm::mtl::FixedQueue<QuestData, 15000>::const_iterator it = mgr->m_orderAchievementQuest.begin();
         it != mgr->m_orderAchievementQuest.end(); ++it) {
        if (acc->getListPurposeID((*it).m_id) == purposeId) {
            return (*it).m_id;
        }
    }
    return QuestID();
}

void GfQuestManager::resetBattleTaskForBattleEnd() {
    ::mm::mtl::FixedVector<unsigned short, 128> enemies;
    unsigned int max = getOrderQuestMax();
    for (unsigned int i = 0; i < max; i++) {
        GfQuestTask::resetBattleTaskForBattleEnd(enemies, getOrderQuest(i));
    }
    for (unsigned short enemy : enemies) {
        GfGameUtil::clearEnemyRepopCounter(enemy);
    }
}

void GfQuestManager::gevBattleEnd() {
    SCOM_BATTLE_TASK_RESET::create();
}

void GfQuestManager::gevPlayEvent(GEV gev, unsigned int id) {
    if (gev == 10) {
        GfQuestTask::completeEventTask(id);
    }
}

void GfQuestManager::gevItemAdd(unsigned int item, int count) {
    unsigned int n = count < 0 ? -count : count;
    if (count != 0) {
        for (unsigned int i = 0; i < n; i++) {
            GfQuestTask::applyGetItem(item, count >= 0);
        }
    }
    eventCheckTaskAll();
}

void GfQuestManager::gevChangeWeather(unsigned int, unsigned int) {
    eventCheckTaskAll();
}

void GfQuestManager::gevChangeTimeRange(unsigned int) {
    eventCheckTaskAll();
}

void GfQuestManager::gevMercenariesMissionFlag(unsigned int, unsigned int, unsigned int) {
    eventCheckTaskAll();
}

void GfQuestManager::gevMapjump(GEV gev, const MapjumpCallbackInfo& info) {
    if (gev == 6) {
        if (GfQuestManager* questMgr = get()) {
            questMgr->m_requestOrderAchievementQuest = true;
            questMgr->m_requestOrderQuest = true;
            questMgr->setupParallelTaskCheck();
        }
        if (s_pThis != nullptr) {
            refreshQuestTaskState();
        }
    }
    if (GfQuestTarget::get() != nullptr) {
        GfQuestTarget::get()->gevMapjump(gev, info);
    }
}

void GfQuestManager::setCurrentQuest(QuestID id) {
    if (!id.empty()) {
        QuestID parent = GfDataQuest::getListPRTQuestID(id);
        if (!parent.empty()) {
            id = parent;
        }
        if (GfQuestInfo::getState(id) != 1) {
            return;
        }
    }
    if (GfDataQuest::getListQuestCategory(id) == 1) {
        s_pThis->setCurrentQuestScenario(id);
    } else {
        s_pThis->setCurrentQuestSelect(id);
    }
}

QuestData::QuestData(QuestID id) : m_id(id) {}

}  // namespace gf
