#include "gf/SDataPouch.h"
#include "gf/GfDataBladeArts.h"
#include "gf/GfKizunaringBlade.h"
#include "gf/GfDataDriver.h"
#include "gf/GfEquipUtil.h"
#include "classes/gf/GfQuestManager.h"
#include "gf/GfPouchUtil.h"
#include "gf/GfRecipeOrbUtil.h"
#include "classes/gf/GfItemBox.h"
#include "gf/GfDataItem.h"
#include "gf/GfItemUtil.h"
#include "gf/GfDataBlade.h"
#include "gf/GfEquipUtil.h"
#include "classes/gf/GfEvent.h"
#include "classes/gf/GfBdatItem.h"
#include "classes/gf/GfGameCond.h"
#include "gf/GfDataDriver.h"
#include "gf/GfDataDevelop.h"
#include "classes/gf/GfBdatShop.h"
#include "classes/gf/GfGameManager.h"
#include "gf/GfReqCommand.h"
#include "gf/GfKizunaringBlade.h"
#include "gf/GfQuestInfo.h"
#include "gf/QuestListAcc.h"
#include "gf/AchievQuest.h"
#include "classes/gf/GfQuestManager.h"
#include "gf/GfPouchUtil.h"
#include "gf/GfRecipeOrbUtil.h"
#include "gf/SDataPouch.h"
#include "classes/gf/DataParamAcc.h"
#include "gf/GfDataAchievement.h"
#include "gf/GfDataBladeSkill.h"
#include "gf/GfDataBladeArts.h"
#include "gf/GfDataFieldSkill.h"
#include "gf/GfDataUtil.h"
#include "gf/OwnerBonus.h"
#include "classes/gf/GfBdatBtl.h"
#include "gf/GfDataDriverArts.h"
#include "classes/gf/SCOM_ADD_MONEY.h"
#include "classes/gf/SCOM_POPUP.h"
#include "classes/gf/SCOM_FIELD_VOICE.h"
#include "classes/gf/SCOM_ITEM_USE.h"
#include "classes/gf/SCOM_ADD_TRUST.h"
#include "classes/gf/SCOM_ACHIEV_INC.h"
#include "fw/UpdateInfo.h"
#include "gf/GfShopUtil.h"
#include "classes/gf/GfItemManager.h"
#include "gf/GfUtil.h"
#include "mm/mtl/FixStr.h"
#include "gf/GfDataShop.h"
#include "gf/GfAchievStats.h"
#include "classes/gf/SCOM_ADD_DEVELOP.h"
#include "gf/GfKizunaringUtil.h"
#include "gf/GfQuestReward.h"
#include "gf/GfQuestTask.h"
#include "gf/GfDataQuest.h"
#include "gf/GfGameUtil.h"
#include "gf/GfQuestUtil.h"

