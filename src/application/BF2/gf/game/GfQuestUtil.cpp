#include "gf/GfQuestUtil.h"
#include "gf/AchievQuest.h"
#include "gf/QuestTaskParam.h"
#include "gf/SDataGame.h"
#include "gf/GfDataQuest.h"
#include "gf/GfQuestInfo.h"
#include "gf/GfQuestTask.h"
#include "gf/QuestListAcc.h"
#include "gf/GfDataItem.h"
#include "gf/GfDataEnemy.h"
#include "gf/GfItemUtil.h"
#include "gf/GfDataMap.h"
#include "classes/gf/GfBdatChrEnParam.h"
#include "classes/gf/GfBdatRsc.h"
#include "classes/gf/GfGameFlag.h"
#include "classes/gf/GfGameManager.h"
#include "classes/gf/GfBdatMsg.h"
#include "classes/gf/GfPlayComTalk.h"
#include "gf/GfDataBlade.h"
#include "gf/GfQuestReward.h"
#include "mm/mtl/FixStr.h"
#include "mm/mtl/FixedArray.h"
#include "mm/mtl/FixedVector.h"
#include "classes/gf/GfAchievManager.h"
#include "classes/gf/GfDataManager.h"
#include "classes/gf/GfQuestManager.h"
#include "classes/gf/GfBdatCond.h"
#include "classes/gf/GfGameCond.h"
#include "classes/gmk/AGmkBase.h"
#include "classes/gf/SCOM_ADD_MONEY.h"
#include "classes/gf/SCOM_ADD_COIN.h"
#include "classes/gf/SCOM_ADD_SP.h"
#include "classes/gf/SCOM_ADD_EXP.h"
#include "classes/gf/SCOM_ADD_DEVELOP.h"
#include "classes/gf/SCOM_ADD_TRUST.h"
#include "classes/gf/SCOM_ADD_MERCENARIES_POINT.h"
#include "classes/gf/SCOM_ADD_ITEM.h"
#include "classes/gf/SCOM_ADD_IDEA.h"
#include "gf/FileStaticVec3.h"   // Switch 2: these units construct its two constants

