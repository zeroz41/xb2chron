#ifndef CLASSES_GF_GFBDATMSG_H
#define CLASSES_GF_GFBDATMSG_H

#include "classes/gf/IDataBdat.h"
#include "classes/mm/mtl/PtrSingleton.h"

namespace gf { class QuestID; }
class CBdatWrapper;

namespace gf {
// table 0x7100B471A8; its singleton is the primary base, so the table's third slot is IDataBdat's override
class GfBdatMsg : public ::mm::mtl::PtrSingleton<GfBdatMsg>, public ::gf::IDataBdat {
public:
    GfBdatMsg();
    virtual ~GfBdatMsg();  // slot 0
    virtual void bdatRefresh();  // slot 2
    static void destroyFP();
    static void createFP();
    static unsigned char* getFpEnemy();
    static const char* getNameQuest(QuestID quest, unsigned int id);
    static unsigned char* getFpQuest(QuestID quest);
    static unsigned char* getFpQuest(unsigned int id);
    static unsigned char* getFpMapInfo();
    static const char* getNameMapInfo(unsigned int id);
    static unsigned char* getFpCollection();
    static unsigned char* getFpCrystal();
    static unsigned char* getFpPrecious();
    static unsigned char* getFpInfo();
    static unsigned char* getFpEvent();
    static unsigned char* getFpPcWpn();
    static unsigned char* getFpPcWpnChip();
    static unsigned char* getFpPcWpnType();
    static unsigned char* getFpSalvage();
    static unsigned char* getFpTresure();
    static unsigned char* getFpBooster();
    static unsigned char* getFpFavorite();
    static unsigned char* getFpOrb();
    static unsigned char* getFpPcEquip();
    static unsigned char* getFpCommonBladeName();
    static unsigned char* getFpMerceName();
    static unsigned char* getFpFieldSkill();
    static const char* getNameFieldSkill(unsigned int id);
    static unsigned char* getFpAchievement();
    static unsigned char* getFpChrDr();
    static unsigned char* getFpBtlClass();
    static unsigned char* getFpBlArtsMs();
    static unsigned char* getFpBlSpArtsMs();
    static unsigned char* getFpBlSkill();
    static unsigned char* getFpBtlEnhanceCap();
    static unsigned char* getFpBlBuffMs();
    static unsigned char* getFpBlBuffCap();
    static unsigned char* getFpBtlHanaRole();
    static unsigned char* getFpBtlHanaNArts();
    static unsigned char* getFpBtlHanaAtr();
    static unsigned char* getFpBtlSkillDr();
    // the message files createFP opens, each held in a block of its own
    static CBdatWrapper* m_fpBldBladeName;
    static CBdatWrapper* m_fpBldMerceName;
    static CBdatWrapper* m_fpFldEnemyName;
    static CBdatWrapper* m_fpFldNpcName;
    static CBdatWrapper* m_fpFldQuest;
    static CBdatWrapper* m_fpFldMapInfo;
    static CBdatWrapper* m_fpFldLandmark;
    static CBdatWrapper* m_fpFldFieldSkill;
    static CBdatWrapper* m_fpItmCollection;
    static CBdatWrapper* m_fpItmCrystal;
    static CBdatWrapper* m_fpItmPrecious;
    static CBdatWrapper* m_fpItmInfo;
    static CBdatWrapper* m_fpItmEvent;
    static CBdatWrapper* m_fpItmPcWpn;
    static CBdatWrapper* m_fpItmPcWpnChip;
    static CBdatWrapper* m_fpItmPcWpnType;
    static CBdatWrapper* m_fpItmSalvage;
    static CBdatWrapper* m_fpItmTresure;
    static CBdatWrapper* m_fpItmFavorite;
    static CBdatWrapper* m_fpItmBooster;
    static CBdatWrapper* m_fpItmOrb;
    static CBdatWrapper* m_fpItmPcEquip;
    static CBdatWrapper* m_fpChrDr;
    static CBdatWrapper* m_fpChrBl;
    static CBdatWrapper* m_fpBtlClass;
    static CBdatWrapper* m_fpBlArtsMs;
    static CBdatWrapper* m_fpBlSpArtsMs;
    static CBdatWrapper* m_fpBlSkill;
    static CBdatWrapper* m_fpDrArtsMs;
    static CBdatWrapper* m_fpBtlEnhanceCap;
    static CBdatWrapper* m_fpFldQuestNormal;
    static CBdatWrapper* m_fpFldQuestMini;
    static CBdatWrapper* m_fpFldQuestBlade;
    static CBdatWrapper* m_fpFldQuestAchievement;
    static CBdatWrapper* m_fpFldQuestMercenaries;
    static CBdatWrapper* m_fpBtlBuffMs;
    static CBdatWrapper* m_fpBtlBuffCap;
    static CBdatWrapper* m_fpFldAchievement;
    static CBdatWrapper* m_fpBtlHanaRole;
    static CBdatWrapper* m_fpBtlHanaNArts;
    static CBdatWrapper* m_fpBtlHanaArts;
    static CBdatWrapper* m_fpBtlHanaAtr;
    static CBdatWrapper* m_fpBtlHanaAssist;
    static CBdatWrapper* m_fpBtlSkillDr;
    static CBdatWrapper* m_fpBtlEnGenus;
};
}  // namespace gf

#endif
