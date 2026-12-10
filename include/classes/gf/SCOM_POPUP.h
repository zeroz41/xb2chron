#ifndef CLASSES_GF_SCOM_POPUP_H
#define CLASSES_GF_SCOM_POPUP_H

#include "classes/gf/SCOM.h"
#include "classes/gf/GfMenuObjPopup.h"
#include "gf/QuestID.h"

namespace fw { class UpdateInfo; }

namespace gf {
// table 0x7100B6AB98
class SCOM_POPUP : public ::gf::SCOM {
public:
    // out of line on Switch 2 (0x71006565D0, its 12 callers are the create functions): type 76, the popup to open,
    // the frames exec waits first (20)
    SCOM_POPUP(GF_SCOM_HANDLE* handle, const GfMenuObjPopup::OpenParam& param);
    virtual bool exec(fw::UpdateInfo const&);  // slot 2
    static GF_SCOM_HANDLE* createAffinity(unsigned int, unsigned int, unsigned int);
    static GF_SCOM_HANDLE* createIdea(unsigned int, unsigned int, unsigned int);
    static GF_SCOM_HANDLE* createPouch(unsigned int, unsigned int, unsigned int);
    static GF_SCOM_HANDLE* createDevelop(unsigned int, unsigned int);
    static GF_SCOM_HANDLE* createCrystalOK(unsigned int);
    static GF_SCOM_HANDLE* createQuest(QuestID);
    static GF_SCOM_HANDLE* createMercenaryReturn(unsigned int, unsigned int);
    static GF_SCOM_HANDLE* createMercenaryAdd(unsigned int);
    // 2.0.0's symbols name it. What it does: builds the popup request type 8 with the map id, the team and the team's
    // leader (GfDataMercenaries::getTeamLeader) and drops that request from the popup queue (GfMenuObjPopup::remove;
    // its answer is dropped); GfGameMercenaries::cancelMission passes the mission's map id and the team when it cancels
    // a mission whose flag is 3.
    static void cancelMercenaryReturn(unsigned int mapId, unsigned int teamId);
    static GF_SCOM_HANDLE* createArts(unsigned int, unsigned int);
    // queues an affinity chart achievement popup for a blade's skill line and level; the request's ID
    static GF_SCOM_HANDLE* createAchievement(unsigned int blade, unsigned int line, unsigned int level);
    // 2.0.0's symbols name them. createChBtlNewChallenge: popup type 10 with 47 once the game started,
    // GfGameManager::isInstalledBattleArenaContents holds, item 25443 is in the box and local flag (1, 35337) is set;
    // its argument is unused (callers GfArenaUtil::applyChallengeStatus, GfArenaUtil::createPopupForKillEnemy).
    // createCraft: popup type 11 with its three arguments unless the game is starting or
    // GfDataDriver::isActivateUnuse(first) (caller GfGameUtilShop::execIraCraftPopupCheck).
    static GF_SCOM_HANDLE* createChBtlNewChallenge(unsigned int);
    static GF_SCOM_HANDLE* createCraft(unsigned int driver, unsigned int, unsigned int);

    // the names are not the original's: the popup to open, and the frames exec waits first (the constructor sets 20)
    GfMenuObjPopup::OpenParam m_param;
    int m_wait;
};
}  // namespace gf

#endif