namespace gf {

// Placeholder name (no symbol): counts the finished quests down the quest's next-quest chain (getClearChildQuest).
static void fn_710037CB50(int& count, QuestID id);
// Placeholder name (no symbol): how many of the enemy the quest's battle task still needs (getEnemyPopRemainNumber).
static int fn_710037CD20(QuestID id, unsigned int enemy);
// Placeholder name (no symbol): resets the type's parent quests but the kept ones (setupNewGameParam).
static void fn_710037CFC0(QTYPE type);

// The parent quests a new game keeps (fn_710037CFC0; lbl_71009BC46C, and lbl_71009BC470 in the mode
// GfGameManager::isGameTypeIra tests). The names are not the original's.
static const unsigned short s_newGameKeepQuests[] = {0xA4B, 0xA60};
static const unsigned short s_newGameKeepQuestsMode[] = {0x8E1, 0x8E3, 0x8E5, 0x8E7, 0x8E9, 0x8EB};

bool GfQuestUtil::isEnemyGroup(unsigned int group, unsigned int enemy) {
    if (group == 0) {
        return false;
    }
    GfBdatChrEnParam* enParam = GfBdatChrEnParam::get();
    for (unsigned int slot = 0; slot < 12; slot++) {
        if (enParam->getEnemyGroupEnemyID(group, slot) == enemy) {
            return true;
        }
    }
    return false;
}

bool GfQuestUtil::getMsgQuestTaskLog(GfQuestTaskLogResult& result, const QuestTaskParam& param) {
    QuestListAcc* acc = QuestListAcc::get();
    QuestID parent;
    QuestID quest = param.m_questId;
    if (!quest.empty()) {
        parent = GfDataQuest::getListPRTQuestID(quest);
        if (parent.empty()) {
            parent = quest;
            quest = GfQuestInfo::getProgressQuest(quest);
        }
    }
    if (quest.empty()) {
        if (parent.empty()) {
            return false;
        }
        // no quest in progress: the parent's first child
        unsigned short id = parent.m_id;
        unsigned short achieveId = parent.m_achieveId;
        QuestID next(id + 1);
        if (achieveId != 0) {
            next.m_achieveId = achieveId;
        }
        quest = next;
    }
    QuestTaskParam task(quest, param.m_task, TASK_STATE(0));
    if (task.m_purposeId == 0 || GfQuestInfo::getTaskHide(task) == 1) {
        return false;
    }
    result.m_param = task.m_taskType;
    result.m_complete = GfQuestInfo::isCompleteTask(task) || GfPlayComTalk::getQuestTargetNpc(task.m_task) != 0;
    result.m_type = task.m_questId.m_id;
    result.m_type2 = task.m_questId.m_achieveId;
    unsigned int limit;
    unsigned int count;
    unsigned int item;
    unsigned int category;
    if (GfQuestTask::getTaskCount(task, limit, count, item, category)) {
        result.m_count = limit;
        result.m_dispCount = result.m_complete ? limit : count;
        result.m_count2 = item;
        result.m_count3 = category;
    } else if (GfGameManager::isGameTypeIra()) {
        // each quest its own case (the original's switch has no shared case blocks: no range or bit tests)
        unsigned int& total = result.m_count;
        unsigned int& met = result.m_dispCount;
        switch (task.m_questId.m_id) {
        case 0x7E6:
            fn_710037DD70(task, total, met);
            break;
        case 0x7F1:
            fn_710037DA10(task, total, met);
            total = 4;
            break;
        case 0x7F2:
            fn_710037DA10(task, total, met);
            break;
        case 0x7F3:
            fn_710037DA10(task, total, met);
            break;
        case 0x82E:
            fn_710037DD70(task, total, met);
            break;
        case 0x83A:
            fn_710037DA10(task, total, met);
            break;
        case 0x8EE:
            fn_710037DD70(task, total, met);
            break;
        case 0x8F1:
            fn_710037DD70(task, total, met);
            break;
        case 0x8F4:
            fn_710037DD70(task, total, met);
            break;
        case 0x8F7:
            fn_710037DD70(task, total, met);
            break;
        case 0x8FA:
            fn_710037DD70(task, total, met);
            break;
        }
    }
    result.m_log = acc->getTaskTaskLog(task.m_purposeId, task.m_task);
    result.m_fp = GfBdatMsg::getFpQuest(quest);
    return result.m_log != 0;
}

QuestID GfQuestUtil::getCurrentTBoxWithEvent(GF_OBJ_HANDLE* handle) {
    gmk::AGmkBase* gimmick = gmk::getBindedGmkInst(handle);
    if (gimmick == nullptr || gimmick->getGmkType() != gmk::GmkType(9)) {
        return QuestID();
    }
    gimmick->getBindedBdatFp();  // the original fetches the row's BDAT and does not use it
    unsigned int tbox = gimmick->m_createInfo.m_bdatId;
    if (tbox == 0) {
        return QuestID();
    }
    QuestListAcc* acc = QuestListAcc::get();
    unsigned int max = GfQuestManager::getOrderQuestMax();
    for (unsigned int i = 0; i < max; i++) {
        QuestID quest = GfQuestManager::getOrderQuest(i);
        if (quest.empty()) {
            continue;
        }
        if (GfDataQuest::getListCallEventA(quest) == 0) {
            continue;
        }
        unsigned int purposeId = GfDataQuest::getListPurposeID(quest);
        if (purposeId == 0) {
            continue;
        }
        for (unsigned int task = 0; task < 4; task++) {
            QuestTaskParam param(quest, task, purposeId, TASK_STATE(0));
            if (param.m_taskType == 8 && !GfQuestInfo::isCompleteTask(param) &&
                acc->getGimmickTboxPopID(param.m_taskId) == tbox) {
                return quest;
            }
        }
    }
    return QuestID();
}

void GfQuestUtil::finishTalkNpc(unsigned int map, unsigned int npc, QuestID quest) {
    if (npc == 0) {
        return;
    }
    QuestListAcc* acc = QuestListAcc::get();
    unsigned int max = GfQuestManager::getOrderQuestMaxWithAchievement();
    for (unsigned int i = 0; i < max; i++) {
        QuestID order = GfQuestManager::getOrderQuestWithAchievement(i);
        if (order == quest) {
            continue;
        }
        for (unsigned int task = 0; task < 4; task++) {
            QuestTaskParam param(order, task, TASK_STATE(0));
            if (param.m_taskType == 6 && acc->getTalkMapID(param.m_taskId) == map &&
                acc->getTalkNpcID(param.m_taskId) == npc) {
                GfQuestTask::completeTalkTask(param.m_taskId, quest);
                break;
            }
        }
    }
    for (unsigned int i = 0; i < max; i++) {
        QuestID order = GfQuestManager::getOrderQuestWithAchievement(i);
        if (order == quest) {
            continue;
        }
        for (unsigned int task = 0; task < 4; task++) {
            QuestTaskParam param(order, task, TASK_STATE(0));
            if (param.m_taskType != 6 || acc->getTalkMapID(param.m_taskId) != map) {
                continue;
            }
            unsigned int group = acc->getTalkDummyGroup(param.m_taskId);
            if (group == 0) {
                continue;
            }
            for (unsigned int bit = 0; bit < 8; bit++) {
                if (acc->getDummyGroupNpcID(group, bit) == npc) {
                    if (!GfQuestInfo::isDummuTalkGroupFlag(group, bit)) {
                        GfQuestInfo::setDummuTalkGroupFlag(group, bit);
                        GfQuestManager::eventChangeTaskState(param);
                    }
                    return;
                }
            }
        }
    }
    for (unsigned int talk = acc->getTalkStart(), end = acc->getTalkEnd(); talk < end; talk++) {
        if (acc->getTalkMapID(talk) == map && acc->getTalkNpcID(talk) == npc) {
            GfQuestTask::completeTalkTask(talk, quest);
            return;
        }
    }
}

void GfQuestUtil::removeQuestItem(const QuestTaskParam& param) {
    QuestListAcc* acc = QuestListAcc::get();
    if (param.m_taskType == 3 && acc->getCollectDeduct(param.m_taskId) != 0) {
        unsigned int item = acc->getCollectItemID(param.m_taskId);
        GfItemUtil::addItemBox(item, -acc->getCollectCount(param.m_taskId));
    }
}

void GfQuestUtil::sendItemLog(const QuestTaskParam& param) {
    QuestListAcc* acc = QuestListAcc::get();
    unsigned int item = acc->getCollectItemID(param.m_taskId);
    unsigned int count = acc->getCollectCount(param.m_taskId);
    const char* name = GfDataItem::getName(item);
    int have = GfItemUtil::getItemBoxCount(item);
    if (name != nullptr) {
        mm::mtl::FixStr<256> text;
        text.format("%s %d / %d", name, have, count);
    }
}

void GfQuestUtil::sendSuppressLog(const QuestTaskParam& param, unsigned int enemy) {
    if (enemy == 0) {
        return;
    }
    QuestListAcc* acc = QuestListAcc::get();
    unsigned int limit = GfQuestInfo::getSuppressLimit(param);
    const char* name = GfDataEnemy::getName(enemy);
    if (name != nullptr) {
        unsigned int count = GfQuestInfo::getSuppressCount(param);
        mm::mtl::FixStr<256> text;
        text.format("%s %d / %d", name, count, limit);
    }
}

unsigned int GfQuestUtil::getMsgQuestTitle(QuestID id) {
    if (id.empty()) {
        id = GfQuestManager::getProgressCurrentQuest(QTYPE(0));
    }
    if (id.empty()) {
        return 0;
    }
    QuestID quest = GfDataQuest::getListPRTQuestID(id);
    if (quest.empty()) {
        quest = id;
    }
    if (quest.empty()) {
        return 0;
    }
    return QuestListAcc::get()->getListQuestTitle(quest);
}

unsigned int GfQuestUtil::getMsgQuestSummary(QuestID id) {
    if (id.empty()) {
        id = GfQuestManager::getProgressCurrentQuest(QTYPE(0));
    }
    if (id.empty()) {
        return 0;
    }
    QuestID quest = GfDataQuest::getListPRTQuestID(id);
    if (quest.empty()) {
        quest = id;
    }
    if (quest.empty()) {
        return 0;
    }
    return GfDataQuest::getListSummary(quest);
}

unsigned int GfQuestUtil::getMsgQuestNeedFieldSkill(unsigned int index, QuestID id) {
    if (id.empty()) {
        id = GfQuestManager::getCurrentQuest(QTYPE(0));
    }
    if (id.empty()) {
        return 0;
    }
    QuestListAcc* acc = QuestListAcc::get();
    QuestID quest = GfDataQuest::getListPRTQuestID(id);
    if (quest.empty()) {
        quest = id;
    }
    unsigned int hints = GfDataQuest::getListHintsID(quest);
    if (hints != 0) {
        unsigned int skill = acc->getHintsFSkillID(hints, index);
        if (skill != 0) {
            return acc->getFLD_FieldSkillListName(skill);
        }
    }
    return 0;
}

unsigned int GfQuestUtil::getMsgQuestResult(QuestID id) {
    if (id.empty()) {
        id = GfQuestManager::getPrevCompleteQuest();
    }
    QuestID quest = GfDataQuest::getListPRTQuestID(id);
    if (quest.empty()) {
        quest = id;
    }
    if (GfQuestInfo::isQuestFin(quest)) {
        if (GfQuestInfo::getState(quest) == 2) {
            return GfDataQuest::getListResultA(quest);
        }
        if (GfQuestInfo::getState(quest) == 3) {
            return GfDataQuest::getListResultB(quest);
        }
    }
    return 0;
}

// the quest reward row's rewards as texts and numbers (the items' names; with skipPrecious, no precious items); false
// for row 0
bool GfQuestUtil::getReward(GfQuestReward& reward, unsigned int id, bool skipPrecious) {
    reward.m_items.assign(GfQuestReward::Param());
    reward.m_trustBlade = 0;
    if (id == 0) {
        return false;
    }
    QuestListAcc* acc = QuestListAcc::get();
    unsigned int gold = acc->getRewardGold(id);
    if (gold != 0) {
        reward.m_items[0].m_text = "GOLD";
        reward.m_items[0].m_value = gold;
    }
    unsigned int coin = acc->getRewardCoin(id);
    if (coin != 0) {
        reward.m_items[1].m_text = "COIN";
        reward.m_items[1].m_value = coin;
    }
    unsigned int sp = acc->getRewardSp(id);
    if (sp != 0) {
        reward.m_items[2].m_text = "SP";
        reward.m_items[2].m_value = sp;
    }
    unsigned int exp = acc->getRewardEXP(id);
    if (exp != 0) {
        reward.m_items[3].m_text = "EXP";
        reward.m_items[3].m_value = exp;
    }
    unsigned short developZone = acc->getRewardDevelopZone(id);
    unsigned short zone = GfDataMap::getZoneIdForDevelopPoint(developZone);
    unsigned short develop = acc->getRewardDevelopPoint(id);
    if (develop != 0) {
        reward.m_items[4].m_text = "DEVELOP";
        reward.m_items[4].m_low = develop;
        reward.m_items[4].m_high = zone;
    }
    unsigned short trust = acc->getRewardTrustPoint(id);
    if (trust != 0) {
        reward.m_items[5].m_text = "TRUST";
        reward.m_items[5].m_low = trust;
    }
    unsigned short mercenaries = acc->getRewardMercenariesPoint(id);
    if (mercenaries != 0) {
        reward.m_items[7].m_text = "MERCE";
        reward.m_items[7].m_low = mercenaries;
    }
    unsigned short category = acc->getRewardIdeaCategory(id);
    unsigned short idea = acc->getRewardIdeaValue(id);
    if (idea != 0) {
        reward.m_items[6].m_text = "IDEA";
        reward.m_items[6].m_low = idea;
        reward.m_items[6].m_high = category;
    }
    for (unsigned int i = 0; i < 4; i++) {
        unsigned short item = acc->getRewardItemID(id, i);
        unsigned short number = acc->getRewardItemNumber(id, i);
        if (skipPrecious && GfItemUtil::isPrecious(item)) {
            continue;
        }
        if (number != 0) {
            reward.m_items[8 + i].m_text = GfDataItem::getName(item);
            reward.m_items[8 + i].m_low = item;
            reward.m_items[8 + i].m_high = number;
        }
    }
    return true;
}

bool GfQuestUtil::isReduceHpObj(GF_OBJ_HANDLE* handle) {
    QuestID id = GfQuestManager::getProgressCurrentQuest(QTYPE(0));
    if (id.empty()) {
        return false;
    }
    return GfQuestTask::isReduceHpObj(id, handle);
}

void GfQuestUtil::execReward(const GfQuestReward& reward) {
    SCOM_ADD_MONEY::create(reward.m_items[0].m_value);
    SCOM_ADD_COIN::create(reward.m_items[1].m_value);
    SCOM_ADD_SP::create(reinterpret_cast<GF_OBJ_HANDLE*>(-1), reward.m_items[2].m_value);
    SCOM_ADD_EXP::createInnExp(reward.m_items[3].m_value);
    SCOM_ADD_DEVELOP::create(static_cast<unsigned short>(reward.m_items[4].getDevelopZone()),
                             static_cast<unsigned short>(reward.m_items[4].m_value));
    SCOM_ADD_TRUST::create(reward.m_trustBlade, static_cast<unsigned short>(reward.m_items[5].m_value));
    SCOM_ADD_MERCENARIES_POINT::create(static_cast<unsigned short>(reward.m_items[7].m_value));
    for (int i = 8; i < 12; i++) {
        SCOM_ADD_ITEM::create(reward.m_items[i].m_low, reward.m_items[i].m_high);
    }
    // the idea (item 6: category in the high half, points in the low half) goes to the trust blade's driver
    if (reward.m_trustBlade != 0) {
        SCOM_ADD_IDEA::create(GfDataBlade::getCreator(reward.m_trustBlade), reward.m_items[6].m_high,
                              reward.m_items[6].m_low);
    } else {
        SCOM_ADD_IDEA::create(reinterpret_cast<GF_OBJ_HANDLE*>(-1), reward.m_items[6].m_high,
                              reward.m_items[6].m_low);
    }
}

void GfQuestUtil::addOrderParentQuest(QuestID id) {
    SDataGame* data = GfDataManager::getDataGame();
    removeOrderParentQuest(id);
    if (data->m_orderParentQuestCount < 256) {
        data->m_orderParentQuests[data->m_orderParentQuestCount++] = id;
    }
}

void GfQuestUtil::removeOrderParentQuest(QuestID id) {
    SDataGame* data = GfDataManager::getDataGame();
    for (unsigned long i = 0; i < data->m_orderParentQuestCount; i++) {
        if (data->m_orderParentQuests[i] == id) {
            for (unsigned int j = i; j < data->m_orderParentQuestCount - 1; j++) {
                data->m_orderParentQuests[j] = data->m_orderParentQuests[j + 1];
            }
            data->m_orderParentQuestCount--;
            return;
        }
    }
}

void GfQuestUtil::questCompleteItem(QuestID id) {
    QuestListAcc* acc = QuestListAcc::get();
    unsigned int lost = acc->getListItemLost(id);
    if (lost == 0) {
        return;
    }
    unsigned int item = acc->getUseItemID(lost);
    unsigned int category = acc->getUseCategory(lost);
    int number = acc->getUseItemNumber(lost);
    if (item != 0) {
        GfItemUtil::addItemBox(item, -number);
        if (GfDataItem::isNoMultiple(item) && GfItemUtil::getItemBoxCount(item) == 0) {
            GfDataItem::setNoMultiple(item, false);
        }
        return;
    }
    if (category == 0) {
        return;
    }
    unsigned int begin;
    unsigned int end;
    if (!GfDataItem::getItemBdatCount(begin, end, ItemType::Type(category))) {
        return;
    }
    for (int i = 0; i < number; i++) {
        unsigned int most = begin;
        unsigned int mostCount = GfItemUtil::getItemBoxCount(begin);
        for (unsigned int other = begin + 1; other < end; other++) {
            unsigned int count = GfItemUtil::getItemBoxCount(other);
            if (count >= mostCount) {
                most = other;
                mostCount = count;
            }
        }
        if (mostCount == 0) {
            break;
        }
        GfItemUtil::addItemBox(most, -1);
    }
}

QuestID GfQuestUtil::getLastOrderCategoryQuest(QTYPE type) {
    SDataGame* data = GfDataManager::getDataGame();
    if (data->m_orderParentQuestCount != 0) {
        for (int i = data->m_orderParentQuestCount; i > 0; i--) {
            if (GfDataQuest::getListQuestCategory(data->m_orderParentQuests[i - 1]) == type) {
                return data->m_orderParentQuests[i - 1];
            }
        }
    }
    return QuestID();
}

QuestID GfQuestUtil::getLastOrderInvalidCategoryQuest(QTYPE type) {
    SDataGame* data = GfDataManager::getDataGame();
    if (data->m_orderParentQuestCount != 0) {
        for (int i = data->m_orderParentQuestCount; i > 0; i--) {
            if (GfDataQuest::getQuestCategory(data->m_orderParentQuests[i - 1]) != type) {
                return data->m_orderParentQuests[i - 1];
            }
        }
    }
    return QuestID();
}

QuestID GfQuestUtil::getLastOrderParentQuest() {
    SDataGame* data = GfDataManager::getDataGame();
    if (data->m_orderParentQuestCount == 0) {
        return QuestID();
    }
    return data->m_orderParentQuests[data->m_orderParentQuestCount - 1];
}

void GfQuestUtil::clearOrderParentQuest() {
    GfDataManager::getDataGame()->m_orderParentQuestCount = 0;
}

bool GfQuestUtil::getNeedCharacterByQuestTask(mm::mtl::FixedVector<unsigned short, 32>& characters, QuestID id,
                                              unsigned int task) {
    characters.clear();
    if (GfQuestInfo::isParent(id)) {
        id = GfQuestInfo::getProgressQuest(id);
    }
    QuestListAcc* acc = QuestListAcc::get();
    unsigned int condition = acc->getTaskTaskCondition(acc->getListPurposeID(id), task);
    QuestListAcc::get();  // the original fetches the accessor once more and does not use it
    if (condition != 0) {
        GfBdatCond* cond = mm::mtl::PtrSingleton<GfBdatCond>::get();
        for (unsigned int i = 0; i < 8; i++) {
            if (cond->getConditionListConditionType(condition, i) != 6) {
                continue;
            }
            unsigned int party = cond->getConditionListCondition(condition, i);
            if (party == 0 || cond->getConditionPTCategory(party) != 0) {
                continue;
            }
            for (unsigned int slot = 0; slot < 3; slot++) {
                unsigned int pc = cond->getConditionPTPCID(party, slot);
                if (pc != 0) {
                    characters.push_back(pc);
                }
            }
        }
    }
    return characters.size() != 0;
}

// the end check of the quest gimmick row (getGimmickStart..getGimmickEnd) whose id column for
// the gimmick's type holds the id; 0 for an unlisted type or id
int GfQuestUtil::getGimmickTaskEndCheck(gmk::GmkType type, unsigned int gimmickId) {
    if (gimmickId == 0) {
        return 0;
    }
    QuestListAcc* acc = QuestListAcc::get();
    unsigned int start = acc->getGimmickStart();
    if (start == 0) {
        return 0;
    }
    unsigned int end = acc->getGimmickEnd();
    if (start >= end) {
        return 0;
    }
    switch (type) {
    case 9:
        for (unsigned int i = start; i < end; i++) {
            if (acc->getGimmickTboxPopID(i) == gimmickId) {
                return acc->getGimmickEndCheck(i);
            }
        }
        break;
    case 0x1C:
        for (unsigned int i = start; i < end; i++) {
            if (acc->getGimmickCollectionPopID(i) == gimmickId) {
                return acc->getGimmickEndCheck(i);
            }
        }
        break;
    case 0x1F:
        for (unsigned int i = start; i < end; i++) {
            if (acc->getGimmickSalvagePointID(i) == gimmickId) {
                return acc->getGimmickEndCheck(i);
            }
        }
        break;
    case 0x21:
        for (unsigned int i = start; i < end; i++) {
            if (acc->getGimmickMapGimmickID(i) == gimmickId) {
                return acc->getGimmickEndCheck(i);
            }
        }
        break;
    case 0x25:
        for (unsigned int i = start; i < end; i++) {
            if (acc->getGimmickJumpGimmickID(i) == gimmickId) {
                return acc->getGimmickEndCheck(i);
            }
        }
        break;
    case 0x26:
        for (unsigned int i = start; i < end; i++) {
            if (acc->getGimmickWarpGimmickID(i) == gimmickId) {
                return acc->getGimmickEndCheck(i);
            }
        }
        break;
    case 0x29:
        for (unsigned int i = start; i < end; i++) {
            if (acc->getGimmickDoorGimmickID(i) == gimmickId) {
                return acc->getGimmickEndCheck(i);
            }
        }
        break;
    case 0x2A:
        for (unsigned int i = start; i < end; i++) {
            if (acc->getGimmickElevatorGimmickID(i) == gimmickId) {
                return acc->getGimmickEndCheck(i);
            }
        }
        break;
    case 0x3A:
        for (unsigned int i = start; i < end; i++) {
            if (acc->getGimmickEnemyWaveID(i) == gimmickId) {
                return acc->getGimmickEndCheck(i);
            }
        }
        break;
    case 0x3E:
        for (unsigned int i = start; i < end; i++) {
            if (acc->getGimmickCampPopID(i) == gimmickId) {
                return acc->getGimmickEndCheck(i);
            }
        }
        break;
    }
    return 0;
}

unsigned short GfQuestUtil::getBladeID(QuestID id) {
    AchievQuest* quest = GfDataQuest::getAchievQuest(id);
    if (quest == nullptr) {
        return 0;
    }
    return quest->m_blade;
}

void GfQuestUtil::addTaskHanyouCount(unsigned int purposeId, unsigned int task, unsigned int add) {
    if (purposeId == 0) {
        return;
    }
    QuestTaskParam param(QuestID(), task, purposeId, TASK_STATE(0));
    unsigned int type;
    unsigned int flag;
    unsigned int count;
    unsigned int limit;
    if (!GfDataQuest::getHanyouFlg(type, flag, count, limit, param)) {
        return;
    }
    unsigned int value = 0;
    if (type == 8) {
        value = GfGameFlag::getLocal(8, flag);
    } else if (type == 16) {
        value = GfGameFlag::getLocal(16, flag);
    }
    if (value == limit) {
        return;
    }
    unsigned int next = value + add;
    if (next > limit) {
        next = limit;
    }
    if (value == next) {
        return;
    }
    if (type == 8) {
        GfGameFlag::setLocal(8, flag, next);
    } else if (type == 16) {
        GfGameFlag::setLocal(16, flag, next);
    }
    param.m_questId = GfQuestManager::getOrderQuestId(purposeId);
    GfQuestManager::eventChangeTaskState(param);
}

bool GfQuestUtil::getDummyTalkGroup(unsigned int& group, unsigned int& bit, unsigned int mapId, unsigned int npcId,
                                    QuestID questId) {
    if (GfGameManager::getMapID() != mapId || !GfQuestInfo::isQuestProgress(questId)) {
        return false;
    }
    QuestListAcc* acc = QuestListAcc::get();
    for (unsigned int task = 0; task < 4; task++) {
        QuestTaskParam param(questId, task, TASK_STATE(0));
        if (param.m_taskType != 6 || !GfQuestTask::isEnableTaskCondition(param)) {
            continue;
        }
        unsigned int dummy = acc->getTalkDummyGroup(param.m_taskId);
        if (dummy == 0) {
            continue;
        }
        for (unsigned int i = 0; i < 8; i++) {
            if (acc->getDummyGroupNpcID(dummy, i) == npcId) {
                group = dummy;
                bit = i;
                return true;
            }
        }
    }
    return false;
}

bool GfQuestUtil::getTalkNpcInfo(unsigned int& condId, unsigned int npc, QuestID quest) {
    QuestListAcc* acc = QuestListAcc::get();
    for (unsigned int task = 0; task < 4; task++) {
        QuestTaskParam param(quest, task, TASK_STATE(0));
        if (param.m_taskType == 6 && acc->getTalkNpcID(param.m_taskId) == npc &&
            acc->getTalkMapID(param.m_taskId) == GfGameManager::getMapID()) {
            condId = task;
            return true;
        }
    }
    return false;
}

void GfQuestUtil::incFieldSkillTask(unsigned int blade, unsigned int skill) {
    QuestListAcc* acc = QuestListAcc::get();
    for (unsigned int line = 0; line < 10; line++) {
        AchievInfo* info = GfDataBlade::getAchievInfo(blade, line);
        if (info->m_achievementId == 0) {
            continue;
        }
        for (unsigned int level = 1; level <= 5; level++) {
            AchievQuest& quest = info->m_quests[level - 1];
            if (quest.m_countType != 11) {
                continue;
            }
            if (!GfQuestInfo::isQuestOrder(quest.m_questId) || quest.isCountComplete()) {
                continue;
            }
            QuestTaskParam param(GfDataQuest::getListNextQuestA(quest.m_questId), 0, TASK_STATE(0));
            if (acc->getFieldSkillCountFieldSkillID(param.m_taskId) == skill) {
                quest.incleseCount(1);
                GfQuestTask::updateQuestTask(quest.m_questId);
                return;
            }
        }
    }
}

int GfQuestUtil::getClearChildQuest(QuestID id) {
    if (!GfQuestInfo::isParent(id)) {
        return 0;
    }
    int count = 0;
    fn_710037CB50(count, GfDataQuest::getListNextQuestA(id));
    return count;
}

static void fn_710037CB50(int& count, QuestID id) {
    if (GfQuestInfo::getState(id) > 1) {
        count++;
        QuestID next = GfDataQuest::getListNextQuestA(id);
        if (!next.empty()) {
            fn_710037CB50(count, next);
        }
        QuestID other = GfDataQuest::getListNextQuestB(id);
        if (!other.empty()) {
            fn_710037CB50(count, other);
        }
    }
}

int GfQuestUtil::getEnemyPopRemainNumber(unsigned int enemy) {
    bool wanted = false;
    QuestID id = GfQuestManager::getProgressCurrentQuest(QTYPE(0));
    if (!id.empty()) {
        int remain = fn_710037CD20(id, enemy);
        wanted = remain >= 0;
        if (remain > 0) {
            return remain;
        }
    }
    unsigned int max = GfQuestManager::getOrderQuestMax();
    for (unsigned int i = 0; i < max; i++) {
        id = GfQuestManager::getOrderQuest(i);
        int remain = fn_710037CD20(id, enemy);
        if (remain > 0) {
            return remain;
        }
        if (remain == 0) {
            wanted = true;
        }
    }
    return wanted ? 0 : -1;
}

static int fn_710037CD20(QuestID id, unsigned int enemy) {
    QuestListAcc* acc = QuestListAcc::get();
    if (acc->getListAutoStart(GfQuestInfo::getParentQuest(id)) != 0) {
        return -1;
    }
    unsigned int genus = GfBdatRsc::get()->getRscEnTypeGenus(GfDataEnemy::getRscIdByArrangeId(enemy));
    for (unsigned int i = 0; i < 4; i++) {
        QuestTaskParam param(id, i, TASK_STATE(0));
        if (param.m_taskType != 1) {
            break;
        }
        bool found = false;
        unsigned int target = acc->getBattleEnemyID(param.m_taskId);
        if (target != 0) {
            found = target == enemy;
        } else {
            unsigned int group = acc->getBattleEnemyGroupID(param.m_taskId);
            if (group != 0) {
                GfBdatChrEnParam* enParam = GfBdatChrEnParam::get();
                for (unsigned int slot = 0; slot < 12; slot++) {
                    if (enParam->getEnemyGroupEnemyID(group, slot) == enemy) {
                        found = true;
                        break;
                    }
                }
            } else {
                unsigned int species = acc->getBattleEnemySpeciesID(param.m_taskId);
                found = species != 0 && species == genus;
            }
        }
        if (found) {
            unsigned int count = GfQuestInfo::getSuppressCount(param);
            unsigned int limit = GfQuestInfo::getSuppressLimit(param);
            return limit > count ? limit - count : 0;
        }
    }
    return -1;
}

void GfQuestUtil::setupNewGameParam() {
    fn_710037CFC0(QTYPE(1));
    fn_710037CFC0(QTYPE(3));
    fn_710037CFC0(QTYPE(2));
}

static void fn_710037CFC0(QTYPE type) {
    QuestListAcc* acc = QuestListAcc::get();
    for (qlist_iterator it = acc->begin(type); it != acc->end(type); ++it) {
        if (!GfQuestInfo::isParent(it.getQuestID())) {
            continue;
        }
        unsigned short id = it.getQuestID().m_id;
        unsigned long count;
        const unsigned short* keep;
        if (GfGameManager::isGameTypeIra()) {
            keep = s_newGameKeepQuestsMode;
            count = 6;
        } else {
            keep = s_newGameKeepQuests;
            count = 2;
        }
        bool kept = false;
        for (long i = 0; i < count; i++) {
            if (keep[i] == id) {
                kept = true;
                break;
            }
        }
        if (!kept) {
            GfQuestManager::resetQuest(it.getQuestID());
        }
    }
}

bool GfQuestUtil::getResultIdea(unsigned int& idea, unsigned int& count, unsigned int blade, unsigned int line,
                                unsigned int level) {
    AchievInfo* info = GfDataBlade::getAchievInfo(blade, line);
    bool result = false;
    if (info->m_achievementId != 0) {
        GfQuestReward reward;
        if (GfQuestManager::getRewardItem(reward, info->m_quests[level - 1].m_questId, true)) {
            count = reward.m_items[6].m_low;
            if (count != 0) {
                idea = reward.m_items[6].m_high;
                result = true;
            }
        }
    }
    return result;
}

bool GfQuestUtil::getTaskMap(mm::mtl::FixedArray<unsigned short, 4>& maps, QuestID id) {
    if (id.empty()) {
        return false;
    }
    if (GfQuestInfo::isParent(id)) {
        return false;
    }
    for (unsigned int task = 0; task < 4; task++) {
        QuestTaskParam param(id, task, TASK_STATE(0));
        maps[task] = GfQuestTask::getTaskMap(param);
        if (maps[task] == 0) {
            mm::mtl::FixedVector<QuestID, 16> links;
            GfQuestManager::getLinkQuest(links, id);
            for (QuestID& link : links) {
                if (link == id) {
                    continue;
                }
                QuestTaskParam linked(GfDataQuest::getListNextQuestA(link), task, TASK_STATE(0));
                maps[task] = GfQuestTask::getTaskMap(linked);
                if (maps[task] != 0) {
                    break;
                }
            }
        }
    }
    return true;
}

void GfQuestUtil::applyNeedFollowQuestTask(QuestID id) {
    if (id.empty() || GfQuestInfo::isParent(id)) {
        return;
    }
    for (unsigned int task = 0; task < 4; task++) {
        QuestTaskParam param(id, task, TASK_STATE(0));
        if (param.m_taskType != 3) {
            continue;
        }
        unsigned int item = QuestListAcc::get()->getCollectItemID(param.m_taskId);
        if (item == 0) {
            continue;
        }
        unsigned int limit = GfQuestInfo::getCollectUseLimit(param);
        if (limit == 0) {
            continue;
        }
        unsigned int count = GfQuestInfo::getCollectUseCount(param);
        if (limit > count) {
            unsigned int rest = limit - count;
            if (static_cast<unsigned int>(GfItemUtil::getItemBoxCount(item)) >= limit) {
                for (unsigned int i = 0; i < rest; i++) {
                    GfQuestInfo::incCollectUseCount(param, item);
                }
            }
        }
    }
}

void GfQuestUtil::applyNeedFollowQuestState() {
    if (GfQuestInfo::getState(QuestID(0x13BB)) >= 2 && GfQuestInfo::getState(QuestID(0x13BC)) == 0) {
        if (GfQuestManager* manager = mm::mtl::PtrSingleton<GfQuestManager>::get()) {
            manager->acceptOrder(QuestID(0x13BC));
        }
    }
    if (GfQuestInfo::getState(QuestID(0x14E2)) >= 2 && GfQuestInfo::getState(QuestID(0x14D1)) == 0) {
        GfQuestManager::resetQuest(QuestID(0x14E2));
        if (GfQuestManager* manager = mm::mtl::PtrSingleton<GfQuestManager>::get()) {
            manager->acceptOrder(QuestID(0x14E2));
        }
    }
    if (GfGameFlag::getLocal(1, 0xC5E3) == 0 && GfGameFlag::getLocal(1, 0xC424) == 1) {
        GfGameFlag::setLocal(1, 0xC5E3, 1);
        unsigned int value = GfGameFlag::getLocal(8, 0x85B);
        if (value < 0xFF) {
            value++;
        }
        GfGameFlag::setLocal(8, 0x85B, value);
    }
}

void fn_710037DA10(const QuestTaskParam& param, unsigned int& total, unsigned int& met) {
    QuestListAcc* acc = QuestListAcc::get();
    if (param.m_taskType != 10) {
        return;
    }
    GfBdatCond* cond = mm::mtl::PtrSingleton<GfBdatCond>::get();
    unsigned int id = acc->getConditionConditionID(param.m_taskId);
    if (id == 0 || cond->getConditionListPremise(id) != 0) {
        return;
    }
    for (unsigned int i = 0; i < 8; i++) {
        if (cond->getConditionListConditionType(id, i) != 4) {
            continue;
        }
        unsigned int flag = cond->getConditionListCondition(id, i);
        if (flag == 0 || flag == 0x581) {
            continue;
        }
        total++;
        if (GfGameCond::isFlag(flag, nullptr, nullptr)) {
            met++;
        }
    }
}

void fn_710037DD70(const QuestTaskParam& param, unsigned int& min, unsigned int& value) {
    QuestListAcc* acc = QuestListAcc::get();
    if (param.m_taskType != 10) {
        return;
    }
    GfBdatCond* cond = mm::mtl::PtrSingleton<GfBdatCond>::get();
    unsigned int id = acc->getConditionConditionID(param.m_taskId);
    if (id == 0) {
        return;
    }
    if (cond->getConditionListConditionType(id, 0) != 4) {
        return;
    }
    unsigned int flag = cond->getConditionListCondition(id, 0);
    if (flag == 0) {
        return;
    }
    min = cond->getConditionFlagFlagMin(flag);
    value = GfGameFlag::getLocal(8, cond->getConditionFlagFlagID(flag));
    value = value > min ? min : value;
}

}  // namespace gf
