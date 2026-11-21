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

unsigned char** GfBdatMsg::m_fpBldBladeName;
unsigned char** GfBdatMsg::m_fpBldMerceName;
unsigned char** GfBdatMsg::m_fpFldEnemyName;
unsigned char** GfBdatMsg::m_fpFldNpcName;
unsigned char** GfBdatMsg::m_fpFldQuest;
unsigned char** GfBdatMsg::m_fpFldMapInfo;
unsigned char** GfBdatMsg::m_fpFldLandmark;
unsigned char** GfBdatMsg::m_fpFldFieldSkill;
unsigned char** GfBdatMsg::m_fpItmCollection;
unsigned char** GfBdatMsg::m_fpItmCrystal;
unsigned char** GfBdatMsg::m_fpItmPrecious;
unsigned char** GfBdatMsg::m_fpItmInfo;
unsigned char** GfBdatMsg::m_fpItmEvent;
unsigned char** GfBdatMsg::m_fpItmPcWpn;
unsigned char** GfBdatMsg::m_fpItmPcWpnChip;
unsigned char** GfBdatMsg::m_fpItmPcWpnType;
unsigned char** GfBdatMsg::m_fpItmSalvage;
unsigned char** GfBdatMsg::m_fpItmTresure;
unsigned char** GfBdatMsg::m_fpItmFavorite;
unsigned char** GfBdatMsg::m_fpItmBooster;
unsigned char** GfBdatMsg::m_fpItmOrb;
unsigned char** GfBdatMsg::m_fpItmPcEquip;
unsigned char** GfBdatMsg::m_fpChrDr;
unsigned char** GfBdatMsg::m_fpChrBl;
unsigned char** GfBdatMsg::m_fpBtlClass;
unsigned char** GfBdatMsg::m_fpBlArtsMs;
unsigned char** GfBdatMsg::m_fpBlSpArtsMs;
unsigned char** GfBdatMsg::m_fpBlSkill;
unsigned char** GfBdatMsg::m_fpDrArtsMs;
unsigned char** GfBdatMsg::m_fpBtlEnhanceCap;
unsigned char** GfBdatMsg::m_fpFldQuestNormal;
unsigned char** GfBdatMsg::m_fpFldQuestMini;
unsigned char** GfBdatMsg::m_fpFldQuestBlade;
unsigned char** GfBdatMsg::m_fpFldQuestAchievement;
unsigned char** GfBdatMsg::m_fpFldQuestMercenaries;
unsigned char** GfBdatMsg::m_fpBtlBuffMs;
unsigned char** GfBdatMsg::m_fpBtlBuffCap;
unsigned char** GfBdatMsg::m_fpFldAchievement;
unsigned char** GfBdatMsg::m_fpBtlHanaRole;
unsigned char** GfBdatMsg::m_fpBtlHanaNArts;
unsigned char** GfBdatMsg::m_fpBtlHanaArts;
unsigned char** GfBdatMsg::m_fpBtlHanaAtr;
unsigned char** GfBdatMsg::m_fpBtlHanaAssist;
unsigned char** GfBdatMsg::m_fpBtlSkillDr;
unsigned char** GfBdatMsg::m_fpBtlEnGenus;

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
#define NEW_FP(id) new (getAllocator(ALLOCATOR(1)), GF_NEW_FILE, GF_NEW_LINE, 8) unsigned char*(GfDataBdat::getFP(id))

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
    return *m_fpFldEnemyName;
}

const char* GfBdatMsg::getNameQuest(QuestID quest, unsigned int id) {
    switch (GfDataQuest::getListQuestCategory(quest)) {
    case 1:
        return Bdat::getMSText(*m_fpFldQuest, id);
    case 2:
        return Bdat::getMSText(*m_fpFldQuestBlade, id);
    case 3:
        if (quest.m_id < 2000) {
            return Bdat::getMSText(*m_fpFldQuestMini, id);
        }
        return Bdat::getMSText(*m_fpFldQuestNormal, id);
    case 4:
        return Bdat::getMSText(*m_fpFldQuest, id);
    case 5:
        return Bdat::getMSText(*m_fpFldQuestMercenaries, id);
    case 6:
        return Bdat::getMSText(*m_fpFldQuestAchievement, id);
    default:
        return Bdat::getMSText(*m_fpFldQuest, id);
    }
}