namespace gf {

// The helper is inferred (no symbol names it): the quests' resets come out as the original's only from an inlined
// function (its argument copies start fresh each line). The name is not the original's.
static inline void resetAchievQuests(AchievInfo* info) {
    for (int i = 0; i < 5; i++) {
        GfQuestManager::resetQuest(info->m_quests[i].m_questId);
    }
}

void GfKizunaringBlade::removeAchievement(unsigned int blade) {
    if (blade == 0) {
        return;
    }
    for (unsigned int line = 0; line < 10; line++) {
        AchievInfo* info = GfDataBlade::getAchievInfo(blade, line);
        if (info->m_achievementId != 0) {
            resetAchievQuests(info);
        }
    }
}

void GfKizunaringBlade::refreshAchievementCount(unsigned int blade) {
    if (blade == 0) {
        return;
    }
    for (unsigned int line = 0; line < 10; line++) {
        AchievInfo* info = GfDataBlade::getAchievInfo(blade, line);
        if (info->m_achievementId == 0) {
            return;
        }
        for (int i = 0; i < 5; i++) {
            GfQuestTask::refreshTaskParam(GfDataQuest::getListNextQuestA(info->m_quests[i].m_questId));
        }
    }
}

unsigned int GfKizunaringBlade::getReleaseAchievement(unsigned int blade, unsigned int line, unsigned int level) {
    // Proposed name, not the original's: the symbols leave it unnamed (lbl_71009BC0BC). The state by the bits
    // ordered (1), finished (2), released flag (4) and no quest (8).
    static const unsigned int s_releaseState[16] = {1, 2, 3, 0, 4, 4, 4, 4, 0, 0, 0, 0, 4, 0, 0, 0};
    unsigned int state = 1;
    if (blade != 0) {
        AchievInfo* info = GfDataBlade::getAchievInfo(blade, line);
        if (info->m_achievementId == 0) {
            state = 0;
        } else {
            AchievQuest& quest = info->m_quests[level - 1];
            unsigned long bits = GfQuestInfo::isQuestOrder(quest.m_questId);
            bits |= GfQuestInfo::isQuestFin(quest.m_questId) ? 2 : 0;
            bits |= quest.m_flags & 1 ? 4 : 0;
            bits |= quest.m_questId.empty() ? 8 : 0;
            state = s_releaseState[bits];
        }
    }
    if (level == 1 && line == 9) {
        state = 5;
    }
    return state;
}

void GfKizunaringBlade::releaseAchievement(unsigned int blade, unsigned int line, unsigned int level) {
    if (blade == 0) {
        return;
    }
    AchievInfo* info = GfDataBlade::getAchievInfo(blade, line);
    info->m_quests[level - 1].m_flags |= 1;
    if (GfDataBlade::getAchievReleaseLevel(blade, line) < level) {
        GfGameUtil::setAchievementReleaseLevel(blade, line, level);
        if (line == 9 && static_cast<int>(GfDataBlade::getTrustRank(blade)) < static_cast<int>(level)) {
            GfGameUtil::addTrustRankForKizunaRing(blade);
        }
        if (GfDataBlade::isCompleteAchievement(blade)) {
            if (static_cast<int>(GfDataBlade::getTrustRank(blade)) <= 5) {
                GfGameUtil::addTrustRankForKizunaRing(blade);
            }
            GfQuestReward reward;
            if (GfKizunaringUtil::getCompleteKizunaringReward(reward, blade)) {
                GfQuestUtil::execReward(reward);
            }
        }
        for (unsigned int next = level + 1; next <= 5; next++) {
            AchievQuest& quest = info->m_quests[next - 1];
            if (GfQuestInfo::isQuestOrder(quest.m_questId)) {
                int count = GfAchievStats::getAchievementTotalCount(quest);
                if (count >= 1) {
                    quest.setCount(count);
                } else {
                    GfQuestTask::setupOrderTask(quest.m_questId);
                }
                break;
            }
        }
        if (level < 5) {
            AchievQuest& quest = GfDataBlade::getAchievInfo(blade, line)->m_quests[level];
            if (quest.isCountComplete()) {
                GfQuestTask::updateQuestTask(GfDataQuest::getListNextQuestA(quest.m_questId));
            }
        }
    }
    GfAchievStats::checkBladeActivate(info->m_quests[level - 1].m_blade);
}

unsigned int GfKizunaringBlade::getAchievementCategory(unsigned int blade, unsigned int line, unsigned int level) {
    if (blade != 0) {
        unsigned int set = GfDataBlade::getAchievInfo(blade, line)->m_achievementId;
        if (set != 0) {
            unsigned int id = QuestListAcc::get()->getFLD_AchievementSetAchievementID(set, level - 1);
            if (id != 0) {
                return QuestListAcc::get()->getFLD_AchievementListCategory(id);
            }
        }
    }
    return 0;
}

bool GfKizunaringBlade::getAchievementResultMsg(unsigned char*& bdat, unsigned int& id, unsigned int blade,
                                                unsigned int line, unsigned int level) {
    DataParamAcc acc(4, blade, GimmickType(0));
    ACHIEVEMENT_TYPE type;
    unsigned int index;
    GfDataAchievement::getAchievementType(type, index, line);
    if (type == 0) {
        return GfDataBladeArts::getEnhanceCaption(bdat, id, acc.getBladeArts(index, false), level);
    } else if (type == 1) {
        return GfDataBladeSkill::getEnhanceCaption(bdat, id, acc.getBladeSkill(index, false), level);
    } else if (type == 2) {
        return GfDataFieldSkill::getCaption(bdat, id, acc.getFieldSkill(index, false));
    }
    return false;
}

unsigned int GfKizunaringBlade::getAchievementResultEnhance(unsigned int blade, unsigned int line, unsigned int level) {
    DataParamAcc acc(4, blade, GimmickType(0));
    ACHIEVEMENT_TYPE type;
    unsigned int index;
    GfDataAchievement::getAchievementType(type, index, line);
    if (type == 0) {
        return GfDataBladeArts::getEnhance(acc.getBladeArts(index, false), level);
    } else if (type == 1) {
        return GfDataBladeSkill::getEnhance(acc.getBladeSkill(index, false), level);
    }
    return 0;
}

}
