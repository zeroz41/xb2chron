#include "gf/GfDataQuest.h"
#include "classes/gf/GfBdatMsg.h"
#include "classes/gf/GfAllocator.h"
#include "classes/gf/GfDataBdat.h"
#include "plugin/Bdat.h"

namespace gf {
namespace _gfbms {
// what the name getters return for an id outside their table
const char* szEmpty = "";
}  // namespace _gfbms

CBdatWrapper* GfBdatMsg::m_fpBldBladeName;
CBdatWrapper* GfBdatMsg::m_fpBldMerceName;
CBdatWrapper* GfBdatMsg::m_fpFldEnemyName;
CBdatWrapper* GfBdatMsg::m_fpFldNpcName;
CBdatWrapper* GfBdatMsg::m_fpFldQuest;
CBdatWrapper* GfBdatMsg::m_fpFldMapInfo;
CBdatWrapper* GfBdatMsg::m_fpFldLandmark;
CBdatWrapper* GfBdatMsg::m_fpFldFieldSkill;
CBdatWrapper* GfBdatMsg::m_fpItmCollection;
CBdatWrapper* GfBdatMsg::m_fpItmCrystal;
CBdatWrapper* GfBdatMsg::m_fpItmPrecious;
CBdatWrapper* GfBdatMsg::m_fpItmInfo;
CBdatWrapper* GfBdatMsg::m_fpItmEvent;
CBdatWrapper* GfBdatMsg::m_fpItmPcWpn;
CBdatWrapper* GfBdatMsg::m_fpItmPcWpnChip;
CBdatWrapper* GfBdatMsg::m_fpItmPcWpnType;
CBdatWrapper* GfBdatMsg::m_fpItmSalvage;
CBdatWrapper* GfBdatMsg::m_fpItmTresure;
CBdatWrapper* GfBdatMsg::m_fpItmFavorite;
CBdatWrapper* GfBdatMsg::m_fpItmBooster;
CBdatWrapper* GfBdatMsg::m_fpItmOrb;
CBdatWrapper* GfBdatMsg::m_fpItmPcEquip;
CBdatWrapper* GfBdatMsg::m_fpChrDr;
CBdatWrapper* GfBdatMsg::m_fpChrBl;
CBdatWrapper* GfBdatMsg::m_fpBtlClass;
CBdatWrapper* GfBdatMsg::m_fpBlArtsMs;
CBdatWrapper* GfBdatMsg::m_fpBlSpArtsMs;
CBdatWrapper* GfBdatMsg::m_fpBlSkill;
CBdatWrapper* GfBdatMsg::m_fpDrArtsMs;
CBdatWrapper* GfBdatMsg::m_fpBtlEnhanceCap;
CBdatWrapper* GfBdatMsg::m_fpFldQuestNormal;
CBdatWrapper* GfBdatMsg::m_fpFldQuestMini;
CBdatWrapper* GfBdatMsg::m_fpFldQuestBlade;
CBdatWrapper* GfBdatMsg::m_fpFldQuestAchievement;
CBdatWrapper* GfBdatMsg::m_fpFldQuestMercenaries;
CBdatWrapper* GfBdatMsg::m_fpBtlBuffMs;
CBdatWrapper* GfBdatMsg::m_fpBtlBuffCap;
CBdatWrapper* GfBdatMsg::m_fpFldAchievement;
CBdatWrapper* GfBdatMsg::m_fpBtlHanaRole;
CBdatWrapper* GfBdatMsg::m_fpBtlHanaNArts;
CBdatWrapper* GfBdatMsg::m_fpBtlHanaArts;
CBdatWrapper* GfBdatMsg::m_fpBtlHanaAtr;
CBdatWrapper* GfBdatMsg::m_fpBtlHanaAssist;
CBdatWrapper* GfBdatMsg::m_fpBtlSkillDr;
CBdatWrapper* GfBdatMsg::m_fpBtlEnGenus;

GfBdatMsg::GfBdatMsg() {
    m_fpBldBladeName = nullptr;
    m_fpBldMerceName = nullptr;
    m_fpFldEnemyName = nullptr;
    m_fpFldNpcName = nullptr;
    m_fpFldQuest = nullptr;
    m_fpFldMapInfo = nullptr;
    m_fpFldLandmark = nullptr;
    m_fpFldFieldSkill = nullptr;
    m_fpFldAchievement = nullptr;
    m_fpItmCollection = nullptr;
    m_fpItmCrystal = nullptr;
    m_fpItmPrecious = nullptr;
    m_fpItmInfo = nullptr;
    m_fpItmEvent = nullptr;
    m_fpItmPcWpn = nullptr;
    m_fpItmPcWpnChip = nullptr;
    m_fpItmPcWpnType = nullptr;
    m_fpItmSalvage = nullptr;
    m_fpItmTresure = nullptr;
    m_fpItmFavorite = nullptr;
    m_fpItmBooster = nullptr;
    m_fpItmOrb = nullptr;
    m_fpItmPcEquip = nullptr;
    m_fpChrDr = nullptr;
    m_fpChrBl = nullptr;
    m_fpBtlClass = nullptr;
    m_fpBlArtsMs = nullptr;
    m_fpBlSpArtsMs = nullptr;
    m_fpBlSkill = nullptr;
    m_fpDrArtsMs = nullptr;
    m_fpBtlEnhanceCap = nullptr;
    m_fpFldQuestNormal = nullptr;
    m_fpFldQuestMini = nullptr;
    m_fpFldQuestBlade = nullptr;
    m_fpFldQuestAchievement = nullptr;
    m_fpFldQuestMercenaries = nullptr;
    m_fpBtlBuffMs = nullptr;
    m_fpBtlBuffCap = nullptr;
    m_fpBtlHanaRole = nullptr;
    m_fpBtlHanaNArts = nullptr;
    m_fpBtlHanaArts = nullptr;
    m_fpBtlHanaAtr = nullptr;
    m_fpBtlHanaAssist = nullptr;
    m_fpBtlSkillDr = nullptr;
    m_fpBtlEnGenus = nullptr;
    bdatRefresh();
}

GfBdatMsg::~GfBdatMsg() {
    destroyFP();
}

// a message file's block, released
#define DELETE_FP(fp) \
    if (fp != nullptr) { \
        delete fp; \
        fp = nullptr; \
    }

void GfBdatMsg::destroyFP() {
    DELETE_FP(m_fpBtlEnGenus);
    DELETE_FP(m_fpBldMerceName);
    DELETE_FP(m_fpBldBladeName);
    DELETE_FP(m_fpFldEnemyName);
    DELETE_FP(m_fpFldNpcName);
    DELETE_FP(m_fpFldQuest);
    DELETE_FP(m_fpFldMapInfo);
    DELETE_FP(m_fpFldLandmark);
    DELETE_FP(m_fpFldFieldSkill);
    DELETE_FP(m_fpFldAchievement);
    DELETE_FP(m_fpItmCollection);
    DELETE_FP(m_fpItmCrystal);
    DELETE_FP(m_fpItmPrecious);
    DELETE_FP(m_fpItmInfo);
    DELETE_FP(m_fpItmEvent);
    DELETE_FP(m_fpItmPcWpn);
    DELETE_FP(m_fpItmPcWpnChip);
    DELETE_FP(m_fpItmPcWpnType);
    DELETE_FP(m_fpItmSalvage);
    DELETE_FP(m_fpItmTresure);
    DELETE_FP(m_fpItmFavorite);
    DELETE_FP(m_fpItmBooster);
    DELETE_FP(m_fpItmOrb);
    DELETE_FP(m_fpItmPcEquip);
    DELETE_FP(m_fpChrDr);
    DELETE_FP(m_fpChrBl);
    DELETE_FP(m_fpBtlClass);
    DELETE_FP(m_fpBlArtsMs);
    DELETE_FP(m_fpBlSpArtsMs);
    DELETE_FP(m_fpBlSkill);
    DELETE_FP(m_fpDrArtsMs);
    DELETE_FP(m_fpBtlEnhanceCap);
    DELETE_FP(m_fpFldQuestNormal);
    DELETE_FP(m_fpFldQuestMini);
    DELETE_FP(m_fpFldQuestBlade);
    DELETE_FP(m_fpFldQuestAchievement);
    DELETE_FP(m_fpFldQuestMercenaries);
    DELETE_FP(m_fpBtlBuffMs);
    DELETE_FP(m_fpBtlBuffCap);
    DELETE_FP(m_fpBtlHanaRole);
    DELETE_FP(m_fpBtlHanaNArts);
    DELETE_FP(m_fpBtlHanaArts);
    DELETE_FP(m_fpBtlHanaAtr);
    DELETE_FP(m_fpBtlHanaAssist);
    DELETE_FP(m_fpBtlSkillDr);
}

// one message file's block, allocated where the statement is
#define NEW_FP(id) new (getAllocator(ALLOCATOR(1)), GF_NEW_FILE, GF_NEW_LINE, 8) CBdatWrapper(GfDataBdat::getFP(id))

void GfBdatMsg::createFP() {
#line 188
    m_fpBldBladeName = NEW_FP(BDAT_bld_bladename);
    m_fpBldMerceName = NEW_FP(BDAT_bld_mercename);
    m_fpFldEnemyName = NEW_FP(BDAT_fld_enemyname);
    m_fpFldNpcName = NEW_FP(BDAT_fld_npcname);
    m_fpFldQuest = NEW_FP(BDAT_fld_quest);
    m_fpFldMapInfo = NEW_FP(BDAT_fld_mapinfo);
    m_fpFldLandmark = NEW_FP(BDAT_fld_landmark);
    m_fpFldFieldSkill = NEW_FP(BDAT_fld_fieldskilltxt);
    m_fpFldAchievement = NEW_FP(BDAT_fld_achievementtxt);
    m_fpItmCollection = NEW_FP(BDAT_itm_collection);
    m_fpItmCrystal = NEW_FP(BDAT_itm_crystal);
    m_fpItmPrecious = NEW_FP(BDAT_itm_precious);
    m_fpItmInfo = NEW_FP(BDAT_itm_info);
    m_fpItmEvent = NEW_FP(BDAT_itm_evt);
    m_fpItmPcWpn = NEW_FP(BDAT_itm_pcwpn_ms);
    m_fpItmPcWpnChip = NEW_FP(BDAT_itm_pcwpnchip_ms);
    m_fpItmPcWpnType = NEW_FP(BDAT_itm_pcwpntype_ms);
    m_fpItmSalvage = NEW_FP(BDAT_itm_salvage);
    m_fpItmTresure = NEW_FP(BDAT_itm_tresure);
    m_fpItmFavorite = NEW_FP(BDAT_itm_favorite);
    m_fpItmBooster = NEW_FP(BDAT_itm_booster);
    m_fpItmOrb = NEW_FP(BDAT_itm_orb);
    m_fpItmPcEquip = NEW_FP(BDAT_itm_pcequip);
    m_fpChrDr = NEW_FP(BDAT_chr_dr_ms);
    m_fpChrBl = NEW_FP(BDAT_chr_bl_ms);
    m_fpBtlClass = NEW_FP(BDAT_btl_class_ms);
    m_fpBlArtsMs = NEW_FP(BDAT_btl_arts_bl_ms);
    m_fpBlSpArtsMs = NEW_FP(BDAT_btl_arts_blsp_ms);
    m_fpBlSkill = NEW_FP(BDAT_btl_skill_bl_name);
    m_fpDrArtsMs = NEW_FP(BDAT_btl_arts_dr_ms);
    m_fpBtlEnhanceCap = NEW_FP(BDAT_btl_enhance_cap);
    m_fpFldQuestNormal = NEW_FP(BDAT_fld_quest_normal);
    m_fpFldQuestMini = NEW_FP(BDAT_fld_quest_mini);
    m_fpFldQuestBlade = NEW_FP(BDAT_fld_quest_blade);
    m_fpFldQuestAchievement = NEW_FP(BDAT_fld_quest_achievement);
    m_fpFldQuestMercenaries = NEW_FP(BDAT_fld_quest_mercenaries);
    m_fpBtlBuffMs = NEW_FP(BDAT_btl_buff_ms);
    m_fpBtlBuffCap = NEW_FP(BDAT_btl_buff_cap);
    m_fpBtlHanaRole = NEW_FP(BDAT_itm_hana_role_ms);
    m_fpBtlHanaNArts = NEW_FP(BDAT_itm_hana_narts_set_ms);
    m_fpBtlHanaArts = NEW_FP(BDAT_itm_hana_arts_enh_ms);
    m_fpBtlHanaAtr = NEW_FP(BDAT_itm_hana_atr_ms);
    m_fpBtlHanaAssist = NEW_FP(BDAT_itm_hana_assist_ms);
    m_fpBtlSkillDr = NEW_FP(BDAT_btl_skill_dr_name);
    m_fpBtlEnGenus = NEW_FP(BDAT_btl_engenus_ms);
}

void GfBdatMsg::bdatRefresh() {
    destroyFP();
    createFP();
}

unsigned char* GfBdatMsg::getFpEnemy() {
    return m_fpFldEnemyName->m_fp;
}

const char* GfBdatMsg::getNameQuest(QuestID quest, unsigned int id) {
    switch (GfDataQuest::getListQuestCategory(quest)) {
    case 1:
        return Bdat::getMSText(m_fpFldQuest->m_fp, id);
    case 2:
        return Bdat::getMSText(m_fpFldQuestBlade->m_fp, id);
    case 3:
        if (quest.m_id < 2000) {
            return Bdat::getMSText(m_fpFldQuestMini->m_fp, id);
        }
        return Bdat::getMSText(m_fpFldQuestNormal->m_fp, id);
    case 4:
        return Bdat::getMSText(m_fpFldQuest->m_fp, id);
    case 5:
        return Bdat::getMSText(m_fpFldQuestMercenaries->m_fp, id);
    case 6:
        return Bdat::getMSText(m_fpFldQuestAchievement->m_fp, id);
    default:
        return Bdat::getMSText(m_fpFldQuest->m_fp, id);
    }
}

unsigned char* GfBdatMsg::getFpQuest(QuestID quest) {
    switch (GfDataQuest::getListQuestCategory(quest)) {
    case 1:
        return m_fpFldQuest->m_fp;
    case 2:
        return m_fpFldQuestBlade->m_fp;
    case 3:
        if (quest.m_id < 2000) {
            return m_fpFldQuestMini->m_fp;
        }
        return m_fpFldQuestNormal->m_fp;
    case 4:
        return m_fpFldQuest->m_fp;
    case 5:
        return m_fpFldQuestMercenaries->m_fp;
    case 6:
        return m_fpFldQuestAchievement->m_fp;
    default:
        return m_fpFldQuest->m_fp;
    }
}

unsigned char* GfBdatMsg::getFpQuest(unsigned int id) {
    if (id < 1000) {
        return m_fpFldQuest->m_fp;
    }
    if (id < 2000) {
        return m_fpFldQuestMini->m_fp;
    }
    if (id < 4000) {
        return m_fpFldQuestNormal->m_fp;
    }
    if (id < 6000) {
        return m_fpFldQuestBlade->m_fp;
    }
    if (id < 7000) {
        return m_fpFldQuestMercenaries->m_fp;
    }
    return m_fpFldQuest->m_fp;
}

const char* GfBdatMsg::getNameMapInfo(unsigned int id) {
    if (Bdat::getIdTop(m_fpFldMapInfo->m_fp) <= id &&
        id < Bdat::getIdTop(m_fpFldMapInfo->m_fp) + Bdat::getIdCount(m_fpFldMapInfo->m_fp)) {
        return Bdat::getMSText(m_fpFldMapInfo->m_fp, id);
    }
    return _gfbms::szEmpty;
}

unsigned char* GfBdatMsg::getFpMapInfo() {
    return m_fpFldMapInfo->m_fp;
}

unsigned char* GfBdatMsg::getFpCollection() {
    return m_fpItmCollection->m_fp;
}

unsigned char* GfBdatMsg::getFpCrystal() {
    return m_fpItmCrystal->m_fp;
}

unsigned char* GfBdatMsg::getFpPrecious() {
    return m_fpItmPrecious->m_fp;
}

unsigned char* GfBdatMsg::getFpInfo() {
    return m_fpItmInfo->m_fp;
}

unsigned char* GfBdatMsg::getFpEvent() {
    return m_fpItmEvent->m_fp;
}

unsigned char* GfBdatMsg::getFpPcWpn() {
    return m_fpItmPcWpn->m_fp;
}

unsigned char* GfBdatMsg::getFpPcWpnChip() {
    return m_fpItmPcWpnChip->m_fp;
}

unsigned char* GfBdatMsg::getFpPcWpnType() {
    return m_fpItmPcWpnType->m_fp;
}

unsigned char* GfBdatMsg::getFpSalvage() {
    return m_fpItmSalvage->m_fp;
}

unsigned char* GfBdatMsg::getFpTresure() {
    return m_fpItmTresure->m_fp;
}

unsigned char* GfBdatMsg::getFpBooster() {
    return m_fpItmBooster->m_fp;
}

unsigned char* GfBdatMsg::getFpFavorite() {
    return m_fpItmFavorite->m_fp;
}

unsigned char* GfBdatMsg::getFpOrb() {
    return m_fpItmOrb->m_fp;
}

unsigned char* GfBdatMsg::getFpPcEquip() {
    return m_fpItmPcEquip->m_fp;
}

unsigned char* GfBdatMsg::getFpCommonBladeName() {
    return m_fpBldBladeName->m_fp;
}

unsigned char* GfBdatMsg::getFpMerceName() {
    return m_fpBldMerceName->m_fp;
}

const char* GfBdatMsg::getNameFieldSkill(unsigned int id) {
    if (Bdat::getIdTop(m_fpFldFieldSkill->m_fp) <= id &&
        id < Bdat::getIdTop(m_fpFldFieldSkill->m_fp) + Bdat::getIdCount(m_fpFldFieldSkill->m_fp)) {
        return Bdat::getMSText(m_fpFldFieldSkill->m_fp, id);
    }
    return _gfbms::szEmpty;
}

unsigned char* GfBdatMsg::getFpFieldSkill() {
    return m_fpFldFieldSkill->m_fp;
}

unsigned char* GfBdatMsg::getFpAchievement() {
    return m_fpFldAchievement->m_fp;
}

unsigned char* GfBdatMsg::getFpChrDr() {
    return m_fpChrDr->m_fp;
}

unsigned char* GfBdatMsg::getFpBtlClass() {
    return m_fpBtlClass->m_fp;
}

unsigned char* GfBdatMsg::getFpBlArtsMs() {
    return m_fpBlArtsMs->m_fp;
}

unsigned char* GfBdatMsg::getFpBlSpArtsMs() {
    return m_fpBlSpArtsMs->m_fp;
}

unsigned char* GfBdatMsg::getFpBlSkill() {
    return m_fpBlSkill->m_fp;
}

unsigned char* GfBdatMsg::getFpBtlEnhanceCap() {
    return m_fpBtlEnhanceCap->m_fp;
}

unsigned char* GfBdatMsg::getFpBlBuffMs() {
    return m_fpBtlBuffMs->m_fp;
}

unsigned char* GfBdatMsg::getFpBlBuffCap() {
    return m_fpBtlBuffCap->m_fp;
}

unsigned char* GfBdatMsg::getFpBtlHanaRole() {
    return m_fpBtlHanaRole->m_fp;
}

unsigned char* GfBdatMsg::getFpBtlHanaNArts() {
    return m_fpBtlHanaNArts->m_fp;
}

unsigned char* GfBdatMsg::getFpBtlHanaAtr() {
    return m_fpBtlHanaAtr->m_fp;
}

unsigned char* GfBdatMsg::getFpBtlSkillDr() {
    return m_fpBtlSkillDr->m_fp;
}

}  // namespace gf