// getFpQuest(QuestID) (0x710020B838) and getFpQuest(unsigned int) (0x710020B8D4) are not here yet: written as
// getNameQuest's switch and as an if chain on the id's ranges (1000, 2000, 4000, 6000, 7000), clang folds the
// statics' addresses into selects (csel) where the original keeps a branch per range and tests 'id > n - 1'

const char* GfBdatMsg::getNameMapInfo(unsigned int id) {
    if (Bdat::getIdTop(*m_fpFldMapInfo) <= id &&
        id < Bdat::getIdTop(*m_fpFldMapInfo) + Bdat::getIdCount(*m_fpFldMapInfo)) {
        return Bdat::getMSText(*m_fpFldMapInfo, id);
    }
    return _gfbms::szEmpty;
}

unsigned char* GfBdatMsg::getFpMapInfo() {
    return *m_fpFldMapInfo;
}

unsigned char* GfBdatMsg::getFpCollection() {
    return *m_fpItmCollection;
}

unsigned char* GfBdatMsg::getFpCrystal() {
    return *m_fpItmCrystal;
}

unsigned char* GfBdatMsg::getFpPrecious() {
    return *m_fpItmPrecious;
}

unsigned char* GfBdatMsg::getFpInfo() {
    return *m_fpItmInfo;
}

unsigned char* GfBdatMsg::getFpEvent() {
    return *m_fpItmEvent;
}

unsigned char* GfBdatMsg::getFpPcWpn() {
    return *m_fpItmPcWpn;
}

unsigned char* GfBdatMsg::getFpPcWpnChip() {
    return *m_fpItmPcWpnChip;
}

unsigned char* GfBdatMsg::getFpPcWpnType() {
    return *m_fpItmPcWpnType;
}

unsigned char* GfBdatMsg::getFpSalvage() {
    return *m_fpItmSalvage;
}

unsigned char* GfBdatMsg::getFpTresure() {
    return *m_fpItmTresure;
}

unsigned char* GfBdatMsg::getFpBooster() {
    return *m_fpItmBooster;
}

unsigned char* GfBdatMsg::getFpFavorite() {
    return *m_fpItmFavorite;
}

unsigned char* GfBdatMsg::getFpOrb() {
    return *m_fpItmOrb;
}

unsigned char* GfBdatMsg::getFpPcEquip() {
    return *m_fpItmPcEquip;
}

unsigned char* GfBdatMsg::getFpCommonBladeName() {
    return *m_fpBldBladeName;
}

unsigned char* GfBdatMsg::getFpMerceName() {
    return *m_fpBldMerceName;
}

const char* GfBdatMsg::getNameFieldSkill(unsigned int id) {
    if (Bdat::getIdTop(*m_fpFldFieldSkill) <= id &&
        id < Bdat::getIdTop(*m_fpFldFieldSkill) + Bdat::getIdCount(*m_fpFldFieldSkill)) {
        return Bdat::getMSText(*m_fpFldFieldSkill, id);
    }
    return _gfbms::szEmpty;
}

unsigned char* GfBdatMsg::getFpFieldSkill() {
    return *m_fpFldFieldSkill;
}

unsigned char* GfBdatMsg::getFpAchievement() {
    return *m_fpFldAchievement;
}

unsigned char* GfBdatMsg::getFpChrDr() {
    return *m_fpChrDr;
}

unsigned char* GfBdatMsg::getFpBtlClass() {
    return *m_fpBtlClass;
}

unsigned char* GfBdatMsg::getFpBlArtsMs() {
    return *m_fpBlArtsMs;
}

unsigned char* GfBdatMsg::getFpBlSpArtsMs() {
    return *m_fpBlSpArtsMs;
}

unsigned char* GfBdatMsg::getFpBlSkill() {
    return *m_fpBlSkill;
}

unsigned char* GfBdatMsg::getFpBtlEnhanceCap() {
    return *m_fpBtlEnhanceCap;
}

unsigned char* GfBdatMsg::getFpBlBuffMs() {
    return *m_fpBtlBuffMs;
}

unsigned char* GfBdatMsg::getFpBlBuffCap() {
    return *m_fpBtlBuffCap;
}

unsigned char* GfBdatMsg::getFpBtlHanaRole() {
    return *m_fpBtlHanaRole;
}

unsigned char* GfBdatMsg::getFpBtlHanaNArts() {
    return *m_fpBtlHanaNArts;
}

unsigned char* GfBdatMsg::getFpBtlHanaAtr() {
    return *m_fpBtlHanaAtr;
}

unsigned char* GfBdatMsg::getFpBtlSkillDr() {
    return *m_fpBtlSkillDr;
}

}  // namespace gf
