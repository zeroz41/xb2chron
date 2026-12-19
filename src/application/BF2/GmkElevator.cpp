#include <algorithm>
#include <string.h>
#include <float.h>
#include "classes/gmk/GmkBdat.h"
#include "classes/gmk/GmkPhantomManager.h"
#include "classes/gmk/GmkLandmarkManager.h"
#include "classes/gmk/GmkBgmCondInfoManager.h"
#include "classes/gf/GfMenuObjLocationTelop.h"
#include "classes/gmk/GmkSquadManager.h"
#include "classes/gmk/TGmkActiveList.h"
#include "classes/gmk/GmkManager.h"
#include "classes/gmk/GmkInstDispTraverserByBdatId.h"
#include "classes/fw/SoundManager.h"
#include "classes/gf/GfFieldBgm.h"
#include "classes/gf/GfComCollider.h"
#include "classes/gf/GfObj.h"
#include "classes/gf/GfObjSetupGimmick.h"
#include "classes/gf/GfObjSetupMapLodAnim.h"
#include "classes/gf/GfGameObj.h"
#include "classes/fw/EffectManager.h"
#include "classes/gmk/AGmkBase.h"
#include "classes/gmk/GmkGrave.h"
#include "classes/gmk/GmkBlade.h"
#include "classes/gmk/GmkKizunaTalk.h"
#include "classes/gmk/GmkTbox.h"
#include "classes/gmk/GmkAreaWeather.h"
#include "classes/gmk/GmkBattleLock.h"
#include "classes/gmk/GmkClimbing.h"
#include "classes/gmk/GmkDmgGimmick.h"
#include "classes/gmk/GmkDoor.h"
#include "classes/gmk/GmkEffectLocator.h"
#include "classes/gmk/GmkElevatorLocator.h"
#include "classes/gmk/GmkEvent.h"
#include "classes/gmk/GmkFieldLock.h"
#include "classes/gmk/GmkFieldVolume.h"
#include "classes/gmk/GmkLandmark.h"
#include "classes/gmk/GmkMapJump.h"
#include "classes/gf/unit_710054C580.h"
#include "classes/gmk/GmkMapObj.h"
#include "classes/gmk/GmkNpc.h"
#include "classes/gmk/GmkPrecious.h"
#include "classes/gmk/GmkRoutedFootPrint.h"
#include "classes/gmk/GmkRoutedMapObj.h"
#include "classes/gmk/GmkRoutedMob.h"
#include "classes/gmk/GmkRoutedNpc.h"
#include "classes/gmk/GmkRouteNavi.h"
#include "ml/MTRand.h"
#include "classes/gmk/GmkSe.h"
#include "classes/gmk/GmkSeLine.h"
#include "classes/gmk/GmkSeLinePoint.h"
#include "classes/gmk/GmkSquadLeader.h"
#include "classes/gmk/GmkSquadMember.h"
#include "classes/gmk/GmkSquad.h"
#include "classes/gmk/GmkTargetPoint.h"
#include "classes/gmk/GmkJump.h"
#include "classes/gmk/GmkMplusFieldGimmick.h"
#include "classes/gmk/GmkMplusEscortGimmick.h"
#include "classes/gf/GfGameCond.h"
#include "classes/gf/GfDataBdat.h"
#include "classes/gf/GfMenuObjFieldIcon.h"
#include "gf/GfDataEnemy.h"
#include "gf/GfItemUtil.h"
#include "classes/gmk/GmkTutorial.h"
#include "classes/gmk/GmkBattleChallengeReward.h"
#include "classes/gmk/GmkBattleChallengePortal.h"
#include "classes/gmk/GmkCamp.h"
#include "classes/gmk/GmkSealedStone.h"
#include "classes/gmk/GmkNpcList.h"
#include "classes/gmk/GmkRoutedEnemyList.h"
#include "classes/gmk/GmkRoutedNpcList.h"
#include "classes/gmk/GmkSalvageList.h"
#include "classes/gmk/GmkSealedStoneList.h"
#include "classes/gmk/GmkBattleChallengeRewardList.h"
#include "classes/gmk/GmkBdat.h"
#include "classes/gmk/GmkLandmarkManager.h"
#include "classes/gmk/GmkSquadManager.h"
#include "classes/gmk/GmkBattleChallengePortalList.h"
#include "classes/gf/GfGameManager.h"
#include "fw/NaviUtil.h"
#include "classes/gf/GfFieldTime.h"
#include "classes/gf/GfFieldWeather.h"
#include "classes/gf/GfGameFlag.h"
#include "gf/GfDataBlade.h"
#include "gf/GfQuestInfo.h"
#include "gf/GfObjAcc.h"
#include "classes/gf/GfGameParty.h"
#include "classes/gmk/GmkPhantom.h"
#include "gf/GfGameUtil.h"
#include "classes/gf/GfComBehaviorEnemy.h"
#include "classes/gf/GfComBehaviorNpc.h"
#include "classes/gf/GfComModel.h"
#include "gf/GfObjUtil.h"
#include "classes/gmk/GmkEnemy.h"
#include "classes/gmk/GmkRoutedEnemy.h"
#include "classes/gmk/GmkSalvage.h"
#include "classes/gmk/GmkMob/PopXformFinder.h"
#include "classes/gmk/GmkRoutedMob/PopXformFinder.h"
#include "fw/ColiCheck.h"
#include "classes/gmk/GameFlagCond.h"
#include "classes/gmk/PopPosSafeCond.h"
#include "classes/gf/GfManager.h"
#include "arc/CArcData.h"
#include "classes/fw/CommonResource.h"
#include "classes/fw/SoundResSourceManager.h"
#include "classes/gf/GfAllocator.h"
#include "gf/GfSoundSource.h"
#include "classes/gf/GfObjManager.h"
#include "classes/gf/GfObjSetupNpc.h"
#include "gf/GfStaticRes.h"
#include "gf/GfUtil.h"
#include "classes/fw/TUnk_E1D820.h"
#include "ml/mlUTF.h"
#include "ml/PathUtil.h"
#include "classes/gmk/IGmkList.h"
#include "classes/gmk/GmkGobEventListener.h"
#include "classes/gmk/GmkSalvageLocator.h"
#include "classes/gmk/TGmkList.h"
#include "classes/gmk/GmkNpcManager.h"
#include "classes/gmk/GmkSet.h"
#include "classes/gmk/GmkSetOfSalvageChildren.h"
#include "classes/gmk/GmkManager.h"
#include "classes/gmk/GmkForm.h"
#include "classes/gmk/TGmkFormPc.h"
#include "classes/gmk/TGmkFormPcnpc.h"
#include "classes/gmk/TGmkFormPcList.h"
#include "classes/gmk/TGmkFormPcnpcList.h"
#include "classes/gmk/GmkEnemyList.h"
#include "classes/fw/FrameworkMemory.h"
#include "mtl/MemManager.h"
#include "plugin/Bdat.h"
#include "classes/gmk/IGmkList.h"
#include "classes/gmk/GmkAcc.h"
#include "classes/gmk/GmkAccManager.h"
#include "classes/gmk/GmkCamera.h"
#include "classes/gmk/GmkGobEventListener.h"
#include "classes/gmk/TGmkList.h"
#include "classes/gmk/GmkMob.h"
#include "classes/gmk/GmkRoutePoint.h"
#include "classes/gmk/GmkRoutedEnemyPoint.h"
#include "classes/gmk/GmkDmgPhantom.h"
#include "classes/gmk/GmkDmgEffect.h"
#include "classes/gmk/GmkDmgSe.h"
#include "classes/gmk/GmkRoutedFootPrintPoint.h"
#include "classes/gmk/GmkSalvageLocator.h"
#include "classes/gmk/GmkCollection.h"
#include "classes/gmk/GmkTutorial.h"
#include "classes/gmk/GmkMapGimmick.h"
#include "classes/gmk/GmkTrigger.h"
#include "classes/gmk/GmkMapGimmickList.h"
#include "classes/gmk/GmkRoutePointList.h"
#include "classes/gmk/GmkRoutedEnemyPointList.h"
#include "classes/gmk/GmkMobList.h"
#include "classes/gmk/GmkDmgPhantomList.h"
#include "classes/gmk/GmkDmgEffectList.h"
#include "classes/gmk/GmkDmgSeList.h"
#include "classes/gmk/GmkRoutedFootPrintPointList.h"
#include "classes/gmk/GmkSalvageLocatorList.h"
#include "classes/gmk/GmkCollectionList.h"
#include "classes/gf/GfComBehaviorGmk.h"
#include "classes/gmk/GmkTutorialList.h"
#include "classes/gmk/GmkMapGimmickList.h"
#include "classes/gmk/GmkAntiBladeArea.h"
#include "classes/gmk/GmkAreaBgm.h"
#include "classes/gmk/GmkEffect.h"
#include "classes/gmk/GmkElevator.h"
#include "classes/gmk/GmkJump.h"
#include "classes/gf/GfGameCond.h"
#include "classes/gf/GfDataBdat.h"
#include "gf/GfItemUtil.h"
#include "classes/gmk/GmkTutorial.h"
#include "classes/gmk/GmkMapGimmick.h"
#include "classes/gmk/GmkRoute.h"
#include "classes/gmk/GmkRoutePoint.h"
#include "classes/gmk/GmkTrigger.h"
#include "classes/gmk/GmkWarp.h"
#include "btl/Utility.h"
#include "mm/Mat44.h"
#include "classes/gmk/Lvlb.h"
#include "classes/gf/GfFieldLod.h"
#include "classes/gf/GfFieldGmkTutorial.h"
#include "classes/gf/GfFieldGimmick.h"
#include "classes/gf/MenuCommonWindowParam.h"
#include "gf/GfPlayFactory.h"
#include "gf/GfDataEvent.h"
#include "classes/fw/CameraManager.h"
#include "classes/gf/SCOM_DESTROY_GAME_OBJ.h"
#include "classes/gf/SCOM_QUEST_GIMMICK.h"
#include "classes/gf/SCOM_QUEST_REACH.h"
#include "classes/gf/GfFieldSound.h"
#include "gf/GfQuestUtil.h"
#include "ml/ScnObjAccSeamPos.h"
#include "ml/ScnObjAccPartsPos.h"
#include "classes/gf/GfFieldManager.h"
#include "classes/fw/BdatManager.h"
#include "classes/gf/DataParamAcc.h"
#include "gf/SDataEnemy.h"
#include "classes/gmk/GmkDoorPhantomManager.h"
#include "classes/gmk/GmkDmgPhantomManager.h"
#include "classes/gf/GfEvent.h"
#include "classes/gf/GfGamePlayerFormation.h"
#include "classes/gf/GfBdatChrEnArrange.h"
#include "gf/GfObjFactory.h"
#include "classes/gf/GfComTransform.h"
#include "classes/ml/Scn.h"
#include "classes/ml/ScnObjCam.h"
#include "classes/gmk/DistCond.h"
#include "effect/SendParam.h"
#include "classes/gmk/GmkSquadNavi.h"
#include "fw/ColiCharacterInfo.h"
#include "fw/ColiPhantomInfo.h"
#include "fw/FwDebug.h"
#include "mm/mtl/Vector.h"
#include "gf/GfDataUtil.h"
#include "classes/gmk/GmkRoutedEnemy/PopXformFinder.h"
#include "classes/gmk/GmkEnemy/PopXformFinder.h"
#include "classes/gf/GfQuestTarget.h"
#include "classes/gf/GfMenuCallContext.h"
#include "gf/GfMenuBdat.h"
#include "gf/MenuOffset.h"
#include "classes/gf/SCOM_ADD_ITEM.h"
#include "classes/fw/ParamManager.h"
#include "classes/fw/ParamList.h"
#include "gf/ItemGetParam.h"
#include "classes/fw/ColiUserData.h"
#include "gf/FileStaticVec3.h"
#include "ml/ScnCamUtil.h"
#include "mm/Col4.h"

namespace gmk {
// the collision gimmicks' types (the unit's static initializer stores them after the shared Vec3 constants and
// before GmkEnemyWave::sm_progressInfo, in this order)
mm::mtl::RTTI GmkCollision::m_rtti("gmk::GmkCollision", &::fw::ColiUserData::m_rtti, nullptr);
mm::mtl::RTTI GmkPhantom::m_rtti("gmk::GmkPhantom", &::fw::ColiUserData::m_rtti, nullptr);
mm::mtl::RTTI GmkDoor::m_rtti("gmk::GmkDoor", &::fw::ColiUserData::m_rtti, nullptr);
mm::mtl::RTTI GmkDmgGimmick::m_rtti("gmk::GmkDmgGimmick", &::fw::ColiUserData::m_rtti, nullptr);
}  // namespace gmk

namespace gf {
// the resident sound sources' files, by index (getSoundSourceFileName reads it; bindGFSoundSource loads each)
extern const char* const SS_NAME_TABLE[3];
const char* const SS_NAME_TABLE[3] = {
    "/sound/tag/source/field.ssp",
    "/sound/tag/source/battle.ssp",
    "/sound/tag/source/event.ssp",
};

unsigned int getSoundSourceCount() { return 3; }

const char* getSoundSourceFileName(unsigned int index) { return SS_NAME_TABLE[index]; }

// pushes every sound source of the resident files into fw::SoundResSourceManager
void bindGFSoundSource() {
    if (fw::SoundResSourceManager::sys() == nullptr) {
        return;
    }
    fw::SoundResSourceManager::beginPush(getSoundSourceCount(), getAllocator(ALLOCATOR(0)));
    for (unsigned int i = 0; i < getSoundSourceCount(); i++) {
        fw::CommonResource* res = GfStaticRes::search(getSoundSourceFileName(i));
        if (res != nullptr) {
            arc::CArcData arc(res->getAssetData());
            unsigned int files = arc.getFiles();
            for (unsigned int j = 0; j < files; j++) {
                fw::SoundResSourceManager::pushResource(fw::SoundResSourceImporter::importBinary(arc.getFileAdr(j)));
            }
        }
    }
    fw::SoundResSourceManager::endPush();
}

void unrbindGFSoundSource() {
    if (fw::SoundResSourceManager::sys() != nullptr) {
        fw::SoundResSourceManager::clearAll();
    }
}

namespace util {
// Switch 2 projects through the current camera on a 1280x720 screen (Switch 1 multiplied GfInfo::m_viewProj itself);
// fn_710065FF20 is it: Switch 1's getScreenPos callers (BattleCharacter::NotifyDamage, the menu pos adapters) call it
bool getScreenPos(mm::Vec3& screen, const mm::Vec3& world) {
    const ml::ScnObjCam* cam = GfManager::getSetupParam().m_scn->getCam(-1);
    return ml::ScnCamUtil::fn_7100BB2ED0(screen, cam, true, world, mm::Pnt<int>(1280, 720));
}

bool getHitCollision(mm::Vec3& hit, const mm::Vec3& from, const mm::Vec3& to) {
    fw::TColiCheckResult<256> result;
    fw::ColiCheckConfig config;
    config.m_flags = 9;
    config.m_mask = 0xFFFFFFFF;
    config.m_option = false;
    bool ret = fw::ColiCheck::testLine(result, from, to, config);
    if (ret) {
        hit = result.getPosition(0);
    }
    return ret;
}

bool fn_71006602A0() {
    if (fw::TUnk_E1D820* reader = mm::mtl::PtrSingleton<fw::TUnk_E1D820>::get()) {
        reader->fn_7100154B00();
    }
    return true;
}

int fn_71006602D0() {
    fw::TUnk_E1D820* reader = mm::mtl::PtrSingleton<fw::TUnk_E1D820>::get();
    if (reader == nullptr) {
        return 0;
    }
    if (reader->fn_7100154A90()) {
        return 1;
    }
    return reader->m_read ? 2 : 0;
}

bool fn_7100660340() {
    if (fw::TUnk_E1D820* reader = mm::mtl::PtrSingleton<fw::TUnk_E1D820>::get()) {
        reader->fn_7100154C60();
    }
    return true;
}

int fn_7100660380() {
    unsigned char* fp = Bdat::getFP("AMB_SpecialAmiibo");
    int end = Bdat::getIdEnd(fp);
    fw::TUnk_E1D820* reader = mm::mtl::PtrSingleton<fw::TUnk_E1D820>::get();
    if (reader == nullptr) {
        return 0;
    }
    unsigned int chara = reader->fn_71001550D0() >> 8;
    for (int row = Bdat::getIdTop(fp); row <= end; row++) {
        if ((unsigned short)Bdat::getVal(fp, "CharBaseID", row) == chara) {
            return row;
        }
    }
    return 0;
}

unsigned short fn_7100660B70() {
    fw::TUnk_E1D820* reader = mm::mtl::PtrSingleton<fw::TUnk_E1D820>::get();
    if (reader == nullptr) {
        return 0;
    }
    return reader->m_modelInfo.numberingId;
}

int fn_7100660B90() {
    fw::TUnk_E1D820* reader = mm::mtl::PtrSingleton<fw::TUnk_E1D820>::get();
    if (reader == nullptr) {
        return 0;
    }
    int reason = reader->fn_7100154A90();
    if (reader->fn_7100154A30()) {
        reason = 2;
    }
    if (reader->fn_7100154A50()) {
        reason = 3;
    }
    if (reader->fn_7100154A70()) {
        reason = 4;
    }
    return reason;
}

bool fn_7100660C20() {
    fw::TUnk_E1D820* reader = mm::mtl::PtrSingleton<fw::TUnk_E1D820>::get();
    if (reader == nullptr) {
        return false;
    }
    return reader->m_errorShown;
}

// a debug text in Shift-JIS: str (UTF-8) converted through UTF-16, each '%' replaced with "per " (the result is one
// of eight buffers used in turn)
const char* debugUTF8ToSJIS(const char* str) {
    // Proposed names, not the original's: the symbols leave them unnamed (lbl_7100EB6D18, lbl_7100EB6D1C)
    __attribute__((used)) static unsigned int s_bufferIndex;
    __attribute__((used)) static char s_buffers[8][0x200];
    if (str == nullptr) {
        str = "";
    }
    if (s_bufferIndex >= 8) {
        s_bufferIndex = 0;
    }
    unsigned short utf16[0x200];
    mlUTF8toUTF16(utf16, 0x200, str);
    if (!mlUTF16toSJIS(s_buffers[s_bufferIndex], 0x200, utf16)) {
        s_buffers[s_bufferIndex][0] = '\0';
    }
    mm::mtl::FixStr<256> text(s_buffers[s_bufferIndex]);
    while (text.m_nLen > 0) {
        int pos = text.find('%');
        if (pos == -1) {
            break;
        }
        if (text.m_nLen > pos) {
            int end = pos + 1 < text.m_nLen ? pos + 1 : text.m_nLen;
            strcpy(text.m_str + pos, text.m_str + end);
            text.m_nLen = strlen(text.m_str);
        }
        text.insert(pos, "per ", 4);
    }
    char* out = s_buffers[s_bufferIndex];
    memcpy(out, text.m_str, text.m_nLen);
    out[text.m_nLen] = '\0';
    ++s_bufferIndex;
    return out;
}

const char* getFilePtrFromPath(const char* path) { return ml::PathUtil::getFilePtrFromPath(path); }

mm::mtl::FixStr<64> getNoPathExtName(const char* path) { return ml::PathUtil::getNoPathExtName(path); }
}  // namespace util
}  // namespace gf

// the gimmick kinds' names, by GmkType: the gimmick-set table's column of each (GmkSet::createGmkLists reads
// "<name>" and "<name>_bdat"; GmkManager::getSheetnameByType returns them; the name is not the original's)
static const char* s_gmkKindNames[gmk::GmkSet::GMK_LIST_NUM] = {
    "enemy",
    "enemy",
    "enemy",
    "npc",
    "npc",
    "npc",
    "mapObj",
    "mapObj",
    "mapObj",
    "tbox",
    "event",
    "enemy",
    "fieldLock",
    "effect",
    "effect",
    "se",
    "se",
    "se",
    "mob",
    "mob",
    "mob",
    "landmark",
    nullptr,
    nullptr,
    "formPc",
    "formPc",
    "formPcEv",
    "formPcEv",
    "collection",
    "areaBgm",
    "areaWeather",
    "salvage",
    nullptr,
    "mapGimmick",
    "precious",
    "grave",
    "kizunaTalk",
    "jump",
    "warp",
    "squad",
    "squad",
    "door",
    "elevator",
    "elevator",
    "mapJump",
    "fieldVolume",
    "climbing",
    "blade",
    "dmgGimmick",
    "dmgGimmick",
    "dmgGimmick",
    "dmgGimmick",
    nullptr,
    "enemy",
    "footPrint",
    "footPrint",
    "antiBladeArea",
    "tutorial",
    "enemyWave",
    "battleChallenge",
    "mapObj",
    "npc",
    "campPop",
    "sealedStone",
    "mplusFieldGimmick",
    "mplusEscortGimmick",
    "mplusEnemyWave",
    "mplus",
};

// one kind's entry of the names table; its users pass the table in, which keeps it writable (.data, reached
// without the GOT) as the original's is (the name is not the original's)
static inline const char* getGmkKindName(const char** names, unsigned int type) {
    return names[type];
}

namespace gmk {

// ---- GmkEnemyWaveExtension's pop settings reader
GmkEnemyWaveExtension::GmkEnemyWaveExtension() {}

GmkEnemyWaveExtension::~GmkEnemyWaveExtension() {}

void GmkEnemyWaveExtension::getWavePopInfo(const GmkEnemy* enemy, WavePopInfo& info) const {
    if ((gf::GfGameManager::isInstalledBattleArenaContents() || gf::GfGameManager::isGameTypeIra()) &&
        !gf::GfGameManager::fn_7100305E50()) {
        unsigned char* fp = enemy->m_list->getBindedBdatFp();
        int row = enemy->m_createInfo.m_bdatId;
        info.m_partyFlag = Bdat::getValCheck(fp, "party_flag", row, 1);
        info.m_popPriority = Bdat::getValCheck(fp, "Wpop_Priority", row, 1);
        info.m_popTimerCond = Bdat::getValCheck(fp, "Wpop_TimerCond", row, 2);
        info.m_popNumCond = Bdat::getValCheck(fp, "Wpop_PopNumCond", row, 1);
        info.m_battleLockName = static_cast<short>(Bdat::getValCheck(fp, "battlelockname", row, 2)) - 1;
    }
}

// the enemy wave gimmick (in the enemy's list's wave list) that binds enemy, none outside the battle arena and Ira
GmkEnemyWave* GmkEnemyWaveExtension::getBindedGmkEnemyWave(const GmkEnemy* enemy) const {
    if (gf::GfGameManager::isInstalledBattleArenaContents() || gf::GfGameManager::isGameTypeIra()) {
        IGmkList* list = enemy->m_list;
        bool enabled = gf::GfGameManager::isInstalledBattleArenaContents() || gf::GfGameManager::isGameTypeIra();
        if (list == nullptr || !enabled) {
            return nullptr;
        }
        if (list->getGmkType() == GmkEnemy::TYPE) {
            IGmkList* waves = &static_cast<GmkEnemyList*>(list)->m_waveExt.m_waveList;
            for (unsigned int i = 0; i < waves->getInstNum(); i++) {
                GmkEnemyWave* wave = static_cast<GmkEnemyWave*>(waves->getInst(i));
                if (wave != nullptr) {
                    unsigned int num = wave->getBindedEnemyNum();
                    for (unsigned int j = 0; j < num; j++) {
                        if (wave->getBindedEnemy(j) == enemy) {
                            return wave;
                        }
                    }
                }
            }
        }
    }
    return nullptr;
}

// on Ira, the progress of the wave binding the object's enemy is updated at the object's position
void GmkEnemyWaveExtension::createSealedEnergyEffect(gf::GF_OBJ_HANDLE* handle) const {
    bool ira = gf::GfGameManager::isGameTypeIra();
    if (handle == reinterpret_cast<gf::GF_OBJ_HANDLE*>(-1) || !ira) {
        return;
    }
    AGmkBase* gmk = getBindedGmkInst(handle);
    if (gmk == nullptr || gmk->getGmkType() != GmkEnemy::TYPE) {
        return;
    }
    GmkEnemyWave* wave = getBindedGmkEnemyWave(static_cast<GmkEnemy*>(gmk));
    if (wave == nullptr) {
        return;
    }
    gf::GfObjAcc acc(handle);
    gf::GfObj* obj = acc.getObj();
    if (obj == nullptr) {
        return;
    }
    gf::GfComBehaviorEnemy* behavior = obj->getComponent<gf::GfComBehaviorEnemy>(gf::GFCOM_SLOT_BEHAVIOR);
    if (behavior == nullptr) {
        return;
    }
    wave->updateProgress(behavior->getTransform().position);
}

void GmkEnemyWaveExtension::backHome(const GmkEnemy* enemy) {
    if ((gf::GfGameManager::isInstalledBattleArenaContents() || gf::GfGameManager::isGameTypeIra()) &&
        !gf::GfGameManager::fn_7100305E50()) {
        unsigned int num = enemy->getGobInstNum();
        for (unsigned int i = 0; i < num; i++) {
            btl::Utility::AI_StartActionEscape(enemy->getGobInst(i));
        }
    }
}

void GmkEnemyListWaveExtension::createPopEffect(const mm::Vec3& pos) const {
    if (m_popEffect == nullptr) {
        return;
    }
    unsigned int handle = mm::mtl::PtrSingleton<fw::EffectManager>::sys()->create(m_popEffect, true);
    if (handle == 0) {
        return;
    }
    mm::mtl::PtrSingleton<fw::EffectManager>::sys()->setCategory(handle, fw::EF_CATEGORY(2));
    effect::SendParam param;
    param.m_mtx.setTrans(pos);
    mm::mtl::PtrSingleton<fw::EffectManager>::sys()->setParam(handle, &param);
}

GmkEnemyListWaveExtension::GmkEnemyListWaveExtension() : m_waveList(-1), m_popEffect(nullptr) {}

GmkEnemyListWaveExtension::~GmkEnemyListWaveExtension() {}

// ---- GmkEnemyWaveList (GmkEnemyList's list at 0x470; placeholder slot symbols: see its header)
GmkEnemyWaveList::~GmkEnemyWaveList() { dispose(); }

static inline const char* getSheetnameByKindName(const GmkManager* manager, int id, const char* kindName);

void GmkEnemyListWaveExtension::create(IGmkList::CreateInfo& info) {
    if (!(gf::GfGameManager::isInstalledBattleArenaContents() || gf::GfGameManager::isGameTypeIra()) ||
        gf::GfGameManager::fn_7100305E50()) {
        return;
    }
    IGmkList::CreateInfo waveInfo = info;
    const char* name = getSheetnameByKindName(GmkManager::sys(), static_cast<const GmkSet*>(info.m_param)->m_createInfo.m_bdatId,
                                              "enemyWave");
    if (name != nullptr) {
        waveInfo.m_bdatName = name;
        m_waveList.create(waveInfo);
    }
    if (gf::GfGameManager::isGameTypeIra()) {
        if (fw::EffectPack* pack = gf::GfFieldManager::getEffectPack()) {
            m_popEffect = mm::mtl::PtrSingleton<fw::EffectManager>::sys()->search("ma40a_01_130_dlc", pack);
        }
    }
}

void GmkEnemyWaveList::create(const IGmkList::CreateInfo& info) { TGmkList::create(info); }

void GmkEnemyWaveList::dispose() {
    m_subList.dispose();
    const GmkSet* set = static_cast<const GmkSet*>(getCreateInfo().m_param);
    if (set != nullptr && !set->m_createInfo.m_flag) {
        gf::GfGameManager::setStopMainMenuOpenForGimmick(false);
    }
    TGmkList::dispose();
}

void GmkEnemyWaveList::update(float dt) {
    TGmkList::update(dt);
    m_subList.update(dt);
}

bool GmkEnemyWaveList::updateImmediate() { return TGmkList::updateImmediate() && m_subList.updateImmediate(); }

void GmkEnemyWaveList::debugUpdateMmf() {
    TGmkList::debugUpdateMmf();
    m_subList.debugUpdateMmf();
}
}  // namespace gmk

// instantiated for gmk::GmkRoutedEnemy::createRouteNavis, gmk::GmkRoutedMob::createRouteNavis (not written yet)
template void mm::mtl::Vector<std::pair<gf::GF_OBJ_HANDLE*, gmk::GmkRouteNavi> >::expand(unsigned long, unsigned long);

namespace gmk {

void GmkEnemyWaveList::debugDraw() const {
    TGmkList::debugDraw();
    m_subList.debugDraw();
}

// ---- GmkEnemyMplusExtension (Switch 2 only; GmkEnemy's member at 0x231)
GmkEnemyMplusExtension::GmkEnemyMplusExtension() {}

GmkEnemyMplusExtension::~GmkEnemyMplusExtension() {}

void GmkEnemyMplusExtension::fn_7100672280(const GmkEnemy* enemy, GmkEnemyWaveExtension::WavePopInfo& info) const {
    if (gf::GfGameManager::fn_7100305E50()) {
        unsigned char* fp = enemy->m_list->getBindedBdatFp();
        int row = enemy->m_createInfo.m_bdatId;
        info.m_partyFlag = Bdat::getValCheck(fp, "party_flag", row, 1);
        info.m_popPriority = Bdat::getValCheck(fp, "Wpop_Priority", row, 1);
        info.m_popTimerCond = Bdat::getValCheck(fp, "Wpop_TimerCond", row, 2);
        info.m_popNumCond = Bdat::getValCheck(fp, "Wpop_PopNumCond", row, 1);
        info.m_battleLockName = static_cast<short>(Bdat::getValCheck(fp, "battlelockname", row, 2)) - 1;
    }
}

// ---- GmkEnemyListMplusExtension, GmkMplusEnemyWaveList (Switch 2 only; GmkEnemyList's member at 0x8a0)
GmkEnemyListMplusExtension::GmkEnemyListMplusExtension() : m_list(-1) {}

GmkEnemyListMplusExtension::~GmkEnemyListMplusExtension() {}

GmkMplusEnemyWaveList::~GmkMplusEnemyWaveList() { dispose(); }

void GmkEnemyListMplusExtension::create(IGmkList::CreateInfo& info) {
    if (!gf::GfGameManager::fn_7100305E50()) {
        return;
    }
    IGmkList::CreateInfo listInfo = info;
    const char* name = getSheetnameByKindName(GmkManager::sys(), static_cast<const GmkSet*>(info.m_param)->m_createInfo.m_bdatId,
                                              "mplusEnemyWave");
    if (name != nullptr) {
        listInfo.m_bdatName = name;
        m_list.create(listInfo);
    }
}

void GmkMplusEnemyWaveList::create(const IGmkList::CreateInfo& info) { TGmkList::create(info); }

void GmkMplusEnemyWaveList::dispose() {
    m_subList.dispose();
    const GmkSet* set = static_cast<const GmkSet*>(getCreateInfo().m_param);
    if (set != nullptr && !set->m_createInfo.m_flag) {
        gf::GfGameManager::setStopMainMenuOpenForGimmick(false);
    }
    TGmkList::dispose();
}

void GmkMplusEnemyWaveList::update(float dt) {
    TGmkList::update(dt);
    m_subList.update(dt);
}

bool GmkMplusEnemyWaveList::updateImmediate() { return TGmkList::updateImmediate() && m_subList.updateImmediate(); }

void GmkMplusEnemyWaveList::debugUpdateMmf() {
    TGmkList::debugUpdateMmf();
    m_subList.debugUpdateMmf();
}

void GmkMplusEnemyWaveList::debugDraw() const {
    TGmkList::debugDraw();
    m_subList.debugDraw();
}

unsigned char GmkEnemyInsts::BdatInfo::fn_71006732C0(CBdatWrapper bdat, int row) {
    unsigned char groups = Bdat::getFlagVal(bdat.m_fp, "flag", row, "pop_smn") != 0;
    if (Bdat::getMember(bdat.m_fp, "pop_smn2") != nullptr && Bdat::getFlagVal(bdat.m_fp, "flag", row, "pop_smn2") != 0) {
        groups |= 2;
    }
    if (Bdat::getMember(bdat.m_fp, "pop_smn3") != nullptr && Bdat::getFlagVal(bdat.m_fp, "flag", row, "pop_smn3") != 0) {
        groups |= 4;
    }
    if (Bdat::getMember(bdat.m_fp, "pop_smn4") != nullptr && Bdat::getFlagVal(bdat.m_fp, "flag", row, "pop_smn4") != 0) {
        groups |= 8;
    }
    return groups;
}

void GmkTbox::onPlayerAccessed(gf::GF_OBJ_HANDLE*) {}

void GmkEffect::debugUpdateMmf() {}

void GmkRoute::debugUpdateMmf() {}

void GmkRoutePoint::debugUpdateMmf() {}

void GmkAreaBgm::debugDraw() const {}

void GmkMapGimmick::onPlayerAccessed(gf::GF_OBJ_HANDLE*) {}

void GmkJump::debugUpdateMmf() {}

void GmkWarp::debugUpdateMmf() {}

void GmkElevator::onLeavePhantom(const gmk::IGmkPhantomEventListener::OnLeaveInfo&) {}

void GmkTrigger::debugDraw() const {}

void GmkTrigger::seqUpdate(float) { applyPopCondMatched(m_phantom.m_isInside); }

void GmkTrigger::update(float dt) {
    AGmkBase::update(dt);
    if (m_seq) {
        (this->*m_seq)(dt);
    }
}

void GmkAntiBladeArea::debugDraw() const {}

// the route point lists move their points' positions by the list's placement (rotation about y, then the
// position), as TGmkList::createGmk does for the transforms (the helper and its name are inferred: both lists'
// createGmk have the same body)
template <class List>
static inline void movePointsByPlacement(List* list) {
    const IGmkList::CreateInfo& info = list->getCreateInfo();
    if (info.m_rotY != 0.0f || !info.m_pos.isZero()) {
        const IGmkList::CreateInfo& placement = list->getCreateInfo();
        mm::Mat44 mat = mm::Mat44::identity;
        if (placement.m_rotY != 0.0f || !placement.m_pos.isZero()) {
            mat.setRotY(placement.m_rotY);
            mat.addTrans(mm::Vec3(placement.m_pos.x, placement.m_pos.y, placement.m_pos.z));
        }
        unsigned int count = list->getInstNum();
        for (unsigned int i = 0; i < count; ++i) {
            mm::Vec3& pos = list->m_gmks[i].getData()->m_pos;
            float x = pos.x;
            float y = pos.y;
            float z = pos.z;
            pos.x = x * mat.m[0][0] + y * mat.m[1][0] + z * mat.m[2][0] + mat.m[3][0];
            pos.y = x * mat.m[0][1] + y * mat.m[1][1] + z * mat.m[2][1] + mat.m[3][1];
            pos.z = x * mat.m[0][2] + y * mat.m[1][2] + z * mat.m[2][2] + mat.m[3][2];
        }
    }
}

void GmkRoutePointList::createGmk(void* data) {
    TGmkList::createGmk(data);
    movePointsByPlacement(this);
}

void GmkRoutedEnemyPointList::createGmk(void* data) {
    TGmkList::createGmk(data);
    movePointsByPlacement(this);
}

void GmkMobList::onResetUpdateGmkIndex() {
    if (++m_resetCount >= 2) {
        m_resetCount = 0;
        gf::GfFieldGimmick* fieldGimmick = mm::mtl::PtrSingleton<gf::GfFieldGimmick>::sys();
        if (fieldGimmick != nullptr) {
            fieldGimmick->m_mobSlotMgr.m_failedPopDistSqs.clear();
            fieldGimmick->m_mobSlotMgr.m_popDistSqLimit = 1.0e12f;
        }
    }
}

gmk::AGmkBase* GmkDmgPhantomList::getInst(unsigned int index) const {
    return const_cast<GmkDmgPhantom*>(&m_gmks[index]);
}

gmk::AGmkBase* GmkDmgEffectList::getInst(unsigned int index) const {
    return const_cast<GmkDmgEffect*>(&m_gmks[index]);
}

gmk::AGmkBase* GmkDmgSeList::getInst(unsigned int index) const {
    return const_cast<GmkDmgSe*>(&m_gmks[index]);
}

gmk::AGmkBase* GmkSalvageLocatorList::getInst(unsigned int index) const {
    return const_cast<GmkSalvageLocator*>(&m_gmks[index]);
}

bool GmkManager::isGmkSetsReady() const {
    if (!isValid() || m_gmkSets.empty()) {
        return false;
    }
    for (GmkSet* const* it = m_gmkSets.begin(); it != m_gmkSets.end(); ++it) {
        if (!(*it)->isValid() || !(*it)->isGmkListsCreated()) {
            return false;
        }
    }
    return true;
}

bool GmkSet::isGmkListsCreated() const {
    // the step's constant first: clang folds the null-pointer case of the member pointer compare away
    if (&GmkSet::seqUpdate != m_seq) {
        return false;
    }
    for (const IGmkList* list : m_gmkLists) {
        if (list == nullptr) {
            continue;
        }
        const IGmkList::CreateInfo& info = list->getCreateInfo();
        if (info.m_allocHandle.m_handle == 0 || info.m_path.length() == 0) {
            continue;
        }
        if (!list->isValid()) {
            return false;
        }
    }
    return true;
}

bool GmkManager::updateImmediate() {
    if (!isValid() || &GmkManager::seqUpdate != m_seq) {
        update(0.0f);
        return false;
    }
    if (m_gmkSets.empty()) {
        return true;
    }
    for (GmkSet* const* it = m_gmkSets.begin(); it != m_gmkSets.end(); ++it) {
        if (!(*it)->updateImmediate()) {
            return false;
        }
    }
    return true;
}

void GmkManager::seqUpdate(float dt) {
    m_phantomManager.update(dt);
    for (mm::mtl::IntrusiveList<GmkSquad>::iterator it = m_squadManager.m_list.begin(); it != m_squadManager.m_list.end(); ++it) {
        GmkSquad& squad = *it;
        if (squad.m_seq) {
            (squad.*squad.m_seq)(dt);
        }
    }
    TGmkActiveList<GmkPrecious>::sys()->m_updating = true;
    {
        TGmkActiveList<GmkPrecious>* list = TGmkActiveList<GmkPrecious>::sys();
        for (mm::mtl::IntrusiveList<GmkPrecious>::iterator it = list->m_list.begin(); it != list->m_list.end(); ++it) {
            (*it).updateInActiveList(dt);
        }
    }
    TGmkActiveList<GmkPrecious>::sys()->m_updating = false;
    TGmkActiveList<GmkSe>::sys()->m_updating = true;
    {
        TGmkActiveList<GmkSe>* list = TGmkActiveList<GmkSe>::sys();
        for (mm::mtl::IntrusiveList<GmkSe>::iterator it = list->m_list.begin(); it != list->m_list.end(); ++it) {
            (*it).updateInActiveList(dt);
        }
    }
    TGmkActiveList<GmkSe>::sys()->m_updating = false;
    TGmkActiveList<GmkSeLine>::sys()->m_updating = true;
    {
        TGmkActiveList<GmkSeLine>* list = TGmkActiveList<GmkSeLine>::sys();
        for (mm::mtl::IntrusiveList<GmkSeLine>::iterator it = list->m_list.begin(); it != list->m_list.end(); ++it) {
            (*it).updateInActiveList(dt);
        }
    }
    TGmkActiveList<GmkSeLine>::sys()->m_updating = false;
    TGmkActiveList<GmkEvent>::sys()->m_updating = true;
    {
        TGmkActiveList<GmkEvent>* list = TGmkActiveList<GmkEvent>::sys();
        for (mm::mtl::IntrusiveList<GmkEvent>::iterator it = list->m_list.begin(); it != list->m_list.end(); ++it) {
            (*it).updateInActiveList(dt);
        }
    }
    TGmkActiveList<GmkEvent>::sys()->m_updating = false;
    TGmkActiveList<GmkTutorial>::sys()->m_updating = true;
    {
        TGmkActiveList<GmkTutorial>* list = TGmkActiveList<GmkTutorial>::sys();
        for (mm::mtl::IntrusiveList<GmkTutorial>::iterator it = list->m_list.begin(); it != list->m_list.end(); ++it) {
            GmkTutorial& tutorial = *it;
            if (tutorial.m_phantom.m_isInside && gf::GfGameFlag::getLocal(1, tutorial.getGameFlagId()) == 0 &&
                gf::GfGameManager::isGmkTutorialOK()) {
                tutorial.beginTutorial();
            }
        }
    }
    TGmkActiveList<GmkTutorial>::sys()->m_updating = false;
    size_t num = m_gmkSets.size();
    for (size_t i = 0; i < num; ++i) {
        if (GmkSet* set = m_gmkSets[i]) {
            set->update(dt);
        }
    }
}

void GmkManager::update(float dt) {
    if (m_bdat.m_seq) {
        (m_bdat.*m_bdat.m_seq)(dt);
    }
    if (m_seq) {
        (this->*m_seq)(dt);
    }
}

bool GmkManager::isValid() const {
    bool valid = m_bdat.m_assetData != 0 && fw::BdatManager::isEnableBdat(m_bdat.m_createInfo.m_param);
    return valid & (m_bdatFp != nullptr);
}

void GmkManager::create(const CreateInfo& info) {
    dispose();
    m_createInfo = info;
    GmkBdat::CreateInfo bdatInfo;
    bdatInfo.m_handle = info.m_handle;
    bdatInfo.m_path = m_createInfo.m_bdatPath.m_str;
    bdatInfo.m_param = 3;
    m_bdat.create(bdatInfo);
    m_gmkSets.setAllocator(fw::FrameworkMemory::getAllocator(5));
    m_gmkSets.reserve(static_cast<unsigned int>(info.m_param));
    m_seq = &GmkManager::seqWaitValidateResDefBdatFp;
}

void GmkManager::seqWaitValidateResDefBdatFp(float) {
    if (m_bdat.m_assetData != 0 && fw::BdatManager::isEnableBdat(m_bdat.m_createInfo.m_param)) {
        m_bdatFp = Bdat::getFP(m_createInfo.m_tableName.m_str);
        m_seq = &GmkManager::seqUpdate;
    }
}

void GmkManager::createGmkSet(mtl::ALLOC_HANDLE handle, int bdatId, const mm::Vec3& pos, float rot) {
    if (!m_gmkSets.empty()) {
        for (GmkSet** it = m_gmkSets.begin(); it != m_gmkSets.end(); ++it) {
            if ((*it)->m_createInfo.m_bdatId == bdatId) {
                return;
            }
        }
    }
    GmkSet::CreateInfo info;
    info.m_allocHandle = handle;
    info.m_bdatId = bdatId;
    info.m_pos = pos;
    info.m_rotY = rot;
    GmkSet* set = new (fw::FrameworkMemory::getMem(5), nullptr, 0) GmkSet(&info);
    m_gmkSets.push_back(set);
}

bool GmkBdat::create(const CreateInfo& info) {
    dispose();
    m_createInfo = info;
    m_resource = fw::CommonResource::request(info.m_handle, m_createInfo.m_path.m_str, 9, false);
    if (m_resource->m_RefCount != 1) {
        return false;
    }
    m_seq = &GmkBdat::seqWaitResourceLoaded;
    return true;
}

void GmkBdat::dispose() {
    m_seq = nullptr;
    if (m_createInfo.m_param >= 0) {
        fw::BdatManager::unregistBdat(m_createInfo.m_param);
        m_createInfo.m_param = -1;
    }
    if (m_resource != nullptr) {
        m_resource->release();
        m_resource = nullptr;
    }
    m_assetData = nullptr;
    m_createInfo = CreateInfo();
}

void GmkManager::dispose() {
    m_seq = nullptr;
    for (GmkSet** it = m_gmkSets.begin(); it != m_gmkSets.end(); ++it) {
        if (*it != nullptr) {
            delete *it;
            *it = nullptr;
        }
    }
    m_gmkSets.clear();
    m_bdatFp = nullptr;
    m_bdat.dispose();
}

void GmkManager::disposeGmkSet(int bdatId) {
    if (m_gmkSets.empty()) {
        return;
    }
    for (GmkSet** it = m_gmkSets.begin(); it != m_gmkSets.end(); ++it) {
        if ((*it)->m_createInfo.m_bdatId == bdatId) {
            delete *it;
            m_gmkSets.erase(it);
            return;
        }
    }
}
}  // namespace gmk

// instantiated for gmk::GmkManager::disposeGmkSet
template mm::mtl::Vector<gmk::GmkSet*>::iterator mm::mtl::Vector<gmk::GmkSet*>::erase(gmk::GmkSet**);

namespace gmk {

const char* GmkManager::getSheetnameByType(int id, GmkType type) const {
    mm::mtl::FixStr<256> column;
    column.format("%s_bdat", getGmkKindName(s_gmkKindNames, type));
    unsigned char* setFp = m_bdatFp;
    return Bdat::getMember(setFp, column.m_str) != nullptr ? reinterpret_cast<const char*>(Bdat::getValCheck(setFp, column.m_str, id, 7)) : nullptr;
}

int GmkManager::getMapBdatId(int id) const {
    unsigned char* fp = m_bdatFp;
    int count = Bdat::getIdCount(fp);
    int top = Bdat::getIdTop(fp);
    if (id < top || id >= top + count) {
        return -1;
    }
    return static_cast<unsigned short>(Bdat::getValCheck(fp, "mapId", id, 2));
}

GmkSet* GmkManager::findGmkSet(int bdatId) const {
    for (GmkSet* const* it = m_gmkSets.begin(); it != m_gmkSets.end(); ++it) {
        if (*it != nullptr && (*it)->m_createInfo.m_bdatId == bdatId) {
            return *it;
        }
    }
    return nullptr;
}

int GmkManager::findFirstBdatId_RSC_GmkSetList(GmkType type, int bdatId) const {
    int id = findFirstBdatId_RSC_GmkSetList(gf::GfGameManager::getMapID());
    if (id > 0 && isBdatIdOfGmkInstExist(id, type, bdatId)) {
        return id;
    }
    unsigned char* fp = m_bdatFp;
    if (fp != nullptr) {
        int count = Bdat::getIdCount(fp);
        int top = Bdat::getIdTop(fp);
        for (int i = top; i < top + count; ++i) {
            if (isBdatIdOfGmkInstExist(i, type, bdatId)) {
                return i;
            }
        }
    }
    return -1;
}

int GmkManager::findFirstBdatId_RSC_GmkSetList(int mapId) const {
    if (m_bdat.m_assetData != 0 && fw::BdatManager::isEnableBdat(m_bdat.m_createInfo.m_param)) {
        unsigned char* fp = m_bdatFp;
        int count = Bdat::getIdCount(fp);
        int top = Bdat::getIdTop(fp);
        for (int id = top; id < top + count; ++id) {
            if (getMapBdatId(id) == mapId) {
                return id;
            }
        }
    }
    return -1;
}

bool GmkManager::isBdatIdOfGmkInstExist(int id, GmkType type, int bdatId) const {
    if (id > 0) {
        const char* sheet = getSheetnameByType(id, type);
        if (sheet != nullptr && sheet[0] != '\0') {
            unsigned char* fp = Bdat::isExistFP(sheet);
            if (fp != nullptr) {
                int count = Bdat::getIdCount(fp);
                int top = Bdat::getIdTop(fp);
                return bdatId >= top && bdatId < top + count;
            }
        }
    }
    return false;
}

AGmkBase* GmkManager::findFirstGmkInstByBdatId(GmkType type, int bdatId) const {
    for (GmkSet* const* it = m_gmkSets.begin(); it != m_gmkSets.end(); ++it) {
        GmkSet* set = *it;
        if (set != nullptr && set->isValid()) {
            AGmkBase* gmk = set->findFirstGmkInstByBdatId(type, bdatId);
            if (gmk != nullptr) {
                return gmk;
            }
        }
    }
    return nullptr;
}

static inline IGmkList* getWaveGmkList(IGmkList* enemyList) {
    return &static_cast<GmkEnemyList*>(enemyList)->m_waveExt.m_waveList;
}

static inline IGmkList* getMplusGmkList(IGmkList* enemyList) {
    return &static_cast<GmkEnemyList*>(enemyList)->m_mplusExt.m_list;
}

AGmkBase* GmkSet::findFirstGmkInstByBdatId(GmkType type, int bdatId) const {
    IGmkList* list = nullptr;
    if (type == GmkEnemyWave::TYPE) {
        IGmkList* enemyList = m_gmkLists[GmkEnemy::TYPE];
        if (enemyList != nullptr &&
            (gf::GfGameManager::isInstalledBattleArenaContents() || gf::GfGameManager::isGameTypeIra()) &&
            !gf::GfGameManager::fn_7100305E50() && enemyList->getGmkType() == GmkEnemy::TYPE) {
            list = getWaveGmkList(enemyList);
        }
    } else if (type == GmkType(0x42)) {
        IGmkList* enemyList = m_gmkLists[GmkEnemy::TYPE];
        if (enemyList != nullptr && gf::GfGameManager::fn_7100305E50() &&
            enemyList->getGmkType() == GmkEnemy::TYPE) {
            list = getMplusGmkList(enemyList);
        }
    } else {
        list = m_gmkLists[static_cast<unsigned int>(type)];
    }
    if (list != nullptr) {
        unsigned int num = list->getInstNum();
        for (unsigned int i = 0; i < num; ++i) {
            AGmkBase* gmk = list->getInst(i);
            if (gmk->isValid() && gmk->m_createInfo.m_bdatId == bdatId) {
                return gmk;
            }
        }
    }
    return nullptr;
}

bool GmkManager::isValidView() const {
    if (!isValid() || &GmkManager::seqUpdate != m_seq) {
        return false;
    }
    for (GmkSet* const* it = m_gmkSets.begin(); it != m_gmkSets.end(); ++it) {
        if (!(*it)->isValid() || !(*it)->isValidView()) {
            return false;
        }
    }
    return true;
}

bool GmkSet::isValidView() const {
    if (!isValid() || &GmkSet::seqUpdate != m_seq) {
        return false;
    }
    for (IGmkList* const* it = m_gmkLists; it != m_gmkLists + GMK_LIST_NUM; ++it) {
        IGmkList* list = *it;
        if (list == nullptr) {
            continue;
        }
        const IGmkList::CreateInfo& info = list->getCreateInfo();
        if (info.m_allocHandle.m_handle == 0 || info.m_path.length() == 0) {
            continue;
        }
        if (!list->isValid()) {
            return false;
        }
        list->getGmkType();  // the original calls it and drops the result
        unsigned int num = list->getInstNum();
        for (unsigned int i = 0; i < num; ++i) {
            AGmkBase* gmk = list->getInst(i);
            if (gmk != nullptr && gmk->isValid() && !isGmkInstValidView(*gmk)) {
                return false;
            }
        }
    }
    return true;
}

void GmkPhantomManager::update(float) {
    mm::mtl::FixedArray<fw::TColiCheckResult<256>, 3>& results = m_results;
    for (unsigned int i = 0; i < 3; ++i) {
        results[i].clear();
    }
    {
        gf::GfObjAcc acc(gf::GfGameManager::getControlMoverForGimmick());
        if (acc.isValidTransform()) {
            const fw::Transform& transform = acc.getWorldTransform();
            fw::ColiCheckConfig config;
            config.m_flags = 2;
            config.m_mask = 0x100000;
            config.m_mode = 0;
            fw::ColiCheck::testSpherePhantom(results[0], transform.position, 0.0f, config);
        }
    }
    {
        gf::GfObjAcc acc(gf::GfGameParty::getHandleDriver(1, gf::PTPOS(0)));
        if (acc.isValidTransform()) {
            const fw::Transform& transform = acc.getWorldTransform();
            fw::ColiCheckConfig config;
            config.m_flags = 2;
            config.m_mask = 0x100000;
            config.m_mode = 0;
            fw::ColiCheck::testSpherePhantom(results[1], transform.position, 0.0f, config);
        }
    }
    {
        gf::GfObjAcc acc(gf::GfGameParty::getHandleDriver(2, gf::PTPOS(0)));
        if (acc.isValidTransform()) {
            const fw::Transform& transform = acc.getWorldTransform();
            fw::ColiCheckConfig config;
            config.m_flags = 2;
            config.m_mask = 0x100000;
            config.m_mode = 0;
            fw::ColiCheck::testSpherePhantom(results[2], transform.position, 0.0f, config);
        }
    }
    for (mm::mtl::IntrusiveList<GmkPhantom>::iterator it = m_phantoms.begin(); it != m_phantoms.end(); ++it) {
        it->update(results);
    }
}

GmkRoutedEnemyList::GmkRoutedEnemyList(unsigned int updateGmkNumPerFrame) : TGmkList(updateGmkNumPerFrame), m_triggerList(-1) {}

void GmkRoutedEnemyList::setUpdateGmkNumPerFrame(unsigned int num) {
    TGmkList::setUpdateGmkNumPerFrame(num);
    m_triggerList.setUpdateGmkNumPerFrame(num);
}

void GmkRoutedEnemyList::create(const IGmkList::CreateInfo& info) {
    if (m_bdatInfo.create()) {
        TGmkList::create(info);
    } else {
        dispose();
    }
}

void GmkRoutedEnemyList::dispose() {
    m_triggerList.dispose();
    TGmkList::dispose();
}

void GmkRoutedEnemyList::createGmk(void* data) {
    TGmkList::createGmk(data);
    IGmkList::CreateInfo info = getCreateInfo();
    if (info.m_allocHandle.m_handle != 0 && info.m_path.length() != 0) {
        info.m_bdatName.clear();
        m_triggerList.create(info);
    }
}

void GmkRoutedEnemyList::update(float dt) {
    m_triggerList.update(dt);
    TGmkList::update(dt);
}

bool GmkRoutedEnemyList::updateImmediate() {
    return TGmkList::updateImmediate() && m_triggerList.updateImmediate();
}

void GmkRoutedEnemyList::debugUpdateMmf() {
    TGmkList::debugUpdateMmf();
    m_triggerList.debugUpdateMmf();
}

void GmkRoutedEnemyList::debugDraw() const {
    TGmkList::debugDraw();
    m_triggerList.debugDraw();
}

GmkEnemyList::GmkEnemyList(unsigned int updateGmkNumPerFrame)
    : TGmkList(updateGmkNumPerFrame), m_triggerList(-1) {}

void GmkEnemyList::setUpdateGmkNumPerFrame(unsigned int num) {
    TGmkList::setUpdateGmkNumPerFrame(num);
    m_triggerList.setUpdateGmkNumPerFrame(num);
    if ((gf::GfGameManager::isInstalledBattleArenaContents() || gf::GfGameManager::isGameTypeIra()) &&
        !gf::GfGameManager::fn_7100305E50()) {
        m_waveExt.m_waveList.setUpdateGmkNumPerFrame(num);
    }
    if (gf::GfGameManager::fn_7100305E50()) {
        m_mplusExt.m_list.setUpdateGmkNumPerFrame(num);
    }
}

void GmkEnemyList::create(const IGmkList::CreateInfo& info) {
    if (m_bdatInfo.create()) {
        TGmkList::create(info);
    } else {
        dispose();
    }
}

void GmkEnemyList::dispose() {
    m_triggerList.dispose();
    if ((gf::GfGameManager::isInstalledBattleArenaContents() || gf::GfGameManager::isGameTypeIra()) &&
        !gf::GfGameManager::fn_7100305E50()) {
        m_waveExt.m_waveList.dispose();
        m_waveExt.m_popEffect = nullptr;
    }
    if (gf::GfGameManager::fn_7100305E50()) {
        m_mplusExt.m_list.dispose();
    }
    TGmkList::dispose();
}

void GmkEnemyList::createGmk(void* data) {
    TGmkList::createGmk(data);
    IGmkList::CreateInfo info = getCreateInfo();
    if (info.m_allocHandle.m_handle != 0 && info.m_path.length() != 0) {
        info.m_bdatName.clear();
        m_triggerList.create(info);
        m_waveExt.create(info);
        m_mplusExt.create(info);
    }
}

bool GmkEnemyList::updateImmediate() {
    if (!TGmkList::updateImmediate()) {
        return false;
    }
    if (gf::GfGameManager::fn_7100305E50()) {
        return m_triggerList.updateImmediate() && gf::GfGameManager::fn_7100305E50() && m_mplusExt.m_list.updateImmediate();
    }
    return m_triggerList.updateImmediate() &&
           (gf::GfGameManager::isInstalledBattleArenaContents() || gf::GfGameManager::isGameTypeIra()) &&
           !gf::GfGameManager::fn_7100305E50() && m_waveExt.m_waveList.updateImmediate();
}

void GmkEnemyList::debugUpdateMmf() {
    TGmkList::debugUpdateMmf();
    m_triggerList.debugUpdateMmf();
    if ((gf::GfGameManager::isInstalledBattleArenaContents() || gf::GfGameManager::isGameTypeIra()) &&
        !gf::GfGameManager::fn_7100305E50()) {
        m_waveExt.m_waveList.debugUpdateMmf();
    }
    if (gf::GfGameManager::fn_7100305E50()) {
        m_mplusExt.m_list.debugUpdateMmf();
    }
}

void GmkEnemyList::debugDraw() const {
    TGmkList::debugDraw();
    m_triggerList.debugDraw();
    if ((gf::GfGameManager::isInstalledBattleArenaContents() || gf::GfGameManager::isGameTypeIra()) &&
        !gf::GfGameManager::fn_7100305E50()) {
        m_waveExt.m_waveList.debugDraw();
    }
    if (gf::GfGameManager::fn_7100305E50()) {
        m_mplusExt.m_list.debugDraw();
    }
}

GmkEnemyList::~GmkEnemyList() {
    dispose();
}

GmkRoutedEnemyList::~GmkRoutedEnemyList() {
    dispose();
}

GmkCollectionList::GmkCollectionList(unsigned int updateGmkNumPerFrame) : TGmkList(updateGmkNumPerFrame) {}

GmkCollectionList::~GmkCollectionList() {
    dispose();
}

inline bool GmkCollectionList::BdatInfo::create() {
    unsigned char* fp = gf::GfDataBdat::getFP(gf::BDAT_FLD_maplist);
    if (fp != nullptr) {
        int mapId = gf::GfGameManager::getMapID();
        m_mapId = mapId;
        if (mapId >= Bdat::getIdTop(fp) && Bdat::getIdTop(fp) + Bdat::getIdCount(fp) > m_mapId) {
            m_repopTime = static_cast<unsigned char>(Bdat::getValCheck(fp, "m_repoptime", m_mapId, 1));
            return true;
        }
    }
    m_mapId = -1;
    return false;
}

void GmkCollectionList::create(const IGmkList::CreateInfo& info) {
    if (m_bdatInfo.create()) {
        TGmkList::create(info);
    } else {
        dispose();
    }
}

// Switch 2: out of line (0x710068EBD0, GmkSet::createGmkLists's only call)
GmkSalvageList::GmkSalvageList(unsigned int updateGmkNumPerFrame) : TGmkList(updateGmkNumPerFrame) {}

void GmkSalvageList::update(float dt) {
    TGmkList::update(dt);
    m_gmkSet.update(dt);
}

void GmkSalvageList::debugUpdateMmf() {
    TGmkList::debugUpdateMmf();
}

void GmkSalvageList::debugDraw() const {
    TGmkList::debugDraw();
}

GmkTutorialList::GmkTutorialList(unsigned int updateGmkNumPerFrame) : TGmkList(updateGmkNumPerFrame) {}

GmkTutorialList::~GmkTutorialList() {
    dispose();
}

GmkMapGimmickList::~GmkMapGimmickList() {
    dispose();
}

void GmkMapGimmickList::setUpdateGmkNumPerFrame(unsigned int num) {
    TGmkList::setUpdateGmkNumPerFrame(num);
    m_triggerList.setUpdateGmkNumPerFrame(num);
}

void GmkMapGimmickList::dispose() {
    m_triggerList.dispose();
    TGmkList::dispose();
}

void GmkMapGimmickList::update(float dt) {
    m_triggerList.update(dt);
    TGmkList::update(dt);
}

bool GmkMapGimmickList::updateImmediate() {
    return TGmkList::updateImmediate() && m_triggerList.updateImmediate();
}

void GmkMapGimmickList::debugUpdateMmf() {
    TGmkList::debugUpdateMmf();
    m_triggerList.debugUpdateMmf();
}

void GmkMapGimmickList::debugDraw() const {
    TGmkList::debugDraw();
    m_triggerList.debugDraw();
}

void GmkMapGimmickList::createGmk(void* data) {
    TGmkList::createGmk(data);
    IGmkList::CreateInfo info = getCreateInfo();
    if (info.m_allocHandle.m_handle != 0 && info.m_path.length() != 0) {
        info.m_bdatName.clear();
        m_triggerList.create(info);
    }
}

AGmkBase* GmkMapGimmickList::getInst(unsigned int index) const {
    return const_cast<GmkMapGimmick*>(&m_gmks[index]);
}


void GmkSetOfSalvageChildren::createGmkLists(int id) {
    for (int i = 0; i < GMK_LIST_NUM; ++i) {
        if (m_gmkLists[i] != nullptr) {
            delete m_gmkLists[i];
            m_gmkLists[i] = nullptr;
        }
    }
    unsigned char* fp = GmkManager::sys()->m_bdatFp;
    if (Bdat::getMember(fp, "salvage") == nullptr) {
        return;
    }
    const char* name = reinterpret_cast<const char*>(Bdat::getValCheck(fp, "salvage", id, 7));
    if (name == nullptr || *name == '\0') {
        return;
    }
    m_gmkLists[GmkEnemy::TYPE] = new (fw::FrameworkMemory::getMem(5), nullptr, 0) GmkEnemyList(0);
    typedef TGmkFormPc<GmkType(24), TGmkFormPcnpc<GmkType(25)> > FormPc;
    typedef TGmkFormPcnpc<GmkType(25)> FormPcnpc;
    m_gmkLists[FormPc::TYPE] = new (fw::FrameworkMemory::getMem(5), nullptr, 0)
        TGmkFormPcList<FormPc, TGmkList<FormPc, FormPc::BdatInfo, 1129337414u, 3u, GmkFormPcGob> >(0);
    m_gmkLists[FormPcnpc::TYPE] = new (fw::FrameworkMemory::getMem(5), nullptr, 0)
        TGmkFormPcnpcList<FormPcnpc, TGmkList<FormPcnpc, FormPcnpc::BdatInfo, 1347310150u, 2u, GmkFormPcnpcGob> >(0);
    m_gmkLists[GmkSalvageLocator::TYPE] = new (fw::FrameworkMemory::getMem(5), nullptr, 0) GmkSalvageLocatorList(0);
    for (int i = 0; i < GMK_LIST_NUM; ++i) {
        IGmkList* list = m_gmkLists[i];
        if (list == nullptr) {
            continue;
        }
        const char* bdatName;
        {
            GmkManager* manager = GmkManager::sys();
            mm::mtl::FixStr<256> column;
            column.format("%s_bdat", getGmkKindName(s_gmkKindNames, i));
            unsigned char* setFp = manager->m_bdatFp;
            bdatName = Bdat::getMember(setFp, column.m_str) != nullptr ? reinterpret_cast<const char*>(Bdat::getValCheck(setFp, column.m_str, id, 7)) : nullptr;
        }
        IGmkList::CreateInfo info;
        info.m_allocHandle = m_createInfo.m_allocHandle;
        info.m_param = this;
        info.m_path = "gmk/";
        info.m_path += name;
        info.m_path += ".lvb";
        if (bdatName != nullptr) {
            info.m_bdatName = bdatName;
        }
        info.m_pos = m_createInfo.m_pos;
        info.m_rotY = m_createInfo.m_rotY;
        list->create(info);
    }
    m_npcManager.dispose();
}

bool GmkSet::isValid() const {
    // read through a copy: the handle's own 4-byte load (the set's 16-aligned field is not widened with m_bdatId)
    mtl::ALLOC_HANDLE handle = m_createInfo.m_allocHandle;
    if (handle.m_handle == 0 || !(m_createInfo.m_bdatId > 0)) {
        return false;
    }
    // a set whose BDAT file was not asked for needs none
    const GmkBdat::CreateInfo& bdat = m_bdat.m_createInfo;
    if (bdat.m_handle.m_handle == 0 || !(bdat.m_path.length() > 0) || bdat.m_param < 0) {
        return true;
    }
    return m_bdat.m_assetData != 0 && fw::BdatManager::isEnableBdat(bdat.m_param);
}

void GmkSet::update(float dt) {
    if (!GmkManager::sys()->isValid()) {
        return;
    }
    if (m_bdat.m_seq) {
        (m_bdat.*m_bdat.m_seq)(dt);
    }
    m_npcManager.update(dt);
    if (m_seq) {
        (this->*m_seq)(dt);
    }
}

// defined after update (the original's address is lower): the original passes 0.0f to m_npcManager.update but leaves
// GmkNpcIdInfo::update's unused float unset, i.e. dead-argument elimination saw GmkNpcManager::update before
// GmkNpcIdInfo::update in the module; referencing GmkNpcIdInfo::update here before update's body is emitted reverses
// that order
bool GmkSet::updateImmediate() {
    if (!isValid() || &GmkSet::seqUpdate != m_seq) {
        update(0.0f);
        return false;
    }
    for (int i = 0; i < GMK_LIST_NUM; ++i) {
        if (m_gmkLists[i] != nullptr) {
            m_gmkLists[i]->updateImmediate();
        }
    }
    unsigned int size = m_npcManager.m_npcIdInfos.size();
    for (unsigned long i = 0; i < size; ++i) {
        GmkNpcIdInfo& info = m_npcManager.m_npcIdInfos[i];
        if (info.isValid()) {
            info.update(0.0f, m_npcManager.m_flag);
        }
    }
    return true;
}

// whether an enemy gimmick pops no more objects: its kind's objects are at capacity, its pop conditions or range do
// not hold, or its pop has finished (inline; the name is not the original's)
static inline bool isPopDone(const GmkEnemyInsts& insts) {
    int capacity = gf::GfObjManager::getGfObjCapacity(5);
    if ((capacity > 0 && capacity <= gf::GfObjManager::getObjectNum(5)) || (insts.m_flags & 3) != 3) {
        return true;
    }
    return insts.m_popInfo.isPopFinished();
}

// the same for a mob gimmick: its pop has finished once it holds as many objects as it pops (inline; the name is not
// the original's)
static inline bool isPopDone(const GmkMobInsts& insts) {
    int capacity = gf::GfObjManager::getGfObjCapacity(7);
    if ((capacity > 0 && capacity <= gf::GfObjManager::getObjectNum(7)) || (insts.m_flags & 3) != 3) {
        return true;
    }
    unsigned int num = insts.getGobInstNum();
    return insts.m_popInfo.m_popNum == static_cast<int>(num);
}

// a gimmick whose game object is gone or has no resource to search does not hold the view back (inline; the name is
// not the original's)
static inline bool isGobValidView(gf::GF_OBJ_HANDLE* handle) {
    if (handle == reinterpret_cast<gf::GF_OBJ_HANDLE*>(-1) || gf::GfObjUtil::isSearchEmptyResource(handle)) {
        return true;
    }
    return isValidView(handle);
}

// the same for an NPC gimmick, whose object is its NPC id's while the object is bound to it (inline; the name is not
// the original's)
static inline bool isNpcGobValidView(const AGmkBase& gmk, const GmkNpcIdInfo* info) {
    if (info == nullptr) {
        return true;
    }
    gf::GF_OBJ_HANDLE* handle = info->m_handle;
    return isGobValidView(getBindedGmkInst(handle) == &gmk ? handle : reinterpret_cast<gf::GF_OBJ_HANDLE*>(-1));
}

template <class T>
bool isGmkValidViewUnbound(const AGmkBase& gmk) {
    if (!isPopDone(static_cast<const T&>(gmk).m_insts)) {
        return false;
    }
    unsigned int num = static_cast<const T&>(gmk).getGobInstNum();
    for (unsigned int i = 0; i < num; ++i) {
        gf::GF_OBJ_HANDLE* handle = static_cast<const T&>(gmk).getGobInst(i);
        if (handle == reinterpret_cast<gf::GF_OBJ_HANDLE*>(-1) || gf::GfObjUtil::isSearchEmptyResource(handle)) {
            continue;
        }
        if (!isValidView(handle)) {
            return false;
        }
    }
    return true;
}

bool fn_7100666F80(const AGmkBase& gmk) {
    return isNpcGobValidView(gmk, static_cast<const GmkNpc&>(gmk).m_npcIdInfo);
}

bool fn_7100667050(const AGmkBase& gmk) {
    return isNpcGobValidView(gmk, static_cast<const GmkRoutedNpc&>(gmk).m_npcIdInfo);
}

bool GmkSet::isGmkInstValidView(const AGmkBase& gmk) {
    switch (gmk.getGmkType()) {
    case GmkMapObj::TYPE:
        return isGobValidView(static_cast<const GmkMapObj&>(gmk).m_gobInst);
    case GmkTbox::TYPE:
        return isGobValidView(static_cast<const GmkTbox&>(gmk).m_gob);
    case GmkBlade::TYPE:
        return isGobValidView(static_cast<const GmkBlade&>(gmk).m_gob);
    case GmkRoutedMapObj::TYPE:
        return isGobValidView(static_cast<const GmkRoutedMapObj&>(gmk).m_gobInst);
    case GmkGrave::TYPE:
        return isGobValidView(static_cast<const GmkGrave&>(gmk).m_gob);
    case GmkEnemy::TYPE:
        return gmk::isGmkValidViewUnbound<GmkEnemy>(gmk);
    case GmkRoutedEnemy::TYPE:
        return gmk::isGmkValidViewUnbound<GmkRoutedEnemy>(gmk);
    case GmkNpc::TYPE:
        return fn_7100666F80(gmk);
    case GmkRoutedNpc::TYPE:
        return fn_7100667050(gmk);
    case GmkMob::TYPE:
        // mobs hold the view back only in an event
        if (!gf::GfGameManager::isEvent(false)) {
            return true;
        }
        return gmk::isGmkValidViewUnbound<GmkMob>(gmk);
    case GmkRoutedMob::TYPE:
        return gmk::isGmkValidViewUnbound<GmkRoutedMob>(gmk);
    case GmkMplusEscortGimmick::TYPE:
        return isGobValidView(static_cast<const GmkMplusEscortGimmick&>(gmk).m_gobInst);
    default:
        return true;
    }
}

int getCurrentMapBdatId() { return gf::GfGameManager::getMapID(); }

const IGmkList* GmkSet::getGmkList(GmkType type) const { return m_gmkLists[static_cast<unsigned int>(type)]; }

IGmkList* GmkSet::getGmkList(GmkType type) { return m_gmkLists[static_cast<unsigned int>(type)]; }



void GmkNpcManager::update(float dt) {
    if (gf::GfGameManager::isFadeout()) {
        unsigned int size = m_npcIdInfos.size();
        for (unsigned long i = 0; i < size; ++i) {
            GmkNpcIdInfo& info = m_npcIdInfos[i];
            if (info.isValid()) {
                info.update(dt, m_flag);
            }
        }
        return;
    }
    unsigned int size = m_npcIdInfos.size();
    if (size <= m_updateIdx) {
        m_updateIdx = 0;
    }
    unsigned int num = m_updateNumPerFrame < size ? m_updateNumPerFrame : size;
    for (unsigned int n = 0; n < num; ++n, ++m_updateIdx) {
        if (size <= m_updateIdx) {
            m_updateIdx = 0;
            return;
        }
        GmkNpcIdInfo& info = m_npcIdInfos[m_updateIdx];
        if (info.isValid()) {
            info.update(dt, m_flag);
        }
    }
}


GmkNpcIdInfo::BdatInfo::BdatInfo()
    : m_questId(0), m_reserved2(0), m_shopId(0), m_mountPoint(0), m_mountObject(0), m_mountPoint2(0),
      m_mountObject2(0) {}

inline void GmkNpcIdInfo::create(const CreateInfo& info) {
    dispose();
    m_createInfo = info;
    m_gmks = new (gf::getAllocator(gf::ALLOCATOR(0)), GF_NEW_FILE, GF_NEW_LINE, 8) mm::mtl::IntrusiveList<AGmkNpc>;
}

GmkNpcIdInfo::GmkNpcIdInfo(const CreateInfo* info)
    : m_gmks(nullptr), m_gmk(nullptr), m_handle(reinterpret_cast<gf::GF_OBJ_HANDLE*>(-1)) {
    if (info != nullptr) {
        create(*info);
    }
}

void GmkNpcIdInfo::dispose() {
    if (m_handle != reinterpret_cast<gf::GF_OBJ_HANDLE*>(-1)) {
        m_gmk->unbindToGameObj(m_handle);
        gf::GfObjUtil::destroy(m_handle);
        m_handle = reinterpret_cast<gf::GF_OBJ_HANDLE*>(-1);
        m_gmk = nullptr;
        for (mm::mtl::IntrusiveList<AGmkNpc>::iterator it = m_gmks->begin(); it != m_gmks->end(); ++it) {
            if (it->isPopCondMatched()) {
                setActiveGmkNpc(&*it);
                break;
            }
        }
    }
    setActiveGmkNpc(nullptr);
    if (m_gmks != nullptr) {
        delete m_gmks;
        m_gmks = nullptr;
    }
    m_createInfo = CreateInfo();
}

void GmkNpcIdInfo::update(float, bool flag) {
    if (!isValid() || !isInterestPosExist()) {
        return;
    }
    {
        gf::GfObjAcc acc(m_handle);
        if (gf::GfObj* obj = acc.getObj()) {
            switch (obj->m_type) {
            case 5:
                if (acc.isBattle()) {
                    return;
                }
                break;
            case 6:
                if (gf::GfComBehaviorNpc* behavior = obj->getComponent<gf::GfComBehaviorNpc>(gf::GFCOM_SLOT_BEHAVIOR)) {
                    if (behavior->m_talking) {
                        return;
                    }
                }
                break;
            }
        }
    }
    for (mm::mtl::IntrusiveList<AGmkNpc>::iterator it = m_gmks->begin(); it != m_gmks->end(); ++it) {
        if (it->isPopCondMatched()) {
            setActiveGmkNpc(&*it);
            break;
        }
    }
    if (m_handle == reinterpret_cast<gf::GF_OBJ_HANDLE*>(-1)) {
        if (flag && m_gmk != nullptr && m_gmk->isPopDistCondMatched()) {
            createGobInst();
        }
    } else if (m_gmk->isDepopCondMatched() || m_gmk->isDepopDistCondMatched()) {
        gf::GF_OBJ_HANDLE* handle = m_handle;
        if (handle != reinterpret_cast<gf::GF_OBJ_HANDLE*>(-1)) {
            gf::GfObjAcc acc(handle);
            if (acc.getObj() != nullptr && !acc.isDestroy() && !acc.testFlag(0x11)) {
                gf::SCOM_DESTROY_GAME_OBJ::create(handle, 1.0f, 0);
            }
        }
    }
}

inline void GmkNpcIdInfo::disposeGobInst() {
    if (m_handle != reinterpret_cast<gf::GF_OBJ_HANDLE*>(-1)) {
        m_gmk->unbindToGameObj(m_handle);
        gf::GfObjUtil::destroy(m_handle);
        m_handle = reinterpret_cast<gf::GF_OBJ_HANDLE*>(-1);
        m_gmk = nullptr;
        for (mm::mtl::IntrusiveList<AGmkNpc>::iterator it = m_gmks->begin(); it != m_gmks->end(); ++it) {
            if (it->isPopCondMatched()) {
                setActiveGmkNpc(&*it);
                break;
            }
        }
    }
}

// makes the gimmick the game object's user data 0. Switch 2's code is an inline function: its GfObjAcc comes
// before the caller's locals in the frame, which blocks in the callers do not give (the name is not the original's)
static inline void setGobUserData(gf::GF_OBJ_HANDLE* gob, AGmkBase* gmk) {
    gf::GfObjAcc acc(gob);
    acc.setUserData(gf::GfObjUserData(0), reinterpret_cast<unsigned long>(gmk));
}

// an object's setup as T when the setup and the object are of the given type, null otherwise (as gf_obj_factory's;
// the name is not the original's: the original's code is inline in each caller)
template <class T>
static inline T* getSetupOf(gf::GFOBJ_INFO* info, int type) {
    if (info == nullptr || info->m_setup == nullptr) {
        return nullptr;
    }
    if (info->m_setup->m_type == static_cast<int>(info->m_obj->m_type) && type == static_cast<int>(info->m_obj->m_type)) {
        gf::GfObjSetup* setup = info->m_setup;
        return setup->getRTTI()->isKindOf(&T::m_rtti) ? static_cast<T*>(setup) : nullptr;
    }
    return nullptr;
}

void GmkNpcIdInfo::createGobInst() {
    disposeGobInst();
    m_handle = gf::GfObjFactory::createGmkNpc(CBdatWrapper(m_gmk->getBindedBdatFp()), m_gmk->getBindedBdatId());
    if (m_handle == reinterpret_cast<gf::GF_OBJ_HANDLE*>(-1)) {
        return;
    }
    m_gmk->bindToGameObj(m_handle);
    m_gmk->validateDisp();
    gf::GfObjSetupNpc* setup = getSetupOf<gf::GfObjSetupNpc>(gf::GfObjManager::getObjInfo(m_handle), 6);
    mm::Vec3 pos;
    mm::Vec3 rot;
    m_gmk->findPopPosRot(pos, rot);
    setup->m_initialPos = pos;
    setup->m_initialRot = rot;
}

void GmkNpcIdInfo::removeGmkNpc(AGmkNpc* npc) {
    if (npc == nullptr) {
        return;
    }
    npc->m_npcIdInfo = nullptr;
    if (m_gmk == npc) {
        disposeGobInst();
        m_gmk = nullptr;
    }
    m_gmks->remove(npc);
}

GmkNpcManager::GmkNpcManager(unsigned int updateNumPerFrame)
    : m_npcIdInfos(fw::FrameworkMemory::getAllocator(5)), m_npcIdTop(0), m_updateNumPerFrame(updateNumPerFrame),
      m_updateIdx(0), m_flag(true) {
    create();
}

void GmkNpcManager::create() {
    unsigned char* fpA8 = gf::GfDataBdat::getFP(gf::BDAT_RSC_NpcList);
    unsigned char* fp88 = gf::GfDataBdat::getFP(gf::BDAT_CHR_Dr);
    unsigned char* fp8a = gf::GfDataBdat::getFP(gf::BDAT_CHR_Bl);
    unsigned int num = Bdat::getIdCount(fpA8) + Bdat::getIdCount(fp88) + Bdat::getIdCount(fp8a);
    m_npcIdInfos.reserve(num);
    m_npcIdInfos.resize(num);
    m_npcIdTop = Bdat::getIdTop(gf::GfDataBdat::getFP(gf::BDAT_RSC_NpcList));
}

const GmkNpcIdInfo* GmkNpcManager::getNpcIdInfoByNpcId(int npcId) const {
    return &m_npcIdInfos[getNpcIdInfoIdxFromNpcId(npcId)];
}

int GmkNpcManager::getNpcIdInfoIdxFromNpcId(int npcId) {
    unsigned char* fp88 = gf::GfDataBdat::getFP(gf::BDAT_CHR_Dr);
    unsigned char* fp8a = gf::GfDataBdat::getFP(gf::BDAT_CHR_Bl);
    unsigned char* fpA8 = gf::GfDataBdat::getFP(gf::BDAT_RSC_NpcList);
    if (npcId >= Bdat::getIdTop(fp88) && npcId < Bdat::getIdTop(fp88) + Bdat::getIdCount(fp88)) {
        return npcId - Bdat::getIdTop(fp88);
    }
    if (npcId >= Bdat::getIdTop(fp8a) && npcId < Bdat::getIdTop(fp8a) + Bdat::getIdCount(fp8a)) {
        return Bdat::getIdCount(fp88) + npcId - Bdat::getIdTop(fp8a);
    }
    int count88 = Bdat::getIdCount(fp88);
    int count8a = Bdat::getIdCount(fp8a);
    int topA8 = Bdat::getIdTop(fpA8);
    return count88 + npcId + count8a - topA8;
}

void GmkNpcManager::dispose() {
    m_npcIdTop = 0;
    if (m_npcIdInfos.size() != 0) {
        for (GmkNpcIdInfo* it = m_npcIdInfos.begin(); it != m_npcIdInfos.end(); ++it) {
            it->dispose();
        }
    }
    // Switch 2 empties the vector and keeps its storage (the destructor frees it)
    m_npcIdInfos.clear();
}

void GmkNpcManager::addGmkNpc(AGmkNpc* npc) {
    unsigned char* fp = npc->getBindedBdatFp();
    int row = npc->getBindedBdatId();
    if (row < Bdat::getIdTop(fp)) {
        return;
    }
    unsigned short npcId = Bdat::getValCheck(fp, "NpcID", row, 2);
    GmkNpcIdInfo& info = m_npcIdInfos[getNpcIdInfoIdxFromNpcId(npcId)];
    if (!info.isValid()) {
        const CBdatWrapper bdat(fp);
        GmkNpcIdInfo::CreateInfo createInfo;
        createInfo.m_npcId = npcId;
        createInfo.m_bdat = bdat;
        info.create(createInfo);
    }
    // kept in BDAT row order: before the first gimmick of a row at or past this one's
    for (mm::mtl::IntrusiveList<AGmkNpc>::iterator it = info.m_gmks->begin(); it != info.m_gmks->end(); ++it) {
        if (it->getBindedBdatId() >= npc->getBindedBdatId()) {
            info.m_gmks->insert_before(it, npc);
            break;
        }
    }
    if (!npc->intoNode()) {
        info.m_gmks->push_back(npc);
    }
    npc->m_npcIdInfo = &info;
}

void GmkNpcManager::removeGmkNpc(AGmkNpc* npc) {
    if (npc == nullptr) {
        return;
    }
    unsigned char* fp = npc->getBindedBdatFp();
    int row = npc->getBindedBdatId();
    if (row < Bdat::getIdTop(fp)) {
        return;
    }
    unsigned short npcId = Bdat::getValCheck(fp, "NpcID", row, 2);
    m_npcIdInfos[getNpcIdInfoIdxFromNpcId(npcId)].removeGmkNpc(npc);
}

GmkBdat::GmkBdat(const CreateInfo* info) : m_resource(nullptr), m_assetData(nullptr), m_seq(nullptr) {
    if (info != nullptr) {
        create(*info);
    }
}

GmkSet::GmkSet(const CreateInfo* info) : m_bdat(nullptr), m_npcManager(-1), m_gmkLists(), m_seq() {
    if (info != nullptr) {
        create(*info);
    }
}

void GmkSet::create(const CreateInfo& info) {
    dispose();
    m_createInfo = info;
    m_npcManager.m_flag = !info.m_flag;
    m_seq = &GmkSet::seqWaitToValidate_GfGameManager_m_mapID;
}

void GmkSet::dispose() {
    m_seq = nullptr;
    for (int i = 0; i < GMK_LIST_NUM; ++i) {
        if (m_gmkLists[i] != nullptr) {
            delete m_gmkLists[i];
            m_gmkLists[i] = nullptr;
        }
    }
    m_bdat.dispose();
    // copied from a default one with a self-assignment guard: the guard's compare keeps the default on the stack
    // here (the original's 0x30-byte temporary) and folds away where dispose is inlined
    const CreateInfo defaultInfo;
    if (&m_createInfo != &defaultInfo) {
        m_createInfo = defaultInfo;
    }
}

GmkSet::~GmkSet() { dispose(); }

// after ~GmkSet: Switch 2 emits it as an alias of ~GmkSet (its table's slot 0 is ~GmkSet's), which clang only does
// once the base destructor is defined
GmkSetOfSalvageChildren::~GmkSetOfSalvageChildren() {}

void GmkSet::seqWaitToValidate_GfGameManager_m_mapID(float) {
    if (gf::GfGameManager::getMapID() != 0) {
        m_seq = &GmkSet::seqCreateMapBdat;
    }
}

void GmkSet::createGmkLists(int id) {
    m_npcManager.m_updateNumPerFrame = 0x20;
    for (int i = 0; i < GMK_LIST_NUM; ++i) {
        if (m_gmkLists[i] != nullptr) {
            delete m_gmkLists[i];
            m_gmkLists[i] = nullptr;
        }
    }
    typedef TGmkFormPc<GmkType(24), TGmkFormPcnpc<GmkType(25)> > FormPc24;
    typedef TGmkFormPcnpc<GmkType(25)> FormPcnpc25;
    typedef TGmkFormPc<GmkType(26), TGmkFormPcnpc<GmkType(27)> > FormPc26;
    typedef TGmkFormPcnpc<GmkType(27)> FormPcnpc27;
    m_gmkLists[0] = new (fw::FrameworkMemory::getMem(5), nullptr, 0) GmkEnemyList(32);
    m_gmkLists[1] = new (fw::FrameworkMemory::getMem(5), nullptr, 0) GmkRoutedEnemyList(8);
    m_gmkLists[2] = new (fw::FrameworkMemory::getMem(5), nullptr, 0) GmkRoutedEnemyPointList(1);
    m_gmkLists[3] = new (fw::FrameworkMemory::getMem(5), nullptr, 0) GmkNpcList(0);
    m_gmkLists[4] = new (fw::FrameworkMemory::getMem(5), nullptr, 0) GmkRoutedNpcList(0);
    m_gmkLists[5] = new (fw::FrameworkMemory::getMem(5), nullptr, 0) GmkRoutePointList(1);
    m_gmkLists[6] = new (fw::FrameworkMemory::getMem(5), nullptr, 0) TGmkList<GmkMapObj, GmkMapObj::BdatInfo, 1330659661u, 3u, GmkMapObjGob>(8);
    m_gmkLists[7] = new (fw::FrameworkMemory::getMem(5), nullptr, 0) TGmkList<GmkRoutedMapObj, GmkMapObj::BdatInfo, 1330662738u, 7u, GmkRouteGob>(4);
    m_gmkLists[8] = new (fw::FrameworkMemory::getMem(5), nullptr, 0) GmkRoutePointList(1);
    m_gmkLists[9] = new (fw::FrameworkMemory::getMem(5), nullptr, 0) TGmkList<GmkTbox, GmkTbox::BdatInfo, 1481589332u, 6u, GmkTboxGob>(8);
    m_gmkLists[10] = new (fw::FrameworkMemory::getMem(5), nullptr, 0) TGmkList<GmkEvent, GmkEvent::BdatInfo, 1414420037u, 4u, GmkEventGob>(8);
    m_gmkLists[11] = new (fw::FrameworkMemory::getMem(5), nullptr, 0) TGmkList<GmkBattleLock, GmkBattleLock::BdatInfo, 1129075778u, 3u, GmkBattleLockGob>(8);
    m_gmkLists[12] = new (fw::FrameworkMemory::getMem(5), nullptr, 0) TGmkList<GmkFieldLock, GmkFieldLock::BdatInfo, 1129071686u, 2u, GmkFieldLockGob>(8);
    m_gmkLists[13] = new (fw::FrameworkMemory::getMem(5), nullptr, 0) TGmkList<GmkEffect, GmkEffect::BdatInfo, 1413695045u, 8u, GmkEffectGobCustom>(8);
    m_gmkLists[14] = new (fw::FrameworkMemory::getMem(5), nullptr, 0) TGmkList<GmkEffectLocator, GmkEffectLocator::BdatInfo, 1129072197u, 1u, GmkEffectLocatorGob>(1);
    m_gmkLists[15] = new (fw::FrameworkMemory::getMem(5), nullptr, 0) TGmkList<GmkSe, GmkSe::BdatInfo, 1162104403u, 2u, GmkSeGob>(8);
    m_gmkLists[16] = new (fw::FrameworkMemory::getMem(5), nullptr, 0) TGmkList<GmkSeLine, GmkSe::BdatInfo, 1313621331u, 2u, GmkSeLineGobCustom>(4);
    m_gmkLists[17] = new (fw::FrameworkMemory::getMem(5), nullptr, 0) TGmkList<GmkSeLinePoint, GmkSeLinePoint::BdatInfo, 1414548563u, 1u, GmkSeLinePointGobCustom>(1);
    m_gmkLists[18] = new (fw::FrameworkMemory::getMem(5), nullptr, 0) GmkMobList(8);
    m_gmkLists[19] = new (fw::FrameworkMemory::getMem(5), nullptr, 0) TGmkList<GmkRoutedMob, GmkMob::BdatInfo, 1112493394u, 6u, GmkRouteGob>(4);
    m_gmkLists[20] = new (fw::FrameworkMemory::getMem(5), nullptr, 0) GmkRoutePointList(1);
    m_gmkLists[21] = new (fw::FrameworkMemory::getMem(5), nullptr, 0) TGmkList<GmkLandmark, GmkLandmark::BdatInfo, 1263354956u, 2u, GmkLandmarkGob>(8);
    m_gmkLists[22] = new (fw::FrameworkMemory::getMem(5), nullptr, 0) TGmkList<GmkRoute, GmkRoute::BdatInfo, 1448236355u, 5u, GmkRouteGob>(1);
    m_gmkLists[23] = new (fw::FrameworkMemory::getMem(5), nullptr, 0) GmkRoutePointList(1);
    m_gmkLists[24] = new (fw::FrameworkMemory::getMem(5), nullptr, 0) TGmkFormPcList<FormPc24, TGmkList<FormPc24, FormPc24::BdatInfo, 1129337414u, 3u, GmkFormPcGob> >(1);
    m_gmkLists[25] = new (fw::FrameworkMemory::getMem(5), nullptr, 0) TGmkFormPcnpcList<FormPcnpc25, TGmkList<FormPcnpc25, FormPcnpc25::BdatInfo, 1347310150u, 2u, GmkFormPcnpcGob> >(1);
    m_gmkLists[26] = new (fw::FrameworkMemory::getMem(5), nullptr, 0) TGmkFormPcList<FormPc26, TGmkList<FormPc26, FormPc26::BdatInfo, 1129337414u, 3u, GmkFormPcGob> >(1);
    m_gmkLists[27] = new (fw::FrameworkMemory::getMem(5), nullptr, 0) TGmkFormPcnpcList<FormPcnpc27, TGmkList<FormPcnpc27, FormPcnpc27::BdatInfo, 1347310150u, 2u, GmkFormPcnpcGob> >(1);
    m_gmkLists[28] = new (fw::FrameworkMemory::getMem(5), nullptr, 0) GmkCollectionList(1);
    m_gmkLists[29] = new (fw::FrameworkMemory::getMem(5), nullptr, 0) TGmkList<GmkAreaBgm, GmkAreaBgm::BdatInfo, 1380009794u, 2u, GmkAreaBgmGob>(1);
    m_gmkLists[30] = new (fw::FrameworkMemory::getMem(5), nullptr, 0) TGmkList<GmkAreaWeather, GmkAreaWeather::BdatInfo, 1381259073u, 2u, GmkAreaWeatherGob>(1);
    m_gmkLists[31] = new (fw::FrameworkMemory::getMem(5), nullptr, 0) GmkSalvageList(1);
    m_gmkLists[32] = nullptr;
    m_gmkLists[33] = new (fw::FrameworkMemory::getMem(5), nullptr, 0) GmkMapGimmickList(1);
    m_gmkLists[34] = new (fw::FrameworkMemory::getMem(5), nullptr, 0) TGmkList<GmkPrecious, GmkPrecious::BdatInfo, 1396920912u, 2u, GmkPreciousGob>(1);
    m_gmkLists[35] = new (fw::FrameworkMemory::getMem(5), nullptr, 0) TGmkList<GmkGrave, GmkGrave::BdatInfo, 1447121479u, 4u, GmkGraveGob>(1);
    m_gmkLists[36] = new (fw::FrameworkMemory::getMem(5), nullptr, 0) TGmkList<GmkKizunaTalk, GmkKizunaTalk::BdatInfo, 1414421067u, 1u, GmkKizunaTalkGob>(1);
    m_gmkLists[37] = new (fw::FrameworkMemory::getMem(5), nullptr, 0) TGmkList<GmkJump, GmkJump::BdatInfo, 1347245386u, 3u, GmkJumpGobCustom>(1);
    m_gmkLists[38] = new (fw::FrameworkMemory::getMem(5), nullptr, 0) TGmkList<GmkWarp, GmkWarp::BdatInfo, 1347567959u, 1u, GmkWarpGobCustom>(1);
    m_gmkLists[39] = new (fw::FrameworkMemory::getMem(5), nullptr, 0) TGmkList<GmkSquadLeader, GmkSquadLeader::BdatInfo, 1145852243u, 2u, GmkSquadLeaderGobCustom>(1);
    m_gmkLists[40] = new (fw::FrameworkMemory::getMem(5), nullptr, 0) TGmkList<GmkSquadMember, GmkSquadMember::BdatInfo, 1112363347u, 1u, GmkSquadMemberGobCustom>(1);
    m_gmkLists[41] = new (fw::FrameworkMemory::getMem(5), nullptr, 0) TGmkList<GmkDoor, GmkDoor::BdatInfo, 1380929348u, 2u, GmkDoorGob>(1);
    m_gmkLists[42] = new (fw::FrameworkMemory::getMem(5), nullptr, 0) TGmkList<GmkElevator, GmkElevator::BdatInfo, 1414941765u, 2u, GmkElevatorGobCustom>(1);
    m_gmkLists[43] = new (fw::FrameworkMemory::getMem(5), nullptr, 0) TGmkList<GmkElevatorLocator, GmkElevatorLocator::BdatInfo, 1129073733u, 2u, GmkElevatorLocatorGob>(1);
    m_gmkLists[44] = new (fw::FrameworkMemory::getMem(5), nullptr, 0) TGmkList<GmkMapJump, GmkMapJump::BdatInfo, 1347047501u, 2u, GmkMapJumpGob>(1);
    m_gmkLists[45] = new (fw::FrameworkMemory::getMem(5), nullptr, 0) TGmkList<GmkFieldVolume, GmkFieldVolume::BdatInfo, 1296848454u, 2u, GmkFieldVolumeGob>(1);
    m_gmkLists[46] = new (fw::FrameworkMemory::getMem(5), nullptr, 0) TGmkList<GmkClimbing, GmkClimbing::BdatInfo, 1112362051u, 2u, GmkClimbingGob>(1);
    m_gmkLists[47] = new (fw::FrameworkMemory::getMem(5), nullptr, 0) TGmkList<GmkBlade, GmkBlade::BdatInfo, 1145130050u, 4u, GmkBladeGob>(1);
    m_gmkLists[48] = new (fw::FrameworkMemory::getMem(5), nullptr, 0) TGmkList<GmkDmgGimmick, GmkDmgGimmick::BdatInfo, 1296518468u, 1u, GmkDmgGimmickGobCustom>(1);
    m_gmkLists[49] = new (fw::FrameworkMemory::getMem(5), nullptr, 0) GmkDmgPhantomList(1);
    m_gmkLists[50] = new (fw::FrameworkMemory::getMem(5), nullptr, 0) GmkDmgEffectList(1);
    m_gmkLists[51] = new (fw::FrameworkMemory::getMem(5), nullptr, 0) GmkDmgSeList(1);
    m_gmkLists[52] = nullptr;
    m_gmkLists[53] = new (fw::FrameworkMemory::getMem(5), nullptr, 0) TGmkList<GmkTargetPoint, GmkTargetPoint::BdatInfo, 1414547284u, 1u, GmkTargetPointGob>(1);
    m_gmkLists[54] = new (fw::FrameworkMemory::getMem(5), nullptr, 0) TGmkList<GmkRoutedFootPrint, GmkRoutedFootPrint::BdatInfo, 1414547026u, 2u, GmkRoutedFootPrintGobCustom>(1);
    m_gmkLists[55] = new (fw::FrameworkMemory::getMem(5), nullptr, 0) GmkRoutedFootPrintPointList(1);
    m_gmkLists[56] = new (fw::FrameworkMemory::getMem(5), nullptr, 0) TGmkList<GmkAntiBladeArea, GmkAntiBladeArea::BdatInfo, 1095516737u, 2u, GmkAntiBladeAreaGob>(1);
    m_gmkLists[57] = new (fw::FrameworkMemory::getMem(5), nullptr, 0) GmkTutorialList(1);
    m_gmkLists[58] = nullptr;
    m_gmkLists[59] = nullptr;
    m_gmkLists[60] = new (fw::FrameworkMemory::getMem(5), nullptr, 0) GmkBattleChallengeRewardList(3);
    m_gmkLists[61] = new (fw::FrameworkMemory::getMem(5), nullptr, 0) GmkBattleChallengePortalList(1);
    m_gmkLists[62] = gf::GfGameManager::isGameTypeIra() ? 
        new (fw::FrameworkMemory::getMem(5), nullptr, 0) TGmkList<GmkCamp, GmkCamp::BdatInfo, 1347240259u, 4u, GmkCampGob>(1) : nullptr;
    m_gmkLists[63] = gf::GfGameManager::isGameTypeIra() ? 
        new (fw::FrameworkMemory::getMem(5), nullptr, 0) GmkSealedStoneList(1) : nullptr;
    m_gmkLists[64] = new (fw::FrameworkMemory::getMem(5), nullptr, 0) TGmkList<GmkMplusFieldGimmick, GmkMplusFieldGimmick::BdatInfo, 1195790413u, 1u, GmkMplusFieldGimmickGob>(10);
    m_gmkLists[65] = new (fw::FrameworkMemory::getMem(5), nullptr, 0) TGmkList<GmkMplusEscortGimmick, GmkMplusEscortGimmick::BdatInfo, 1397051469u, 1u, GmkMplusEscortGimmickGob>(1);
    m_gmkLists[66] = nullptr;
    m_gmkLists[67] = nullptr;
    for (int i = 0; i < GMK_LIST_NUM; ++i) {
        IGmkList* list = m_gmkLists[i];
        if (list == nullptr) {
            continue;
        }
        // the route and point lists of the routed kinds read their rows with their owners'
        if ((0x0010000100C00000ULL >> i) & 1) {
            continue;
        }
        const char* kindName = getGmkKindName(s_gmkKindNames, i);
        GmkManager* manager = GmkManager::sys();
        unsigned char* fp = manager->m_bdatFp;
        if (Bdat::getMember(fp, kindName) == nullptr) {
            continue;
        }
        const char* name = reinterpret_cast<const char*>(Bdat::getValCheck(fp, kindName, id, 7));
        if (name == nullptr || *name == '\0') {
            continue;
        }
        const char* bdatName;
        {
            GmkManager* manager = GmkManager::sys();
            mm::mtl::FixStr<256> column;
            column.format("%s_bdat", kindName);
            unsigned char* setFp = manager->m_bdatFp;
            bdatName = Bdat::getMember(setFp, column.m_str) != nullptr ? reinterpret_cast<const char*>(Bdat::getValCheck(setFp, column.m_str, id, 7)) : nullptr;
        }
        IGmkList::CreateInfo info;
        info.m_allocHandle = m_createInfo.m_allocHandle;
        info.m_param = this;
        info.m_path = "gmk/";
        info.m_path += name;
        info.m_path += ".lvb";
        if (bdatName != nullptr) {
            info.m_bdatName = bdatName;
        }
        info.m_pos = m_createInfo.m_pos;
        info.m_rotY = m_createInfo.m_rotY;
        list->create(info);
    }
}

void GmkSet::seqCreateMapBdat(float) {
    createGmkLists(m_createInfo.m_bdatId);
    m_seq = &GmkSet::seqUpdate;
}

void GmkSet::seqUpdate(float dt) {
    for (int i = 0; i < GMK_LIST_NUM; ++i) {
        if (m_gmkLists[i] != nullptr) {
            m_gmkLists[i]->update(dt);
        }
    }
}

void setDispByGmkType(GmkType type, bool disp) {
    GmkInstDispTraverserByBdatId f(0, disp);
    GmkManager::get()->traverseGmkInst(type, f);
}

void setDispByGmkTypeAndBdatId(GmkType type, int bdatId, bool disp) {
    GmkInstDispTraverserByBdatId f(bdatId, disp);
    GmkManager::get()->traverseGmkInst(type, f);
}

void setDispByGmkTypeAndGmkIdx(int gmkSetId, GmkType type, unsigned int idx, bool disp) {
    GmkSet* set = GmkManager::get()->findGmkSet(gmkSetId);
    if (set == nullptr) {
        return;
    }
    IGmkList* list = set->getGmkList(type);
    if (list == nullptr || idx >= list->getInstNum()) {
        return;
    }
    if (AGmkBase* inst = list->getInst(idx)) {
        fn_71006C5640(*inst, false, disp);
    }
}

unsigned char* AGmkBase::getBindedBdatFp() const { return m_list->getBindedBdatFp(); }

GmkGobEventListener::GmkGobEventListener() : m_refCount(0) { gf::GfObjManager::addListener(this, gf::IGfObjListener::OBJEVT(0)); }

GmkGobEventListener::~GmkGobEventListener() { gf::GfObjManager::removeListener(this); }
void GmkGobEventListener::listenerGfObj(gf::IGfObjListener::OBJEVT evt, gf::GF_OBJ_HANDLE* handle, unsigned int) {
    gf::GfObjAcc acc(handle);
    AGmkBase* gmk = static_cast<AGmkBase*>(acc.getUserData(gf::GfObjUserData(0)));
    if (gmk != nullptr) {
        gmk->onGobEvent(evt, handle);
    }
}

// ---- each kind's type (its TYPE constant)
gmk::GmkType GmkAreaBgm::getGmkType() const { return TYPE; }
GmkPrecious::GmkPrecious() {}
gmk::GmkType GmkPrecious::getGmkType() const { return TYPE; }
gmk::GmkType GmkSe::getGmkType() const { return TYPE; }
gmk::GmkType GmkSeLine::getGmkType() const { return TYPE; }
gmk::GmkType GmkEvent::getGmkType() const { return TYPE; }
GmkTutorial::GmkTutorial() : m_phantom(nullptr) {}
gmk::GmkType GmkTutorial::getGmkType() const { return gmk::GmkType(57); }
gmk::GmkType GmkTrigger::getGmkType() const { return gmk::GmkType(52); }
gmk::GmkType GmkEnemy::getGmkType() const { return TYPE; }

bool GmkEnemy::isValid() const { return AGmkBase::isValid() && m_insts.isValid(); }

gmk::GmkType GmkRoute::getGmkType() const { return TYPE; }
gmk::GmkType GmkRoutedEnemy::getGmkType() const { return TYPE; }

bool GmkRoutedEnemy::isValid() const { return GmkRoute::isValid() && m_insts.isValid(); }

gmk::GmkType GmkRoutePoint::getGmkType() const { return gmk::GmkType(23); }
gmk::GmkType GmkNpc::getGmkType() const { return TYPE; }
gmk::GmkType GmkRoutedNpc::getGmkType() const { return TYPE; }
GmkMapObj::GmkMapObj() {}
gmk::GmkType GmkMapObj::getGmkType() const { return TYPE; }
GmkRoutedMapObj::GmkRoutedMapObj() {}
gmk::GmkType GmkRoutedMapObj::getGmkType() const { return TYPE; }
GmkTbox::GmkTbox() {}
gmk::GmkType GmkTbox::getGmkType() const { return TYPE; }
gmk::GmkType GmkBattleLock::getGmkType() const { return TYPE; }
gmk::GmkType GmkFieldLock::getGmkType() const { return TYPE; }
gmk::GmkType GmkEffect::getGmkType() const { return TYPE; }
gmk::GmkType GmkMob::getGmkType() const { return gmk::GmkType(18); }
GmkRoutedMob::GmkRoutedMob() : m_navis(gf::getAllocator(gf::ALLOCATOR(0))) {}
gmk::GmkType GmkRoutedMob::getGmkType() const { return TYPE; }
GmkLandmark::GmkLandmark() : m_phantom(nullptr), m_isCondMatched(false), m_isInPhantom(false) {}
gmk::GmkType GmkLandmark::getGmkType() const { return TYPE; }
GmkCollection::GmkCollection() {}
gmk::GmkType GmkCollection::getGmkType() const { return gmk::GmkType(28); }
gmk::GmkType GmkAreaWeather::getGmkType() const { return TYPE; }
gmk::GmkType GmkSalvage::getGmkType() const { return gmk::GmkType(31); }
gmk::GmkType GmkSalvageLocator::getGmkType() const { return gmk::GmkType(32); }
GmkMapGimmick::GmkMapGimmick() {}
gmk::GmkType GmkMapGimmick::getGmkType() const { return gmk::GmkType(33); }
GmkGrave::GmkGrave() {}
gmk::GmkType GmkGrave::getGmkType() const { return TYPE; }
gmk::GmkType GmkKizunaTalk::getGmkType() const { return TYPE; }
GmkJump::GmkJump() {}
gmk::GmkType GmkJump::getGmkType() const { return TYPE; }
gmk::GmkType GmkWarp::getGmkType() const { return TYPE; }
gmk::GmkType GmkDoor::getGmkType() const { return TYPE; }
gmk::GmkType GmkElevator::getGmkType() const { return TYPE; }
gmk::GmkType GmkMapJump::getGmkType() const { return TYPE; }
gmk::GmkType GmkFieldVolume::getGmkType() const { return TYPE; }
gmk::GmkType GmkClimbing::getGmkType() const { return TYPE; }
gmk::GmkType GmkBlade::getGmkType() const { return TYPE; }
gmk::GmkType GmkDmgGimmick::getGmkType() const { return TYPE; }
gmk::GmkType GmkDmgPhantom::getGmkType() const { return gmk::GmkType(49); }
gmk::GmkType GmkDmgEffect::getGmkType() const { return gmk::GmkType(50); }
gmk::GmkType GmkDmgSe::getGmkType() const { return gmk::GmkType(51); }
GmkRoutedFootPrint::GmkRoutedFootPrint() {}
gmk::GmkType GmkRoutedFootPrint::getGmkType() const { return TYPE; }
gmk::GmkType GmkRoutedFootPrintPoint::getGmkType() const { return gmk::GmkType(55); }

GmkRoutedFootPrintPoint::GmkRoutedFootPrintPoint() {
    m_effectHandle = 0;
    m_dispFlag = 1;
    m_horizDistSq = 900.0f;
    m_vertDistSq = 100.0f;
}
gmk::GmkType GmkAntiBladeArea::getGmkType() const { return TYPE; }
gmk::GmkType GmkEffectLocator::getGmkType() const { return TYPE; }
gmk::GmkType GmkSeLinePoint::getGmkType() const { return TYPE; }
gmk::GmkType GmkSquadLeader::getGmkType() const { return TYPE; }
gmk::GmkType GmkSquadMember::getGmkType() const { return TYPE; }
gmk::GmkType GmkElevatorLocator::getGmkType() const { return TYPE; }
gmk::GmkType GmkTargetPoint::getGmkType() const { return TYPE; }
gmk::GmkType GmkRoutedEnemyPoint::getGmkType() const { return gmk::GmkType(2); }

// ---- constructors Switch 2 keeps out of line (its vector<T>::__append calls them per element)
GmkRoute::GmkRoute() : pad_48(nullptr) {}

GmkSeLine::GmkSeLine() : m_popCondMatched(false), m_played(false), m_seHandle(fw::SoundManager::kNoHandle), pad_60(0), pad_64() {}

GmkDmgGimmick::GmkDmgGimmick() {
    m_effect = nullptr;
    m_soundPack = nullptr;
    m_seq = nullptr;
    m_self = this;
}

GmkEffect::GmkEffect()
    : pad_48(0), m_seq(nullptr), m_resHandle(nullptr), m_hasCamAxis(0), m_effectHandle(0), pad_b0(1), pad_b1(0), pad_b2(0), pad_c0(0), pad_c1(0) {}

GmkSalvageLocator::GmkSalvageLocator()
    : m_seq(nullptr), m_isDropitemCreated(0), m_dropitemEmitter(nullptr), m_gob(reinterpret_cast<gf::GF_OBJ_HANDLE*>(-1)), m_isAccessed(false),
      m_salvage(nullptr), m_popWait(0.0f), m_popTimer(0.0f), m_disposeWait(0.0f), m_disposeTimer(0.0f), m_popRowId(-1), pad_ec(0),
      pad_f0(0), m_enemyDead(false), m_enemyHomeToPlayerAccess(false) {}

// ---- AGmkBase: its destructor is the key function (the table and its inline slots come out here)
AGmkBase::~AGmkBase() {
    m_list = nullptr;
    m_pos = nullptr;
    m_info = nullptr;
}
}  // namespace gmk

// instantiated for gmk::GmkSquad::seqInit, mm::mtl::Vector<mm::Vec3>::push_back
template void mm::mtl::Vector<mm::Vec3>::expand(unsigned long, unsigned long);

// instantiated for anm::Control::Control (not written yet), gmk::GmkSquad::seqInit
template void mm::mtl::Vector<float>::expand(unsigned long, unsigned long);

namespace gmk {

// valid while its route point list holds points
bool GmkRoute::isValid() const {
    bool valid = false;
    if (AGmkBase::isValid()) {
        IGmkList* list = getBindedRoutePointList();
        if (list != nullptr && list->getInstNum() != 0) {
            valid = true;
        }
    }
    return valid;
}

bool AGmkBase::isValid() const {
    return m_list != nullptr && m_createInfo.m_data != nullptr && m_createInfo.m_bdatInfo != nullptr;
}

void AGmkBase::dispose() {
    m_createInfo.m_version = 0;
    m_createInfo.m_data = nullptr;
    m_createInfo.m_bdatInfo = nullptr;
}

// drops what it had and keeps a copy of what it is created with
void AGmkBase::create(const CreateInfo& info) {
    dispose();
    m_createInfo = info;
}

// the original calls debugUpdateMmf here (its table's slot 10)
void AGmkBase::update(float) {
    debugUpdateMmf();
}

// asks isValid and drops the answer (the drawing itself is not in this build)
void AGmkBase::debugDraw() const {
    isValid();
}

// on event 3 the object's user data is cleared
void AGmkBase::onGobEvent(gf::IGfObjListener::OBJEVT evt, gf::GF_OBJ_HANDLE* handle) {
    if (evt == gf::IGfObjListener::OBJEVT(3) && handle != reinterpret_cast<gf::GF_OBJ_HANDLE*>(-1)) {
        gf::GfObjAcc acc(handle);
        if (acc.m_obj != nullptr) {
            acc.setUserData(gf::GfObjUserData(0), 0);
        }
    }
}

// m_pos points at the gimmick's Xform: its scale is the third vector
float AGmkBase::getYSnapRayLength() const {
    switch (m_info->m_shape) {
    case 1:
        return m_pos[2].y;
    case 2:
        return m_pos[2].x;
    case 3:
        return m_pos[2].y;
    case 4:
        return m_pos[2].x + m_pos[2].y;
    default:
        return 1.0f;
    }
}

// snaps a point of from (its y raised by half the ray length, from the gimmick's own y when useOwnY) onto the
// ground with the pop finders' line test
static inline bool getYSnapPosForPop(mm::Vec3& pos, const mm::Vec3& from, float length);

bool AGmkBase::getPositionAppliedYSnap(mm::Vec3& out, const mm::Vec3& from, bool useOwnY) const {
    float half = getYSnapRayLength() * 0.5f;
    mm::Vec3 start;
    start.x = from.x;
    start.y = half + (useOwnY ? m_pos : &from)->y;
    start.z = from.z;
    return getYSnapPosForPop(out, start, half + half);
}

void AGmkBase::unbindToGameObj(gf::GF_OBJ_HANDLE* handle) const {
    if (handle != reinterpret_cast<gf::GF_OBJ_HANDLE*>(-1)) {
        gf::GfObjAcc acc(handle);
        if (acc.m_obj != nullptr) {
            acc.setUserData(gf::GfObjUserData(0), 0);
        }
    }
}

// names the gimmick: its set's row, its kind and its index in its list
void GmkAcc::CreateInfo::validate(const AGmkBase& gmk) {
    IGmkList* list = gmk.m_list;
    m_bdatId = static_cast<const GmkSet*>(list->getCreateInfo().m_param)->m_createInfo.m_bdatId;
    m_type = gmk.getGmkType();
    unsigned int num = list->getInstNum();
    for (unsigned int i = 0; i < num; i++) {
        if (list->getInst(i) == &gmk) {
            m_indx = i;
        }
    }
}

GmkAcc::GmkAcc() : m_gmk(nullptr) {}

GmkAcc::GmkAcc(const CreateInfo& info) : m_gmk(nullptr) { create(info); }

void GmkAcc::create(const CreateInfo& info) {
    dispose();
    m_info = info;
    if (info.m_findNow != 0) {
        update();
    }
    GmkAccManager* manager = GmkAccManager::sys();
    if (isValid()) {
        manager->m_list1.push_back(this);
    } else {
        manager->m_list0.push_back(this);
    }
}

// the same, from a type and row
GmkAcc::GmkAcc(const CreateInfoByBdatId& info) : m_gmk(nullptr) { create(info); }

void GmkAcc::create(const CreateInfoByBdatId& info) {
    dispose();
    m_infoByBdatId = info;
    if (info.m_flag) {
        update();
    }
    GmkAccManager* manager = GmkAccManager::sys();
    if (isValid()) {
        manager->m_list1.push_back(this);
    } else {
        manager->m_list0.push_back(this);
    }
}

GmkAcc::GmkAcc(const GmkAcc& other) : m_gmk(nullptr) {
    if (other.m_info.isValid()) {
        create(other.m_info);
    } else if (other.m_infoByBdatId.isValid()) {
        create(other.m_infoByBdatId);
    }
}

void GmkAcc::dispose() {
    GmkAccManager* manager = GmkAccManager::sys();
    if (manager != nullptr) {
        manager->removeGmkAcc(this);
    }
    m_gmk = nullptr;
    m_infoByBdatId = CreateInfoByBdatId();
    m_info = CreateInfo();
}

bool GmkAcc::isValid() const {
    if (m_gmk != nullptr) {
        return m_gmk->isValid();
    }
    return false;
}

// finds the gimmick again: by its set's row, kind and index, else by its kind and BDAT row
void GmkAcc::update() {
    if (GmkAccManager::sys() == nullptr || isValid()) {
        return;
    }
    if (m_info.isValid()) {
        AGmkBase* gmk = nullptr;
        GmkType type = m_info.m_type;
        GmkManager* manager = GmkManager::sys();
        unsigned int idx = m_info.m_indx;
        GmkSet* set = manager->findGmkSet(m_info.m_bdatId);
        if (set != nullptr) {
            IGmkList* list = set->getGmkList(type);
            if (list != nullptr && list->getInstNum() > idx) {
                gmk = list->getInst(idx);
            }
        }
        m_gmk = gmk;
    } else if (m_infoByBdatId.isValid()) {
        m_gmk = GmkManager::sys()->findFirstGmkInstByBdatId(m_infoByBdatId.m_type, m_infoByBdatId.m_bdatId);
    }
}

// unlinks a named access from the list it is in (m_list1 while it reaches a valid gimmick)
void GmkAccManager::removeGmkAcc(GmkAcc* acc) {
    if (acc == nullptr) {
        return;
    }
    if (!acc->m_info.isValid() && !acc->m_infoByBdatId.isValid()) {
        return;
    }
    if (acc->isValid()) {
        m_list1.remove(acc);
    } else {
        m_list0.remove(acc);
    }
}

// the accesses it still holds lose their gimmick
GmkAccManager::~GmkAccManager() {
    for (::mm::mtl::IntrusiveList<GmkAcc>::iterator it = m_list1.begin(); it != m_list1.end(); ++it) {
        it->m_gmk = nullptr;
    }
    for (::mm::mtl::IntrusiveList<GmkAcc>::iterator it = m_list0.begin(); it != m_list0.end(); ++it) {
        it->m_gmk = nullptr;
    }
}

// the accesses that reach a valid gimmick again move to m_list1
void GmkAccManager::update() {
    for (::mm::mtl::IntrusiveList<GmkAcc>::iterator it = m_list0.begin(); it != m_list0.end();) {
        it->update();
        if (it->isValid()) {
            GmkAcc* acc = it.operator->();
            it = m_list0.erase(it);
            m_list1.push_back(*acc);
        } else {
            ++it;
        }
    }
}

// the accesses reaching a gimmick of that list lose it; the valid ones move to m_list0
void GmkAccManager::invalidateAccs(const IGmkList& list) {
    if (sys() == nullptr) {
        return;
    }
    for (::mm::mtl::IntrusiveList<GmkAcc>::iterator it = sys()->m_list0.begin(); it != sys()->m_list0.end(); ++it) {
        if (it->m_gmk != nullptr && it->m_gmk->m_list == &list) {
            it->m_gmk = nullptr;
        }
    }
    list.getGmkType();
    ::mm::mtl::IntrusiveList<GmkAcc>& accs = sys()->m_list1;
    for (::mm::mtl::IntrusiveList<GmkAcc>::iterator it = accs.begin(); it != accs.end();) {
        if (it->m_gmk->m_list == &list) {
            it->m_gmk = nullptr;
            GmkAcc* acc = it.operator->();
            it = accs.erase(it);
            sys()->m_list0.push_back(*acc);
        } else {
            ++it;
        }
    }
}

void disposeGobInst(gf::GF_OBJ_HANDLE* handle, float time) {
    gf::GfObjAcc acc(handle);
    if (acc.getObj() != nullptr && !acc.isDestroy() && !acc.testFlag(17)) {
        gf::SCOM_DESTROY_GAME_OBJ::create(handle, time, 0);
    }
}

bool GmkCamera::CreateInfo::validateTransform(gf::GF_OBJ_HANDLE* handle) {
    gf::GfObjAcc acc(handle);
    if (!acc.isValidTransform()) {
        return false;
    }
    const fw::Transform& transform = acc.getWorldTransformNoSync();
    const mm::Quat& q = transform.rotation;
    float x2 = q.x + q.x;
    float y2 = q.y + q.y;
    float z2 = q.z + q.z;
    float xx = q.x * x2;
    float xz = q.x * z2;
    float yy = q.y * y2;
    float wy = q.w * y2;
    float m20 = xz + wy;
    float m22 = 1.0f - (xx + yy);
    float rotY = atan2f(m20, m22);
    m_hasTransform = true;
    m_pos = transform.position;
    m_rotY = rotY;
    return true;
}

bool GmkCamera::CreateInfo::validateTransform(unsigned short lodId) {
    mm::Mat44 mtx;
    if (!gf::GfFieldLod::sys()->findTransform(mtx, lodId)) {
        return false;
    }
    mm::Vec3 pos = mtx.getTrans();
    float rotY = atan2f(mtx.m[2][0], mtx.m[2][2]);
    m_hasTransform = true;
    m_pos = pos;
    m_rotY = rotY;
    return true;
}

GmkCamera::GmkCamera(const CreateInfo* info) : m_camera(nullptr), m_seq(nullptr) {
    if (info != nullptr) {
        create(*info);
    }
}

void GmkCamera::create(const CreateInfo& info) {
    dispose();
    m_info = info;
    if (info.m_hasTransform) {
        m_camera = gf::GimmickCamera::create(info.m_name.m_str, info.m_pos, info.m_rotY);
    } else {
        m_camera = gf::GimmickCamera::create(info.m_name.m_str);
    }
    static_cast<gf::GimmickCamera*>(m_camera.get())->setAuto(info.m_isAuto);
    m_seq = &GmkCamera::seqWaitToLoaded;
    gf::GfGameManager::setStopMainMenuOpenForGimmick(true);
}

bool GmkCamera::isLoaded() const { return static_cast<gf::GimmickCamera*>(m_camera.get())->isLoaded(); }

bool GmkCamera::isEnd() const {
    if (m_camera.get() == nullptr) {
        return true;
    }
    return static_cast<gf::GimmickCamera*>(m_camera.get())->isPlayEnd();
}

// once the camera is loaded: an auto camera is pushed (after GfPlayFactory::createGmkCamera when m_usePlayFactory is set);
// then waits for its end
void GmkCamera::seqWaitToLoaded(float) {
    if (!isLoaded()) {
        return;
    }
    if (m_info.m_isAuto) {
        if (m_info.m_usePlayFactory && !gf::GfPlayFactory::createGmkCamera(m_camera)) {
            return;
        }
        fw::CameraManager::sys()->m_layers[0].push(m_camera, 0.0f);
        switch (m_info.m_attr) {
        case 1:
            setDispOfParty(false, false);
            break;
        case 2:
            setDispOfParty(false, true);
            break;
        }
    }
    m_seq = &GmkCamera::seqWaitToEnd;
}

void GmkCamera::update(float dt) {
    if (m_info.m_name.length() > 0 && m_seq) {
        (this->*m_seq)(dt);
    }
}

void GmkCamera::play() { m_seq = &GmkCamera::seqWaitToPlay; }

// pushes the camera (after GfPlayFactory::createGmkCamera when m_usePlayFactory is set) and plays it, then waits for its end
void GmkCamera::seqWaitToPlay(float) {
    if (m_info.m_usePlayFactory && !gf::GfPlayFactory::createGmkCamera(m_camera)) {
        return;
    }
    fw::CameraManager::sys()->m_layers[0].push(m_camera, 0.0f);
    static_cast<gf::GimmickCamera*>(m_camera.get())->play();
    switch (m_info.m_attr) {
    case 1:
        setDispOfParty(false, false);
        break;
    case 2:
        setDispOfParty(false, true);
        break;
    }
    m_seq = &GmkCamera::seqWaitToEnd;
}

// shows or hides the three members' drivers and blades; with the second argument set, not the object the player
// controls
void GmkCamera::setDispOfParty(bool disp, bool exceptMover) {
    gf::GF_OBJ_HANDLE* mover = gf::GfGameManager::getControlMover();
    for (unsigned int i = 0; i < 3; i++) {
        gf::GF_OBJ_HANDLE* driver = gf::GfGameParty::getHandleDriver(i, gf::PTPOS(0));
        if (exceptMover) {
            if (mover != driver) {
                gf::GfObjAcc acc(driver);
                acc.setDisp(gf::OBJDISP(0x10), disp);
            }
        } else {
            gf::GfObjAcc acc(driver);
            acc.setDisp(gf::OBJDISP(0x10), disp);
        }
        gf::GF_OBJ_HANDLE* blade = gf::GfGameParty::getHandleBlade(i, -1);
        if (exceptMover) {
            if (mover != blade) {
                gf::GfObjAcc acc(blade);
                acc.setDisp(gf::OBJDISP(0x10), disp);
            }
        } else {
            gf::GfObjAcc acc(blade);
            acc.setDisp(gf::OBJDISP(0x10), disp);
        }
    }
}

// once the camera has played: shows the party again (by m_attr), pops and releases the camera
void GmkCamera::seqWaitToEnd(float) {
    if (!static_cast<gf::GimmickCamera*>(m_camera.get())->isPlayEnd()) {
        return;
    }
    switch (m_info.m_attr) {
    case 1:
        setDispOfParty(true, false);
        break;
    case 2:
        setDispOfParty(true, true);
        break;
    }
    m_seq = nullptr;
    if (m_camera.get() != nullptr) {
        fw::CameraManager::sys()->m_layers[0].pop(m_camera, 0.0f);
        m_camera = nullptr;
    }
    gf::GfGameManager::setStopMainMenuOpenForGimmick(false);
}

// the entry's matrix: rotation then translation, scaled first unless noScale (AGmkBase::getMatrix calls it,
// TGmkList::createGmk inlines it)
mm::Mat44& Xform::toMatrix(mm::Mat44& mat, bool noScale) const {
    mm::Mat44 trans;
    trans.setTrans(m_pos);
    mm::Mat44 rot;
    rot.setRotXYZ(m_rot);
    if (noScale) {
        mat = rot * trans;
    } else {
        mm::Mat44 scale;
        scale.setScale(m_scale);
        mat = scale * rot * trans;
    }
    return mat;
}

// ---- kinds whose isValid/dispose/destructor are the base pattern
bool GmkTutorial::isValid() const { return m_list != nullptr && m_createInfo.m_data != nullptr; }
bool GmkTrigger::isValid() const { return m_list != nullptr && m_createInfo.m_data != nullptr; }
bool GmkRoutePoint::isValid() const { return m_list != nullptr && m_createInfo.m_data != nullptr; }
bool GmkBattleLock::isValid() const { return m_list != nullptr && m_createInfo.m_data != nullptr; }
bool GmkAreaWeather::isValid() const { return m_list != nullptr && m_createInfo.m_data != nullptr; }
bool GmkSalvageLocator::isValid() const { return m_list != nullptr && m_createInfo.m_data != nullptr; }
bool GmkFieldVolume::isValid() const { return m_list != nullptr && m_createInfo.m_data != nullptr; }
void GmkDmgPhantom::dispose() {
    m_phantom.dispose();
    AGmkBase::dispose();
}

// Switch 2 takes the allocator in the member's constructor; create only empties the vector before reserving
GmkDmgPhantomManager::GmkDmgPhantomManager() : m_targets(gf::getAllocator(gf::ALLOCATOR(0))), pad_38(false) {
    gf::GfObjManager::addListener(this, gf::IGfObjListener::OBJEVT(0));
    gf::GfEvent::addEventCallback(this);
    create();
}

void GmkDmgPhantomManager::create() {
    m_targets.clear();
    int capacity = gf::GfObjManager::getGfObjCapacity(5);
    m_targets.reserve(capacity > 0 ? static_cast<unsigned int>(capacity + 3) : 3u);
}

GmkDmgPhantomManager::~GmkDmgPhantomManager() {
    m_targets.clear();
    gf::GfEvent::removeEventCallback(this);
    gf::GfObjManager::removeListener(this);
}


bool GmkDmgPhantomManager::isGobInstInsideDmgPhantom(gf::GF_OBJ_HANDLE* handle) const {
    for (const GmkDmgPhantomTargetInfo* it = m_targets.begin(); it != m_targets.end(); ++it) {
        if (((it->m_gob != reinterpret_cast<gf::GF_OBJ_HANDLE*>(-1)) & (it->m_insideCount > 0)) && it->m_gob == handle) {
            return true;
        }
    }
    return false;
}

void GmkDmgPhantomManager::addTargetInfo(gf::GF_OBJ_HANDLE* handle) {
    for (const GmkDmgPhantomTargetInfo& info : m_targets) {
        if (info.m_gob == handle) {
            return;
        }
    }
    if (m_targets.size() != m_targets.capacity()) {
        m_targets.push_back(GmkDmgPhantomTargetInfo(handle));
    }
}

// whether an object of the given type is one the damage phantoms watch: the players standing alone, and enemies
// with the flag (inlined; the name is not the original's)
static bool isDmgPhantomTarget(gf::GF_OBJ_HANDLE* handle, unsigned int type) {
    gf::GfObjAcc acc(handle);
    if (type == 3 || type == 4) {
        unsigned int index = mm::mtl::PtrSingleton<gf::GfGamePlayerFormation>::sys()->findPlayer(handle);
        if (index == static_cast<unsigned int>(-1)) {
            return false;
        }
        return mm::mtl::PtrSingleton<gf::GfGamePlayerFormation>::sys()->m_players[index].m_standalone;
    }
    if (type != 5) {
        return false;
    }
    gf::DataParamAcc param(handle);
    const gf::SDataEnemy* enemy = param.getSDataEnemy();
    if (enemy == nullptr) {
        return false;
    }
    return enemy->m_fieldDamage;
}

void GmkDmgPhantomManager::listenerGfObj(gf::IGfObjListener::OBJEVT evt, gf::GF_OBJ_HANDLE* handle, unsigned int type) {
    if (!isDmgPhantomTarget(handle, type)) {
        return;
    }
    switch (evt) {
    case gf::IGfObjListener::OBJEVT(2):
        addTargetInfo(handle);
        break;
    case gf::IGfObjListener::OBJEVT(3):
        if (handle != reinterpret_cast<gf::GF_OBJ_HANDLE*>(-1)) {
            for (GmkDmgPhantomTargetInfo* it = m_targets.begin(); it != m_targets.end(); ++it) {
                if (it->m_gob == handle) {
                    m_targets.erase(it);
                    break;
                }
            }
        }
        break;
    }
}

void GmkDmgPhantomManager::gevPartyMover(gf::GF_OBJ_HANDLE* handle, bool mover) {
    int type = gf::GfObjUtil::getObjType(handle);
    if (type == 3 || type == 4) {
        if (mover) {
            if (gf::GfGameManager::isPartyMover(handle)) {
                addTargetInfo(handle);
            }
        } else if (handle != reinterpret_cast<gf::GF_OBJ_HANDLE*>(-1)) {
            for (GmkDmgPhantomTargetInfo* it = m_targets.begin(); it != m_targets.end(); ++it) {
                if (it->m_gob == handle) {
                    m_targets.erase(it);
                    break;
                }
            }
        }
    }
}

bool GmkDmgPhantom::isValid() const { return m_list != nullptr && m_createInfo.m_data != nullptr; }

// a gimmick shape's phantom shape (LvlbInfo::m_shape 2: sphere, 3: box, 4: capsule; 1 has none): lbl_71009C652C,
// read by the phantoms' and the locks' collision setups (the name is not the original's)
static const unsigned int sPhantomTypeByShape[] = {0, 0, 1, 3, 2};

// takes the gimmick's position, rotation and its scale halved as the sizes
void GmkPhantomSimple::CreateInfo::validateByAGmkBase(const AGmkBase& gmk) {
    unsigned int shape = gmk.m_info->m_shape;
    if (shape == 1) {
        // the result is not used
        gmk.m_list->getCreateInfo();
        return;
    }
    m_type = sPhantomTypeByShape[shape];
    m_pos = gmk.m_pos[0];
    m_rot = gmk.m_pos[1];
    switch (m_type) {
    case 1:
        m_size[0] = gmk.m_pos[2].x * 0.5f;
        if (m_size[0] < 0.0f) {
            m_size[0] = -m_size[0];
        }
        break;
    case 2:
        m_size[0] = gmk.m_pos[2].y;
        m_size[1] = gmk.m_pos[2].x * 0.5f;
        if (m_size[0] < 0.0f) {
            m_size[0] = -m_size[0];
        }
        if (m_size[1] < 0.0f) {
            m_size[1] = -m_size[1];
        }
        break;
    case 3:
        m_size[0] = gmk.m_pos[2].x * 0.5f;
        m_size[1] = gmk.m_pos[2].y * 0.5f;
        m_size[2] = gmk.m_pos[2].z * 0.5f;
        if (m_size[0] < 0.0f) {
            m_size[0] = -m_size[0];
        }
        if (m_size[1] < 0.0f) {
            m_size[1] = -m_size[1];
        }
        if (m_size[2] < 0.0f) {
            m_size[2] = -m_size[2];
        }
        break;
    }
}

GmkPhantomSimple::GmkPhantomSimple(const CreateInfo* info) : m_coliObject(nullptr) {
    if (info != nullptr) {
        create(*info);
    }
}

void GmkPhantomSimple::create(const CreateInfo& info) {
    dispose();
    m_info = info;
    fw::ColiPhantomInfo coliInfo;
    coliInfo.m_followType = fw::ColiType(0);
    coliInfo.pad_14 = 0x100000;
    switch (info.m_type) {
    case 1: {
        fw::ColiShapeSphere shape(info.m_size[0]);
        coliInfo.m_shape = &shape;
        m_coliObject = fw::ColiObject::createColiPhantom(coliInfo, mm::mtl::IntrusivePtr<fw::ReferenceFrame>());
        break;
    }
    case 2: {
        fw::ColiShapeCapsule shape(info.m_size[0], info.m_size[1]);
        coliInfo.m_shape = &shape;
        m_coliObject = fw::ColiObject::createColiPhantom(coliInfo, mm::mtl::IntrusivePtr<fw::ReferenceFrame>());
        break;
    }
    case 3: {
        fw::ColiShapeBox shape(mm::Vec3(info.m_size[0], info.m_size[1], info.m_size[2]));
        coliInfo.m_shape = &shape;
        m_coliObject = fw::ColiObject::createColiPhantom(coliInfo, mm::mtl::IntrusivePtr<fw::ReferenceFrame>());
        break;
    }
    }
    mm::Mat44 mat;
    mat.setRotXYZ(info.m_rot);
    mat.addTrans(info.m_pos);
    m_coliObject->setMatrix(mat);
}

GmkPhantom::GmkPhantom(const CreateInfo* info) {
    m_stateWord = 0;
    m_coliObject = nullptr;
    m_name = nullptr;
    if (info != nullptr) {
        create(*info);
    }
    GmkPhantomManager::get()->m_phantoms.push_back(*this);
}

void GmkPhantom::create(const CreateInfo& info) {
    dispose();
    m_info = info;
    fw::ColiPhantomInfo coliInfo;
    coliInfo.m_followType = fw::ColiType(0);
    coliInfo.m_userData = this;
    coliInfo.pad_14 = 0x100000;
    switch (info.m_type) {
    case 1: {
        fw::ColiShapeSphere shape(info.m_size[0]);
        coliInfo.m_shape = &shape;
        m_coliObject = fw::ColiObject::createColiPhantom(coliInfo, mm::mtl::IntrusivePtr<fw::ReferenceFrame>());
        break;
    }
    case 2: {
        fw::ColiShapeCapsule shape(info.m_size[0], info.m_size[1]);
        coliInfo.m_shape = &shape;
        m_coliObject = fw::ColiObject::createColiPhantom(coliInfo, mm::mtl::IntrusivePtr<fw::ReferenceFrame>());
        break;
    }
    case 3: {
        fw::ColiShapeBox shape(mm::Vec3(info.m_size[0], info.m_size[1], info.m_size[2]));
        coliInfo.m_shape = &shape;
        m_coliObject = fw::ColiObject::createColiPhantom(coliInfo, mm::mtl::IntrusivePtr<fw::ReferenceFrame>());
        break;
    }
    }
    mm::Mat44 mat;
    mat.setRotXYZ(info.m_rot);
    mat.addTrans(info.m_pos);
    m_coliObject->setMatrix(mat);
}
void GmkPhantom::create(const AGmkBase& gmk, IGmkPhantomEventListener* listener, bool flag) {
    CreateInfo info;
    unsigned int shape = gmk.m_info->m_shape;
    if (shape == 1) {
        // the result is not used
        gmk.m_list->getCreateInfo();
        return;
    }
    info.m_type = sPhantomTypeByShape[shape];
    info.m_pos = gmk.m_pos[0];
    info.m_rot = gmk.m_pos[1];
    switch (info.m_type) {
    case 1:
        info.m_size[0] = gmk.m_pos[2].x * 0.5f;
        if (info.m_size[0] < 0.0f) {
            info.m_size[0] = -info.m_size[0];
        }
        break;
    case 2:
        info.m_size[0] = gmk.m_pos[2].y;
        info.m_size[1] = gmk.m_pos[2].x * 0.5f;
        if (info.m_size[0] < 0.0f) {
            info.m_size[0] = -info.m_size[0];
        }
        if (info.m_size[1] < 0.0f) {
            info.m_size[1] = -info.m_size[1];
        }
        break;
    case 3:
        info.m_size[0] = gmk.m_pos[2].x * 0.5f;
        info.m_size[1] = gmk.m_pos[2].y * 0.5f;
        info.m_size[2] = gmk.m_pos[2].z * 0.5f;
        if (info.m_size[0] < 0.0f) {
            info.m_size[0] = -info.m_size[0];
        }
        if (info.m_size[1] < 0.0f) {
            info.m_size[1] = -info.m_size[1];
        }
        if (info.m_size[2] < 0.0f) {
            info.m_size[2] = -info.m_size[2];
        }
        break;
    }
    info.m_listener = listener;
    info.m_flag = flag;
    create(info);
    m_name = gmk.m_info->m_name;
}
bool GmkDmgEffect::isValid() const { return m_list != nullptr && m_createInfo.m_data != nullptr; }
bool GmkDmgSe::isValid() const { return m_list != nullptr && m_createInfo.m_data != nullptr; }
bool GmkRoutedFootPrintPoint::isValid() const { return m_list != nullptr && m_createInfo.m_data != nullptr; }
bool GmkEffectLocator::isValid() const { return m_list != nullptr && m_createInfo.m_data != nullptr; }
bool GmkSeLinePoint::isValid() const { return m_list != nullptr && m_createInfo.m_data != nullptr; }
bool GmkSquadLeader::isValid() const { return m_list != nullptr && m_createInfo.m_data != nullptr; }
bool GmkSquadMember::isValid() const { return m_list != nullptr && m_createInfo.m_data != nullptr; }
bool GmkElevatorLocator::isValid() const { return m_list != nullptr && m_createInfo.m_data != nullptr; }
bool GmkTargetPoint::isValid() const { return m_list != nullptr && m_createInfo.m_data != nullptr; }
void GmkRoute::dispose() { AGmkBase::dispose(); }
void GmkRoutePoint::dispose() { AGmkBase::dispose(); }
void GmkSquadLeader::dispose() { AGmkBase::dispose(); }
void GmkSquadMember::dispose() { AGmkBase::dispose(); }

// the colour is filled member by member (the original stores r alone, then g and b as one pair, then a)
void GmkRoutePoint::debugDraw() const {
    AGmkBase::debugDraw();
    if (isValid()) {
        mm::Col4 col;
        const mm::Col3& cyan = mm::Col3::cyan;
        col.r = cyan.r;
        col.g = cyan.g;
        col.b = cyan.b;
        col.a = 0.8f;
        const Data* data = getData();
        fw::debug::drawLine(data->m_pos + data->m_offsetAxis, data->m_pos - data->m_offsetAxis, col);
    }
}
// kinds whose create is the base one
void GmkRoute::create(const CreateInfo& info) { AGmkBase::create(info); }

GmkRouteNavi::CreateInfo::CreateInfo(const GmkRoute* route)
    : m_bdatId(-1), m_type(GMK_TYPE_NUM), m_routeIndx(0), m_offset(0.0f), m_arriveRadius(1.0f), m_arriveHeight(2.0f), pad_18(0x10),
      m_initResult(nullptr) {
    if (route != nullptr) {
        IGmkList* list = route->m_list;
        m_bdatId = static_cast<const GmkSet*>(list->getCreateInfo().m_param)->m_createInfo.m_bdatId;
        m_type = route->getGmkType();
        unsigned int num = list->getInstNum();
        for (unsigned int i = 0; i < num; i++) {
            if (list->getInst(i) == route) {
                m_routeIndx = i;
            }
        }
    }
}

bool GmkRouteNavi::CreateInfo::isValid() const {
    if (m_bdatId > 0) {
        switch (m_type) {
        case GmkType(1):
        case GmkType(4):
        case GmkType(7):
        case GmkType(19):
        case GmkType(22):
            return pad_18 != 0;
        default:
            break;
        }
    }
    return false;
}

GmkRouteNavi::GmkRouteNavi(const CreateInfo* info)
    : m_arriveRadius(1.0f), m_arriveHeight(2.0f), m_seq(nullptr), pad_80(false), m_targetPos(0.0f, 0.0f, 0.0f), m_nextPointIndx(0), m_reverse(false),
      pad_a8(0), pad_ac(0) {
    if (info != nullptr) {
        create(*info);
    }
}

// a quadratic curve through the corner at the point: from the radius (the route's m_cornerRadius, at most half of each side)
// before it to the radius after it
bool GmkRouteNavi::getPosDirOnCurve(mm::Vec3& pos, mm::Vec3& dir, unsigned int indx, float t) const {
    const GmkRoute* route = getRoute();
    if (route == nullptr) {
        return false;
    }
    int step = m_reverse ? -1 : 1;
    bool reverse = m_reverse;
    int prev = wrapPointIndx(indx - step, reverse);
    int next = wrapPointIndx(step + indx, reverse);
    const GmkRoutePoint* from = route->getRoutePoint(prev);
    const GmkRoutePoint* corner = route->getRoutePoint(indx);
    const GmkRoutePoint* to = route->getRoutePoint(next);
    if (from == nullptr || corner == nullptr || to == nullptr) {
        return false;
    }
    const GmkRoutePoint::Data* fromData = from->getData();
    const GmkRoutePoint::Data* cornerData = corner->getData();
    const GmkRoutePoint::Data* toData = to->getData();
    float offset = getPointOffset();
    mm::Vec3 a(offset * fromData->m_offsetAxis.x, offset * fromData->m_offsetAxis.y, offset * fromData->m_offsetAxis.z);
    a += fromData->m_pos;
    mm::Vec3 b(offset * cornerData->m_offsetAxis.x, offset * cornerData->m_offsetAxis.y, offset * cornerData->m_offsetAxis.z);
    b += cornerData->m_pos;
    mm::Vec3 c(offset * toData->m_offsetAxis.x, offset * toData->m_offsetAxis.y, offset * toData->m_offsetAxis.z);
    c += toData->m_pos;
    mm::Vec3 in = b - a;
    mm::Vec3 out = c - b;
    float inLen = in.length();
    float outLen = out.length();
    float radius = route->getData()->m_cornerRadius;
    float inRadius = radius < inLen * 0.5 ? radius : inLen * 0.5f;
    float outRadius = radius < outLen * 0.5 ? radius : outLen * 0.5f;
    mm::Vec3 begin = b - in * (inRadius / inLen);
    mm::Vec3 end = b + out * (outRadius / outLen);
    mm::Vec3 q0 = begin + (b - begin) * t;
    mm::Vec3 q1 = b + (end - b) * t;
    dir = q1 - q0;
    pos = q0 + dir * t;
    return true;
}

bool GmkRouteNavi::getPosDirOnLine(mm::Vec3& pos, mm::Vec3& dir, unsigned int indx, float t) const {
    const GmkRoute* route = getRoute();
    if (route == nullptr) {
        return false;
    }
    bool reverse = m_reverse;
    int prev = wrapPointIndx(indx - (m_reverse ? -1 : 1), reverse);
    const GmkRoutePoint* from = route->getRoutePoint(prev);
    const GmkRoutePoint* to = route->getRoutePoint(indx);
    if (from == nullptr || to == nullptr) {
        return false;
    }
    const GmkRoutePoint::Data* fromData = from->getData();
    const GmkRoutePoint::Data* toData = to->getData();
    float offset = getPointOffset();
    mm::Vec3 a(offset * fromData->m_offsetAxis.x + fromData->m_pos.x, offset * fromData->m_offsetAxis.y + fromData->m_pos.y,
               offset * fromData->m_offsetAxis.z + fromData->m_pos.z);
    mm::Vec3 b(offset * toData->m_offsetAxis.x + toData->m_pos.x, offset * toData->m_offsetAxis.y + toData->m_pos.y,
               offset * toData->m_offsetAxis.z + toData->m_pos.z);
    dir = b - a;
    pos = a + dir * t;
    return true;
}

void GmkRouteNavi::update(const UpdateInfo& info) {
    if (isValid() && m_seq) {
        (this->*m_seq)(info);
    }
}

void GmkRouteNavi::updateNextPos() {
    UpdateInfo info;
    info.m_pos.x = m_targetPos.x;
    info.m_pos.y = m_targetPos.y;
    info.m_pos.z = m_targetPos.z;
    update(info);
}

bool GmkRouteNavi::isArrived(const mm::Vec3& pos, const mm::Vec3& target) const {
    float dy = pos.y - target.y;
    if (m_arriveHeight < dy) {
        return false;
    }
    float dx = pos.x - target.x;
    float dz = pos.z - target.z;
    float distSq = dx * dx + dz * dz;
    float rSq = m_arriveRadius * m_arriveRadius;
    return !(rSq < distSq);
}

void GmkRouteNavi::updateNextPointIndx() {
    if (m_reverse) {
        m_nextPointIndx = wrapPointIndx(m_nextPointIndx - 1, m_reverse);
    } else {
        m_nextPointIndx = wrapPointIndx(m_nextPointIndx + 1, m_reverse);
    }
}

void GmkRouteNavi::create(const CreateInfo& info) {
    dispose();
    m_info = info;
    m_arriveRadius = info.m_arriveRadius;
    m_arriveHeight = info.m_arriveHeight;
    m_nextPointIndx = 1;
    pad_a8 = 0;
    {
        GmkAcc::CreateInfo accInfo;
        accInfo.m_bdatId = info.m_bdatId;
        accInfo.m_type = info.m_type;
        accInfo.m_indx = info.m_routeIndx;
        m_acc.create(accInfo);
    }
    if (isValid()) {
        unsigned int flags = getRoute()->getData()->m_flags;
        if ((flags & 6) == 6) {
            m_reverse = ml::mtRandf1() > 0.5f;
        } else if (flags & 2) {
            m_reverse = false;
        } else if (flags & 4) {
            m_reverse = true;
        }
    }
    if (info.m_initResult != nullptr) {
        initAtRandom(*info.m_initResult);
    } else {
        m_seq = &GmkRouteNavi::seqInit;
    }
}

void GmkRouteNavi::dispose() {
    pad_ac = 0;
    m_reverse = false;
    m_nextPointIndx = 0;
    pad_80 = false;
    m_info = CreateInfo();
}

unsigned int GmkRoute::getRoutePointNum() const { return getData()->m_pointEnd - getData()->m_pointBegin; }
bool GmkRoute::isClosed() const { return getData()->m_flags & 1; }

const GmkRoutePoint* GmkRoute::getRoutePoint(unsigned int index) const {
    const IGmkList* list = getBindedRoutePointList();
    if (list != nullptr) {
        unsigned int pointIdx = getData()->m_pointBegin + index;
        if (list->getInstNum() > pointIdx) {
            return static_cast<const GmkRoutePoint*>(list->getInst(pointIdx));
        }
    }
    return nullptr;
}

GmkRoutedEnemy::GmkRoutedEnemy() : m_navis(gf::getAllocator(gf::ALLOCATOR(0))) {}

bool GmkRoutedEnemy::isPopPointRouteEnd(const GmkRouteNavi& navi) const {
    if (navi.isValid()) {
        bool reverse = navi.m_reverse;
        const Data* data = getData();
        if (data->m_pointBegin == data->m_popPointIndx) {
            if (reverse && (data->m_flags & 8)) {
                return true;
            }
        } else if (!reverse && data->m_pointEnd - 1 == data->m_popPointIndx && (data->m_flags & 8)) {
            return true;
        }
    }
    return false;
}

bool GmkRoute::getRoutePointPos(mm::Vec3& pos, unsigned int index) const {
    const GmkRoutePoint* point = getRoutePoint(index);
    if (point != nullptr && point->isValid()) {
        pos = point->getData()->m_pos;
        return true;
    }
    return false;
}

void GmkRoute::debugDrawRoute(const mm::Col4& color) const {
    unsigned int num = getRoutePointNum();
    for (unsigned int i = 1; i < num; i++) {
        mm::Vec3 fromPos;
        if (getRoutePointPos(fromPos, i - 1)) {
            mm::Vec3 toPos;
            if (getRoutePointPos(toPos, i)) {
                fw::debug::drawLine(fromPos, toPos, color);
            }
        }
    }
    if (isClosed()) {
        mm::Vec3 fromPos;
        if (getRoutePointPos(fromPos, num - 1)) {
            mm::Vec3 toPos;
            if (getRoutePointPos(toPos, 0)) {
                fw::debug::drawLine(fromPos, toPos, color);
            }
        }
    }
}

void GmkRoute::debugDraw() const {
    AGmkBase::debugDraw();
    if (isValid()) {
        debugDrawRoute(mm::Col4::yellow);
    }
}

// a squad member other than the leader keeps its place in the squad; any other object takes the first free
// navigator
bool GmkRoutedEnemy::PopXformFinder::onPopGob(gf::GF_OBJ_HANDLE* handle) const {
    {
        gf::GfObjAcc acc(handle);
        if (gf::GfObj* obj = acc.getObj()) {
            if (gf::GfComBehaviorEnemy* behavior = obj->getComponent<gf::GfComBehaviorEnemy>(gf::GFCOM_SLOT_BEHAVIOR)) {
                const GmkSquadNavi& navi = behavior->m_field.m_squadNavi;
                if (navi.isInSquad() && navi.m_index != 0) {
                    return true;
                }
            }
        }
    }
    if (GmkRouteNavi* navi = m_gmk->findRouteNavi(reinterpret_cast<gf::GF_OBJ_HANDLE*>(-1))) {
        m_gmk->bindRouteNavi(handle, *navi);
        return true;
    }
    return false;
}

void GmkRoutedEnemy::bindRouteNavi(gf::GF_OBJ_HANDLE* handle, GmkRouteNavi& navi) {
    if (handle != reinterpret_cast<gf::GF_OBJ_HANDLE*>(-1)) {
        for (std::pair<gf::GF_OBJ_HANDLE*, GmkRouteNavi>* it = m_navis.begin(); it != m_navis.end(); ++it) {
            if (it->first == handle) {
                it->first = reinterpret_cast<gf::GF_OBJ_HANDLE*>(-1);
                it->second.dispose();
                break;
            }
        }
    }
    for (std::pair<gf::GF_OBJ_HANDLE*, GmkRouteNavi>* it = m_navis.begin(); it != m_navis.end(); ++it) {
        if (&it->second == &navi) {
            it->first = handle;
            return;
        }
    }
}

// with no row only disposes; else creates the route and the insts from the row's distances (the list's defaults
// where the row has none)
void GmkRoutedEnemy::create(const AGmkBase::CreateInfo& info) {
    if (info.m_bdatInfo == nullptr) {
        dispose();
        return;
    }
    GmkRoute::create(info);
    GmkEnemyInsts::CreateInfo createInfo;
    const GmkEnemy::BdatInfo* bdat = static_cast<const GmkEnemy::BdatInfo*>(info.m_bdatInfo);
    const GmkRoutedEnemyList* list = static_cast<const GmkRoutedEnemyList*>(m_list);
    createInfo.m_gmk = this;
    createInfo.m_bdat = list->getBindedBdatFp();
    createInfo.m_bdatId = m_createInfo.m_bdatId;
    createInfo.m_popHeight = bdat->m_dispH != 0 ? bdat->m_dispH : list->m_bdatInfo.m_dispH;
    createInfo.m_depopHeight = createInfo.m_popHeight + list->m_bdatInfo.m_releaseH;
    createInfo.m_popRange = bdat->m_dispR != 0 ? bdat->m_dispR : list->m_bdatInfo.m_dispR;
    createInfo.m_depopRange = createInfo.m_popRange + list->m_bdatInfo.m_releaseR;
    createInfo.m_repopTime = list->m_bdatInfo.m_repopTime * 60.0f;
    m_insts.create(createInfo);
}

// the insts pop and depop by the route position nearest to the player
void GmkRoutedEnemy::update(float dt) {
    AGmkBase::update(dt);
    if (isValid() && isPlayerExist()) {
        mm::Vec3 pos;
        if (getNearestPos(pos, getPlayerPos())) {
            GmkEnemyInsts::UpdateInfo updateInfo;
            PopXformFinder finder(this);
            updateInfo.m_dt = dt;
            updateInfo.m_pos = &pos;
            updateInfo.m_finder = &finder;
            if (m_insts.isValid()) {
                m_insts.updatePopDepopCond(updateInfo);
                if (m_insts.m_seq) {
                    (m_insts.*m_insts.m_seq)(updateInfo);
                }
            }
        }
    }
}

void GmkRoutedEnemy::createRouteNavis(unsigned int num) {
    if (m_navis.size() != 0) {
        m_navis.destroy();
    }
    m_navis.setAllocator(gf::getAllocator(gf::ALLOCATOR(0)));
    m_navis.reserve(num);
    m_navis.resize(num);
    if (m_navis.size() != 0) {
        for (std::pair<gf::GF_OBJ_HANDLE*, GmkRouteNavi>* it = m_navis.begin(); it != m_navis.end(); ++it) {
            it->first = reinterpret_cast<gf::GF_OBJ_HANDLE*>(-1);
        }
    }
}

// the route point list of each routed kind in the gimmick set that made its list (GmkSet::createGmkLists passes the
// set as the list's CreateInfo::m_param); kinds 5, 8 and 20 have no class in the headers yet
IGmkList* GmkRoutedEnemy::getBindedRoutePointList() const {
    return getSet()->m_gmkLists[GmkRoutedEnemyPoint::TYPE];
}

GmkRouteNavi* GmkRoutedEnemy::findRouteNavi(gf::GF_OBJ_HANDLE* handle) const {
    for (std::pair<gf::GF_OBJ_HANDLE*, GmkRouteNavi>* it = m_navis.begin(); it != m_navis.end(); ++it) {
        if (it->first == handle) {
            return &it->second;
        }
    }
    return nullptr;
}

void GmkRoutedEnemy::onEnemyDead(gf::GF_OBJ_HANDLE* handle) {
    if (handle != reinterpret_cast<gf::GF_OBJ_HANDLE*>(-1)) {
        for (std::pair<gf::GF_OBJ_HANDLE*, GmkRouteNavi>* it = m_navis.begin(); it != m_navis.end(); ++it) {
            if (it->first == handle) {
                it->first = reinterpret_cast<gf::GF_OBJ_HANDLE*>(-1);
                it->second.dispose();
                break;
            }
        }
    }
    m_insts.onEnemyDead(handle);
}

void GmkRoutedEnemy::onGobEvent(gf::IGfObjListener::OBJEVT evt, gf::GF_OBJ_HANDLE* handle) {
    AGmkBase::onGobEvent(evt, handle);
    if (evt == gf::IGfObjListener::OBJEVT(3)) {
        if (handle != reinterpret_cast<gf::GF_OBJ_HANDLE*>(-1)) {
            for (std::pair<gf::GF_OBJ_HANDLE*, GmkRouteNavi>* it = m_navis.begin(); it != m_navis.end(); ++it) {
                if (it->first == handle) {
                    it->first = reinterpret_cast<gf::GF_OBJ_HANDLE*>(-1);
                    break;
                }
            }
        }
        m_insts.m_popInfo.removeGobInst(handle, false);
        if (m_insts.m_popInfo.getGobInstNum() == 0) {
            m_insts.m_isPopCondMatched = 0;
        }
    }
}
gf::GF_OBJ_HANDLE* GmkNpc::getGobInst() const {
    if (m_npcIdInfo == nullptr) {
        return reinterpret_cast<gf::GF_OBJ_HANDLE*>(-1);
    }
    gf::GF_OBJ_HANDLE* handle = m_npcIdInfo->m_handle;
    const void* owner = nullptr;
    if (handle != reinterpret_cast<gf::GF_OBJ_HANDLE*>(-1)) {
        gf::GfObjAcc acc(handle);
        if (acc.m_obj != nullptr && !acc.isDestroy() && !acc.testFlag(0x11) && acc.getObj() != nullptr) {
            owner = acc.getUserData(gf::GfObjUserData(0));
        }
    }
    return this == owner ? handle : reinterpret_cast<gf::GF_OBJ_HANDLE*>(-1);
}

bool GmkNpc::isPopCondMatchedExceptDist() const {
    if (m_npcIdInfo == nullptr || m_npcIdInfo->m_gmk != static_cast<const AGmkNpc*>(this)) {
        return false;
    }
    return isPopCondMatched();
}

// the NPC ids setDispSpecified keeps hidden unless asked to show them (the name is not the original's)
static inline bool isDispSpecifiedHiddenNpc(unsigned short npcId) {
    switch (npcId) {
    case 0xd20:
    case 0xd21:
    case 0xd22:
    case 0xd23:
    case 0xd75:
    case 0xdf1:
    case 0xe3b:
    case 0xe3c:
    case 0xe3d:
    case 0xe3e:
    case 0xe3f:
    case 0xe40:
    case 0xe41:
        return true;
    }
    return false;
}

void GmkNpc::setDispSpecified(bool disp) const {
    if (!isValid()) {
        return;
    }
    unsigned char* fp = getBindedBdatFp();
    m_isDispSpecified = disp || !isDispSpecifiedHiddenNpc(Bdat::getValCheck(fp, "NpcID", getBindedBdatId(), 2));
    validateDisp();
}

bool GmkNpc::isPopCondMatched() const {
    if (isValid()) {
        const BdatInfo* info = getBdatInfo();
        if (gf::GfGameManager::isBattle() && info->m_battleReaction == 0) {
            return false;
        }
        return info->isPopCommonCondMatched(*this);
    }
    return false;
}

bool GmkNpc::isDepopCondMatched() const {
    if (isValid()) {
        return !getBdatInfo()->isPopCommonCondMatched(*this);
    }
    return false;
}

// whether the interest position lies within the row's Visible_XZ / Visible_Y distances of pos (the name is not the original's)
template <class T>
static inline bool isInsideVisibleDist(const mm::Vec3& pos, const T* info) {
    if (!isInterestPosExist()) {
        return false;
    }
    mm::Vec3 d = getInterestPos() - pos;
    float vSq = d.y * d.y;
    float hSq = d.x * d.x + d.z * d.z;
    if (info->m_visibleYSq < vSq) {
        return false;
    }
    return !(info->m_visibleXZSq < hSq);
}

// whether the interest position lies beyond the row's Invisible_XZ / Invisible_Y distances of pos (the name is not the original's)
template <class T>
static inline bool isOutsideInvisibleDist(const mm::Vec3& pos, const T* info) {
    if (!isInterestPosExist()) {
        return true;
    }
    mm::Vec3 d = getInterestPos() - pos;
    float vSq = d.y * d.y;
    float hSq = d.x * d.x + d.z * d.z;
    if (info->m_invisibleYSq < vSq) {
        return true;
    }
    return info->m_invisibleXZSq < hSq;
}

bool GmkNpc::isPopDistCondMatched() const {
    if (isValid()) {
        const GmkNpc::BdatInfo* info = static_cast<const GmkNpc::BdatInfo*>(m_createInfo.m_bdatInfo);
        return isInsideVisibleDist(*m_pos, info);
    }
    return false;
}

bool GmkNpc::isDepopDistCondMatched() const {
    if (isValid()) {
        const GmkNpc::BdatInfo* info = static_cast<const GmkNpc::BdatInfo*>(m_createInfo.m_bdatInfo);
        return isOutsideInvisibleDist(*m_pos, info);
    }
    return false;
}

// m_pos points at the gimmick's Xform: its position, then its rotation
bool GmkNpc::findPopPosRot(mm::Vec3& pos, mm::Vec3& rot) const {
    pos = m_pos[0];
    rot = m_pos[1];
    return true;
}

void GmkNpc::bindToGameObj(gf::GF_OBJ_HANDLE* handle) const {
    {
        gf::GfObjAcc acc(handle);
        acc.setUserData(gf::GfObjUserData(0), reinterpret_cast<unsigned long>(this));
    }
    gf::GfObjAcc acc(handle);
    gf::GfObj* obj = acc.getObj();
    if (obj != nullptr && !acc.isDestroy() && !acc.testFlag(0x11)) {
        if (gf::GfComBehaviorNpc* behavior = obj->getComponent<gf::GfComBehaviorNpc>(gf::GFCOM_SLOT_BEHAVIOR)) {
            behavior->validateBindedGmkInstInfo(true);
        }
    }
}

void GmkNpc::validateDisp() const {
    gf::GF_OBJ_HANDLE* handle = getGobInst();
    if (handle == reinterpret_cast<gf::GF_OBJ_HANDLE*>(-1)) {
        return;
    }
    bool disp = m_isDisp && m_isDispSpecified;
    if (disp) {
        // the original calls getGmkType here and drops its answer (as GmkRoutedNpc's)
        getGmkType();
    }
    gf::GfObjAcc acc(handle);
    if (acc.m_obj != nullptr) {
        acc.setDisp(gf::OBJDISP(8), disp);
    }
}

void GmkNpc::onGobEvent(gf::IGfObjListener::OBJEVT evt, gf::GF_OBJ_HANDLE* handle) {
    AGmkBase::onGobEvent(evt, handle);
    if (evt == gf::IGfObjListener::OBJEVT(3)) {
        unbindToGameObj(handle);
        GmkNpcIdInfo* info = m_npcIdInfo;
        if (info->m_handle == handle) {
            info->disposeGobInst();
        }
    }
}

gf::GF_OBJ_HANDLE* GmkRoutedNpc::getGobInst() const {
    if (m_npcIdInfo == nullptr) {
        return reinterpret_cast<gf::GF_OBJ_HANDLE*>(-1);
    }
    gf::GF_OBJ_HANDLE* handle = m_npcIdInfo->m_handle;
    const void* owner = nullptr;
    if (handle != reinterpret_cast<gf::GF_OBJ_HANDLE*>(-1)) {
        gf::GfObjAcc acc(handle);
        if (acc.m_obj != nullptr && !acc.isDestroy() && !acc.testFlag(0x11) && acc.getObj() != nullptr) {
            owner = acc.getUserData(gf::GfObjUserData(0));
        }
    }
    return this == owner ? handle : reinterpret_cast<gf::GF_OBJ_HANDLE*>(-1);
}

bool GmkRoutedNpc::isPopCondMatchedExceptDist() const {
    if (m_npcIdInfo == nullptr || m_npcIdInfo->m_gmk != static_cast<const AGmkNpc*>(this)) {
        return false;
    }
    return isPopCondMatched();
}

// a navi on its route at a random sideways offset, unless the gimmick set that made its list has m_flag set
void GmkRoutedNpc::create(const AGmkBase::CreateInfo& info) {
    GmkRoute::create(info);
    const GmkSet* set = getSet();
    if (set == nullptr || !set->m_createInfo.m_flag) {
        GmkRouteNavi::CreateInfo naviInfo(this);
        naviInfo.m_offset = ml::mtRandf1(-1.0f, 1.0f);
#line 84 "D:/Monolithsoft/BF2/prog/application/BF2\\gmk/gmk_npc/gmk_routed_npc_impl.h"
        m_navi = new (gf::getAllocator(gf::ALLOCATOR(0)), GF_NEW_FILE, GF_NEW_LINE, 8) GmkRouteNavi(&naviInfo);
    }
    m_popAtRandom = 1;
}

void GmkRoutedNpc::dispose() {
    if (m_navi != nullptr) {
        delete m_navi;
        m_navi = nullptr;
    }
    GmkRoute::dispose();
}

IGmkList* GmkRoutedNpc::getBindedRoutePointList() const {
    return getSet()->m_gmkLists[5];
}

bool GmkRoutedNpc::isPopCondMatched() const {
    if (isValid()) {
        return static_cast<const GmkNpc::BdatInfo*>(m_createInfo.m_bdatInfo)->isPopCommonCondMatched(*this);
    }
    return false;
}

bool GmkRoutedNpc::isDepopCondMatched() const {
    if (isValid()) {
        return !static_cast<const GmkNpc::BdatInfo*>(m_createInfo.m_bdatInfo)->isPopCommonCondMatched(*this);
    }
    return false;
}

bool GmkRoutedNpc::isPopDistCondMatched() const {
    if (isValid() && isPlayerExist()) {
        mm::Vec3 pos;
        if (getNearestPos(pos, getPlayerPos())) {
            const GmkNpc::BdatInfo* info = static_cast<const GmkNpc::BdatInfo*>(m_createInfo.m_bdatInfo);
            return isInsideVisibleDist(pos, info);
        }
    }
    return false;
}

bool GmkRoutedNpc::isDepopDistCondMatched() const {
    if (isValid() && isPlayerExist()) {
        mm::Vec3 pos;
        if (getNearestPos(pos, getPlayerPos())) {
            const GmkNpc::BdatInfo* info = static_cast<const GmkNpc::BdatInfo*>(m_createInfo.m_bdatInfo);
            return isOutsideInvisibleDist(pos, info);
        }
    }
    return false;
}

// a random point of the route (once after create or a destroyed game object), else where the last one was unbound;
// the rotation is the direction's yaw
bool GmkRoutedNpc::findPopPosRot(mm::Vec3& pos, mm::Vec3& rot) const {
    mm::Vec3 dir;
    if (m_popAtRandom == 1) {
        m_popAtRandom = 0;
        GmkRouteNavi::InitResult result;
        if (!m_navi->initAtRandom(result)) {
            return false;
        }
        pos = result.m_pos;
        result.m_dir.normalize();
        dir = result.m_dir;
    } else {
        pos = m_lastPos;
        dir = m_lastRot.rotate(mm::Vec3(0.0f, 0.0f, 1.0f));
    }
    rot.y = atan2f(dir.x, dir.z);
    rot.x = rot.z = 0.0f;
    return true;
}

void GmkRoutedNpc::debugDraw() const {
    if (isValid()) {
        bool matched = static_cast<const GmkNpc::BdatInfo*>(m_createInfo.m_bdatInfo)->isPopCommonCondMatched(*this);
        if (isValid()) {
            if (matched) {
                debugDrawRoute(mm::Col4(mm::Col4::yellow));
            } else {
                debugDrawRoute(mm::Col4(mm::Col4::gray));
            }
        }
    }
}

void GmkRoutedNpc::bindToGameObj(gf::GF_OBJ_HANDLE* handle) const {
    {
        gf::GfObjAcc acc(handle);
        acc.setUserData(gf::GfObjUserData(0), reinterpret_cast<unsigned long>(this));
    }
    gf::GfObjAcc acc(handle);
    if (gf::GfObj* obj = acc.getObj()) {
        if (gf::GfComBehaviorNpc* behavior = obj->getComponent<gf::GfComBehaviorNpc>(gf::GFCOM_SLOT_BEHAVIOR)) {
            behavior->validateBindedGmkInstInfo(true);
        }
    }
}

// keeps the game object's last world position and rotation, then clears its user data
void GmkRoutedNpc::unbindToGameObj(gf::GF_OBJ_HANDLE* handle) const {
    {
        gf::GfObjAcc acc(handle);
        if (acc.isValidTransform()) {
            fw::Transform transform = acc.getWorldTransformNoSync();
            m_lastPos = transform.position;
            m_lastRot = transform.rotation;
        }
    }
    if (handle != reinterpret_cast<gf::GF_OBJ_HANDLE*>(-1)) {
        gf::GfObjAcc acc(handle);
        if (acc.m_obj != nullptr) {
            acc.setUserData(gf::GfObjUserData(0), 0);
        }
    }
}

void GmkRoutedNpc::onGobEvent(gf::IGfObjListener::OBJEVT evt, gf::GF_OBJ_HANDLE* handle) {
    AGmkBase::onGobEvent(evt, handle);
    if (evt == gf::IGfObjListener::OBJEVT(3)) {
        unbindToGameObj(handle);
        m_popAtRandom = 1;
        GmkNpcIdInfo* info = m_npcIdInfo;
        if (info->m_handle == handle) {
            info->disposeGobInst();
        }
    }
}

void GmkRoutedNpc::validateDisp() const {
    gf::GF_OBJ_HANDLE* handle = getGobInst();
    if (handle == reinterpret_cast<gf::GF_OBJ_HANDLE*>(-1)) {
        return;
    }
    bool disp;
    if (m_isDisp) {
        // the original calls getGmkType here and drops its answer
        getGmkType();
        disp = true;
    } else {
        disp = false;
    }
    gf::GfObjAcc acc(handle);
    if (acc.m_obj != nullptr) {
        acc.setDisp(gf::OBJDISP(8), disp);
    }
}

void GmkRoutedNpcList::create(const IGmkList::CreateInfo& info) {
    TGmkList::create(info);
}
IGmkList* GmkRoutedMapObj::getBindedRoutePointList() const {
    return getSet()->m_gmkLists[8];
}
IGmkList* GmkRoutedMob::getBindedRoutePointList() const {
    return getSet()->m_gmkLists[20];
}

GmkRouteNavi* GmkRoutedMob::findRouteNavi(gf::GF_OBJ_HANDLE* handle) const {
    for (std::pair<gf::GF_OBJ_HANDLE*, GmkRouteNavi>* it = m_navis.begin(); it != m_navis.end(); ++it) {
        if (it->first == handle) {
            return &it->second;
        }
    }
    return nullptr;
}
IGmkList* GmkRoute::getBindedRoutePointList() const {
    return getSet()->m_gmkLists[GmkRoutePoint::TYPE];
}

GmkEvent::GmkEvent() : m_phantom(nullptr) {}
void GmkEvent::create(const CreateInfo& info) { AGmkBase::create(info); }
GmkBattleLock::GmkBattleLock() {}
GmkFieldLock::GmkFieldLock() {}
void GmkBattleLock::create(const CreateInfo& info) { AGmkBase::create(info); }
void GmkFieldLock::create(const CreateInfo& info) { AGmkBase::create(info); }

void GmkCollection::create(const CreateInfo& info) {
    AGmkBase::create(info);
    if (!isValid()) {
        dispose();
        return;
    }
    setTargetable(gf::GfGameManager::isMapjumpWithSaveData() ? !isWaitRepop() : true);
    Bdat::uVal popDist;
    popDist.ulong = Bdat::getValCheck(gf::GfDataBdat::getFP(gf::BDAT_FLD_wildcardData), 0, 1, 8);
    m_popDistSq = popDist.real * popDist.real;
}

void GmkCollection::dispose() {
    disposeIcon(false);
    if (m_gob != reinterpret_cast<gf::GF_OBJ_HANDLE*>(-1)) {
        gf::GfObjAcc acc(m_gob);
        if (acc.m_obj != nullptr) {
            acc.setUserData(gf::GfObjUserData(0), 0);
        }
        gf::GfObjUtil::destroy(m_gob);
        m_gob = reinterpret_cast<gf::GF_OBJ_HANDLE*>(-1);
    }
    AGmkBase::dispose();
}

void GmkCollection::update(float dt) {
    AGmkBase::update(dt);
    if (m_seq) {
        (this->*m_seq)(dt);
    }
}

// ---- kinds holding one effect or sound handle: the destructor is the key function (dispose inlined)
void GmkDmgEffect::dispose() {
    if (m_effectHandle != 0) {
        mm::mtl::PtrSingleton<fw::EffectManager>::sys()->remove(m_effectHandle);
        m_effectHandle = 0;
    }
    AGmkBase::dispose();
}

void GmkDmgSe::dispose() {
    if (m_seHandle != fw::SoundManager::kNoHandle) {
        mm::mtl::PtrSingleton<fw::SoundManager>::sys()->stopSe(m_seHandle, 0.0f);
        m_seHandle = fw::SoundManager::kNoHandle;
    }
    AGmkBase::dispose();
}

void GmkRoutedFootPrintPoint::dispose() {
    if (m_effectHandle != 0) {
        mm::mtl::PtrSingleton<fw::EffectManager>::sys()->dead(m_effectHandle);
        m_effectHandle = 0;
    }
    AGmkBase::dispose();
}

void GmkPrecious::create(const CreateInfo& info) {
    AGmkBase::create(info);
    Bdat::uVal popDist;
    popDist.ulong = Bdat::getValCheck(gf::GfDataBdat::getFP(gf::BDAT_FLD_wildcardData), 0, 0x22, 8);
    m_popDistSq = popDist.real * popDist.real;
}

// ---- debug draws and updates of the base form
void GmkEvent::debugDraw() const { AGmkBase::debugDraw(); }
void GmkBattleLock::debugDraw() const { AGmkBase::debugDraw(); }
void GmkFieldLock::debugDraw() const { AGmkBase::debugDraw(); }
void GmkEffect::debugDraw() const { AGmkBase::debugDraw(); }
void GmkMob::debugDraw() const { AGmkBase::debugDraw(); }
GmkMapJump::GmkMapJump() : m_phantom(nullptr) {}

void GmkMapJump::dispose() {
    m_phantom.dispose();
    AGmkBase::dispose();
}

void GmkMapJump::debugDraw() const { AGmkBase::debugDraw(); }

void GmkMapJump::update(float) {
    debugUpdateMmf();
    if (!isValid()) {
        return;
    }
    bool matched = getBdatInfo()->isPopCondMatched();
    if (m_isCondMatched != matched) {
        if (matched) {
            const GmkSet* set = getSet();
            if (set == nullptr || !set->m_createInfo.m_flag) {
                m_phantom.create(*this, nullptr, false);
            }
        } else {
            m_phantom.dispose();
        }
        m_isCondMatched = matched;
    }
    if (m_phantom.m_isInside) {
        beginEvent();
    } else if (m_jumpStarted) {
        m_jumpStarted = false;
    }
}

void GmkMapJump::beginEvent() {
    if (m_jumpStarted) {
        return;
    }
    if (!gf::GfGameManager::isMapjumpOK()) {
        return;
    }
    // Switch 2: no jump while the wave battle is active
    if (mm::mtl::PtrSingleton<gf::GfGameWaveBattle>::sys()->fn_710054D5E0()) {
        return;
    }
    m_jumpStarted = true;
    gf::GfMapjumpInfo info(getBdatInfo()->m_mapJumpId);
    info.m_flags = gf::GfMapjumpInfo::Flags();
    gf::GfPlayFactory::createMapjump(info);
}
void GmkGrave::BdatInfo::create(unsigned char* fp, int row, const AGmkBase& gmk) {
    m_enPopId = 0;
    m_windowArg = 0;
    m_enPopId = Bdat::getValCheck(fp, "en_popID", row, 2);
    unsigned char* mapFp = gf::GfDataBdat::getFP(gf::BDAT_FLD_maplist);
    if (mapFp != nullptr) {
        int mapId = gf::GfGameManager::getMapID();
        if (mapId >= Bdat::getIdTop(mapFp) && Bdat::getIdTop(mapFp) + Bdat::getIdCount(mapFp) > mapId) {
            unsigned char dispR = Bdat::getValCheck(mapFp, "ene_disp_r", mapId, 1);
            unsigned char dispH = Bdat::getValCheck(mapFp, "ene_disp_h", mapId, 1);
            m_eneDisp.m_horizontalSq = static_cast<float>(dispR) * static_cast<float>(dispR);
            m_eneDisp.m_verticalSq = static_cast<float>(dispH) * static_cast<float>(dispH);
            unsigned char releaseR = Bdat::getValCheck(mapFp, "ene_release_r", mapId, 1);
            unsigned char releaseH = Bdat::getValCheck(mapFp, "ene_release_h", mapId, 1);
            int rh = dispR + releaseR;
            int vh = dispH + releaseH;
            m_eneRelease.m_horizontalSq = static_cast<float>(rh) * static_cast<float>(rh);
            m_eneRelease.m_verticalSq = static_cast<float>(vh) * static_cast<float>(vh);
            const GmkSet* set = static_cast<const GmkSet*>(gmk.m_list->getCreateInfo().m_param);
            unsigned char* enemyFp;
            const IGmkList* list = set->m_gmkLists[GmkEnemy::TYPE];
            if (list == nullptr || (enemyFp = list->getBindedBdatFp()) == nullptr) {
                list = set->m_gmkLists[GmkRoutedEnemy::TYPE];
                if (list == nullptr) {
                    return;
                }
                enemyFp = list->getBindedBdatFp();
                if (enemyFp == nullptr) {
                    return;
                }
            }
            m_windowArg = Bdat::getValCheck(enemyFp, "ene1ID", m_enPopId, 2);
            return;
        }
    }
    m_windowArg = 0;
    m_enPopId = 0;
}

void GmkGrave::update(float dt) {
    AGmkBase::update(dt);
    if (!isValid()) {
        return;
    }
    const BdatInfo* info = getBdatInfo();
    if (!info->isEnable()) {
        return;
    }
    m_suppressed = gf::GfDataEnemy::getEnemySuppress(info->m_windowArg) != 0;
    validateTargetable();
    if (!isInterestPosExist()) {
        return;
    }
    if (canPopGobInst()) {
        createGobInst();
    } else if (canDepopGobInst()) {
        gf::GF_OBJ_HANDLE* gob = m_gob;
        if (gob != reinterpret_cast<gf::GF_OBJ_HANDLE*>(-1)) {
            gf::GfObjAcc acc(gob);
            if (acc.getObj() != nullptr && !acc.isDestroy() && !acc.testFlag(0x11)) {
                gf::SCOM_DESTROY_GAME_OBJ::create(gob, 1.0f, 0);
            }
        }
    }
}

// the gimmick as a T when it is one (its type asked before any null test; inline, the name is not the original's)
template <class T> static inline const T* asGmkOf(const AGmkBase* gmk) {
    return gmk->getGmkType() == T::TYPE ? static_cast<const T*>(gmk) : nullptr;
}

// whether an enemy gimmick is still popping for the grave: a force pop pending or objects out (inline; the name is
// not the original's)
template <class T> static inline bool isGravePopPending(const T* gmk) {
    if (gmk == nullptr) {
        return false;
    }
    if (gmk->m_insts.pad_141) {
        return true;
    }
    return gmk->m_insts.isValid() && gmk->getGobInstNum() != 0;
}

// the grave's object becomes targetable again once the enemy popped by reqPopEnemy is gone
void GmkGrave::validateTargetable() {
    if (m_gob == reinterpret_cast<gf::GF_OBJ_HANDLE*>(-1) || !pad_98) {
        return;
    }
    if (isGravePopPending(asGmkOf<GmkEnemy>(m_acc.m_gmk))) {
        return;
    }
    if (isGravePopPending(asGmkOf<GmkRoutedEnemy>(m_acc.m_gmk))) {
        return;
    }
    pad_98 = false;
    fn_7100682930(m_gob, true);
}

bool GmkGrave::canPopGobInst() const {
    if (m_gob == reinterpret_cast<gf::GF_OBJ_HANDLE*>(-1) && m_suppressed &&
        getBdatInfo()->m_eneDisp.isMatch(*m_pos)) {
        return true;
    }
    return false;
}

void GmkGrave::debugDraw() const {
    AGmkBase::debugDraw();
    isValid();
}

void GmkGrave::createGobInst() {
    const GmkSet* set = getSet();
    if (set != nullptr && set->m_createInfo.m_flag) {
        return;
    }
    if (m_gob != reinterpret_cast<gf::GF_OBJ_HANDLE*>(-1)) {
        gf::GfObjAcc acc(m_gob);
        if (acc.m_obj != nullptr) {
            acc.setUserData(gf::GfObjUserData(0), 0);
        }
        gf::GfObjUtil::destroy(m_gob);
        m_gob = reinterpret_cast<gf::GF_OBJ_HANDLE*>(-1);
    }
    {
        CBdatWrapper bdat(m_list->getBindedBdatFp());
        m_gob = gf::GfObjFactory::createGmkMapObj(bdat, m_createInfo.m_bdatId);
        setGobUserData(m_gob, this);
        fn_7100682930(m_gob, true);
        {
            gf::GF_OBJ_HANDLE* handle = m_gob;
            // the original calls getGmkType here and drops its answer
            getGmkType();
            gf::GfObjAcc acc(handle);
            if (acc.m_obj != nullptr) {
                acc.setDisp(gf::OBJDISP(8), true);
            }
        }
    }
    gf::GfObjSetupGimmick* setup = getSetupOf<gf::GfObjSetupGimmick>(gf::GfObjManager::getObjInfo(m_gob), 8);
    const mm::Vec3* xform = m_pos;
    setup->m_initialPos = xform[0];
    setup->m_initialRot = xform[1];
    // the first byte of the gimmick's data: its scale in tenths
    setup->setInitialScale(m_createInfo.m_data[0] * 0.1f);
}

bool GmkGrave::canDepopGobInst() const {
    if (m_gob == reinterpret_cast<gf::GF_OBJ_HANDLE*>(-1)) {
        return false;
    }
    if (m_suppressed != 1) {
        return true;
    }
    return !getBdatInfo()->m_eneRelease.isMatch(*m_pos);
}

void GmkDmgEffect::update(float dt) { AGmkBase::update(dt); }

int IGmkList::debugGetDocId() const { return 0; }

bool isInterestPosExist() {
    GmkManager* manager = GmkManager::sys();
    if (manager != nullptr && manager->m_interestMode != 1) {
        if (manager->m_interestMode == 0) {
            return isPlayerExist();
        }
        return false;
    }
    ml::Scn* scn = ml::Scn::sys();
    if (scn == nullptr) {
        return false;
    }
    return scn->getCam(-1) != nullptr;
}

bool isPlayerExist() { return gf::GfGameManager::getControlMoverForGimmick() != reinterpret_cast<gf::GF_OBJ_HANDLE*>(-1); }

const mm::Vec3& getInterestPos() {
    GmkManager* manager = GmkManager::sys();
    if (manager != nullptr && manager->m_interestMode != 1) {
        if (manager->m_interestMode == 0) {
            return getPlayerPos();
        }
        return mm::Vec3::zero;
    }
    return ml::Scn::sys()->getCam(-1)->m_info.m_render->m_value.m_transform.m_posGbl;
}

const mm::Vec3& getPlayerPos() {
    if (gf::GfGameManager::fn_7100305E50()) {
        gf::GfObj* obj = gf::GfObjUtil::getObj(gf::GfGameManager::getControlMoverForGimmick());
        gf::GfComTransform* transform = obj->getComponent<gf::GfComTransform>(gf::GFCOM_SLOT_TRANSFORM);
        if (transform == nullptr) {
            return mm::Vec3::zero;
        }
        return transform->getPosition();
    }
    if (gf::GfGameManager::isGameTypeIra()) {
        return gf::GfGameManager::getControlMoverPosition();
    }
    gf::GfObj* obj = gf::GfObjUtil::getObj(gf::GfGameManager::getControlMoverForGimmick());
    return obj->getComponent<gf::GfComTransform>(gf::GFCOM_SLOT_TRANSFORM)->getPosition();
}

// the icon row of a quest target icon type (BDAT 0x7B member 1, rows 15..19), -1 for the others
int getBdatIdOfQuestTargetIcon(unsigned int iconType) {
    unsigned char* fp = gf::GfDataBdat::getFP(gf::BDAT_FLD_wildcardData);
    switch (iconType) {
    // case 6 first: the lookup table's hole for 5 holds the first case's row, and the original's holds 0x13
    case 6:
        return (unsigned short)Bdat::getValCheck(fp, 1, 0x13, 2);
    case 1:
        return (unsigned short)Bdat::getValCheck(fp, 1, 0xf, 2);
    case 2:
        return (unsigned short)Bdat::getValCheck(fp, 1, 0x10, 2);
    case 3:
        return (unsigned short)Bdat::getValCheck(fp, 1, 0x11, 2);
    case 4:
        return (unsigned short)Bdat::getValCheck(fp, 1, 0x12, 2);
    default:
        return -1;
    }
}

AGmkBase* getBindedGmkInst(gf::GF_OBJ_HANDLE* handle) {
    if (handle == reinterpret_cast<gf::GF_OBJ_HANDLE*>(-1)) {
        return nullptr;
    }
    gf::GfObjAcc acc(handle);
    if (acc.m_obj == nullptr || acc.isDestroy() || acc.testFlag(0x11) || acc.getObj() == nullptr) {
        return nullptr;
    }
    return reinterpret_cast<AGmkBase*>(acc.getUserData(gf::GfObjUserData(0)));
}

bool isNaviMeshExist(const mm::Vec3& pos) {
    mm::Vec3 out;
    return fw::NaviUtil::testNaviColi(out, pos, 2.0f, 2.0f);
}

const char* debugGetGmkBdatRowName(const AGmkBase&) { return "(null)"; }
const char* debugGetGmkBdatSheetName(const AGmkBase&) { return "(null)"; }

void applyLodFade(unsigned short lodId, bool flag) {
    if (const gf::GfFieldLod::BdatInfo* lodInfo = mm::mtl::PtrSingleton<gf::GfFieldLod>::get()->findBdatInfo(lodId)) {
        if (lodInfo->m_fadeInTime > 0.0f) {
            mm::mtl::PtrSingleton<gf::GfFieldLod>::get()->setFade(lodId, true, flag);
        } else if (lodInfo->m_fadeOutTime > 0.0f) {
            mm::mtl::PtrSingleton<gf::GfFieldLod>::get()->setFade(lodId, false, flag);
        }
    }
}

// whether the gimmick's npc motion blinks: its bdat row's "Mot" (u16) names a FLD_NpcMobMotionId row whose
// "notEyeBlink" flag is clear; false without a bound table or motion
bool hasEyeBlink(const AGmkBase& gmk) {
    unsigned char* fp = gmk.getBindedBdatFp();
    if (fp == nullptr) {
        return false;
    }
    unsigned short mot = Bdat::getValCheckU16(fp, "Mot", gmk.m_createInfo.m_bdatId);
    if (mot == 0) {
        return false;
    }
    return Bdat::getFlagVal(Bdat::getFP("FLD_NpcMobMotionId"), "flag", mot, "notEyeBlink") == 0;
}

int GmkTbox::getProgress() const { return gf::GfGameFlag::getLocal(2, m_createInfo.m_bdatId + 31765); }

int getBindedFsId(const AGmkBase& gmk) {
    switch (gmk.getGmkType()) {
    case GmkTbox::TYPE: {
        const GmkTbox& tbox = static_cast<const GmkTbox&>(gmk);
        const char* column = "FSID";
        if (tbox.getBdatInfo()->m_dig && tbox.getProgress() == 0) {
            column = "FSID2";
        }
        return Bdat::getValCheck(gmk.getBindedBdatFp(), column, gmk.m_createInfo.m_bdatId, 2);
    }
    case GmkMapGimmick::TYPE:
    case GmkJump::TYPE:
    case GmkWarp::TYPE:
    case GmkType(0x40):
        return Bdat::getValCheck(gmk.getBindedBdatFp(), "FSID", gmk.m_createInfo.m_bdatId, 2);
    default:
        return 0;
    }
}

bool canPopSquadMember(gf::GF_OBJ_HANDLE* handle) {
    if (gf::GfGameUtil::isGameObjWait(handle)) {
        return false;
    }
    gf::GfObjAcc acc(handle);
    if (!acc.isValidTransform() || acc.isDestroy() || acc.testFlag(0x11)) {
        return false;
    }
    gf::GfObj* obj = acc.getObj();
    if (obj == nullptr) {
        return false;
    }
    const gf::GfComBehaviorEnemy* behavior = obj->getComponent<gf::GfComBehaviorEnemy>(gf::GFCOM_SLOT_BEHAVIOR);
    if (behavior == nullptr) {
        return false;
    }
    return behavior->getStateId() != 13;
}

void GmkTbox::debugDraw() const {
    AGmkBase::debugDraw();
    isValid();
}

bool GmkMapObj::BdatInfo::isPopCondMatched(const mm::Vec3& pos) const {
    if (!isInsideVisibleDist(pos, this)) {
        return false;
    }
    if (m_condition != 0 && !gf::GfGameCond::isGameCond(m_condition)) {
        return false;
    }
    if (gf::GfGameManager::fn_7100305E50() && m_missionId != 0 && GmkMplus::sm_targetGmkBdatId != m_missionId) {
        return false;
    }
    return true;
}

bool GmkMapObj::BdatInfo::isDepopCondMatched(const mm::Vec3& pos) const {
    if (isOutsideInvisibleDist(pos, this)) {
        return true;
    }
    if (m_condition != 0 && !gf::GfGameCond::isGameCond(m_condition)) {
        return true;
    }
    return false;
}

void GmkMapObj::reqDisposeGob(float wait, unsigned int arg) const {
    m_disposeWait = wait;
    m_disposeArg = arg;
}

// the two effects of its row's "FootEffect": the name as given, then with its last character counted up by one
void GmkRoutedFootPrint::create(const CreateInfo& info) {
    AGmkBase::create(info);
    if (info.m_bdatInfo == nullptr) {
        dispose();
        return;
    }
    const BdatInfo* bdat = static_cast<const BdatInfo*>(m_createInfo.m_bdatInfo);
    if (bdat->m_footEffect != nullptr && *bdat->m_footEffect != '\0') {
        fw::EffectPack* pack = gf::GfFieldManager::getEffectPack();
        if (pack != nullptr) {
            mm::mtl::FixStr<32> name(bdat->m_footEffect);
            m_footEffectRes = mm::mtl::PtrSingleton<fw::EffectManager>::sys()->search(name.m_str, pack);
            name.m_str[name.length() - 1]++;
            m_footEffectRes2 = mm::mtl::PtrSingleton<fw::EffectManager>::sys()->search(name.m_str, pack);
        }
    }
}

// its effect made while the player (or camera) is near its place (the data's position: within pad_4c squared
// vertically and pad_48 squared across), killed once away
void GmkRoutedFootPrintPoint::updateConcrete(void* effect, float) {
    debugUpdateMmf();
    if (!isValid()) {
        return;
    }
    const mm::Vec3& pos = *reinterpret_cast<const mm::Vec3*>(m_createInfo.m_data);
    bool created = m_effectHandle != 0;
    bool inside = false;
    if (isInterestPosExist()) {
        mm::Vec3 d = getInterestPos() - pos;
        float vSq = d.y * d.y;
        float hSq = d.x * d.x + d.z * d.z;
        if (!(m_vertDistSq < vSq)) {
            inside = !(m_horizDistSq < hSq);
        }
    }
    if (created) {
        if (!inside && m_effectHandle != 0) {
            mm::mtl::PtrSingleton<fw::EffectManager>::sys()->dead(m_effectHandle);
            m_effectHandle = 0;
        }
        return;
    }
    if (!inside) {
        return;
    }
    const GmkSet* set = getSet();
    if (set != nullptr && set->m_createInfo.m_flag) {
        return;
    }
    if (m_effectHandle != 0) {
        mm::mtl::PtrSingleton<fw::EffectManager>::sys()->dead(m_effectHandle);
        m_effectHandle = 0;
    }
    m_effectHandle = mm::mtl::PtrSingleton<fw::EffectManager>::sys()->create(effect, true);
    mm::mtl::PtrSingleton<fw::EffectManager>::sys()->setCategory(m_effectHandle, fw::EF_CATEGORY(1));
    applyEffectParam(false);
}

void GmkRoutedFootPrint::dispose() {
    AGmkBase::dispose();
    m_footEffectRes = nullptr;
    m_footEffectRes2 = nullptr;
}

void GmkRoutedFootPrint::debugDraw() const {
    AGmkBase::debugDraw();
    if (isValid()) {
        debugDrawRoute(mm::Col4::yellow);
    }
}

namespace {
// the footprint's index-th point, none when the point list has no such element (an inferred helper; the name is not
// the original's)
static inline const GmkRoutedFootPrintPoint* getFootPrintPoint(const GmkRoutedFootPrint* footPrint, unsigned int index) {
    const GmkSet* set = static_cast<const GmkSet*>(footPrint->m_list->getCreateInfo().m_param);
    GmkRoutedFootPrintPointList* points =
        static_cast<GmkRoutedFootPrintPointList*>(set->m_gmkLists[GmkRoutedFootPrintPoint::TYPE]);
    if (points == nullptr) {
        return nullptr;
    }
    unsigned int pointIndex = footPrint->getData()->m_pointBegin + index;
    if (points->getInstNum() <= pointIndex) {
        return nullptr;
    }
    return &points->m_gmks[pointIndex];
}

// the index-th point's position when that point is valid (an inferred helper like GmkRoute::getRoutePointPos; the
// name is not the original's)
static inline bool getFootPrintPointPos(const GmkRoutedFootPrint* footPrint, mm::Vec3& pos, unsigned int index) {
    const GmkRoutedFootPrintPoint* point = getFootPrintPoint(footPrint, index);
    if (point != nullptr && point->isValid()) {
        const mm::Vec3NA& pointPos = point->getData()->m_pos;
        pos.x = pointPos.x;
        pos.y = pointPos.y;
        pos.z = pointPos.z;
        return true;
    }
    return false;
}
}

// a line between each two neighbouring points that are valid
void GmkRoutedFootPrint::debugDrawRoute(const mm::Col4& color) const {
    const Data* data = getData();
    unsigned int num = data->m_pointEnd - data->m_pointBegin;
    for (unsigned int i = 1; i < num; i++) {
        mm::Vec3 fromPos;
        if (getFootPrintPointPos(this, fromPos, i - 1)) {
            mm::Vec3 toPos;
            if (getFootPrintPointPos(this, toPos, i)) {
                fw::debug::drawLine(fromPos, toPos, color);
            }
        }
    }
}

unsigned int GmkTutorial::getGameFlagId() const { return m_createInfo.m_bdatId + 54162; }

bool GmkLandmark::isFound() const { return gf::GfGameFlag::getLocal(1, m_createInfo.m_bdatId + 51161) != 0; }

void GmkJump::reqDeadIcon() {
    if (!pad_78) {
        pad_78 = true;
        if (m_effectHandle != 0) {
            mm::mtl::PtrSingleton<fw::EffectManager>::sys()->dead(m_effectHandle);
            m_effectHandle = 0;
        }
    }
}

void GmkJump::reqRecreateIcon() {
    if (pad_78) {
        pad_78 = false;
        if (m_effectHandle == 0) {
            createIcon();
        }
    }
}

GmkSalvage::RaffleResult::RaffleResult() {
    m_dropIds[0] = -1;
    m_dropIds[1] = -1;
    m_dropIds[2] = -1;
    m_tboxIds[0] = -1;
    m_tboxIds[1] = -1;
    m_tboxIds[2] = -1;
    m_enemyIds[0] = -1;
    m_enemyIds[1] = -1;
    m_enemyIds[2] = -1;
}

GmkSalvage::GmkSalvage()
    : m_seq(nullptr), m_gob(reinterpret_cast<gf::GF_OBJ_HANDLE*>(-1)), m_popDistSq(0.0f), pad_64(0.0f),
      m_eventLocator(nullptr), pad_d0(false), pad_d1(false), m_isDisp(true), m_isTboxDepopPending(false) {}

const TGmkFormPc<GmkType(24), TGmkFormPcnpc<GmkType(25)> >* GmkSalvage::getGmkFormPc() const {
    typedef TGmkFormPc<GmkType(24), TGmkFormPcnpc<GmkType(25)> > FormPc;
    const Data* data = getData();
    int num = data->pad_c - data->m_formPcIdx;
    if (num > 0) {
        unsigned int idx = data->m_formPcIdx;
        const IGmkList* list = static_cast<const GmkSalvageList*>(m_list)->m_gmkSet.m_gmkLists[FormPc::TYPE];
        if (list->getInstNum() > idx) {
            return static_cast<const FormPc*>(list->getInst(idx));
        }
    }
    return nullptr;
}

void GmkSalvage::disposeRaffle(bool req) {
    if (!pad_d0) {
        return;
    }
    m_raffleResult.m_dropDrawn.reset();
    m_raffleResult.m_dropIds[0] = -1;
    m_raffleResult.m_dropIds[1] = -1;
    m_raffleResult.m_dropIds[2] = -1;
    m_raffleResult.m_tboxDrawn.reset();
    m_raffleResult.m_tboxIds[0] = -1;
    m_raffleResult.m_tboxIds[1] = -1;
    m_raffleResult.m_tboxIds[2] = -1;
    m_raffleResult.m_enemyDrawn.reset();
    m_raffleResult.m_enemyIds[0] = -1;
    m_raffleResult.m_enemyIds[1] = -1;
    m_raffleResult.m_enemyIds[2] = -1;
    for (int i = 0; i < 3; i++) {
        m_raffleResult.m_enemies[i].m_id = 0;
        m_raffleResult.m_enemies[i].m_lvOffset = 0;
    }
    pad_d0 = false;
    pad_d1 = false;
    const GmkSet& set = static_cast<const GmkSalvageList*>(m_list)->m_gmkSet;
    if (!set.isValid()) {
        return;
    }
    const IGmkList* locators = set.m_gmkLists[GmkSalvageLocator::TYPE];
    if (locators == nullptr || !locators->isValid()) {
        return;
    }
    const mm::mtl::FixedVector<GmkSalvageLocator*, 3>& tboxes = m_tboxLocators;
    for (unsigned int i = 0, n = tboxes.size(); i < n; i++) {
        GmkSalvageLocator* locator = tboxes[i];
        if (locator != nullptr) {
            locator->m_isAccessed = false;
            locator->disposeGobInst(req);
        }
    }
    const mm::mtl::FixedVector<GmkSalvageLocator*, 3>& drops = m_dropLocators;
    for (unsigned int i = 0, n = drops.size(); i < n; i++) {
        GmkSalvageLocator* locator = drops[i];
        if (locator != nullptr) {
            locator->m_isDropitemCreated = 0;
            locator->m_dropitemEmitter.dispose();
        }
    }
    const mm::mtl::FixedVector<GmkSalvageLocator*, 3>& enemies = m_enemyLocators;
    for (unsigned int i = 0, n = enemies.size(); i < n; i++) {
        GmkSalvageLocator* locator = enemies[i];
        if (locator != nullptr) {
            locator->disposeGobInst(req);
        }
    }
}

void GmkSalvage::popByRaffleResult() {
    const mm::mtl::FixedVector<GmkSalvageLocator*, 3>& drops = m_dropLocators;
    for (unsigned int i = 0; i < 3; i++) {
        if (m_raffleResult.m_dropDrawn[i]) {
            GmkSalvageLocator* locator = drops[i];
            CreateInfo info = locator->m_createInfo;
            locator->create(info);
            locator->m_popRowId = m_raffleResult.m_dropIds[i];
            locator->m_popWait = 0.0f;
            locator->m_popTimer = 0.0f;
            locator->m_seq = &GmkSalvageLocator::seqWaitPop;
        }
    }
    const mm::mtl::FixedVector<GmkSalvageLocator*, 3>& tboxes = m_tboxLocators;
    for (unsigned int i = 0; i < 3; i++) {
        if (m_raffleResult.m_tboxDrawn[i]) {
            GmkSalvageLocator* locator = tboxes[i];
            CreateInfo info = locator->m_createInfo;
            locator->create(info);
            locator->m_popRowId = m_raffleResult.m_tboxIds[i];
            locator->m_popWait = 0.0f;
            locator->m_popTimer = 0.0f;
            locator->m_seq = &GmkSalvageLocator::seqWaitPop;
        }
    }
    const mm::mtl::FixedVector<GmkSalvageLocator*, 3>& enemies = m_enemyLocators;
    for (unsigned int i = 0; i < 3; i++) {
        if (m_raffleResult.m_enemyDrawn[i]) {
            GmkSalvageLocator* locator = enemies[i];
            CreateInfo info = locator->m_createInfo;
            locator->create(info);
            const RaffleResult::Enemy& enemy = m_raffleResult.m_enemies[i];
            int id = m_raffleResult.m_enemyIds[i];
            unsigned int enemyId = enemy.m_id;
            unsigned char enemyPad = enemy.m_lvOffset;
            locator->m_popRowId = id;
            locator->pad_ec = enemyId;
            locator->pad_f0 = enemyPad;
            locator->m_popWait = 0.0f;
            locator->m_popTimer = 0.0f;
            locator->m_seq = &GmkSalvageLocator::seqWaitPop;
        }
    }
    pad_d1 = true;
}

void GmkSalvage::create(const CreateInfo& info) {
    AGmkBase::create(info);
    unsigned char* fp = gf::GfDataBdat::getFP(gf::BDAT_FLD_wildcardData);
    unsigned int popDist = Bdat::getValCheck(fp, 0, 0x1E, 8);
    m_popDistSq = __builtin_bit_cast(float, popDist) * __builtin_bit_cast(float, popDist);
    unsigned int dist = Bdat::getValCheck(fp, 0, 0x3A, 8);
    pad_64 = __builtin_bit_cast(float, dist) * __builtin_bit_cast(float, dist);
    m_seq = &GmkSalvage::seqValidateGmkSalvageLocatorDetails;
}

// the salvage's index-th locator, none when the locator list has no such element (an inferred helper; the name is
// not the original's)
static inline GmkSalvageLocator* getSalvageLocator(const GmkSalvage* salvage, unsigned int index) {
    GmkSalvageLocatorList* locators = static_cast<GmkSalvageLocatorList*>(
        static_cast<const GmkSalvageList*>(salvage->m_list)->m_gmkSet.m_gmkLists[GmkSalvageLocator::TYPE]);
    if (locators == nullptr) {
        return nullptr;
    }
    unsigned int locatorIndex = salvage->getData()->m_locatorBegin + index;
    if (locators->getInstNum() <= locatorIndex) {
        return nullptr;
    }
    return &locators->m_gmks[locatorIndex];
}

void GmkSalvage::seqValidateGmkSalvageLocatorDetails(float) {
    const Data* data = getData();
    unsigned int num = data->m_locatorEnd - data->m_locatorBegin;
    if (num != 0) {
        if (getSalvageLocator(this, 0) == nullptr) {
            return;
        }
        for (unsigned int i = 0; i < num; i++) {
            GmkSalvageLocator* locator = getSalvageLocator(this, i);
            locator->m_salvage = this;
            switch (locator->m_createInfo.m_data[0]) {
            case 1:
                if (m_dropLocators.size() != m_dropLocators.capacity()) {
                    m_dropLocators.push_back(locator);
                }
                break;
            case 2:
                if (m_tboxLocators.size() != m_tboxLocators.capacity()) {
                    m_tboxLocators.push_back(locator);
                }
                break;
            case 3:
                if (m_eventLocator == nullptr) {
                    m_eventLocator = locator;
                }
                break;
            case 4:
                if (m_enemyLocators.size() != m_enemyLocators.capacity()) {
                    m_enemyLocators.push_back(locator);
                }
                break;
            }
        }
    }
    m_seq = &GmkSalvage::seqUpdatePopDepop;
}

void GmkSalvage::dispose() {
    disposeRaffle(false);
    m_seq = nullptr;
    m_enemyLocators.clear();
    m_eventLocator = nullptr;
    m_tboxLocators.clear();
    m_dropLocators.clear();
    if (m_gob != reinterpret_cast<gf::GF_OBJ_HANDLE*>(-1)) {
        gf::GfObjAcc acc(m_gob);
        if (acc.m_obj != nullptr) {
            acc.setUserData(gf::GfObjUserData(0), 0);
        }
        gf::GfObjUtil::destroy(m_gob);
        m_gob = reinterpret_cast<gf::GF_OBJ_HANDLE*>(-1);
    }
    AGmkBase::dispose();
}

void GmkSalvage::update(float dt) {
    AGmkBase::update(dt);
    if (isValid()) {
        if (m_isTboxDepopPending) {
            m_isTboxDepopPending = false;
            const mm::mtl::FixedVector<GmkSalvageLocator*, 3>& tboxes = m_tboxLocators;
            for (unsigned int i = 0, n = tboxes.size(); i < n; i++) {
                GmkSalvageLocator* locator = tboxes[i];
                if (locator != nullptr) {
                    locator->m_isAccessed = false;
                    locator->disposeGobInst(true);
                }
            }
        }
        if (m_seq) {
            (this->*m_seq)(dt);
        }
    }
}

void GmkSalvage::onGobEvent(gf::IGfObjListener::OBJEVT evt, gf::GF_OBJ_HANDLE* handle) {
    AGmkBase::onGobEvent(evt, handle);
    if (evt == gf::IGfObjListener::OBJEVT(3)) {
        // the salvage's object went away: if it was an enemy the raffle placed, its treasure boxes go too
        bool isEnemy = false;
        const mm::mtl::FixedVector<GmkSalvageLocator*, 3>& enemies = m_enemyLocators;
        for (unsigned int i = 0, n = enemies.size(); i < n; i++) {
            GmkSalvageLocator* locator = enemies[i];
            if (locator != nullptr && locator->isValid() && !locator->m_enemyDead) {
                isEnemy |= locator->m_gob == handle;
                if (locator->m_gob == handle) {
                    break;
                }
            }
        }
        if (isEnemy) {
            const mm::mtl::FixedVector<GmkSalvageLocator*, 3>& tboxes = m_tboxLocators;
            for (unsigned int i = 0, n = tboxes.size(); i < n; i++) {
                GmkSalvageLocator* locator = tboxes[i];
                if (locator != nullptr) {
                    locator->m_isAccessed = false;
                    locator->disposeGobInst(true);
                }
            }
        }
        m_gob = reinterpret_cast<gf::GF_OBJ_HANDLE*>(-1);
    }
}

void GmkSalvage::onPlayerAccessed(gf::GF_OBJ_HANDLE*) { gf::GfGameFlag::setLocal(1, m_createInfo.m_bdatId + 11804, 1); }

void GmkSalvage::debugDraw() const {
    AGmkBase::debugDraw();
    isValid();
}

void GmkSalvage::createGfObjHandle() {
    const GmkSet* set = getSet();
    if (set != nullptr && set->m_createInfo.m_flag) {
        return;
    }
    if (m_gob != reinterpret_cast<gf::GF_OBJ_HANDLE*>(-1)) {
        gf::GfObjAcc acc(m_gob);
        if (acc.m_obj != nullptr) {
            acc.setUserData(gf::GfObjUserData(0), 0);
        }
        gf::GfObjUtil::destroy(m_gob);
        m_gob = reinterpret_cast<gf::GF_OBJ_HANDLE*>(-1);
    }
    {
        CBdatWrapper bdat(m_list->getBindedBdatFp());
        m_gob = gf::GfObjFactory::createGmkCollection(bdat, m_createInfo.m_bdatId);
        setGobUserData(m_gob, this);
        bool disp = m_isDisp;
        if (disp) {
            getGmkType();
        }
        gf::GF_OBJ_HANDLE* handle = m_gob;
        if (handle != reinterpret_cast<gf::GF_OBJ_HANDLE*>(-1)) {
            gf::GfObjAcc acc(handle);
            if (acc.m_obj != nullptr) {
                acc.setDisp(gf::OBJDISP(8), disp);
            }
        }
        fn_7100682930(m_gob, true);
    }
    gf::GfObjSetupGimmick* setup = mm::mtl::rttiCast<gf::GfObjSetupGimmick>(gf::GfObjManager::getObjInfo(m_gob)->m_setup);
    const mm::Vec3* xform = m_pos;
    setup->m_initialPos = xform[0];
    setup->m_initialRot = xform[1];
}
void GmkRoutedMapObj::create(const CreateInfo& info) { GmkRoute::create(info); }
void GmkLandmark::create(const CreateInfo& info) { AGmkBase::create(info); }
void GmkRoutePoint::create(const CreateInfo& info) { AGmkBase::create(info); }
void GmkFieldVolume::create(const CreateInfo& info) { AGmkBase::create(info); }
void GmkTutorial::create(const CreateInfo& info) { AGmkBase::create(info); }
void GmkSquadLeader::create(const CreateInfo& info) { AGmkBase::create(info); }

IGmkList* GmkSquadLeader::getBindedSquadMemberList() const {
    return getSet()->m_gmkLists[GmkSquadMember::TYPE];
}
void GmkSquadMember::create(const CreateInfo& info) { AGmkBase::create(info); }

bool GmkRoutedMapObj::canPopGobInst() const {
    if (m_gobInst == reinterpret_cast<gf::GF_OBJ_HANDLE*>(-1) && isPlayerExist()) {
        const GmkMapObj::BdatInfo* info = static_cast<const GmkMapObj::BdatInfo*>(m_createInfo.m_bdatInfo);
        mm::Vec3 pos;
        if (getNearestPos(pos, getPlayerPos())) {
            return info->isPopCondMatched(pos);
        }
    }
    return false;
}

bool GmkRoutedMapObj::canDepopGobInst() const {
    if (m_gobInst != reinterpret_cast<gf::GF_OBJ_HANDLE*>(-1) && isPlayerExist()) {
        const GmkMapObj::BdatInfo* info = static_cast<const GmkMapObj::BdatInfo*>(m_createInfo.m_bdatInfo);
        mm::Vec3 pos;
        if (getNearestPos(pos, getPlayerPos())) {
            return info->isDepopCondMatched(pos);
        }
    }
    return false;
}

void GmkRoutedMapObj::dispose() {
    if (m_gobInst != reinterpret_cast<gf::GF_OBJ_HANDLE*>(-1)) {
        gf::GfObjAcc acc(m_gobInst);
        if (acc.m_obj != nullptr) {
            acc.setUserData(gf::GfObjUserData(0), 0);
        }
        gf::GfObjUtil::destroy(m_gobInst);
        m_gobInst = reinterpret_cast<gf::GF_OBJ_HANDLE*>(-1);
    }
    GmkRoute::dispose();
}

void GmkRoutedMapObj::update(float dt) {
    AGmkBase::update(dt);
    if (!isValid() || !isInterestPosExist()) {
        return;
    }
    if (canPopGobInst()) {
        createGobInst();
    } else if (canDepopGobInst() && m_gobInst != reinterpret_cast<gf::GF_OBJ_HANDLE*>(-1)) {
        gf::GfObjAcc acc(m_gobInst);
        if (acc.m_obj != nullptr) {
            acc.setUserData(gf::GfObjUserData(0), 0);
        }
        gf::GfObjUtil::destroy(m_gobInst);
        m_gobInst = reinterpret_cast<gf::GF_OBJ_HANDLE*>(-1);
    }
}

void GmkRoutedMapObj::createGobInst() {
    const GmkSet* set = getSet();
    if (set != nullptr && set->m_createInfo.m_flag) {
        return;
    }
    if (m_gobInst != reinterpret_cast<gf::GF_OBJ_HANDLE*>(-1)) {
        gf::GfObjAcc acc(m_gobInst);
        if (acc.m_obj != nullptr) {
            acc.setUserData(gf::GfObjUserData(0), 0);
        }
        gf::GfObjUtil::destroy(m_gobInst);
        m_gobInst = reinterpret_cast<gf::GF_OBJ_HANDLE*>(-1);
    }
    {
        CBdatWrapper bdat(m_list->getBindedBdatFp());
        m_gobInst = gf::GfObjFactory::createGmkMapObj(bdat, m_createInfo.m_bdatId);
        setGobUserData(m_gobInst, this);
        gf::GF_OBJ_HANDLE* handle = m_gobInst;
        if (handle != reinterpret_cast<gf::GF_OBJ_HANDLE*>(-1)) {
            bool disp = m_isDisp;
            if (disp) {
                getGmkType();
            }
            gf::GfObjAcc acc(handle);
            if (acc.m_obj != nullptr) {
                acc.setDisp(gf::OBJDISP(8), disp);
            }
        }
    }
    gf::GfObjSetupGimmick* setup = mm::mtl::rttiCast<gf::GfObjSetupGimmick>(gf::GfObjManager::getObjInfo(m_gobInst)->m_setup);
    const mm::Vec3* xform = m_pos;
    setup->m_initialPos = xform[0];
    setup->m_initialRot = xform[1];
}

void GmkRoutedMapObj::onGobEvent(gf::IGfObjListener::OBJEVT evt, gf::GF_OBJ_HANDLE* handle) {
    AGmkBase::onGobEvent(evt, handle);
    if (evt == gf::IGfObjListener::OBJEVT(3)) {
        m_gobInst = reinterpret_cast<gf::GF_OBJ_HANDLE*>(-1);
    }
}

void GmkSquad::dispose() {
    while (!m_navis.empty()) {
        m_navis.front()->dispose();
    }
    mm::mtl::IntrusiveList<GmkSquad>& list = GmkSquadManager::sys()->m_list;
    if (list.end() != list.find(this)) {
        list.remove(this);
    }
    m_bools.clear();
    m_memberNum = 0;
    m_seq = nullptr;
    m_floats.clear();
    m_vec3s.clear();
    m_acc.dispose();
    m_info = CreateInfo();
}

GmkSquad::~GmkSquad() { dispose(); }

void GmkSquad::seqUpdate(float) {
    if (isValid()) {
        updatePosRotY(false);
    } else {
        m_seq = &GmkSquad::seqInit;
    }
}

GmkSquadLeader* GmkSquad::getBindedGmkSquadLeader() const {
    if (m_acc.isValid()) {
        IGmkList* members = static_cast<GmkSquadLeader*>(m_acc.m_gmk)->getBindedSquadMemberList();
        if (members != nullptr) {
            unsigned int num = members->getInstNum();
            return (m_memberNum != 0 && num != 0) ? static_cast<GmkSquadLeader*>(m_acc.m_gmk) : nullptr;
        }
    }
    return nullptr;
}

bool GmkSquadNavi::getPosRotY(mm::Vec3& pos, float& rotY) const {
    if (isInSquad() && GmkSquad::isValid(m_info.m_squad)) {
        m_info.m_squad->getPosRotY(pos, rotY, m_index);
        pos += pad_30;
        return true;
    }
    return false;
}

void GmkSquad::getPosRotY(mm::Vec3& pos, float& rotY, unsigned int index) const {
    pos = m_vec3s[index];
    rotY = m_floats[index];
}

void GmkSquadNavi::create(const CreateInfo& info) {
    dispose();
    m_info = info;
    m_info.m_squad->addGmkSquadNavi(this);
}

void GmkSquadNavi::dispose() {
    if (m_info.m_squad != nullptr && m_info.m_handle != reinterpret_cast<gf::GF_OBJ_HANDLE*>(-1)) {
        m_info.m_squad->removeGmkSquadNavi(this);
        m_info = CreateInfo();
    }
}

void GmkSquad::removeGmkSquadNavi(GmkSquadNavi* navi) {
    if (navi != nullptr && navi->intoNode()) {
        m_bools[navi->m_index] = false;
        m_navis.remove(navi);
        navi->m_info = GmkSquadNavi::CreateInfo();
    }
}

// ---- GmkDmgGimmick
void GmkDmgGimmick::seqWaitToCreateChild(float) {
    m_seq = &GmkDmgGimmick::seqUpdatePopDepop;
}

void GmkDmgGimmick::create(const CreateInfo& info) {
    AGmkBase::create(info);
    if (!isValid()) {
        dispose();
        return;
    }
    fw::EffectPack* pack = gf::GfFieldManager::getEffectPack();
    if (pack != nullptr) {
        const char* name = static_cast<const BdatInfo*>(m_createInfo.m_bdatInfo)->m_effectName;
        if (name != nullptr && *name != '\0') {
            m_effect = mm::mtl::PtrSingleton<fw::EffectManager>::sys()->search(name, pack);
            if (m_effect == nullptr) {
                // the original asks the list's CreateInfo here and does not use it (a message compiled out)
                m_list->getCreateInfo();
            }
        }
    }
    m_soundPack = mm::mtl::PtrSingleton<gf::GfFieldSound>::sys()->getMapPack();
    m_seq = &GmkDmgGimmick::seqWaitToCreateChild;
}

void GmkDmgGimmick::dispose() {
    m_effect = nullptr;
    AGmkBase::dispose();
    m_seq = nullptr;
}

void GmkDmgGimmick::update(float dt) {
    AGmkBase::update(dt);
    if (isValid() && m_seq) {
        (this->*m_seq)(dt);
    }
}

void GmkDmgGimmick::debugDraw() const {
    AGmkBase::debugDraw();
    isValid();
}

// its phantom (listened to by itself) is made unless the gimmick set says otherwise
void GmkAntiBladeArea::create(const CreateInfo& info) {
    AGmkBase::create(info);
    const GmkSet* set = getSet();
    if (set == nullptr || !set->m_createInfo.m_flag) {
        m_phantom.create(*this, this, false);
    }
}

// the player entered it: it becomes the manager's first area and the active one
void GmkAntiBladeArea::onEnterPhantom(const IGmkPhantomEventListener::OnEnterInfo&) {
    GmkAntiBladeAreaManager::sys()->m_areas.push_front(this);
    GmkAntiBladeAreaManager::sys()->m_active = GmkAntiBladeAreaManager::sys()->m_areas.front();
}

inline void GmkAntiBladeAreaManager::removeArea(GmkAntiBladeArea* area) {
    if (area != nullptr && area->intoNode()) {
        if (sys() != nullptr) {
            sys()->m_areas.remove(area);
            if (sys()->m_areas.empty()) {
                sys()->m_active = nullptr;
            } else {
                sys()->m_active = sys()->m_areas.front();
            }
        }
    }
}

void GmkAntiBladeArea::onLeavePhantom(const IGmkPhantomEventListener::OnLeaveInfo&) {
    GmkAntiBladeAreaManager::removeArea(this);
}

// out of the manager's list, its phantom released
void GmkAntiBladeArea::dispose() {
    GmkAntiBladeAreaManager::removeArea(this);
    m_phantom.dispose();
    AGmkBase::dispose();
}

void GmkAntiBladeAreaManager::dispose() {
    m_active = nullptr;
    m_areas.clear();
}

// ---- GmkSalvageLocator

void GmkSalvageLocator::onPlayerAccessed(gf::GF_OBJ_HANDLE*) {
    m_isAccessed = true;
}

void GmkSalvageLocator::reqDisposeTboxGobInst(float wait) const {
    m_disposeWait = wait;
    m_disposeTimer = 0.0f;
}

void GmkSalvageLocator::setTargetable(bool targetable) const {
    if (m_gob != reinterpret_cast<gf::GF_OBJ_HANDLE*>(-1)) {
        fn_7100682930(m_gob, targetable);
    }
}

void GmkSalvageLocator::seqWaitPop(float dt) {
    m_popTimer += dt;
    if (m_popTimer < m_popWait) {
        return;
    }
    m_seq = &GmkSalvageLocator::seqPop;
}

void GmkSalvageLocator::dispose() {
    pad_f0 = 0;
    m_popRowId = -1;
    pad_ec = 0;
    m_disposeWait = 0.0f;
    m_disposeTimer = 0.0f;
    m_isDropitemCreated = 0;
    m_dropitemEmitter.dispose();
    m_isAccessed = false;
    if (m_gob != reinterpret_cast<gf::GF_OBJ_HANDLE*>(-1)) {
        syncDepopTboxes();
        if (m_gob != reinterpret_cast<gf::GF_OBJ_HANDLE*>(-1)) {
            gf::GfObjAcc acc(m_gob);
            if (acc.m_obj != nullptr) {
                acc.setUserData(gf::GfObjUserData(0), 0);
            }
        }
        gf::GfObjUtil::destroy(m_gob);
        m_gob = reinterpret_cast<gf::GF_OBJ_HANDLE*>(-1);
    }
    AGmkBase::dispose();
}

void GmkSalvageLocator::update(float dt) {
    AGmkBase::update(dt);
    if (m_seq) {
        (this->*m_seq)(dt);
    }
}

void GmkSalvageLocator::syncDepopTboxes() {
    if (m_createInfo.m_data[0] == 4 && !m_enemyDead && !m_enemyHomeToPlayerAccess && m_salvage != nullptr) {
        m_salvage->m_isTboxDepopPending = true;
    }
}

void GmkSalvageLocator::debugDraw() const {
    if (!isValid()) {
        return;
    }
    mm::Vec3 dir = mm::Vec3::unitZ;
    mm::Mat44 rot;
    rot.setRotXYZ(m_pos[1]);
    mm::Vec3 end = m_pos[0] + mm::Vec3(dir.x * rot.m[0][0] + dir.y * rot.m[1][0] + dir.z * rot.m[2][0] + rot.m[3][0],
                                       dir.x * rot.m[0][1] + dir.y * rot.m[1][1] + dir.z * rot.m[2][1] + rot.m[3][1],
                                       dir.x * rot.m[0][2] + dir.y * rot.m[1][2] + dir.z * rot.m[2][2] + rot.m[3][2]);
    const mm::Col3& col = mm::Col3::green;
    fw::debug::drawArrow(m_pos[0], end, mm::Col4(col.r, col.g, col.b, 1.0f));
}

void GmkSalvageLocator::createTboxGobInst() {
    m_isAccessed = false;
    disposeGobInst(false);
    CBdatWrapper bdat(gf::GfDataBdat::getFP(gf::BDAT_FLD_SalvageItemSet));
    m_gob = gf::GfObjFactory::createGmkTbox(bdat, m_popRowId);
    setGobUserData(m_gob, this);
    gf::GF_OBJ_HANDLE* handle = m_gob;
    // the original calls getGmkType here and drops its answer
    getGmkType();
    {
        gf::GfObjAcc acc(handle);
        if (acc.m_obj != nullptr) {
            acc.setDisp(gf::OBJDISP(8), true);
        }
    }
    gf::GfObjSetupGimmick* setup = getSetupOf<gf::GfObjSetupGimmick>(gf::GfObjManager::getObjInfo(m_gob), 8);
    const mm::Vec3* xform = m_pos;
    setup->m_initialPos = xform[0];
    setup->m_initialRot = xform[1];
    setup->m_stateName = "S_drop";
    setTargetable(true);
}

void GmkSalvageLocator::disposeGobInst(bool req) {
    if (m_gob == reinterpret_cast<gf::GF_OBJ_HANDLE*>(-1)) {
        return;
    }
    syncDepopTboxes();
    if (req) {
        gf::GF_OBJ_HANDLE* gob = m_gob;
        gf::GfObjAcc acc(gob);
        if (acc.getObj() != nullptr && !acc.isDestroy() && !acc.testFlag(17)) {
            gf::SCOM_DESTROY_GAME_OBJ::create(gob, 1.0f, 0);
        }
    } else {
        if (m_gob != reinterpret_cast<gf::GF_OBJ_HANDLE*>(-1)) {
            gf::GfObjAcc acc(m_gob);
            if (acc.m_obj != nullptr) {
                acc.setUserData(gf::GfObjUserData(0), 0);
            }
        }
        gf::GfObjUtil::destroy(m_gob);
        m_gob = reinterpret_cast<gf::GF_OBJ_HANDLE*>(-1);
    }
}

void GmkSalvageLocator::onGobEvent(gf::IGfObjListener::OBJEVT evt, gf::GF_OBJ_HANDLE* handle) {
    AGmkBase::onGobEvent(evt, handle);
    if (evt == gf::IGfObjListener::OBJEVT(3) && m_gob != reinterpret_cast<gf::GF_OBJ_HANDLE*>(-1)) {
        syncDepopTboxes();
        if (m_gob != reinterpret_cast<gf::GF_OBJ_HANDLE*>(-1)) {
            gf::GfObjAcc acc(m_gob);
            if (acc.m_obj != nullptr) {
                acc.setUserData(gf::GfObjUserData(0), 0);
            }
        }
        gf::GfObjUtil::destroy(m_gob);
        m_gob = reinterpret_cast<gf::GF_OBJ_HANDLE*>(-1);
    }
}

void GmkSalvageLocator::onEnemyDead(gf::GF_OBJ_HANDLE*) { m_enemyDead = true; }

void GmkSalvageLocator::onEnemyHomeToPlayerAccess(gf::GF_OBJ_HANDLE*) { m_enemyHomeToPlayerAccess = true; }

// ---- GmkEnemyWave (GmkEnemyList's wave; placeholder slot symbols: see its header)
GmkEnemyWave::ProgressInfo GmkEnemyWave::sm_progressInfo;

GmkEnemyWave::GmkEnemyWave()
    : m_gob(reinterpret_cast<gf::GF_OBJ_HANDLE*>(-1)), m_accessDistSq(0.0f), m_phantom(nullptr), m_seq(nullptr),
      m_isAccCounted(false), m_isCleared(false), m_isChallenge(false), m_isStarted(false), m_isInvincibleMarked(false),
      m_isPaused(false), m_sealedStone(nullptr), m_isEnabled(true) {}

GmkEnemyWave::WaveInfo::WaveInfo(unsigned short index, GmkEnemy* enemy) : m_enemy(enemy), m_timer(0), m_index(index), m_state(0) {
    GmkEnemyWaveExtension::WavePopInfo popInfo;
    enemy->pad_1d0.getWavePopInfo(enemy, popInfo);
    m_popInfo.m_partyFlag = popInfo.m_partyFlag;
    m_popInfo.m_popPriority = popInfo.m_popPriority;
    m_popInfo.m_popNumCond = popInfo.m_popNumCond;
    m_popInfo.m_battleLockName = popInfo.m_battleLockName;
    m_popInfo.m_popTimerCond = popInfo.m_popTimerCond;
}

unsigned int GmkEnemyWave::getBindedEnemyNum() const {
    const Data* data = getData();
    return data->m_enemyEnd - data->m_enemyBegin;
}

GmkEnemy* GmkEnemyWave::getBindedEnemy(unsigned int index) {
    const GmkSet* set = getSet();
    GmkEnemyList* enemies = static_cast<GmkEnemyList*>(set->m_gmkLists[GmkEnemy::TYPE]);
    if (enemies == nullptr) {
        return nullptr;
    }
    unsigned int enemyIndex = getData()->m_enemyBegin + index;
    if (enemies->getInstNum() <= enemyIndex) {
        return nullptr;
    }
    return &enemies->m_gmks[enemyIndex];
}

// inline (no copy of its own): its enemies' pop condition taken over (set) and matched or not
inline void GmkEnemyWave::applyPopCondMatchedEnemies(bool matched) {
    unsigned int num = getBindedEnemyNum();
    for (unsigned int i = 0; i < num; i++) {
        GmkEnemy* enemy = getBindedEnemy(i);
        if (enemy != nullptr) {
            enemy->m_insts.m_hasPopCond = 1;
            enemy->m_insts.m_isPopCondMatched = matched;
        }
    }
}

// whether a list of the gimmick set is still loading: it has a path to load but is not valid yet (an inferred helper;
// the name is not the original's)
static inline bool isGmkListLoading(const IGmkList* list) {
    if (list == nullptr) {
        return false;
    }
    const IGmkList::CreateInfo& info = list->getCreateInfo();
    return info.m_allocHandle.m_handle != 0 && info.m_path.length() != 0 && !list->isValid();
}

// takes its enemies (sorted by pop priority, then index), the access to the gimmick its first enemy's battle lock
// names, its phantom (on that gimmick when there is one) unless the gimmick set says otherwise, then runs its first
// step
void GmkEnemyWave::create(const CreateInfo& info) {
    AGmkBase::create(info);
    for (unsigned short i = 0; i < getBindedEnemyNum(); i++) {
        GmkEnemy* enemy = getBindedEnemy(i);
        if (enemy->isValid()) {
            if ((gf::GfGameManager::isInstalledBattleArenaContents() || gf::GfGameManager::isGameTypeIra()) &&
                !gf::GfGameManager::fn_7100305E50()) {
                enemy->m_insts.m_waveExt.m_flags |= 2;
            }
            if ((gf::GfGameManager::isInstalledBattleArenaContents() || gf::GfGameManager::isGameTypeIra()) &&
                !gf::GfGameManager::fn_7100305E50() &&
                (gf::GfGameManager::isInstalledBattleArenaContents() || gf::GfGameManager::isGameTypeIra()) &&
                !gf::GfGameManager::fn_7100305E50()) {
                enemy->m_insts.m_waveExt.m_flags |= 1;
            }
            m_entries.push_back(WaveInfo(i, enemy));
        }
    }
    std::sort(m_entries.begin(), m_entries.end(), [](const WaveInfo& a, const WaveInfo& b) {
        if (a.m_popInfo.m_popPriority != b.m_popInfo.m_popPriority) {
            return a.m_popInfo.m_popPriority < b.m_popInfo.m_popPriority;
        }
        return a.m_index < b.m_index;
    });
    Bdat::uVal dist;
    dist.ulong = Bdat::getValCheck(gf::GfDataBdat::getFP(gf::BDAT_FLD_wildcardData), 0, 0x1E, 8);
    m_accessDistSq = dist.real * dist.real;
    if (m_entries.size() != 0) {
        short lockName = m_entries[0].m_popInfo.m_battleLockName;
        if (lockName >= 0) {
            GmkAcc::CreateInfo accInfo;
            accInfo.m_bdatId = getSet()->m_createInfo.m_bdatId;
            accInfo.m_type = GmkType(0xb);
            accInfo.m_indx = lockName;
            m_acc.create(accInfo);
            m_isAccCounted = false;
        }
    }
    const GmkSet* set = getSet();
    if (set == nullptr || !set->m_createInfo.m_flag) {
        if (m_acc.isValid()) {
            m_phantom.create(*m_acc.m_gmk, nullptr, false);
        } else {
            m_phantom.create(*this, nullptr, false);
        }
    }
    m_seq = &GmkEnemyWave::seqWaitToValidLinkGmkList;
    seqWaitToValidLinkGmkList(0.0f);
}

// false while one of its enemies is not ready; a battle challenge's wave pops once started, the others by their row's
// conditions
bool GmkEnemyWave::isPopCondMatched() const {
    for (const WaveInfo& entry : m_entries) {
        const GmkEnemy* enemy = entry.m_enemy;
        if (enemy == nullptr || !enemy->isValid() || !enemy->m_insts.isValid() || !enemy->m_insts.m_popInfo.m_created) {
            return false;
        }
    }
    if (m_isChallenge) {
        return m_isStarted;
    }
    const BdatInfo* bdat = getBdatInfo();
    if (gf::GfGameManager::isGameTypeIra() && gf::GfGameManager::isPlayEvent()) {
        return false;
    }
    if (bdat->m_condition != 0 && !gf::GfGameCond::isGameCond(bdat->m_condition)) {
        return false;
    }
    if (bdat->m_popTime.m_time != 0 && !bdat->m_popTime.isMatch()) {
        return false;
    }
    if (bdat->m_questFlag.isSet() && !bdat->m_questFlag.isMatch()) {
        return false;
    }
    if (bdat->m_scenarioFlag.m_scenarioFlagMax != 0 && !bdat->m_scenarioFlag.isMatch()) {
        return false;
    }
    return true;
}

// the index-th sealed stone of the gimmick set's list (an inferred helper: the original reaches the element through a
// pointer, not a reference, and re-reads the index; the name is not the original's)
static inline GmkSealedStone* getSealedStone(GmkSealedStoneList* stones, unsigned int index) { return &stones->m_gmks[index]; }

// waits for the gimmick set's enemy lists, takes the sealed stone and the map gimmick its row names, then goes on to
// reset
void GmkEnemyWave::seqWaitToValidLinkGmkList(float dt) {
    const GmkSet* set = getSet();
    if (isGmkListLoading(set->m_gmkLists[GmkEnemy::TYPE]) || isGmkListLoading(set->m_gmkLists[GmkRoutedEnemy::TYPE])) {
        return;
    }
    applyPopCondMatchedEnemies(false);
    const BdatInfo* bdat = getBdatInfo();
    if (gf::GfGameManager::isGameTypeIra()) {
        const GmkSet* gmkSet = getSet();
        if (bdat->m_sealedStoneIndex != 0 && m_sealedStone == nullptr) {
            GmkSealedStoneList* stones = static_cast<GmkSealedStoneList*>(gmkSet->m_gmkLists[63]);
            if (stones == nullptr || !stones->isValid()) {
                return;
            }
            unsigned int index = bdat->m_sealedStoneIndex - 1;
            if (stones->getInstNum() <= index) {
                return;
            }
            m_sealedStone = getSealedStone(stones, bdat->m_sealedStoneIndex - 1);
            if (m_sealedStone == nullptr || !m_sealedStone->isValid()) {
                return;
            }
        }
        if (bdat->m_mapGimmickId != 0 && !m_secondAcc.isValid()) {
            IGmkList* maps = gmkSet->m_gmkLists[GmkMapGimmick::TYPE];
            if (maps == nullptr || !maps->isValid()) {
                return;
            }
            GmkAcc::CreateInfoByBdatId accInfo;
            accInfo.m_type = GmkMapGimmick::TYPE;
            accInfo.m_bdatId = bdat->m_mapGimmickId;
            m_secondAcc.create(accInfo);
            if (!m_secondAcc.isValid()) {
                return;
            }
            GmkMapGimmick* gimmick = static_cast<GmkMapGimmick*>(m_secondAcc.m_gmk);
            gimmick->m_isWaveLinked = true;
            gimmick->m_isWavePopCondMatched = false;
        }
    }
    reset();
}

// places the damage effect at the gimmick's placement (m_pos: position, rotation, scale)
void GmkDmgEffect::applyEffectParam() const {
    if (m_effectHandle == 0) {
        return;
    }
    effect::SendParam param;
    param.m_mtx.setRotXYZ(m_pos[1]);
    param.m_mtx.addTrans(m_pos[0]);
    param.m_scale = m_pos[2];
    bool flag;
    if (pad_48) {
        // the original calls getGmkType here and drops its answer (GmkJump::validateIconPos does the same)
        getGmkType();
        flag = true;
    } else {
        flag = false;
    }
    param.m_flagB = flag;
    mm::mtl::PtrSingleton<fw::EffectManager>::sys()->setParam(m_effectHandle, &param);
}

// marks the map gimmicks, enemies and routed enemies of its data's ranges as driven by it, with matched
void GmkTrigger::applyPopCondMatched(bool matched) {
    unsigned int num = getData()->m_mapGimmickEnd - getData()->m_mapGimmickBegin;
    for (unsigned int i = 0; i < num; i++) {
        const GmkSet* set = getSet();
        IGmkList* list = set->m_gmkLists[GmkMapGimmick::TYPE];
        if (list == nullptr) {
            continue;
        }
        unsigned int index = getData()->m_mapGimmickBegin + i;
        if (list->getInstNum() <= index) {
            continue;
        }
        AGmkBase* gmk = list->getInst(index);
        GmkType type = gmk->getGmkType();
        if (gmk != nullptr && type == GmkMapGimmick::TYPE) {
            GmkMapGimmick* gimmick = static_cast<GmkMapGimmick*>(gmk);
            gimmick->m_isWaveLinked = true;
            gimmick->m_isWavePopCondMatched = matched;
        }
    }
    num = getData()->m_enemyEnd - getData()->m_enemyBegin;
    for (unsigned int i = 0; i < num; i++) {
        const GmkSet* set = getSet();
        IGmkList* list = set->m_gmkLists[GmkEnemy::TYPE];
        if (list == nullptr) {
            continue;
        }
        unsigned int index = getData()->m_enemyBegin + i;
        if (list->getInstNum() <= index) {
            continue;
        }
        AGmkBase* gmk = list->getInst(index);
        GmkType type = gmk->getGmkType();
        if (gmk != nullptr && type == GmkEnemy::TYPE) {
            GmkEnemy* enemy = static_cast<GmkEnemy*>(gmk);
            enemy->m_insts.m_hasPopCond = 1;
            enemy->m_insts.m_isPopCondMatched = matched;
        }
    }
    num = getData()->m_routedEnemyEnd - getData()->m_routedEnemyBegin;
    for (unsigned int i = 0; i < num; i++) {
        const GmkSet* set = getSet();
        IGmkList* list = set->m_gmkLists[GmkRoutedEnemy::TYPE];
        if (list == nullptr) {
            continue;
        }
        unsigned int index = getData()->m_routedEnemyBegin + i;
        if (list->getInstNum() <= index) {
            continue;
        }
        AGmkBase* gmk = list->getInst(index);
        GmkType type = gmk->getGmkType();
        if (gmk != nullptr && type == GmkRoutedEnemy::TYPE) {
            GmkRoutedEnemy* enemy = static_cast<GmkRoutedEnemy*>(gmk);
            enemy->m_insts.m_hasPopCond = 1;
            enemy->m_insts.m_isPopCondMatched = matched;
        }
    }
}

// waits for the gimmick set's map gimmick and enemy lists, then applies its conditions (as unmatched) and goes on to
// seqUpdate
void GmkTrigger::seqWaitToValidLinkGmkList(float) {
    const GmkSet* set = getSet();
    if (isGmkListLoading(set->m_gmkLists[GmkMapGimmick::TYPE]) || isGmkListLoading(set->m_gmkLists[GmkEnemy::TYPE]) ||
        isGmkListLoading(set->m_gmkLists[GmkRoutedEnemy::TYPE])) {
        return;
    }
    applyPopCondMatched(false);
    m_seq = &GmkTrigger::seqUpdate;
}

// its step, phantom, access and game object released
void GmkEnemyWave::dispose() {
    m_seq = nullptr;
    m_phantom.dispose();
    m_acc.dispose();
    if (m_gob != reinterpret_cast<gf::GF_OBJ_HANDLE*>(-1)) {
        gf::GfObjAcc acc(m_gob);
        if (acc.m_obj != nullptr) {
            acc.setUserData(gf::GfObjUserData(0), 0);
        }
        gf::GfObjUtil::destroy(m_gob);
        m_gob = reinterpret_cast<gf::GF_OBJ_HANDLE*>(-1);
    }
    AGmkBase::dispose();
}

// the wave is over: the quest is told (Ira), its map gimmick shown, its flag kept when the row says once only
void GmkEnemyWave::seqFinish(float) {
    if (gf::GfGameManager::isGameTypeIra()) {
        if (!m_isCleared) {
            int bdatId = m_createInfo.m_bdatId;
            gf::GfQuestUtil::getGimmickTaskEndCheck(TYPE, bdatId);
            gf::SCOM_QUEST_GIMMICK::createEnemyWave(bdatId, 0.0f);
            if (m_secondAcc.isValid()) {
                GmkMapGimmick* gimmick = static_cast<GmkMapGimmick*>(m_secondAcc.m_gmk);
                gimmick->m_isWaveLinked = true;
                gimmick->m_isWavePopCondMatched = true;
            }
        }
        if (getBdatInfo()->m_onlyOnce) {
            gf::GfGameFlag::setLocal(1, m_createInfo.m_bdatId + 0xd796, 1);
        }
    }
    releaseAccCount();
    applyPopCondMatchedEnemies(false);
    m_isCleared = true;
    m_seq = nullptr;
    sm_progressInfo.m_restNum = -1;
    gf::GfGameManager::setStopMainMenuOpenForGimmick(false);
}

void GmkEnemyWave::seqWaitAccessing(float) {}

// once its conditions hold: its invincible enemies marked (Ira, once), then, with the player in its phantom, its
// enemies reset and the update step started
void GmkEnemyWave::seqWaitPlayerIntoPhantom(float) {
    if (!isPopCondMatched()) {
        return;
    }
    if (gf::GfGameManager::isGameTypeIra() && !m_isInvincibleMarked) {
        for (WaveInfo& entry : m_entries) {
            GmkEnemy* enemy = entry.m_enemy;
            const GmkEnemyInsts::BdatInfo& bdat = enemy->m_insts.m_bdatInfo;
            if (bdat.m_mutekiCondition != 0 || bdat.m_mutekiQuestFlag.isSet()) {
                enemy->m_insts.m_hasPopCond = 1;
                enemy->m_insts.m_isPopCondMatched = 1;
            }
        }
        m_isInvincibleMarked = true;
    }
    bool enter = m_phantom.m_coliObject == nullptr || m_phantom.m_isInside;
    if (enter) {
        for (WaveInfo& entry : m_entries) {
            GmkEnemy* enemy = entry.m_enemy;
            enemy->m_insts.reqClearRepopCounter();
            if (gf::GfGameManager::isGameTypeIra()) {
                enemy->m_insts.m_waveExt.m_flags &= ~4;
            }
            entry.m_state = 0;
            entry.m_timer = 0;
        }
        m_seq = &GmkEnemyWave::seqUpdate;
        if (gf::GfGameManager::isGameTypeIra() && m_sealedStone != nullptr) {
            m_sealedStone->m_isWaveActive = true;
        }
        gf::GfGameManager::setStopMainMenuOpenForGimmick(true);
    }
}

void GmkEnemyWave::reset() {
    WaveInfo* it = m_entries.begin();
    WaveInfo* end = m_entries.end();
    for (; it != end; ++it) {
        GmkEnemy* enemy = it->m_enemy;
        if (&GmkEnemyInsts::seqUpdateRepopCounter == enemy->m_insts.m_seq) {
            enemy->m_insts.m_clearRepopCounterReq = true;
        }
        if (gf::GfGameManager::isGameTypeIra()) {
            enemy->m_insts.m_waveExt.m_flags &= ~4;
        }
        it->m_state = 0;
        it->m_timer = 0.0f;
    }
    releaseAccCount();
    m_isInvincibleMarked = false;
    unsigned int num = getBindedEnemyNum();
    for (unsigned int i = 0; i < num; ++i) {
        if (GmkEnemy* enemy = getBindedEnemy(i)) {
            enemy->m_insts.m_hasPopCond = 1;
            enemy->m_insts.m_isPopCondMatched = 0;
        }
    }
    int bdatId = m_createInfo.m_bdatId;
    m_isCleared = gf::GfGameManager::isGameTypeIra() ? (gf::GfGameFlag::getLocal(1, bdatId + 55190) != 0) : false;
    if (m_isCleared) {
        if (gf::GfGameManager::isGameTypeIra() && m_sealedStone != nullptr) {
            m_sealedStone->m_progress = 1.0f;
        }
        m_seq = &GmkEnemyWave::seqFinish;
    } else {
        if (gf::GfGameManager::isGameTypeIra() && m_sealedStone != nullptr) {
            m_sealedStone->m_progress = 0.0f;
        }
        switch (getData()->m_accessType) {
        case 1:
            m_seq = &GmkEnemyWave::seqWaitAccessing;
            break;
        case 2:
            m_seq = &GmkEnemyWave::seqWaitPlayerIntoPhantom;
            break;
        }
    }
    sm_progressInfo.m_restNum = -1;
}

// how many game objects its enemies hold
unsigned int GmkEnemyWave::getEnemyGobInstNum() const {
    unsigned int num = 0;
    for (const WaveInfo* it = m_entries.begin(); it != m_entries.end(); ++it) {
        num += it->m_enemy->getGobInstNum();
    }
    return num;
}

// its game object (a collection object of its row), targetable when it is started by access
void GmkEnemyWave::createGfObjHandle() {
    const GmkSet* set = getSet();
    if (set != nullptr && set->m_createInfo.m_flag) {
        return;
    }
    if (m_gob != reinterpret_cast<gf::GF_OBJ_HANDLE*>(-1)) {
        gf::GfObjAcc acc(m_gob);
        if (acc.m_obj != nullptr) {
            acc.setUserData(gf::GfObjUserData(0), 0);
        }
        gf::GfObjUtil::destroy(m_gob);
        m_gob = reinterpret_cast<gf::GF_OBJ_HANDLE*>(-1);
    }
    {
        CBdatWrapper bdat(m_list->getBindedBdatFp());
        m_gob = gf::GfObjFactory::createGmkCollection(bdat, m_createInfo.m_bdatId);
        setGobUserData(m_gob, this);
        {
            gf::GF_OBJ_HANDLE* handle = m_gob;
            // the original calls getGmkType here and drops its answer
            getGmkType();
            gf::GfObjAcc acc(handle);
            if (acc.m_obj != nullptr) {
                acc.setDisp(gf::OBJDISP(8), true);
            }
        }
        fn_7100682930(m_gob, getData()->m_accessType == 1);
    }
    gf::GfObjSetupGimmick* setup = mm::mtl::rttiCast<gf::GfObjSetupGimmick>(gf::GfObjManager::getObjInfo(m_gob)->m_setup);
    const mm::Vec3* xform = m_pos;
    setup->m_initialPos.x = xform[0].x;
    setup->m_initialPos.y = xform[0].y;
    setup->m_initialPos.z = xform[0].z;
    setup->m_initialRot.x = xform[1].x;
    setup->m_initialRot.y = xform[1].y;
    setup->m_initialRot.z = xform[1].z;
}

void GmkEnemyWave::debugDraw() const {}

// how many objects the enemy's pop slots pop, counted for the arena and Ira only (an inferred helper; the name is not
// the original's)
static inline unsigned int getWavePopNum(const GmkEnemy* enemy) {
    if (!gf::GfGameManager::isInstalledBattleArenaContents() && !gf::GfGameManager::isGameTypeIra()) {
        return 0;
    }
    const GmkEnemyInsts::PopInfo& info = enemy->m_insts.m_popInfo;
    return info.m_enemyInfos[0].m_popNum + info.m_enemyInfos[1].m_popNum + info.m_enemyInfos[2].m_popNum +
           info.m_enemyInfos[3].m_popNum;
}

// steps each entry: a waiting one starts its timer while the free slots and the pop-number condition allow, a timed
// one starts popping its enemy, a popping one ends when its enemy is done, the object capacity is full or (Ira) after 5
static inline unsigned int getWaveEnemyPopNum(const GmkEnemy* enemy) {
    if ((!gf::GfGameManager::isInstalledBattleArenaContents() && !gf::GfGameManager::isGameTypeIra()) ||
        gf::GfGameManager::fn_7100305E50()) {
        return 0;
    }
    const GmkEnemyInsts::PopInfo& info = enemy->m_insts.m_popInfo;
    return info.m_enemyInfos[0].m_popNum + info.m_enemyInfos[1].m_popNum + info.m_enemyInfos[2].m_popNum +
           info.m_enemyInfos[3].m_popNum;
}

void GmkEnemyWave::getWavePopStatus(WavePopStatus& status) const {
    status = WavePopStatus();
    const WaveInfo* end = m_entries.end();
    for (const WaveInfo* it = m_entries.begin(); it != end; ++it) {
        const WaveInfo& entry = *it;
        if (entry.m_state == 1 || entry.m_state == 2) {
            unsigned int num = getWaveEnemyPopNum(entry.m_enemy);
            status.m_popingNum += entry.m_popInfo.m_partyFlag == 0 ? (num != 0 ? 1 : 0) : num;
        } else {
            unsigned int num = entry.m_enemy->m_insts.m_popInfo.getGobInstNum();
            status.m_gobNum += entry.m_popInfo.m_partyFlag == 0 ? (num != 0 ? 1 : 0) : num;
        }
        if (entry.m_state == 0) {
            status.m_waitNum++;
        }
        status.m_popNum += getWaveEnemyPopNum(entry.m_enemy);
        if (entry.m_state == 3) {
            status.m_defeatNum += getWaveEnemyPopNum(entry.m_enemy) - entry.m_enemy->m_insts.m_popInfo.getGobInstNum();
        }
        status.m_isFlagged |= (entry.m_enemy->m_insts.m_waveExt.m_flags & 4) != 0;
    }
}

// steps each entry: a waiting one starts its timer while the free slots and the pop-number condition allow, a timed
// one starts popping its enemy, a popping one ends when its enemy is done, the object capacity is full or (Ira) after 5
void GmkEnemyWave::requestPopWaveEnemy(unsigned short gobNum, unsigned short popingNum, unsigned short freeNum, float dt) {
    for (WaveInfo& entry : m_entries) {
        switch (entry.m_state) {
        case 0: {
            unsigned int num = getWavePopNum(entry.m_enemy);
            unsigned int need = entry.m_popInfo.m_partyFlag == 0 ? (num != 0 ? 1 : 0) : num;
            if (freeNum < need) {
                break;
            }
            if (entry.m_popInfo.m_popNumCond != 0 && entry.m_popInfo.m_popNumCond <= gobNum + popingNum) {
                break;
            }
            popingNum += need;
            freeNum -= need;
            entry.m_timer = 0.0f;
            entry.m_state = 1;
            break;
        }
        case 1:
            if (entry.m_timer >= (float)entry.m_popInfo.m_popTimerCond) {
                entry.m_state = 2;
                entry.m_timer = 0.0f;
                GmkEnemy* enemy = entry.m_enemy;
                enemy->m_insts.m_hasPopCond = 1;
                enemy->m_insts.m_isPopCondMatched = 1;
            } else {
                entry.m_timer += dt;
            }
            break;
        case 2: {
            bool timeout = gf::GfGameManager::isGameTypeIra() && entry.m_timer >= 5.0f;
            GmkEnemy* enemy = entry.m_enemy;
            bool done = false;
            if (enemy->m_insts.m_flags & 2) {
                int capacity = gf::GfObjManager::getGfObjCapacity(5);
                if ((capacity > 0 && capacity <= gf::GfObjManager::getObjectNum(5)) || (enemy->m_insts.m_flags & 3) != 3) {
                    done = true;
                } else {
                    done = enemy->m_insts.m_popInfo.isPopFinished();
                }
            }
            if (timeout || done) {
                entry.m_state = 3;
            } else {
                entry.m_timer += dt;
            }
            break;
        }
        }
    }
}

void GmkEnemyWave::onPlayerAccessed(gf::GF_OBJ_HANDLE*) {
    if (!isValid() || m_entries.size() == 0) {
        return;
    }
    if (m_gob != reinterpret_cast<gf::GF_OBJ_HANDLE*>(-1)) {
        gf::GfObjAcc acc(m_gob);
        if (acc.m_obj != nullptr) {
            acc.setUserData(gf::GfObjUserData(0), 0);
        }
        gf::GfObjUtil::destroy(m_gob);
        m_gob = reinterpret_cast<gf::GF_OBJ_HANDLE*>(-1);
    }
    unsigned short condition = getBdatInfo()->m_opCondition;
    if (condition != 0 && !gf::GfGameCond::isGameCond(condition)) {
        const BdatInfo* bdat = getBdatInfo();
        gf::MenuCommonWindowParam param;
        param.m_bdat = gf::GfDataBdat::getFP(gf::BDAT_fld_helpms);
        param.m_msgId = bdat->m_missMsgId;
        gf::GfPlayFactory::createCommonMessage(param);
        return;
    }
    if (getData()->m_accessType != 1) {
        return;
    }
    for (WaveInfo& entry : m_entries) {
        GmkEnemy* enemy = entry.m_enemy;
        enemy->m_insts.reqClearRepopCounter();
        if (gf::GfGameManager::isGameTypeIra()) {
            enemy->m_insts.m_waveExt.m_flags &= ~4;
        }
        entry.m_state = 0;
        entry.m_timer = 0;
    }
    m_seq = &GmkEnemyWave::seqUpdate;
    if (gf::GfGameManager::isGameTypeIra() && m_sealedStone != nullptr) {
        m_sealedStone->m_isWaveActive = true;
    }
    gf::GfGameManager::setStopMainMenuOpenForGimmick(true);
}

void GmkEnemyWave::seqUpdate(float dt) {
    if (gf::GfGameManager::isPlayerDeadSequence()) {
        return;
    }
    const Data* data = getData();
    const BdatInfo* info = getBdatInfo();
    WavePopStatus status;
    getWavePopStatus(status);
    if (!m_isAccCounted && m_acc.isValid()) {
        static_cast<GmkBattleLock*>(m_acc.m_gmk)->m_enemyCount++;
        m_isAccCounted = true;
    }
    if (status.m_isFlagged) {
        m_seq = &GmkEnemyWave::seqAbort;
        return;
    }
    if (status.m_popingNum == 0 && status.m_gobNum == 0 && status.m_waitNum == 0) {
        m_seq = &GmkEnemyWave::seqFinish;
        return;
    }
    float radiusSq = data->m_popRange * data->m_popRange;
    const mm::Vec3* center = m_acc.isValid() ? m_acc.m_gmk->m_pos : m_pos;
    mm::Vec3 diff = *center - gf::GfGameManager::getControlMoverPosition();
    if (diff.dot(diff) >= radiusSq) {
        m_seq = &GmkEnemyWave::seqAbort;
        return;
    }
    int freeNum = info->m_instanceMax - (status.m_gobNum + status.m_popingNum);
    if (freeNum < 0) {
        freeNum = 0;
    }
    requestPopWaveEnemy(status.m_gobNum, status.m_popingNum, freeNum, dt);
    sm_progressInfo.m_restNum = m_entries.size() - status.m_waitNum;
}

void GmkEnemyWave::seqAbort(float) {
    if (gf::GfGameManager::isGameTypeIra() && m_sealedStone != nullptr) {
        m_sealedStone->m_isWaveActive = false;
    }
    if (gf::GfGameManager::isGameTypeIra()) {
        for (WaveInfo& entry : m_entries) {
            entry.m_enemy->pad_1d0.backHome(entry.m_enemy);
        }
    }
    applyPopCondMatchedEnemies(false);
    m_seq = &GmkEnemyWave::seqAbortWait;
}

// waits until its enemies (but the invincible ones) hold no game object, then resets
void GmkEnemyWave::seqAbortWait(float) {
    int num = 0;
    for (const WaveInfo* it = m_entries.begin(); it != m_entries.end(); ++it) {
        const GmkEnemyInsts::BdatInfo& bdat = it->m_enemy->m_insts.m_bdatInfo;
        if (bdat.m_mutekiCondition == 0 && !bdat.m_mutekiQuestFlag.isSet()) {
            unsigned int gobNum = it->m_enemy->getGobInstNum();
            num += it->m_popInfo.m_partyFlag == 0 ? (gobNum != 0 ? 1 : 0) : gobNum;
        }
    }
    if (num != 0) {
        return;
    }
    reset();
    gf::GfGameManager::setStopMainMenuOpenForGimmick(false);
}

void GmkEnemyWave::BdatInfo::create(CBdatWrapper bdat, int row, const AGmkBase& gmk) {
    m_scenarioFlag = ScenarioFlagCond(bdat, row, gmk);
    m_questFlag = QuestFlagCond(bdat, row, gmk);
    m_condition = (unsigned short)Bdat::getValCheck(bdat.m_fp, "Condition", row, 2);
    m_popTime.m_time = (unsigned int)Bdat::getValCheck(bdat.m_fp, "POP_TIME", row, 3);
    m_popWeather.m_weather = (unsigned char)Bdat::getValCheck(bdat.m_fp, "popWeather", row, 1);
    m_instanceMax = (unsigned char)Bdat::getValCheck(bdat.m_fp, "instanceMax", row, 1);
    m_mapGimmickId = (unsigned short)Bdat::getValCheck(bdat.m_fp, "gimmick", row, 2);
    m_onlyOnce = (unsigned char)Bdat::getValCheck(bdat.m_fp, "onlyOnce", row, 1);
    m_nameRadius = (unsigned short)Bdat::getValCheck(bdat.m_fp, "nameRadius", row, 2);
    m_waitTime = (unsigned short)Bdat::getValCheck(bdat.m_fp, "waitTime", row, 2);
    m_sealedStoneIndex = gf::GfGameManager::isGameTypeIra() ? (unsigned short)Bdat::getValCheck(bdat.m_fp, "sealedStonePopID", row, 2) : 0;
    if (gf::GfGameManager::isGameTypeIra()) {
        m_opCondition = (unsigned short)Bdat::getValCheck(bdat.m_fp, "OP_Condition", row, 2);
        m_missMsgId = (unsigned short)Bdat::getValCheck(bdat.m_fp, "missMSG_ID", row, 2);
    }
}

// a gimmick set row's BDAT table name for a kind given by name, as GmkManager::getSheetnameByType reads it (the
// original inlines it with the literal kind name; the name is not the original's)
static inline const char* getSheetnameByKindName(const GmkManager* manager, int id, const char* kindName) {
    mm::mtl::FixStr<256> column;
    column.format("%s_bdat", kindName);
    unsigned char* setFp = manager->m_bdatFp;
    return Bdat::getMember(setFp, column.m_str) != nullptr ? reinterpret_cast<const char*>(Bdat::getValCheck(setFp, column.m_str, id, 7)) : nullptr;
}

GmkEnemyWaveList::GmkEnemyWaveList(unsigned int updateGmkNumPerFrame) : TGmkList(updateGmkNumPerFrame), m_subList(-1) {}

// the second list's BDAT table is the gimmick set's "battleChallenge_bdat" column
void GmkEnemyWaveList::createGmk(void* data) {
    TGmkList::createGmk(data);
    IGmkList::CreateInfo info = getCreateInfo();
    if (info.m_allocHandle.m_handle != 0 && info.m_path.length() != 0) {
        info.m_bdatName.clear();
        IGmkList::CreateInfo subInfo = info;
        subInfo.m_bdatName = getSheetnameByKindName(GmkManager::sys(), static_cast<const GmkSet*>(info.m_param)->m_createInfo.m_bdatId,
                                                    "battleChallenge");
        m_subList.create(subInfo);
    }
}

// ---- GmkBattleChallenge (GmkEnemyList's battle challenge; placeholder slot symbols: see its header)
GmkBattleChallenge* GmkBattleChallenge::sm_activeInstance;
unsigned int GmkBattleChallenge::sm_targetGmkBdatId;
GmkBattleChallenge::State GmkBattleChallenge::sm_battleStatus;

inline GmkEnemyWave* GmkBattleChallenge::getWave(unsigned int index) const {
    const GmkSet* set = getSet();
    GmkEnemyList* enemies = static_cast<GmkEnemyList*>(set->m_gmkLists[GmkEnemy::TYPE]);
    if (enemies == nullptr) {
        return nullptr;
    }
    unsigned int waveIndex = index + getData()->m_waveBegin;
    // through a reference: the original asks the list's count with a virtual call
    GmkEnemyWaveList& waves = enemies->m_waveExt.m_waveList;
    if (waves.getInstNum() <= waveIndex) {
        return nullptr;
    }
    return &waves.m_gmks[waveIndex];
}

// its phantom is made unless the gimmick set says otherwise (on the access's target when there is one); its waves'
// phantoms are released
GmkBattleChallenge::GmkBattleChallenge() : m_phantom(nullptr) {}

inline GmkBattleLock* GmkBattleChallenge::getBattleLock() {
    if (getWaveNum() != 0) {
        GmkEnemyWave* wave = getWave(0);
        if (wave != nullptr && wave->m_acc.isValid()) {
            return static_cast<GmkBattleLock*>(wave->m_acc.m_gmk);
        }
    }
    return nullptr;
}

void GmkBattleChallenge::fn_71006A5E60() {
    const GmkSet* set = getSet();
    if (set == nullptr || !set->m_createInfo.m_flag) {
        AGmkBase* target = getBattleLock();
        if (target != nullptr) {
            m_phantom.create(*target, nullptr, false);
        } else {
            m_phantom.create(*this, nullptr, false);
        }
        m_isAccCounted = false;
    }
}

void GmkBattleChallenge::create(const CreateInfo& info) {
    AGmkBase::create(info);
    fn_71006A5E60();
    for (unsigned int i = 0; i < getWaveNum(); i++) {
        GmkEnemyWave* wave = getWave(i);
        // the phantom taken first: getWave's null result stays a path (a store-first order lets clang drop it)
        GmkPhantom& phantom = wave->m_phantom;
        wave->m_isChallenge = true;
        phantom.dispose();
    }
    m_seq = &GmkBattleChallenge::seqCheckCondition;
}

// starts the challenge once its row's conditions hold and the player is inside its phantom
void GmkBattleChallenge::seqCheckCondition(float) {
    // the original asks the list's CreateInfo here and does not use it
    m_list->getCreateInfo();
    const BdatInfo* info = static_cast<const BdatInfo*>(m_createInfo.m_bdatInfo);
    if (info->m_condition != 0 && !gf::GfGameCond::isGameCond(info->m_condition)) {
        return;
    }
    if (info->m_questFlag.isSet() && !info->m_questFlag.isMatch()) {
        return;
    }
    if (info->m_scenarioFlag.m_scenarioFlagMax != 0 && !info->m_scenarioFlag.isMatch()) {
        return;
    }
    if (!m_phantom.m_isInside) {
        return;
    }
    sm_activeInstance = this;
    if (!m_isAccCounted) {
        GmkBattleLock* lock = getBattleLock();
        if (lock != nullptr) {
            lock->m_enemyCount++;
            m_isAccCounted = true;
        }
    }
    m_result = 0;
    m_seq = &GmkBattleChallenge::seqWaveStart;
}

// the wave it starts is marked started; its row's wait time (none: no limit) is the challenge's timer
void GmkBattleChallenge::seqWaveStart(float) {
    m_seq = &GmkBattleChallenge::seqWaveUpdate;
    GmkEnemyWave* wave = getWave(m_waveCount);
    if (wave != nullptr) {
        wave->m_isStarted = true;
        unsigned short waitTime = wave->getBdatInfo()->m_waitTime;
        m_timer = waitTime != 0 ? (float)waitTime : FLT_MAX;
    }
}

void GmkBattleChallenge::dispose() {
    m_seq = nullptr;
    m_phantom.dispose();
    if (sm_activeInstance == this) {
        terminate();
    }
    AGmkBase::dispose();
}

void GmkBattleChallenge::terminate() {
    sm_battleStatus.clear();
    sm_targetGmkBdatId = 0;
    sm_activeInstance = nullptr;
}

void GmkBattleChallenge::update(float dt) {
    AGmkBase::update(dt);
    if (!m_isPaused) {
        if (m_seq) {
            (this->*m_seq)(dt);
        }
    }
}

void GmkBattleChallenge::debugDraw() const {}

void GmkBattleChallenge::suspendAll(bool pause) {
    m_isPaused = pause;
    unsigned int num = getWaveNum();
    for (unsigned int i = 0; i < num; i++) {
        getWave(i)->m_isPaused = pause;
    }
}

void GmkBattleChallenge::seqWaveUpdate(float dt) {
    updateBattleStatus(false);
    unsigned int clearedNum = 0;
    for (unsigned int i = 0; i < getWaveNum(); i++) {
        if (getWave(i)->m_isCleared) {
            clearedNum = i + 1;
        }
    }
    float timer = m_timer - dt;
    m_timer = timer;
    if (timer <= 0.0f) {
        clearedNum = std::min<unsigned int>(m_waveCount + 1, getWaveNum());
    }
    if (m_waveCount < clearedNum) {
        m_result = timer <= 0.0f ? 1 : 2;
        m_waveCount = clearedNum;
        if (m_waveCount < getWaveNum()) {
            unsigned char* fp = gf::GfDataBdat::getFP(gf::BDAT_FLD_wildcardData);
            Bdat::uVal wait;
            if (timer <= 0.0f) {
                wait.real = 0.0f;
            } else {
                wait.ulong = Bdat::getValCheck(fp, 0, 0x56, 8);
            }
            m_timer = wait.real;
            m_seq = &GmkBattleChallenge::seqWaitNextWave;
        } else {
            m_seq = &GmkBattleChallenge::seqFinish;
            seqFinish(dt);
        }
    }
}

void GmkBattleChallenge::seqFinish(float) {
    updateBattleStatus(true);
    m_seq = nullptr;
}

void GmkBattleChallenge::seqWaitNextWave(float dt) {
    m_timer -= dt;
    if (m_timer < 0.0f) {
        m_seq = &GmkBattleChallenge::seqWaveStart;
    }
}

void GmkBattleChallenge::debugChangeWave(unsigned int) {}

void GmkBattleChallenge::suspend(bool flag) {
    if (sm_activeInstance != nullptr) {
        sm_activeInstance->suspendAll(flag);
    }
}

// ---- GmkBattleChallengeReward (placeholder slot symbols: see its header)
unsigned int GmkBattleChallengeReward::getBdatId_RSC_TboxList() const {
    unsigned char* fp = gf::GfDataBdat::getFP(gf::BDAT_BTL_ChBtl);
    mm::mtl::FixStr<32> column;
    column.format("TresureResource%d", m_index + 1);
    return Bdat::getValCheckU16(fp, column.m_str, m_bdatRow);
}

unsigned int GmkBattleChallengeReward::getBdatId_BTL_ChBtlRewardSet() const {
    unsigned char* fp = gf::GfDataBdat::getFP(gf::BDAT_BTL_ChBtl);
    mm::mtl::FixStr<16> column;
    column.format("TresureSet%d", m_index + 1);
    return Bdat::getValCheckU16(fp, column.m_str, m_bdatRow);
}

void GmkBattleChallengeReward::setTargetable(bool targetable) const {
    if (m_gob != reinterpret_cast<gf::GF_OBJ_HANDLE*>(-1)) {
        fn_7100682930(m_gob, targetable);
    }
}

void GmkBattleChallengeReward::initWaitPopTime(float waitTime) {
    m_waitTime = waitTime;
    m_timer = 0.0f;
    m_seq = &GmkBattleChallengeReward::seqWaitPop;
}

void GmkBattleChallengeReward::seqWaitPop(float dt) {
    m_timer += dt;
    if (m_timer > m_waitTime) {
        if (m_gob == reinterpret_cast<gf::GF_OBJ_HANDLE*>(-1)) {
            createTboxGobInst();
        }
        m_seq = &GmkBattleChallengeReward::seqWait;
    }
}

void GmkBattleChallengeReward::dispose() {
    m_isAccessed = false;
    if (m_gob != reinterpret_cast<gf::GF_OBJ_HANDLE*>(-1)) {
        gf::GfObjAcc acc(m_gob);
        if (acc.m_obj != nullptr) {
            acc.setUserData(gf::GfObjUserData(0), 0);
        }
        gf::GfObjUtil::destroy(m_gob);
        m_gob = reinterpret_cast<gf::GF_OBJ_HANDLE*>(-1);
    }
    AGmkBase::dispose();
}

void GmkBattleChallengeReward::update(float dt) {
    AGmkBase::update(dt);
    if (m_seq) {
        (this->*m_seq)(dt);
    }
}

void GmkBattleChallengeReward::debugDraw() const {
    if (!isValid()) {
        return;
    }
    mm::Vec3 dir = mm::Vec3::unitZ;
    mm::Mat44 rot;
    rot.setRotXYZ(m_pos[1]);
    mm::Vec3 end = m_pos[0] + mm::Vec3(dir.x * rot.m[0][0] + dir.y * rot.m[1][0] + dir.z * rot.m[2][0] + rot.m[3][0],
                                       dir.x * rot.m[0][1] + dir.y * rot.m[1][1] + dir.z * rot.m[2][1] + rot.m[3][1],
                                       dir.x * rot.m[0][2] + dir.y * rot.m[1][2] + dir.z * rot.m[2][2] + rot.m[3][2]);
    const mm::Col3& col = mm::Col3::green;
    fw::debug::drawArrow(m_pos[0], end, mm::Col4(col.r, col.g, col.b, 1.0f));
}

void GmkBattleChallengeReward::validateDisp() const {
    gf::GF_OBJ_HANDLE* gob = m_gob;
    if (gob == reinterpret_cast<gf::GF_OBJ_HANDLE*>(-1)) {
        return;
    }
    {
        bool disp;
        if (m_isDispOn) {
            // the original calls getGmkType here and drops its answer
            getGmkType();
            disp = true;
        } else {
            disp = false;
        }
        gf::GfObjAcc acc(gob);
        if (acc.m_obj != nullptr) {
            acc.setDisp(gf::OBJDISP(8), disp);
        }
    }
    bool active;
    if (m_isDispOn) {
        // the original calls getGmkType here and drops its answer
        getGmkType();
        active = true;
    } else {
        active = false;
    }
    gf::GfObjAcc acc(m_gob);
    if (gf::GfObj* obj = acc.getObj()) {
        if (gf::GfComBehaviorGmk* behavior = obj->getComponent<gf::GfComBehaviorGmk>(gf::GFCOM_SLOT_BEHAVIOR)) {
            behavior->setActivateCollison(active);
        }
    }
}

void GmkBattleChallengeReward::createTboxGobInst() {
    m_isAccessed = false;
    if (m_gob != reinterpret_cast<gf::GF_OBJ_HANDLE*>(-1)) {
        gf::GfObjAcc acc(m_gob);
        if (acc.m_obj != nullptr) {
            acc.setUserData(gf::GfObjUserData(0), 0);
        }
        gf::GfObjUtil::destroy(m_gob);
        m_gob = reinterpret_cast<gf::GF_OBJ_HANDLE*>(-1);
    }
    CBdatWrapper bdat(gf::GfDataBdat::getFP(gf::BDAT_BTL_ChBtl));
    m_gob = gf::GfObjFactory::createGmkTboxBattleChallenge(bdat, m_bdatRow, getBdatId_RSC_TboxList());
    setGobUserData(m_gob, this);
    gf::GF_OBJ_HANDLE* handle = m_gob;
    // the original calls getGmkType here and drops its answer
    getGmkType();
    {
        gf::GfObjAcc acc(handle);
        if (acc.m_obj != nullptr) {
            acc.setDisp(gf::OBJDISP(8), true);
        }
    }
    gf::GfObjSetupGimmick* setup = getSetupOf<gf::GfObjSetupGimmick>(gf::GfObjManager::getObjInfo(m_gob), 8);
    const mm::Vec3* xform = m_pos;
    setup->m_initialPos = xform[0];
    setup->m_initialRot = xform[1];
    setup->m_stateName = "S_drop";
    setTargetable(true);
}

void GmkBattleChallengeReward::onGobEvent(gf::IGfObjListener::OBJEVT event, gf::GF_OBJ_HANDLE* handle) {
    if (event == gf::IGfObjListener::OBJEVT(3) && handle != reinterpret_cast<gf::GF_OBJ_HANDLE*>(-1)) {
        gf::GfObjAcc acc(handle);
        if (acc.m_obj != nullptr) {
            acc.setUserData(gf::GfObjUserData(0), 0);
        }
    }
    if (event == gf::IGfObjListener::OBJEVT(3) && m_gob != reinterpret_cast<gf::GF_OBJ_HANDLE*>(-1)) {
        gf::GfObjAcc acc(m_gob);
        if (acc.m_obj != nullptr) {
            acc.setUserData(gf::GfObjUserData(0), 0);
        }
        gf::GfObjUtil::destroy(m_gob);
        m_gob = reinterpret_cast<gf::GF_OBJ_HANDLE*>(-1);
    }
}

void GmkBattleChallengeReward::seqWait(float) {
    if (m_isAccessed) {
        m_timer = 0.0f;
        m_seq = &GmkBattleChallengeReward::seqDepopWait;
    }
}

void GmkBattleChallengeReward::seqDepopWait(float dt) {
    unsigned char* fp = gf::GfDataBdat::getFP(gf::BDAT_FLD_wildcardData);
    unsigned int value = Bdat::getValCheck(fp, 0, 0x52, 8);
    float waitTime = __builtin_bit_cast(float, value);
    m_timer += dt;
    if (m_timer > waitTime) {
        gf::GF_OBJ_HANDLE* gob = m_gob;
        if (gob != reinterpret_cast<gf::GF_OBJ_HANDLE*>(-1)) {
            gf::GfObjAcc acc(gob);
            if (acc.getObj() != nullptr && !acc.isDestroy() && !acc.testFlag(17)) {
                gf::SCOM_DESTROY_GAME_OBJ::create(gob, 1.0f, 0);
            }
        }
        m_seq = nullptr;
    }
}

GmkBattleChallengeReward::GmkBattleChallengeReward() {}
gmk::GmkType GmkBattleChallengeReward::getGmkType() const { return TYPE; }

bool GmkBattleChallengeReward::isValid() const { return m_list != nullptr && m_createInfo.m_data != nullptr; }

void GmkBattleChallengeReward::onPlayerAccessed(gf::GF_OBJ_HANDLE*) {
    m_isAccessed = true;
}

// ---- GmkBattleChallengePortal (placeholder slot symbols: see its header)
void GmkBattleChallengePortal::BdatInfo::create(CBdatWrapper bdat, int row, const AGmkBase& gmk) {
    m_scenarioFlag = ScenarioFlagCond(bdat, row, gmk);
    m_questFlag = QuestFlagCond(bdat, row, gmk);
    m_timeRange.m_time = (unsigned short)Bdat::getValCheck(bdat.m_fp, "TimeRange", row, 2);
    m_condition = Bdat::getValCheckU16(bdat.m_fp, "Condition", row);
    unsigned int visibleXZ = Bdat::getValCheckU16(bdat.m_fp, "Visible_XZ", row);
    unsigned short visibleY = Bdat::getValCheckU16(bdat.m_fp, "Visible_Y", row);
    m_visibleXZSq = (float)visibleXZ * (float)visibleXZ;
    m_visibleYSq = (float)visibleY * (float)visibleY;
    unsigned short invisibleXZ = Bdat::getValCheckU16(bdat.m_fp, "Invisible_XZ", row);
    if (invisibleXZ <= visibleXZ) {
        invisibleXZ = visibleXZ + 1;
    }
    unsigned short invisibleY = Bdat::getValCheckU16(bdat.m_fp, "Invisible_Y", row);
    if (invisibleY <= visibleY) {
        invisibleY = visibleY + 1;
    }
    m_invisibleXZSq = (float)invisibleXZ * (float)invisibleXZ;
    m_invisibleYSq = (float)invisibleY * (float)invisibleY;
}

bool GmkBattleChallengePortal::BdatInfo::isPopCommonCondMatched(const AGmkBase&) const {
    if (m_scenarioFlag.m_scenarioFlagMax != 0 && !m_scenarioFlag.isMatch()) {
        return false;
    }
    if (m_questFlag.isSet() && !m_questFlag.isMatch()) {
        return false;
    }
    if (m_timeRange.m_time != 0 && !m_timeRange.isMatch()) {
        return false;
    }
    if (m_condition != 0 && !gf::GfGameCond::isGameCond(m_condition)) {
        return false;
    }
    return true;
}

void GmkBattleChallengePortal::seqValidateResHandle(float) {
    fw::EffectPack* pack = gf::GfFieldManager::getEffectPack();
    if (pack == nullptr) {
        return;
    }
    m_portalEffect[0] = mm::mtl::PtrSingleton<fw::EffectManager>::sys()->search("ex_portal_01", pack);
    if (m_portalEffect[0] == nullptr) {
        return;
    }
    m_portalEffect[1] = mm::mtl::PtrSingleton<fw::EffectManager>::sys()->search("ex_portal_02", pack);
    if (m_portalEffect[1] == nullptr) {
        return;
    }
    m_seq = &GmkBattleChallengePortal::seqUpdate;
}

void GmkBattleChallengePortal::dispose() {
    if (m_gob != reinterpret_cast<gf::GF_OBJ_HANDLE*>(-1)) {
        gf::GfObjAcc acc(m_gob);
        if (acc.m_obj != nullptr) {
            acc.setUserData(gf::GfObjUserData(0), 0);
        }
        gf::GfObjUtil::destroy(m_gob);
        m_gob = reinterpret_cast<gf::GF_OBJ_HANDLE*>(-1);
        mm::mtl::PtrSingleton<fw::EffectManager>::sys()->kill(m_effectHandle[0]);
        m_effectHandle[0] = 0;
        mm::mtl::PtrSingleton<fw::EffectManager>::sys()->kill(m_effectHandle[1]);
        m_effectHandle[1] = 0;
    }
    AGmkBase::dispose();
}

void GmkBattleChallengePortal::disposeGobInst(bool fade) {
    gf::GF_OBJ_HANDLE* gob = m_gob;
    if (gob == reinterpret_cast<gf::GF_OBJ_HANDLE*>(-1)) {
        return;
    }
    if (fade) {
        gf::GfObjAcc acc(gob);
        if (acc.getObj() != nullptr && !acc.isDestroy() && !acc.testFlag(0x11)) {
            gf::SCOM_DESTROY_GAME_OBJ::create(gob, 1.0f, 0);
        }
    } else {
        gf::GfObjAcc acc(gob);
        if (acc.m_obj != nullptr) {
            acc.setUserData(gf::GfObjUserData(0), 0);
        }
        gf::GfObjUtil::destroy(m_gob);
        m_gob = reinterpret_cast<gf::GF_OBJ_HANDLE*>(-1);
    }
    for (int i = 0; i < 2; i++) {
        if (fade) {
            mm::mtl::PtrSingleton<fw::EffectManager>::sys()->fadeOutDead(m_effectHandle[i]);
        } else {
            mm::mtl::PtrSingleton<fw::EffectManager>::sys()->kill(m_effectHandle[i]);
        }
        m_effectHandle[i] = 0;
    }
}

void GmkBattleChallengePortal::update(float dt) {
    if (isValid()) {
        AGmkBase::update(dt);
        if (m_seq) {
            (this->*m_seq)(dt);
        }
    }
}

void GmkBattleChallengePortal::debugDraw() const {
    if (!isValid()) {
        return;
    }
    mm::Vec3 dir = mm::Vec3::unitZ;
    mm::Mat44 rot;
    rot.setRotXYZ(m_pos[1]);
    mm::Vec3 end = m_pos[0] + mm::Vec3(dir.x * rot.m[0][0] + dir.y * rot.m[1][0] + dir.z * rot.m[2][0] + rot.m[3][0],
                                       dir.x * rot.m[0][1] + dir.y * rot.m[1][1] + dir.z * rot.m[2][1] + rot.m[3][1],
                                       dir.x * rot.m[0][2] + dir.y * rot.m[1][2] + dir.z * rot.m[2][2] + rot.m[3][2]);
    const mm::Col3& col = mm::Col3::green;
    fw::debug::drawArrow(m_pos[0], end, mm::Col4(col.r, col.g, col.b, 1.0f));
}

bool GmkBattleChallengePortal::isPopCondMatchedExceptDist() const {
    if (isValid()) {
        return getBdatInfo()->isPopCommonCondMatched(*this);
    }
    return false;
}

void GmkBattleChallengePortal::createGobInst() {
    const GmkSet* set = getSet();
    if (set != nullptr && set->m_createInfo.m_flag) {
        return;
    }
    disposeGobInst(false);
    CBdatWrapper bdat(m_list->getBindedBdatFp());
    m_gob = gf::GfObjFactory::createGmkNpc(bdat, m_createInfo.m_bdatId);
    if (m_gob == reinterpret_cast<gf::GF_OBJ_HANDLE*>(-1)) {
        return;
    }
    setGobUserData(m_gob, this);
    gf::GfObjSetupNpc* setup = mm::mtl::rttiCast<gf::GfObjSetupNpc>(gf::GfObjManager::getObjInfo(m_gob)->m_setup);
    // m_pos points at the gimmick's Xform: its position, then its rotation (only the y angle is taken)
    const mm::Vec3* xform = m_pos;
    float rotY = xform[1].y;
    setup->m_initialPos.x = xform[0].x;
    setup->m_initialPos.y = xform[0].y;
    setup->m_initialPos.z = xform[0].z;
    setup->m_initialRot.x = 0.0f;
    setup->m_initialRot.y = rotY;
    setup->m_initialRot.z = 0.0f;
    createEffect(0);
}

bool GmkBattleChallengePortal::createEffect(unsigned int index) {
    unsigned int& handle = m_effectHandle[index];
    handle = mm::mtl::PtrSingleton<fw::EffectManager>::sys()->create(m_portalEffect[index], true);
    if (handle == 0) {
        return false;
    }
    mm::mtl::PtrSingleton<fw::EffectManager>::sys()->setCategory(handle, fw::EF_CATEGORY(1));
    effect::SendParam param;
    getMatrix(param.m_mtx, false);
    mm::mtl::PtrSingleton<fw::EffectManager>::sys()->setParam(handle, &param);
    return true;
}

bool GmkBattleChallengePortal::canPopGobInst() const {
    bool result = false;
    if (m_gob == reinterpret_cast<gf::GF_OBJ_HANDLE*>(-1)) {
        const BdatInfo* info = getBdatInfo();
        if (info->isPopCommonCondMatched(*this) && isInsideVisibleDist(*m_pos, info) && !isOutsideInvisibleDist(*m_pos, info)) {
            result = true;
        }
    }
    return result;
}

bool GmkBattleChallengePortal::canDepopGobInst() const {
    if (m_gob != reinterpret_cast<gf::GF_OBJ_HANDLE*>(-1)) {
        const BdatInfo* info = getBdatInfo();
        if (!info->isPopCommonCondMatched(*this) || isOutsideInvisibleDist(*m_pos, info)) {
            return true;
        }
    }
    return false;
}

void GmkBattleChallengePortal::seqUpdate(float) {
    if (canPopGobInst()) {
        createGobInst();
    } else if (canDepopGobInst()) {
        disposeGobInst(true);
    }
}

void GmkBattleChallengePortal::seqOpen(float) {
    createEffect(1);
    unsigned int mapId = gf::GfGameManager::getMapID();
    unsigned int se;
    switch (mapId) {
    default:
        se = 0;
        break;
    case 3:
        se = 0xD;
        break;
    case 9:
        se = 0x10;
        break;
    case 0x3A:
        se = 2;
        break;
    }
    if (fw::SoundManager* sound = mm::mtl::PtrSingleton<fw::SoundManager>::sys()) {
        if (gf::GfFieldSound* fieldSound = mm::mtl::PtrSingleton<gf::GfFieldSound>::sys()) {
            sound->playSe(se, fieldSound->getMapPack(), 1.0f, fw::SoundCategory(0));
            Bdat::uVal wait;
            wait.ulong = Bdat::getValCheck(gf::GfDataBdat::getFP(gf::BDAT_FLD_wildcardData), 0, 0x55, 8);
            m_timer = wait.real;
            m_seq = &GmkBattleChallengePortal::seqWait;
        }
    }
}

void GmkBattleChallengePortal::seqFinish(float) {}

void GmkBattleChallengePortal::onGobEvent(gf::IGfObjListener::OBJEVT event, gf::GF_OBJ_HANDLE* handle) {
    if (event == gf::IGfObjListener::OBJEVT(3) && handle != reinterpret_cast<gf::GF_OBJ_HANDLE*>(-1)) {
        gf::GfObjAcc acc(handle);
        if (acc.m_obj != nullptr) {
            acc.setUserData(gf::GfObjUserData(0), 0);
        }
    }
    if (event == gf::IGfObjListener::OBJEVT(3) && m_gob != reinterpret_cast<gf::GF_OBJ_HANDLE*>(-1)) {
        gf::GfObjAcc acc(m_gob);
        if (acc.m_obj != nullptr) {
            acc.setUserData(gf::GfObjUserData(0), 0);
        }
        gf::GfObjUtil::destroy(m_gob);
        m_gob = reinterpret_cast<gf::GF_OBJ_HANDLE*>(-1);
        mm::mtl::PtrSingleton<fw::EffectManager>::sys()->kill(m_effectHandle[0]);
        m_effectHandle[0] = 0;
        mm::mtl::PtrSingleton<fw::EffectManager>::sys()->kill(m_effectHandle[1]);
        m_effectHandle[1] = 0;
    }
}

void GmkBattleChallengePortal::seqWait(float dt) {
    m_timer -= dt;
    if (m_timer <= 0.0f) {
        m_seq = &GmkBattleChallengePortal::seqFinish;
    }
}

GmkBattleChallengePortal::GmkBattleChallengePortal()
    : m_gob(reinterpret_cast<gf::GF_OBJ_HANDLE*>(-1)) {
    m_effectHandle[0] = 0;
    m_effectHandle[1] = 0;
    m_seq = &GmkBattleChallengePortal::seqValidateResHandle;
}

gmk::GmkType GmkBattleChallengePortal::getGmkType() const { return TYPE; }

bool GmkBattleChallengePortal::isValid() const { return m_list != nullptr && m_createInfo.m_data != nullptr; }

// ---- GmkCamp, GmkSealedStone (placeholder slot symbols: see their headers)
bool GmkCamp::BdatInfo::isCondMatched() const {
    if (m_condition != 0 && !gf::GfGameCond::isGameCond(m_condition)) {
        return false;
    }
    return true;
}

void GmkCamp::create(const CreateInfo& info) {
    AGmkBase::create(info);
    unsigned char* fp = gf::GfDataBdat::getFP(gf::BDAT_FLD_wildcardData);
    unsigned int dist = Bdat::getValCheck(fp, 0, 0x58, 8);
    float popDist = __builtin_bit_cast(float, dist);
    m_popDistSq = popDist * popDist;
    unsigned int value = Bdat::getValCheck(fp, 0, 0x5B, 8);
    pad_58 = __builtin_bit_cast(float, value);
}

void GmkCamp::dispose() {
    if (m_gob != reinterpret_cast<gf::GF_OBJ_HANDLE*>(-1)) {
        gf::GfObjAcc acc(m_gob);
        if (acc.m_obj != nullptr) {
            acc.setUserData(gf::GfObjUserData(0), 0);
        }
        gf::GfObjUtil::destroy(m_gob);
        m_gob = reinterpret_cast<gf::GF_OBJ_HANDLE*>(-1);
    }
    AGmkBase::dispose();
}

void GmkCamp::update(float) {
    debugUpdateMmf();
    if (!isValid()) {
        return;
    }
    if (getBdatInfo()->isCondMatched()) {
        const mm::Vec3* pos = m_pos;
        float distSq = m_popDistSq;
        if (DistCond::isMatch(distSq, *pos)) {
            if (!hasGob()) {
                createGfObjHandle();
            }
            return;
        }
    }
    if (hasGob()) {
        gf::GfObjAcc acc(m_gob);
        if (acc.m_obj != nullptr) {
            acc.setUserData(gf::GfObjUserData(0), 0);
        }
        gf::GfObjUtil::destroy(m_gob);
        m_gob = reinterpret_cast<gf::GF_OBJ_HANDLE*>(-1);
    }
}

void GmkCamp::createGfObjHandle() {
    const GmkSet* set = getSet();
    if (set != nullptr && set->m_createInfo.m_flag) {
        return;
    }
    if (m_gob != reinterpret_cast<gf::GF_OBJ_HANDLE*>(-1)) {
        gf::GfObjAcc acc(m_gob);
        if (acc.m_obj != nullptr) {
            acc.setUserData(gf::GfObjUserData(0), 0);
        }
        gf::GfObjUtil::destroy(m_gob);
        m_gob = reinterpret_cast<gf::GF_OBJ_HANDLE*>(-1);
    }
    {
        CBdatWrapper bdat(m_list->getBindedBdatFp());
        m_gob = gf::GfObjFactory::createGmkCollection(bdat, m_createInfo.m_bdatId);
        setGobUserData(m_gob, this);
        {
            gf::GF_OBJ_HANDLE* handle = m_gob;
            // the original calls getGmkType here and drops its answer
            getGmkType();
            gf::GfObjAcc acc(handle);
            if (acc.m_obj != nullptr) {
                acc.setDisp(gf::OBJDISP(8), true);
            }
        }
        fn_7100682930(m_gob, true);
    }
    gf::GfObjSetupGimmick* setup = mm::mtl::rttiCast<gf::GfObjSetupGimmick>(gf::GfObjManager::getObjInfo(m_gob)->m_setup);
    const mm::Vec3* xform = m_pos;
    setup->m_initialPos = xform[0];
    setup->m_initialRot = xform[1];
}

void GmkCamp::debugDraw() const { AGmkBase::debugDraw(); }

// the camp is found: its flag is set, the camp event plays at its position and turn, the quest is told
void GmkCamp::onPlayerAccessed(gf::GF_OBJ_HANDLE*) {
    gf::GfGameFlag::setLocal(1, m_createInfo.m_bdatId + 0xD869, 1);
    gf::GfPlayFactory::createCampEvent(gf::GfDataEvent::getEventID("campfev001"), m_pos[0], m_pos[1].y);
    int bdatId = m_createInfo.m_bdatId;
    gf::GfQuestUtil::getGimmickTaskEndCheck(TYPE, bdatId);
    gf::SCOM_QUEST_GIMMICK::createCamp(bdatId, 0.0f);
}

bool GmkCamp::isFound() const { return gf::GfGameFlag::getLocal(1, m_createInfo.m_bdatId + 0xD869) != 0; }

GmkCamp::GmkCamp() {}

gmk::GmkType GmkCamp::getGmkType() const { return TYPE; }

void GmkSealedStone::BdatInfo::create(CBdatWrapper bdat, int row, const AGmkBase& gmk) {
    m_feedbackEffectName = reinterpret_cast<const char*>(Bdat::getValCheck(bdat.m_fp, "FeedbackEffectName", row, 7));
    m_finishEffectName = reinterpret_cast<const char*>(Bdat::getValCheck(bdat.m_fp, "FinishEffectName", row, 7));
    Bdat::uVal waitTime;
    waitTime.uint = (unsigned int)Bdat::getValCheck(bdat.m_fp, "FinishWaitTime", row, 8);
    m_finishWaitTime = waitTime.real;
    unsigned int visibleXZ = Bdat::getValCheckU16(bdat.m_fp, "Visible_XZ", row);
    unsigned short visibleY = Bdat::getValCheckU16(bdat.m_fp, "Visible_Y", row);
    m_visibleXZSq = (float)visibleXZ * (float)visibleXZ;
    m_visibleYSq = (float)visibleY * (float)visibleY;
    unsigned short invisibleXZ = Bdat::getValCheckU16(bdat.m_fp, "Invisible_XZ", row);
    if (invisibleXZ <= visibleXZ) {
        invisibleXZ = visibleXZ + 1;
    }
    unsigned short invisibleY = Bdat::getValCheckU16(bdat.m_fp, "Invisible_Y", row);
    if (invisibleY <= visibleY) {
        invisibleY = visibleY + 1;
    }
    m_invisibleXZSq = (float)invisibleXZ * (float)invisibleXZ;
    m_invisibleYSq = (float)invisibleY * (float)invisibleY;
    if (Bdat::getMember(bdat.m_fp, "Priority") != nullptr) {
        m_priority = (unsigned char)Bdat::getValCheck(bdat.m_fp, "Priority", row, 1);
    }
    Bdat::uVal scale;
    scale.uint = (unsigned int)Bdat::getValCheck(bdat.m_fp, "EffectScale", row, 8);
    m_effectScale = scale.real;
    Bdat::uVal x, y, z;
    x.uint = (unsigned int)Bdat::getValCheck(bdat.m_fp, "EffectOffsetX", row, 8);
    y.uint = (unsigned int)Bdat::getValCheck(bdat.m_fp, "EffectOffsetY", row, 8);
    z.uint = (unsigned int)Bdat::getValCheck(bdat.m_fp, "EffectOffsetZ", row, 8);
    m_effectOffset.x = x.real;
    m_effectOffset.y = y.real;
    m_effectOffset.z = z.real;
}

void GmkSealedStone::create(const CreateInfo& info) {
    AGmkBase::create(info);
    gf::GfDataBdat::getFP(gf::BDAT_FLD_wildcardData);
    m_seq = &GmkSealedStone::seqValidateResHandle;
}

void GmkSealedStone::seqValidateResHandle(float) { m_seq = &GmkSealedStone::seqUpdate; }

void GmkSealedStone::dispose() {
    if (m_effectHandle != 0) {
        mm::mtl::PtrSingleton<fw::EffectManager>::sys()->remove(m_effectHandle);
        m_effectHandle = 0;
    }
    disposeGobInst(false);
    AGmkBase::dispose();
}

void GmkSealedStone::disposeGobInst(bool fade) {
    gf::GF_OBJ_HANDLE* gob = m_gob;
    if (gob == reinterpret_cast<gf::GF_OBJ_HANDLE*>(-1)) {
        return;
    }
    if (fade) {
        float wait = m_disposeWait;
        unsigned int arg = m_disposeArg;
        gf::GfObjAcc acc(gob);
        if (acc.getObj() != nullptr && !acc.isDestroy() && !acc.testFlag(0x11)) {
            gf::SCOM_DESTROY_GAME_OBJ::create(gob, wait, arg);
        }
        m_disposeWait = 0.0f;
    } else {
        {
            gf::GfObjAcc acc(gob);
            if (acc.m_obj != nullptr) {
                acc.setUserData(gf::GfObjUserData(0), 0);
            }
        }
        gmk::disposeGobInst(m_gob, 0.0f);
        m_gob = reinterpret_cast<gf::GF_OBJ_HANDLE*>(-1);
    }
}

void GmkSealedStone::update(float dt) {
    debugUpdateMmf();
    if (!isValid()) {
        return;
    }
    if (m_seq) {
        (this->*m_seq)(dt);
    }
    if (!isInterestPosExist()) {
        return;
    }
    if (canPopGobInst()) {
        createGobInst();
    } else if (canDepopGobInst()) {
        disposeGobInst(true);
    }
}

void GmkSealedStone::debugDraw() const { AGmkBase::debugDraw(); }

void GmkSealedStone::seqUpdate(float) {}

bool GmkSealedStone::canPopGobInst() const {
    if (m_gob == reinterpret_cast<gf::GF_OBJ_HANDLE*>(-1)) {
        const BdatInfo* info = getBdatInfo();
        if (isInsideVisibleDist(*m_pos, info)) {
            return !(m_progress >= 1.0f);
        }
    }
    return false;
}

// beyond the row's Invisible distances, or once the progress reached 1 (2.0.0's symbols name it)
bool GmkSealedStone::canDepopGobInst() const {
    if (m_gob == reinterpret_cast<gf::GF_OBJ_HANDLE*>(-1)) {
        return false;
    }
    const BdatInfo* info = getBdatInfo();
    if (isOutsideInvisibleDist(*m_pos, info)) {
        return true;
    }
    if (m_progress >= 1.0f) {
        return true;
    }
    return false;
}

void GmkSealedStone::createGobInst() {
    const GmkSet* set = getSet();
    if (set != nullptr && set->m_createInfo.m_flag) {
        return;
    }
    disposeGobInst(false);
    {
        CBdatWrapper bdat(m_list->getBindedBdatFp());
        m_gob = gf::GfObjFactory::createGmkMapObj(bdat, m_createInfo.m_bdatId);
        setGobUserData(m_gob, this);
        gf::GF_OBJ_HANDLE* handle = m_gob;
        if (handle != reinterpret_cast<gf::GF_OBJ_HANDLE*>(-1)) {
            bool disp = m_isDisp;
            if (disp) {
                getGmkType();
            }
            gf::GfObjAcc acc(handle);
            if (acc.m_obj != nullptr) {
                acc.setDisp(gf::OBJDISP(8), disp);
            }
        }
    }
    gf::GfObjSetupGimmick* setup = getSetupOf<gf::GfObjSetupGimmick>(gf::GfObjManager::getObjInfo(m_gob), 8);
    const mm::Vec3* xform = m_pos;
    setup->m_initialPos = xform[0];
    setup->m_initialRot = xform[1];
    setup->setInitialScale(m_pos[2].x);
}

void GmkSealedStone::onGobEvent(gf::IGfObjListener::OBJEVT event, gf::GF_OBJ_HANDLE* handle) {
    if (event == gf::IGfObjListener::OBJEVT(3) && handle != reinterpret_cast<gf::GF_OBJ_HANDLE*>(-1)) {
        gf::GfObjAcc acc(handle);
        if (acc.m_obj != nullptr) {
            acc.setUserData(gf::GfObjUserData(0), 0);
        }
    }
    if (event == gf::IGfObjListener::OBJEVT(3)) {
        disposeGobInst(false);
    }
}

void GmkSealedStoneList::postDelayedUpdateProgress(GmkSealedStone* stone, float progress, float delay) const {
    if (m_notifies.size() >= 8) {
        m_notifies.erase(std::min_element(m_notifies.begin(), m_notifies.end(),
                                          [](const NotifyProgress& a, const NotifyProgress& b) {
                                              return a.m_progress < b.m_progress;
                                          }));
    }
    float time = m_time + delay;
    mm::mtl::FixedQueue<NotifyProgress, 8>::iterator it =
        std::lower_bound(m_notifies.begin(), m_notifies.end(), time,
                         [](const NotifyProgress& notify, float t) { return notify.m_time < t; });
    NotifyProgress notify = {stone, progress, time};
    m_notifies.insert(it, notify);
}

// a new progress while it runs: the finishing sound and effect at 1 (and it stops), the feedback ones in between
void GmkSealedStone::updateProgress(float progress) {
    if (m_seq != &GmkSealedStone::seqUpdate || !m_isWaveActive) {
        return;
    }
    float prev = m_progress;
    m_progress = progress;
    if (prev != progress) {
        const BdatInfo* info;
        if (progress == 1.0f) {
            if (fw::SoundManager* sound = mm::mtl::PtrSingleton<fw::SoundManager>::sys()) {
                if (gf::GfFieldSound* fieldSound = mm::mtl::PtrSingleton<gf::GfFieldSound>::sys()) {
                    sound->playSe(0x18, fieldSound->getMapPack(), 1.0f, fw::SoundCategory(0));
                }
            }
            info = getBdatInfo();
            createEffect(info->m_finishEffectName);
            m_seq = nullptr;
        } else if (progress > 0.0f && progress < 1.0f) {
            if (fw::SoundManager* sound = mm::mtl::PtrSingleton<fw::SoundManager>::sys()) {
                if (gf::GfFieldSound* fieldSound = mm::mtl::PtrSingleton<gf::GfFieldSound>::sys()) {
                    sound->playSe(0x17, fieldSound->getMapPack(), 1.0f, fw::SoundCategory(0));
                }
            }
            info = getBdatInfo();
            createEffect(info->m_feedbackEffectName);
        }
    }
}

GmkSealedStone::GmkSealedStone() {}

gmk::GmkType GmkSealedStone::getGmkType() const { return TYPE; }

// ---- GmkSealedStoneList (the list of kind 0x3F; placeholder slot symbols)
void GmkSealedStoneList::create(const IGmkList::CreateInfo& info) {
    TGmkList::create(info);
#line 641 "D:/Monolithsoft/BF2/prog/application/BF2\\gmk/gmk_sealed_stone/gmk_sealed_stone_impl.h"
    m_effects = new (gf::getAllocator(gf::ALLOCATOR(0)), GF_NEW_FILE, GF_NEW_LINE, 8) GmkSealedStoneEnergyEffectManager();
    m_effects->create();
}

void GmkSealedStoneList::dispose() {
    if (m_effects != nullptr) {
        m_effects->dispose();
        if (m_effects != nullptr) {
            delete m_effects;
            m_effects = nullptr;
        }
    }
    m_notifies.clear();
    m_time = 0.0f;
    TGmkList::dispose();
}

inline void GmkSealedStoneEnergyEffectManager::create() {
    dispose();
    if (fw::EffectPack* pack = gf::GfFieldManager::getEffectPack()) {
        m_effectRes = mm::mtl::PtrSingleton<fw::EffectManager>::sys()->search("ma40a_01_140_dlc", pack);
    }
    m_entries.reserve(32);
}

inline void GmkSealedStoneEnergyEffectManager::dispose() {
    if (!m_entries.empty()) {
        for (EffectInfo& entry : m_entries) {
            mm::mtl::PtrSingleton<fw::EffectManager>::sys()->kill(entry.m_effectHandle);
        }
        m_entries.clear();
    }
}

}  // namespace gmk
// out of line in the original (update and createEffect call them; neither is written yet)
template mm::mtl::Vector<gmk::GmkSealedStoneEnergyEffectManager::EffectInfo>::iterator
mm::mtl::Vector<gmk::GmkSealedStoneEnergyEffectManager::EffectInfo>::erase(gmk::GmkSealedStoneEnergyEffectManager::EffectInfo*);
template void mm::mtl::Vector<gmk::GmkSealedStoneEnergyEffectManager::EffectInfo>::push_back(
    const gmk::GmkSealedStoneEnergyEffectManager::EffectInfo&);
namespace gmk {

// passes on the notifications whose time has come
void GmkSealedStoneList::update(float dt) {
    TGmkList::update(dt);
    if (m_effects != nullptr) {
        m_effects->update(dt);
    }
    m_time += dt;
    while (!m_notifies.empty()) {
        const NotifyProgress& notify = m_notifies[0];
        if (notify.m_time > m_time) {
            break;
        }
        notify.m_stone->updateProgress(notify.m_progress);
        m_notifies.pop();
    }
}

GmkSealedStoneList::~GmkSealedStoneList() { dispose(); }

// ---- GmkMplusFieldGimmick, GmkMplusEscortGimmick (Switch 2 only; kinds 0x40 and 0x41 of GmkSet::createGmkLists)
void GmkMplusFieldGimmick::BdatInfo::create(unsigned char* fp, int row, const AGmkBase& gmk) {
    m_condition = (unsigned short)Bdat::getValCheck(fp, "Condition", row, 2);
    m_distThreshold = (unsigned char)Bdat::getValCheck(fp, "distThreshold", row, 1);
    m_waveNo = (unsigned char)Bdat::getValCheck(fp, "waveNo", row, 1);
    unsigned short rscId = Bdat::getValCheck(fp, "RSC_ID", row, 2);
    unsigned char* rscFp = gf::GfDataBdat::getFP(gf::BDAT_RSC_MPlusGmkList);
    unsigned short visibleR = Bdat::getValCheck(rscFp, "visible_Radius", rscId, 2);
    m_visibleRadiusSq = (float)visibleR * (float)visibleR;
    unsigned short invisibleR = Bdat::getValCheck(rscFp, "invisible_Radius", rscId, 2);
    m_invisibleRadiusSq = (float)invisibleR * (float)invisibleR;
    Bdat::uVal waitTime;
    waitTime.ulong = Bdat::getValCheck(rscFp, "spawnWaitTime", rscId, 8);
    m_spawnWaitTime = waitTime.real;
    if (Bdat::getMember(fp, "MissionID") != nullptr) {
        m_missionId = (unsigned short)Bdat::getValCheck(fp, "MissionID", row, 2);
    }
}

GmkMplusFieldGimmick::GmkMplusFieldGimmick() {}

void GmkMplusFieldGimmick::fn_71006AA560() {
    if (m_gob != reinterpret_cast<gf::GF_OBJ_HANDLE*>(-1)) {
        fn_7100682930(m_gob, false);
    }
    m_isTaken = true;
}

void GmkMplusFieldGimmick::create(const CreateInfo& info) { AGmkBase::create(info); }

void GmkMplusFieldGimmick::dispose() {
    if (m_gob != reinterpret_cast<gf::GF_OBJ_HANDLE*>(-1)) {
        gf::GfObjAcc acc(m_gob);
        if (acc.m_obj != nullptr) {
            acc.setUserData(gf::GfObjUserData(0), 0);
        }
        gf::GfObjUtil::destroy(m_gob);
        m_gob = reinterpret_cast<gf::GF_OBJ_HANDLE*>(-1);
    }
    AGmkBase::dispose();
}

void GmkMplusFieldGimmick::update(float dt) {
    AGmkBase::update(dt);
    if (!isValid()) {
        return;
    }
    if (!(getBdatInfo()->m_visibleRadiusSq > 0.0f) || !(getBdatInfo()->m_invisibleRadiusSq > 0.0f)) {
        return;
    }
    if (isInterestPosExist()) {
        if (canPopGobInst()) {
            m_timer += dt;
            if (getBdatInfo()->m_spawnWaitTime <= m_timer) {
                createGobInst();
            }
        } else if (canDepopGobInst() && m_gob != reinterpret_cast<gf::GF_OBJ_HANDLE*>(-1)) {
            gmk::disposeGobInst(m_gob, 1.0f);
        }
    }
    if (m_isTaken && m_gob != reinterpret_cast<gf::GF_OBJ_HANDLE*>(-1)) {
        if (m_timer < m_takenWait) {
            m_timer += dt;
            if (m_takenWait <= m_timer) {
                gmk::disposeGobInst(m_gob, 1.0f);
            }
        }
    }
}

// isInterestPosExist, where Ira (Torna) also counts the player as there without a control mover (the field gimmick's
// tests inline it; the name is not the original's)
static inline bool isInterestPosExistOrIra() {
    GmkManager* manager = GmkManager::sys();
    if (manager != nullptr && manager->m_interestMode != 1) {
        if (manager->m_interestMode == 0) {
            return gf::GfGameManager::isGameTypeIra() || isPlayerExist();
        }
        return false;
    }
    ml::Scn* scn = ml::Scn::sys();
    if (scn == nullptr) {
        return false;
    }
    return scn->getCam(-1) != nullptr;
}

// whether the running mplus wave is the row's (wave 0, before the first, counts as wave 1; the name is not the
// original's)
static inline bool isMplusWaveOf(unsigned char waveNo) {
    unsigned int wave = gf::GfGameWaveBattle::sys()->fn_710054D590()->m_clock->m_waveIndex;
    return (wave == 0 && waveNo == 1) || wave == waveNo;
}

bool GmkMplusFieldGimmick::canPopGobInst() const {
    if (m_gob != reinterpret_cast<gf::GF_OBJ_HANDLE*>(-1) || m_isTaken) {
        return false;
    }
    const BdatInfo* info = getBdatInfo();
    const mm::Vec3* pos = m_pos;
    if (info->m_condition != 0 && !gf::GfGameCond::isGameCond(info->m_condition)) {
        return false;
    }
    float radiusSq = info->m_visibleRadiusSq;
    if (!isInterestPosExistOrIra()) {
        return false;
    }
    mm::Vec3 d = getInterestPos() - *pos;
    if (radiusSq < d.dot(d)) {
        return false;
    }
    if (info->m_missionId == 0 || GmkMplus::sm_targetGmkBdatId != info->m_missionId) {
        return false;
    }
    return isMplusWaveOf(info->m_waveNo);
}

void GmkMplusFieldGimmick::createGobInst() {
    const GmkSet* set = getSet();
    if (set != nullptr && set->m_createInfo.m_flag) {
        return;
    }
    m_timer = 0.0f;
    if (m_gob != reinterpret_cast<gf::GF_OBJ_HANDLE*>(-1)) {
        gf::GfObjAcc acc(m_gob);
        if (acc.m_obj != nullptr) {
            acc.setUserData(gf::GfObjUserData(0), 0);
        }
        gf::GfObjUtil::destroy(m_gob);
        m_gob = reinterpret_cast<gf::GF_OBJ_HANDLE*>(-1);
    }
    CBdatWrapper bdat(m_list->getBindedBdatFp());
    int row = m_createInfo.m_bdatId;
    m_gob = gf::GfObjFactory::fn_7100607A80(bdat, row);
    setGobUserData(m_gob, this);
    gf::GF_OBJ_HANDLE* handle = m_gob;
    if (handle != reinterpret_cast<gf::GF_OBJ_HANDLE*>(-1)) {
        bool disp = m_isDisp;
        if (disp) {
            getGmkType();
        }
        gf::GfObjAcc acc(handle);
        if (acc.m_obj != nullptr) {
            acc.setDisp(gf::OBJDISP(8), disp);
        }
    }
    gf::GfObjSetupGimmick* setup = getSetupOf<gf::GfObjSetupGimmick>(gf::GfObjManager::getObjInfo(m_gob), 8);
    unsigned char* rscFp = gf::GfDataBdat::getFP(gf::BDAT_RSC_MPlusGmkList);
    unsigned short rscId = Bdat::getValCheck(bdat.m_fp, "RSC_ID", row, 2);
    setup->m_stateName = reinterpret_cast<const char*>(Bdat::getValCheck(rscFp, "InitState", rscId, 7));
    const mm::Vec3* xform = m_pos;
    setup->m_initialPos = xform[0];
    setup->m_initialRot = xform[1];
    setup->setInitialScale((float)getData()->m_scale * 0.1f);
    setup->m_hasMenuObj = true;
    if (m_gob != reinterpret_cast<gf::GF_OBJ_HANDLE*>(-1)) {
        fn_7100682930(m_gob, true);
    }
}

bool GmkMplusFieldGimmick::canDepopGobInst() const {
    if (m_gob == reinterpret_cast<gf::GF_OBJ_HANDLE*>(-1)) {
        return false;
    }
    const BdatInfo* info = getBdatInfo();
    const mm::Vec3* pos = m_pos;
    if (info->m_condition != 0 && !gf::GfGameCond::isGameCond(info->m_condition)) {
        return true;
    }
    float radiusSq = info->m_invisibleRadiusSq;
    if (!isInterestPosExistOrIra()) {
        return true;
    }
    mm::Vec3 d = getInterestPos() - *pos;
    if (radiusSq < d.dot(d)) {
        return true;
    }
    return !isMplusWaveOf(info->m_waveNo);
}

void GmkMplusFieldGimmick::debugDraw() const {
    AGmkBase::debugDraw();
    isValid();
}

void GmkMplusFieldGimmick::onGobEvent(gf::IGfObjListener::OBJEVT evt, gf::GF_OBJ_HANDLE* handle) {
    AGmkBase::onGobEvent(evt, handle);
    if (evt == gf::IGfObjListener::OBJEVT(3) && m_gob != reinterpret_cast<gf::GF_OBJ_HANDLE*>(-1)) {
        gf::GfObjAcc acc(m_gob);
        if (acc.m_obj != nullptr) {
            acc.setUserData(gf::GfObjUserData(0), 0);
        }
        gf::GfObjUtil::destroy(m_gob);
        m_gob = reinterpret_cast<gf::GF_OBJ_HANDLE*>(-1);
    }
}

void GmkMplusFieldGimmick::onPlayerAccessed(gf::GF_OBJ_HANDLE*) {}

void GmkMplusEscortGimmick::BdatInfo::create(CBdatWrapper bdat, int row, const AGmkBase& gmk) {
    m_condition = (unsigned short)Bdat::getValCheck(bdat.m_fp, "Condition", row, 2);
    unsigned short visibleXZ = Bdat::getValCheck(bdat.m_fp, "Visible_XZ", row, 2);
    unsigned short visibleY = Bdat::getValCheck(bdat.m_fp, "Visible_Y", row, 2);
    m_visibleXZSq = (float)visibleXZ * (float)visibleXZ;
    m_visibleYSq = (float)visibleY * (float)visibleY;
    unsigned short invisibleXZ = Bdat::getValCheck(bdat.m_fp, "Invisible_XZ", row, 2);
    unsigned short invisibleY = Bdat::getValCheck(bdat.m_fp, "Invisible_Y", row, 2);
    m_invisibleXZSq = (float)invisibleXZ * (float)invisibleXZ;
    m_invisibleYSq = (float)invisibleY * (float)invisibleY;
    m_distThreshold = (unsigned char)Bdat::getValCheck(bdat.m_fp, "distThreshold", row, 1);
    if (Bdat::getMember(bdat.m_fp, "Priority") != nullptr) {
        m_priority = (unsigned char)Bdat::getValCheck(bdat.m_fp, "Priority", row, 1);
    }
    if (Bdat::getMember(bdat.m_fp, "MissionID") != nullptr) {
        m_missionId = (unsigned short)Bdat::getValCheck(bdat.m_fp, "MissionID", row, 2);
    }
}

bool GmkMplusEscortGimmick::BdatInfo::isPopCondMatched(const mm::Vec3& pos) const {
    if (!isInsideVisibleDist(pos, this)) {
        return false;
    }
    if (m_condition != 0 && !gf::GfGameCond::isGameCond(m_condition)) {
        return false;
    }
    return m_missionId != 0 && GmkMplus::sm_targetGmkBdatId == m_missionId;
}

bool GmkMplusEscortGimmick::BdatInfo::isDepopCondMatched(const mm::Vec3& pos) const {
    if (isOutsideInvisibleDist(pos, this)) {
        return true;
    }
    if (m_condition != 0 && !gf::GfGameCond::isGameCond(m_condition)) {
        return true;
    }
    return false;
}

GmkMplusEscortGimmick::GmkMplusEscortGimmick() {}

void GmkMplusEscortGimmick::dispose() {
    disposeGobInst(false);
    AGmkBase::dispose();
}

void GmkMplusEscortGimmick::disposeGobInst(bool req) {
    gf::GF_OBJ_HANDLE* gob = m_gobInst;
    if (gob == reinterpret_cast<gf::GF_OBJ_HANDLE*>(-1)) {
        return;
    }
    if (req && m_disposeWait > 0.0f) {
        float wait = m_disposeWait;
        gf::GfObjAcc acc(gob);
        if (acc.getObj() != nullptr && !acc.isDestroy() && !acc.testFlag(0x11)) {
            gf::SCOM_DESTROY_GAME_OBJ::create(gob, wait, 0);
        }
        m_disposeWait = 0.0f;
    } else {
        {
            gf::GfObjAcc acc(gob);
            if (acc.m_obj != nullptr) {
                acc.setUserData(gf::GfObjUserData(0), 0);
            }
        }
        gmk::disposeGobInst(m_gobInst, 0.0f);
        m_gobInst = reinterpret_cast<gf::GF_OBJ_HANDLE*>(-1);
    }
}

void GmkMplusEscortGimmick::update(float dt) {
    AGmkBase::update(dt);
    if (!isValid()) {
        return;
    }
    const BdatInfo* info = getBdatInfo();
    if (!(info->m_visibleXZSq > 0.0f) || !(info->m_visibleYSq > 0.0f) || !(info->m_invisibleXZSq > 0.0f) ||
        !(info->m_invisibleYSq > 0.0f)) {
        return;
    }
    if (!isInterestPosExist()) {
        return;
    }
    if (canPopGobInst()) {
        createGobInst();
    } else if (canDepopGobInst()) {
        disposeGobInst(true);
    }
}

bool GmkMplusEscortGimmick::canPopGobInst() const {
    return m_gobInst == reinterpret_cast<gf::GF_OBJ_HANDLE*>(-1) && getBdatInfo()->isPopCondMatched(*m_pos) &&
           (!m_gimmickLinked || m_gimmickUnsolved);
}

void GmkMplusEscortGimmick::createGobInst() {
    const GmkSet* set = getSet();
    if (set != nullptr && set->m_createInfo.m_flag) {
        return;
    }
    disposeGobInst(false);
    {
        CBdatWrapper bdat(m_list->getBindedBdatFp());
        m_gobInst = gf::GfObjFactory::fn_7100607BC0(bdat, m_createInfo.m_bdatId);
        setGobUserData(m_gobInst, this);
        gf::GF_OBJ_HANDLE* handle = m_gobInst;
        if (handle != reinterpret_cast<gf::GF_OBJ_HANDLE*>(-1)) {
            bool disp = m_isDisp;
            if (disp) {
                getGmkType();
            }
            gf::GfObjAcc acc(handle);
            if (acc.m_obj != nullptr) {
                acc.setDisp(gf::OBJDISP(8), disp);
            }
        }
    }
    gf::GfObjSetupGimmick* setup = getSetupOf<gf::GfObjSetupGimmick>(gf::GfObjManager::getObjInfo(m_gobInst), 8);
    const mm::Vec3* xform = m_pos;
    setup->m_initialPos = xform[0];
    setup->m_initialRot = xform[1];
    setup->setInitialScale(m_pos[2].x);
}

bool GmkMplusEscortGimmick::canDepopGobInst() const {
    if (m_gobInst == reinterpret_cast<gf::GF_OBJ_HANDLE*>(-1)) {
        return false;
    }
    if (getBdatInfo()->isDepopCondMatched(*m_pos)) {
        return true;
    }
    if (m_gimmickLinked && !m_gimmickUnsolved) {
        return true;
    }
    return false;
}

void GmkMplusEscortGimmick::onGobEvent(gf::IGfObjListener::OBJEVT evt, gf::GF_OBJ_HANDLE* handle) {
    AGmkBase::onGobEvent(evt, handle);
    if (evt == gf::IGfObjListener::OBJEVT(3)) {
        disposeGobInst(false);
    }
}

// ---- GmkMplus, GmkMplusEnemyWave (Switch 2 only; GmkMplusEnemyWaveList's elements)
GmkMplus::GmkMplus() : m_phantom(nullptr), m_seq(nullptr), m_timer(0.0f), m_waveCount(0), m_isAccCounted(false), m_isPaused(false), m_result(0) {}

// GmkMplus runs like GmkBattleChallenge (the same steps, by size and shape) over the mplus enemy waves
GmkMplus* GmkMplus::sm_activeInstance;
unsigned int GmkMplus::sm_targetGmkBdatId;
GmkMplus::State GmkMplus::sm_battleStatus;

inline GmkMplusEnemyWave* GmkMplus::getWave(unsigned int index) const {
    const GmkSet* set = getSet();
    GmkEnemyList* enemies = static_cast<GmkEnemyList*>(set->m_gmkLists[GmkEnemy::TYPE]);
    if (enemies == nullptr) {
        return nullptr;
    }
    unsigned int waveIndex = index + getData()->m_waveBegin;
    // through a reference: the original asks the list's count with a virtual call
    GmkMplusEnemyWaveList& waves = enemies->m_mplusExt.m_list;
    if (waves.getInstNum() <= waveIndex) {
        return nullptr;
    }
    return &waves.m_gmks[waveIndex];
}

inline GmkBattleLock* GmkMplus::getBattleLock() {
    if (getWaveNum() != 0) {
        GmkMplusEnemyWave* wave = getWave(0);
        if (wave != nullptr && wave->m_acc.isValid()) {
            return static_cast<GmkBattleLock*>(wave->m_acc.m_gmk);
        }
    }
    return nullptr;
}

void GmkMplus::fn_71006ABA20() {
    const GmkSet* set = getSet();
    if (set == nullptr || !set->m_createInfo.m_flag) {
        AGmkBase* target = getBattleLock();
        if (target != nullptr) {
            m_phantom.create(*target, nullptr, false);
        } else {
            m_phantom.create(*this, nullptr, false);
        }
        m_isAccCounted = false;
    }
}

void GmkMplus::create(const CreateInfo& info) {
    AGmkBase::create(info);
    fn_71006ABA20();
    for (unsigned int i = 0; i < getWaveNum(); i++) {
        GmkMplusEnemyWave* wave = getWave(i);
        // the phantom taken first: getWave's null result stays a path (a store-first order lets clang drop it)
        GmkPhantom& phantom = wave->m_phantom;
        wave->m_isChallenge = true;
        phantom.dispose();
    }
    m_seq = &GmkMplus::fn_71006ABB10;
}

// seqCheckCondition's clone: also waits for its row to be the target
void GmkMplus::fn_71006ABB10(float) {
    m_list->getCreateInfo();
    const BdatInfo* info = static_cast<const BdatInfo*>(m_createInfo.m_bdatInfo);
    if (info->m_condition != 0 && !gf::GfGameCond::isGameCond(info->m_condition)) {
        return;
    }
    if (info->m_questFlag.isSet() && !info->m_questFlag.isMatch()) {
        return;
    }
    if (info->m_scenarioFlag.m_scenarioFlagMax != 0 && !info->m_scenarioFlag.isMatch()) {
        return;
    }
    if (m_createInfo.m_bdatId == 0 || m_createInfo.m_bdatId != (int)sm_targetGmkBdatId) {
        return;
    }
    if (!m_phantom.m_isInside) {
        return;
    }
    sm_activeInstance = this;
    if (!m_isAccCounted) {
        GmkBattleLock* lock = getBattleLock();
        if (lock != nullptr) {
            lock->m_enemyCount++;
            m_isAccCounted = true;
        }
    }
    m_result = 0;
    m_seq = &GmkMplus::fn_71006AC0C0;
}

void GmkMplus::dispose() {
    m_seq = nullptr;
    m_phantom.dispose();
    if (sm_activeInstance == this) {
        fn_71006ABDA0();
    }
    AGmkBase::dispose();
}

void GmkMplus::fn_71006ABDA0() {
    sm_battleStatus.clear();
    sm_targetGmkBdatId = 0;
    sm_activeInstance = nullptr;
}

void GmkMplus::update(float dt) {
    AGmkBase::update(dt);
    if (!m_isPaused) {
        if (m_seq) {
            (this->*m_seq)(dt);
        }
    }
}

void GmkMplus::debugDraw() const {}

// GmkEnemyWave::reset's clone without the Ira parts (its address lies among GmkMplus's steps)
void GmkMplusEnemyWave::fn_71006ABE60() {
    WaveInfo* it = m_entries.begin();
    WaveInfo* end = m_entries.end();
    for (; it != end; ++it) {
        GmkEnemy* enemy = it->m_enemy;
        if (&GmkEnemyInsts::seqUpdateRepopCounter == enemy->m_insts.m_seq) {
            enemy->m_insts.m_clearRepopCounterReq = true;
        }
        it->m_state = 0;
        it->m_timer = 0.0f;
    }
    releaseAccCount();
    unsigned int num = getBindedEnemyNum();
    for (unsigned int i = 0; i < num; ++i) {
        if (GmkEnemy* enemy = getBindedEnemy(i)) {
            enemy->m_insts.m_hasPopCond = 1;
            enemy->m_insts.m_isPopCondMatched = 0;
        }
    }
    m_isCleared = false;
    switch (getData()->m_accessType) {
    case 1:
        m_seq = &GmkMplusEnemyWave::fn_71006AD100;
        break;
    case 2:
        m_seq = &GmkMplusEnemyWave::fn_71006AD120;
        break;
    }
}

// seqWaveStart's clone: also keeps the row's wait time
void GmkMplus::fn_71006AC0C0(float) {
    sm_battleStatus.m_isStarted = false;
    m_result = 0;
    m_seq = &GmkMplus::fn_71006AC180;
    GmkMplusEnemyWave* wave = getWave(m_waveCount);
    if (wave != nullptr) {
        wave->m_isStarted = true;
        unsigned short waitTime = wave->getBdatInfo()->m_waitTime;
        m_waitTime = (float)waitTime;
        m_timer = waitTime != 0 ? (float)waitTime : FLT_MAX;
    }
}

// seqWaveUpdate's clone: while the wave battle runs its timer, a timeout ends the wave unless the battle's object
// watcher still holds a watched object
void GmkMplus::fn_71006AC180(float dt) {
    sm_battleStatus.m_waveNum = getWaveNum();
    unsigned int waveIndex = m_waveCount + 1;
    sm_battleStatus.m_waveIndex = std::min(getWaveNum(), waveIndex);
    sm_battleStatus.m_timer = m_timer;
    sm_battleStatus.m_waitTime = m_waitTime;
    sm_battleStatus.m_result = m_result;
    sm_battleStatus.m_isEnd = false;
    unsigned int clearedNum = 0;
    for (unsigned int i = 0; i < getWaveNum(); i++) {
        if (getWave(i)->m_isCleared) {
            clearedNum = i + 1;
        }
    }
    gf::GfGameWaveBattle* battle = mm::mtl::PtrSingleton<gf::GfGameWaveBattle>::sys();
    if (battle != nullptr && battle->fn_710054D420()) {
        float timer = fmaxf(m_timer - dt, 0.0f);
        m_timer = timer;
        if (timer <= 0.0f && !battle->fn_710054D630()->fn_7100557E60()) {
            unsigned int waveIndex = std::min<unsigned int>(m_waveCount + 1, getWaveNum());
            if (m_waveCount < waveIndex) {
                m_result = 1;
            }
            return;
        }
    }
    if (m_waveCount < clearedNum) {
        m_waveCount = clearedNum;
        m_result = 2;
        if (m_waveCount < getWaveNum()) {
            sm_battleStatus.m_isStarted = true;
            unsigned char* fp = gf::GfDataBdat::getFP(gf::BDAT_FLD_wildcardData);
            Bdat::uVal wait;
            wait.ulong = Bdat::getValCheck(fp, 0, 0x56, 8);
            m_timer = wait.real;
            m_seq = &GmkMplus::fn_71006AC540;
        } else {
            m_seq = &GmkMplus::fn_71006AC490;
            fn_71006AC490(dt);
        }
    }
}

// seqFinish's clone
void GmkMplus::fn_71006AC490(float) {
    updateBattleStatus(true);
    sm_battleStatus.m_isStarted = true;
    m_seq = nullptr;
}

// seqWaitNextWave's clone
void GmkMplus::fn_71006AC540(float dt) {
    m_timer -= dt;
    if (m_timer < 0.0f) {
        m_seq = &GmkMplus::fn_71006AC0C0;
    }
}

inline void GmkMplus::suspendAll(bool pause) {
    m_isPaused = pause;
    unsigned int num = getWaveNum();
    for (unsigned int i = 0; i < num; i++) {
        getWave(i)->m_isPaused = pause;
    }
}

// suspend's clone
void GmkMplus::fn_71006AC580(bool pause) {
    if (sm_activeInstance != nullptr) {
        sm_activeInstance->suspendAll(pause);
    }
}

void GmkMplusEnemyWave::BdatInfo::create(CBdatWrapper bdat, int row, const AGmkBase& gmk) {
    m_scenarioFlag = ScenarioFlagCond(bdat, row, gmk);
    m_questFlag = QuestFlagCond(bdat, row, gmk);
    m_condition = (unsigned short)Bdat::getValCheck(bdat.m_fp, "Condition", row, 2);
    m_popTime.m_time = (unsigned int)Bdat::getValCheck(bdat.m_fp, "POP_TIME", row, 3);
    m_popWeather.m_weather = (unsigned char)Bdat::getValCheck(bdat.m_fp, "popWeather", row, 1);
    m_instanceMax = (unsigned char)Bdat::getValCheck(bdat.m_fp, "instanceMax", row, 1);
    m_mapGimmickId = (unsigned short)Bdat::getValCheck(bdat.m_fp, "gimmick", row, 2);
    m_onlyOnce = (unsigned char)Bdat::getValCheck(bdat.m_fp, "onlyOnce", row, 1);
    m_nameRadius = (unsigned short)Bdat::getValCheck(bdat.m_fp, "nameRadius", row, 2);
    m_waitTime = (unsigned short)Bdat::getValCheck(bdat.m_fp, "waitTime", row, 2);
    m_bgmCondId = (unsigned short)Bdat::getValCheck(bdat.m_fp, "bgmCndID", row, 2);
}

GmkMplusEnemyWave::GmkMplusEnemyWave()
    : m_gob(reinterpret_cast<gf::GF_OBJ_HANDLE*>(-1)), m_accessDistSq(0.0f), m_phantom(nullptr), m_seq(nullptr), m_isAccCounted(false),
      m_isCleared(false), m_isChallenge(false), m_isStarted(false), m_isPaused(false), m_entries(), m_isEnabled(true) {}

GmkMplusEnemyWave::WaveInfo::WaveInfo(unsigned short index, GmkEnemy* enemy) : m_enemy(enemy), m_timer(0), m_index(index), m_state(0) {
    GmkEnemyWaveExtension::WavePopInfo popInfo;
    enemy->m_mplusWaveExt.fn_7100672280(enemy, popInfo);
    m_popInfo.m_popPriority = popInfo.m_popPriority;
    m_popInfo.m_popNumCond = popInfo.m_popNumCond;
    m_popInfo.m_battleLockName = popInfo.m_battleLockName;
    m_popInfo.m_popTimerCond = popInfo.m_popTimerCond;
}

inline GmkEnemy* GmkMplusEnemyWave::getBindedEnemy(unsigned int index) {
    const GmkSet* set = getSet();
    GmkEnemyList* enemies = static_cast<GmkEnemyList*>(set->m_gmkLists[GmkEnemy::TYPE]);
    if (enemies == nullptr) {
        return nullptr;
    }
    unsigned int enemyIndex = getData()->m_enemyBegin + index;
    if (enemies->getInstNum() <= enemyIndex) {
        return nullptr;
    }
    return &enemies->m_gmks[enemyIndex];
}

// GmkEnemyWave::isPopCondMatched's clone without the Ira event test: every entry's enemy valid and created, then
// the row's conditions
bool GmkMplusEnemyWave::fn_71006AC8A0() const {
    for (const WaveInfo& entry : m_entries) {
        const GmkEnemy* enemy = entry.m_enemy;
        if (enemy == nullptr || !enemy->isValid() || !enemy->m_insts.isValid() || !enemy->m_insts.m_popInfo.m_created) {
            return false;
        }
    }
    if (m_isChallenge) {
        return m_isStarted;
    }
    const BdatInfo* bdat = getBdatInfo();
    if (bdat->m_condition != 0 && !gf::GfGameCond::isGameCond(bdat->m_condition)) {
        return false;
    }
    if (bdat->m_popTime.m_time != 0 && !bdat->m_popTime.isMatch()) {
        return false;
    }
    if (bdat->m_questFlag.isSet() && !bdat->m_questFlag.isMatch()) {
        return false;
    }
    if (bdat->m_scenarioFlag.m_scenarioFlagMax != 0 && !bdat->m_scenarioFlag.isMatch()) {
        return false;
    }
    return true;
}

// GmkEnemyWave::seqWaitToValidLinkGmkList's clone without the Ira part: waits for the enemy lists, marks its enemies'
// pop condition unmatched, then resets
void GmkMplusEnemyWave::fn_71006ACCC0(float dt) {
    const GmkSet* set = getSet();
    if (isGmkListLoading(set->m_gmkLists[GmkEnemy::TYPE]) || isGmkListLoading(set->m_gmkLists[GmkRoutedEnemy::TYPE])) {
        return;
    }
    unsigned int num = getBindedEnemyNum();
    for (unsigned int i = 0; i < num; i++) {
        GmkEnemy* enemy = getBindedEnemy(i);
        if (enemy != nullptr) {
            enemy->m_insts.m_hasPopCond = 1;
            enemy->m_insts.m_isPopCondMatched = 0;
        }
    }
    fn_71006ABE60();
}

// GmkEnemyWave::create's clone: the enemies' mplus flags, no arena or Ira test
void GmkMplusEnemyWave::create(const CreateInfo& info) {
    AGmkBase::create(info);
    for (unsigned short i = 0; i < getBindedEnemyNum(); i++) {
        GmkEnemy* enemy = getBindedEnemy(i);
        if (enemy->isValid()) {
            if (gf::GfGameManager::fn_7100305E50()) {
                enemy->m_insts.m_mplusFlags |= 2;
            }
            if (gf::GfGameManager::fn_7100305E50() && gf::GfGameManager::fn_7100305E50()) {
                enemy->m_insts.m_mplusFlags |= 1;
            }
            m_entries.push_back(WaveInfo(i, enemy));
        }
    }
    std::sort(m_entries.begin(), m_entries.end(), [](const WaveInfo& a, const WaveInfo& b) {
        if (a.m_popInfo.m_popPriority != b.m_popInfo.m_popPriority) {
            return a.m_popInfo.m_popPriority < b.m_popInfo.m_popPriority;
        }
        return a.m_index < b.m_index;
    });
    Bdat::uVal dist;
    dist.ulong = Bdat::getValCheck(gf::GfDataBdat::getFP(gf::BDAT_FLD_wildcardData), 0, 0x1E, 8);
    m_accessDistSq = dist.real * dist.real;
    if (m_entries.size() != 0) {
        short lockName = m_entries[0].m_popInfo.m_battleLockName;
        if (lockName >= 0) {
            GmkAcc::CreateInfo accInfo;
            accInfo.m_bdatId = getSet()->m_createInfo.m_bdatId;
            accInfo.m_type = GmkType(0xb);
            accInfo.m_indx = lockName;
            m_acc.create(accInfo);
            m_isAccCounted = false;
        }
    }
    const GmkSet* set = getSet();
    if (set == nullptr || !set->m_createInfo.m_flag) {
        if (m_acc.isValid()) {
            m_phantom.create(*m_acc.m_gmk, nullptr, false);
        } else {
            m_phantom.create(*this, nullptr, false);
        }
    }
    m_seq = &GmkMplusEnemyWave::fn_71006ACCC0;
    fn_71006ACCC0(0.0f);
}

// GmkEnemyWave::dispose's clone
void GmkMplusEnemyWave::dispose() {
    m_seq = nullptr;
    m_phantom.dispose();
    m_acc.dispose();
    if (m_gob != reinterpret_cast<gf::GF_OBJ_HANDLE*>(-1)) {
        gf::GfObjAcc acc(m_gob);
        if (acc.m_obj != nullptr) {
            acc.setUserData(gf::GfObjUserData(0), 0);
        }
        gf::GfObjUtil::destroy(m_gob);
        m_gob = reinterpret_cast<gf::GF_OBJ_HANDLE*>(-1);
    }
    AGmkBase::dispose();
}

// GmkEnemyWave::seqFinish's clone without the Ira part
void GmkMplusEnemyWave::fn_71006ACFE0(float) {
    mm::mtl::PtrSingleton<gf::GfFieldBgm>::sys()->m_battleBgmOverrideID = 0;
    releaseAccCount();
    unsigned int num = getBindedEnemyNum();
    for (unsigned int i = 0; i < num; i++) {
        GmkEnemy* enemy = getBindedEnemy(i);
        if (enemy != nullptr) {
            enemy->m_insts.m_hasPopCond = 1;
            enemy->m_insts.m_isPopCondMatched = 0;
        }
    }
    m_isCleared = true;
    m_seq = nullptr;
    gf::GfGameManager::setStopMainMenuOpenForGimmick(false);
}

// GmkEnemyWave::seqWaitAccessing's clone (empty)
void GmkMplusEnemyWave::fn_71006AD100(float) {}

// whether the interest position (isInterestPosExistOrIra) lies within distSq of pos (the name is not the original's)
static inline bool isInterestPosWithinOrIra(const mm::Vec3& pos, float distSq) {
    if (!isInterestPosExistOrIra()) {
        return false;
    }
    mm::Vec3 d = getInterestPos() - pos;
    return !(d.dot(d) > distSq);
}

// GmkEnemyWave::update's counterpart: while not paused, its step; then its access object while its conditions hold,
// the interest position is within the access distance, no entry has started and the wave is not cleared
void GmkMplusEnemyWave::update(float dt) {
    if (!isValid() || m_isPaused) {
        return;
    }
    // the original asks getSet here and drops its answer
    getSet();
    if (m_seq) {
        (this->*m_seq)(dt);
    }
    if (!isValid() || m_entries.size() == 0) {
        return;
    }
    bool access = fn_71006AC8A0() && isInterestPosWithinOrIra(*m_pos, m_accessDistSq);
    if (access) {
        for (const WaveInfo& entry : m_entries) {
            if (entry.m_state != 0) {
                access = false;
                break;
            }
        }
    }
    if (access && !m_isCleared) {
        if (m_gob == reinterpret_cast<gf::GF_OBJ_HANDLE*>(-1)) {
            fn_71006AD4E0();
        }
    } else if (m_gob != reinterpret_cast<gf::GF_OBJ_HANDLE*>(-1)) {
        gf::GfObjAcc acc(m_gob);
        if (acc.m_obj != nullptr) {
            acc.setUserData(gf::GfObjUserData(0), 0);
        }
        gf::GfObjUtil::destroy(m_gob);
        m_gob = reinterpret_cast<gf::GF_OBJ_HANDLE*>(-1);
    }
}

// GmkEnemyWave::createGfObjHandle's clone
void GmkMplusEnemyWave::fn_71006AD4E0() {
    const GmkSet* set = getSet();
    if (set != nullptr && set->m_createInfo.m_flag) {
        return;
    }
    if (m_gob != reinterpret_cast<gf::GF_OBJ_HANDLE*>(-1)) {
        gf::GfObjAcc acc(m_gob);
        if (acc.m_obj != nullptr) {
            acc.setUserData(gf::GfObjUserData(0), 0);
        }
        gf::GfObjUtil::destroy(m_gob);
        m_gob = reinterpret_cast<gf::GF_OBJ_HANDLE*>(-1);
    }
    {
        CBdatWrapper bdat(m_list->getBindedBdatFp());
        m_gob = gf::GfObjFactory::createGmkCollection(bdat, m_createInfo.m_bdatId);
        setGobUserData(m_gob, this);
        {
            gf::GF_OBJ_HANDLE* handle = m_gob;
            // the original calls getGmkType here and drops its answer
            getGmkType();
            gf::GfObjAcc acc(handle);
            if (acc.m_obj != nullptr) {
                acc.setDisp(gf::OBJDISP(8), true);
            }
        }
        fn_7100682930(m_gob, getData()->m_accessType == 1);
    }
    gf::GfObjSetupGimmick* setup = mm::mtl::rttiCast<gf::GfObjSetupGimmick>(gf::GfObjManager::getObjInfo(m_gob)->m_setup);
    const mm::Vec3* xform = m_pos;
    setup->m_initialPos.x = xform[0].x;
    setup->m_initialPos.y = xform[0].y;
    setup->m_initialPos.z = xform[0].z;
    setup->m_initialRot.x = xform[1].x;
    setup->m_initialRot.y = xform[1].y;
    setup->m_initialRot.z = xform[1].z;
}

void GmkMplusEnemyWave::debugDraw() const {}

// what a popping entry's enemy pops (getWaveEnemyPopNum's counterpart, by shape; the name is not the original's)
static inline unsigned int getMplusWaveEnemyPopNum(const GmkEnemy* enemy) {
    if (!gf::GfGameManager::fn_7100305E50()) {
        return 0;
    }
    const GmkEnemyInsts::PopInfo& info = enemy->m_insts.m_popInfo;
    return info.m_enemyInfos[0].m_popNum + info.m_enemyInfos[1].m_popNum + info.m_enemyInfos[2].m_popNum +
           info.m_enemyInfos[3].m_popNum;
}

// GmkEnemyWave::seqUpdate's clone: waits while the wave battle is not running, no abort flag, no progress count
void GmkMplusEnemyWave::fn_71006AD8F0(float dt) {
    if (gf::GfGameManager::isPlayerDeadSequence()) {
        return;
    }
    gf::GfGameWaveBattle* battle = mm::mtl::PtrSingleton<gf::GfGameWaveBattle>::sys();
    if (!battle->fn_710054D380() || battle->fn_710054D440()) {
        return;
    }
    const GmkEnemyWave::Data* data = getData();
    const BdatInfo* info = getBdatInfo();
    WavePopStatus status;
    fn_71006ADA60(status);
    if (!m_isAccCounted && m_acc.isValid()) {
        static_cast<GmkBattleLock*>(m_acc.m_gmk)->m_enemyCount++;
        m_isAccCounted = true;
    }
    unsigned int popingNum = status.m_popingNum - status.m_timerWaitNum;
    if (popingNum == 0 && status.m_gobNum == 0 && status.m_waitNum == 0) {
        m_seq = &GmkMplusEnemyWave::fn_71006ACFE0;
        return;
    }
    float radiusSq = data->m_popRange * data->m_popRange;
    const mm::Vec3* center = m_acc.isValid() ? m_acc.m_gmk->m_pos : m_pos;
    mm::Vec3 diff = *center - gf::GfGameManager::getControlMoverPosition();
    if (diff.dot(diff) >= radiusSq) {
        m_seq = &GmkMplusEnemyWave::fn_71006ADDA0;
        return;
    }
    int freeNum = info->m_instanceMax - (status.m_gobNum + status.m_popingNum);
    if (freeNum < 0) {
        freeNum = 0;
    }
    fn_71006AD700(status.m_gobNum, popingNum, freeNum, dt);
}

// GmkEnemyWave::getWavePopStatus's counterpart: the popping entries' pop count, and the part still on its timer
void GmkMplusEnemyWave::fn_71006ADA60(WavePopStatus& status) const {
    status = WavePopStatus();
    for (const WaveInfo& entry : m_entries) {
        if (entry.m_state == 1 || entry.m_state == 2) {
            status.m_popingNum += getMplusWaveEnemyPopNum(entry.m_enemy);
            if (entry.m_timer < (float)entry.m_popInfo.m_popTimerCond) {
                status.m_timerWaitNum += getMplusWaveEnemyPopNum(entry.m_enemy);
            }
        } else {
            status.m_gobNum += entry.m_enemy->m_insts.m_popInfo.getGobInstNum();
        }
        if (entry.m_state == 0) {
            status.m_waitNum++;
        }
    }
}

// GmkEnemyWave::seqAbort's clone without the Ira part
void GmkMplusEnemyWave::fn_71006ADDA0(float) {
    unsigned int num = getBindedEnemyNum();
    for (unsigned int i = 0; i < num; i++) {
        GmkEnemy* enemy = getBindedEnemy(i);
        if (enemy != nullptr) {
            enemy->m_insts.m_hasPopCond = 1;
            enemy->m_insts.m_isPopCondMatched = 0;
        }
    }
    m_seq = &GmkMplusEnemyWave::fn_71006ADE80;
}

// GmkEnemyWave::seqAbortWait's clone: every entry's objects count (no party flag)
void GmkMplusEnemyWave::fn_71006ADE80(float) {
    int num = 0;
    for (const WaveInfo* it = m_entries.begin(); it != m_entries.end(); ++it) {
        const GmkEnemyInsts::BdatInfo& bdat = it->m_enemy->m_insts.m_bdatInfo;
        if (bdat.m_mutekiCondition == 0 && !bdat.m_mutekiQuestFlag.isSet()) {
            num += it->m_enemy->getGobInstNum();
        }
    }
    if (num != 0) {
        return;
    }
    fn_71006ABE60();
    gf::GfGameManager::setStopMainMenuOpenForGimmick(false);
}

GmkMplusEnemyWaveList::GmkMplusEnemyWaveList(unsigned int updateGmkNumPerFrame) : TGmkList(updateGmkNumPerFrame), m_subList(-1) {}

// the second list's BDAT table is the gimmick set's "mplus_bdat" column
void GmkMplusEnemyWaveList::createGmk(void* data) {
    TGmkList::createGmk(data);
    IGmkList::CreateInfo info = getCreateInfo();
    if (info.m_allocHandle.m_handle != 0 && info.m_path.length() != 0) {
        info.m_bdatName.clear();
        IGmkList::CreateInfo subInfo = info;
        subInfo.m_bdatName = getSheetnameByKindName(GmkManager::sys(), static_cast<const GmkSet*>(info.m_param)->m_createInfo.m_bdatId,
                                                    "mplus");
        m_subList.create(subInfo);
    }
}

// ---- kinds holding one game object

// Switch 2 checks the handle here and leaves the rest to an out-of-line function (Switch 1 inlines it)
void GmkTbox::setTargetable(bool targetable) const {
    if (m_gob != reinterpret_cast<gf::GF_OBJ_HANDLE*>(-1)) {
        fn_7100682930(m_gob, targetable);
    }
}

// sets or clears the targetable bits of a game object's gimmick setup and of the object
void fn_7100682930(gf::GF_OBJ_HANDLE* gob, bool targetable) {
    gf::GfObjAcc acc(gob);
    if (acc.m_obj != nullptr) {
        // Switch 2 casts only a gimmick's setup (type 8) of a gimmick object
        gf::GfObjSetupGimmick* setup = nullptr;
        if (gf::GFOBJ_INFO* info = gf::GfObjManager::getObjInfo(gob)) {
            gf::GfObjSetup* base = info->m_setup;
            if (base != nullptr && base->m_type == info->m_obj->m_type && info->m_obj->m_type == 8) {
                setup = mm::mtl::rttiCast<gf::GfObjSetupGimmick>(base);
            }
        }
        if (targetable) {
            setup->pad_6c |= 7;
        } else {
            setup->pad_6c &= ~7;
        }
    }
    if (gf::GfObj* obj = acc.getObj()) {
        if (targetable) {
            obj->m_attribute |= 7;
        } else {
            obj->m_attribute &= ~7;
        }
    }
}

void GmkTbox::create(const CreateInfo& info) {
    AGmkBase::create(info);
    if (gf::GfGameManager::isGameTypeIra() && getBdatInfo()->m_noponBarrel &&
        gf::GfGameFlag::getLocal(1, m_createInfo.m_bdatId + 54134) != 0) {
        gf::GfGameFlag::setLocal(2, m_createInfo.m_bdatId + 31765, 1);
    }
}

void GmkTbox::dispose() {
    if (m_gob != reinterpret_cast<gf::GF_OBJ_HANDLE*>(-1)) {
        gf::GfObjAcc acc(m_gob);
        if (acc.m_obj != nullptr) {
            acc.setUserData(gf::GfObjUserData(0), 0);
        }
        gf::GfObjUtil::destroy(m_gob);
        m_gob = reinterpret_cast<gf::GF_OBJ_HANDLE*>(-1);
    }
    AGmkBase::dispose();
}

void GmkTbox::onGobEvent(gf::IGfObjListener::OBJEVT evt, gf::GF_OBJ_HANDLE* handle) {
    AGmkBase::onGobEvent(evt, handle);
    if (evt == gf::IGfObjListener::OBJEVT(3) && m_gob != reinterpret_cast<gf::GF_OBJ_HANDLE*>(-1)) {
        gf::GfObjAcc acc(m_gob);
        if (acc.m_obj != nullptr) {
            acc.setUserData(gf::GfObjUserData(0), 0);
        }
        gf::GfObjUtil::destroy(m_gob);
        m_gob = reinterpret_cast<gf::GF_OBJ_HANDLE*>(-1);
    }
}

void GmkKizunaTalk::dispose() {
    if (m_gob != reinterpret_cast<gf::GF_OBJ_HANDLE*>(-1)) {
        gf::GfObjAcc acc(m_gob);
        if (acc.m_obj != nullptr) {
            acc.setUserData(gf::GfObjUserData(0), 0);
        }
        gf::GfObjUtil::destroy(m_gob);
        m_gob = reinterpret_cast<gf::GF_OBJ_HANDLE*>(-1);
    }
    AGmkBase::dispose();
}

void GmkBlade::bindToGameObj(gf::GF_OBJ_HANDLE* handle) const {
    {
        gf::GfObjAcc acc(handle);
        acc.setUserData(gf::GfObjUserData(0), reinterpret_cast<unsigned long>(this));
    }
    gf::GfObjAcc acc(handle);
    if (gf::GfObj* obj = acc.getObj()) {
        if (gf::GfComBehaviorNpc* behavior = obj->getComponent<gf::GfComBehaviorNpc>(gf::GFCOM_SLOT_BEHAVIOR)) {
            behavior->validateBindedGmkInstInfo(false);
        }
    }
}

void GmkBlade::dispose() {
    if (m_gob != reinterpret_cast<gf::GF_OBJ_HANDLE*>(-1)) {
        gf::GfObjAcc acc(m_gob);
        if (acc.m_obj != nullptr) {
            acc.setUserData(gf::GfObjUserData(0), 0);
        }
        gf::GfObjUtil::destroy(m_gob);
        m_gob = reinterpret_cast<gf::GF_OBJ_HANDLE*>(-1);
    }
    AGmkBase::dispose();
}

void GmkGrave::dispose() {
    if (m_gob != reinterpret_cast<gf::GF_OBJ_HANDLE*>(-1)) {
        gf::GfObjAcc acc(m_gob);
        if (acc.m_obj != nullptr) {
            acc.setUserData(gf::GfObjUserData(0), 0);
        }
        gf::GfObjUtil::destroy(m_gob);
        m_gob = reinterpret_cast<gf::GF_OBJ_HANDLE*>(-1);
    }
    AGmkBase::dispose();
}

void GmkGrave::onGobEvent(gf::IGfObjListener::OBJEVT evt, gf::GF_OBJ_HANDLE* handle) {
    AGmkBase::onGobEvent(evt, handle);
    if (evt == gf::IGfObjListener::OBJEVT(3) && m_gob != reinterpret_cast<gf::GF_OBJ_HANDLE*>(-1)) {
        gf::GfObjAcc acc(m_gob);
        if (acc.m_obj != nullptr) {
            acc.setUserData(gf::GfObjUserData(0), 0);
        }
        gf::GfObjUtil::destroy(m_gob);
        m_gob = reinterpret_cast<gf::GF_OBJ_HANDLE*>(-1);
    }
}

GmkGrave::~GmkGrave() { dispose(); }

// the first gimmick of kind T with the row's en_popID: reached through m_acc and asked to pop its objects now (a
// force pop with 2 at 0x4 and, for gimmick row 0x43, the byte at 0x8 set), then the grave's object's low flag bits
// cleared
template <class T> bool GmkGrave::reqPopEnemy() const {
    const BdatInfo* info = getBdatInfo();
    if (!info->isEnable()) {
        return false;
    }
    AGmkBase* gmk = GmkManager::sys()->findFirstGmkInstByBdatId(T::TYPE, info->m_enPopId);
    if (gmk == nullptr || gmk->getGmkType() != T::TYPE) {
        return false;
    }
    GmkAcc::CreateInfo accInfo;
    accInfo.validate(*gmk);
    m_acc.create(accInfo);
    ForcePopEnemyInfo popInfo;
    popInfo.pad_4 = 0x40000000;
    popInfo.pad_8 = m_createInfo.m_bdatId == 0x43;
    if (!static_cast<T*>(gmk)->m_insts.reqForcePopGobInst(popInfo)) {
        return false;
    }
    pad_98 = true;
    fn_7100682930(m_gob, false);
    return true;
}

bool GmkGrave::reqPopEnemy() const {
    if (reqPopEnemy<GmkEnemy>()) {
        return true;
    }
    return reqPopEnemy<GmkRoutedEnemy>();
}

void GmkKizunaTalk::create(const CreateInfo& info) {
    AGmkBase::create(info);
    Bdat::uVal popDist;
    popDist.ulong = Bdat::getValCheck(gf::GfDataBdat::getFP(gf::BDAT_FLD_wildcardData), 0, 0x1E, 8);
    m_popDistSq = popDist.real * popDist.real;
}

void GmkKizunaTalk::debugDraw() const {
    if (isValid()) {
        getBdatInfo()->isCondMatched();
    }
}

void GmkKizunaTalk::update(float) {
    debugUpdateMmf();
    if (!isValid()) {
        return;
    }
    if (getBdatInfo()->isCondMatched()) {
        const mm::Vec3* pos = m_pos;
        float distSq = m_popDistSq;
        if (DistCond::isMatch(distSq, *pos)) {
            if (!hasGob()) {
                createGfObjHandle();
            }
            return;
        }
    }
    if (hasGob()) {
        gf::GfObjAcc acc(m_gob);
        if (acc.m_obj != nullptr) {
            acc.setUserData(gf::GfObjUserData(0), 0);
        }
        gf::GfObjUtil::destroy(m_gob);
        m_gob = reinterpret_cast<gf::GF_OBJ_HANDLE*>(-1);
    }
}

void GmkKizunaTalk::createGfObjHandle() {
    const GmkSet* set = getSet();
    if (set != nullptr && set->m_createInfo.m_flag) {
        return;
    }
    if (m_gob != reinterpret_cast<gf::GF_OBJ_HANDLE*>(-1)) {
        gf::GfObjAcc acc(m_gob);
        if (acc.m_obj != nullptr) {
            acc.setUserData(gf::GfObjUserData(0), 0);
        }
        gf::GfObjUtil::destroy(m_gob);
        m_gob = reinterpret_cast<gf::GF_OBJ_HANDLE*>(-1);
    }
    {
        CBdatWrapper bdat(m_list->getBindedBdatFp());
        m_gob = gf::GfObjFactory::createGmkCollection(bdat, m_createInfo.m_bdatId);
        setGobUserData(m_gob, this);
        {
            gf::GF_OBJ_HANDLE* handle = m_gob;
            // the original calls getGmkType here and drops its answer
            getGmkType();
            gf::GfObjAcc acc(handle);
            if (acc.m_obj != nullptr) {
                acc.setDisp(gf::OBJDISP(8), true);
            }
        }
        fn_7100682930(m_gob, true);
    }
    gf::GfObjSetupGimmick* setup = mm::mtl::rttiCast<gf::GfObjSetupGimmick>(gf::GfObjManager::getObjInfo(m_gob)->m_setup);
    const mm::Vec3* xform = m_pos;
    setup->m_initialPos = xform[0];
    setup->m_initialRot = xform[1];
    gf::GfGameFlag::setLocal(2, m_createInfo.m_bdatId, 1);
}

void GmkKizunaTalk::onPlayerAccessed(gf::GF_OBJ_HANDLE*) {
    if (m_gob != reinterpret_cast<gf::GF_OBJ_HANDLE*>(-1)) {
        gf::GfObjAcc acc(m_gob);
        if (acc.m_obj != nullptr) {
            acc.setUserData(gf::GfObjUserData(0), 0);
        }
        gf::GfObjUtil::destroy(m_gob);
        m_gob = reinterpret_cast<gf::GF_OBJ_HANDLE*>(-1);
    }
    if (getBdatInfo()->m_evCondition == 0 || gf::GfGameCond::isGameCond(getBdatInfo()->m_evCondition)) {
        unsigned short eventId = (unsigned short)Bdat::getValCheck(m_list->getBindedBdatFp(), "EventID", m_createInfo.m_bdatId, 2);
        gf::GfPlayFactory::createOneEvent(eventId);
        gf::GfGameFlag::setLocal(2, m_createInfo.m_bdatId, 2);
    } else {
        const BdatInfo* info = getBdatInfo();
        gf::GfMenuObjCommonText::OpenKizunaParam param;
        param.m_bdat = gf::GfDataBdat::getFP(gf::BDAT_fld_kizunatalktitle);
        param.m_id = info->m_title;
        param.m_value = info->m_evCondition;
        gf::GfPlayFactory::createMenuObjCommonText(param);
    }
}

// 1.0.0's out-of-line member; 3.0.1 inlines it (it reads m_current again through the singleton)
inline void GmkBgmCondInfoManager::applyFieldBgm() const {
    unsigned int bgmID = 0;
    if (m_current != nullptr) {
        bgmID = static_cast<const GmkAreaBgm::BdatInfo*>(sys()->m_current->m_owner->m_createInfo.m_bdatInfo)->m_bgmCondition;
    }
    mm::mtl::PtrSingleton<gf::GfFieldBgm>::sys()->setGimmickBgmID(bgmID);
}

inline void GmkBgmCondInfoManager::removeInfo(GmkBgmCondInfo* info) {
    if (info != nullptr && info->intoNode()) {
        if (sys() != nullptr) {
            sys()->m_list.remove(info);
            sys()->m_current = sys()->m_list.empty() ? nullptr : static_cast<GmkBgmCondInfo*>(sys()->m_list.m_root.m_next);
            sys()->applyFieldBgm();
        }
    }
}

inline void GmkBgmCondInfo::dispose() { GmkBgmCondInfoManager::removeInfo(this); }

inline bool GmkBgmCondInfo::isCondMatched() const { return gf::GfGameCond::isGameCond(m_condition); }

void GmkAreaBgm::create(const CreateInfo& info) {
    AGmkBase::create(info);
    createBgmCondInfos();
}

void GmkAreaBgm::createBgmCondInfos() {
    disposeBgmCondInfos();
    if (!isValid()) {
        return;
    }
    unsigned char* fp = gf::GfDataBdat::getFP(gf::BDAT_RSC_BgmCondition);
    unsigned short row = static_cast<const BdatInfo*>(m_createInfo.m_bdatInfo)->m_bgmCondition;
    static const char* const sCondNames[4] = {"ConditionA", "ConditionB", "ConditionC", "ConditionD"};
    static const char* const sBgmNames[4] = {"BgmIDA", "BgmIDB", "BgmIDC", "BgmIDD"};
    for (int i = 0; i < 4; i++) {
        m_condInfos[i].m_owner = this;
        m_condInfos[i].m_condition = Bdat::getValCheck(fp, sCondNames[i], row, 2);
        m_condInfos[i].m_bgmId = Bdat::getValCheck(fp, sBgmNames[i], row, 2);
    }
}

void GmkAreaBgm::dispose() {
    disposeBgmCondInfos();
    m_phantom.dispose();
    AGmkBase::dispose();
}

void GmkAreaBgm::disposeBgmCondInfos() {
    for (int i = 0; i < 4; i++) {
        m_condInfos[i].dispose();
    }
    m_activeCondInfo = nullptr;
}

void GmkAreaBgm::update(float) {
    debugUpdateMmf();
    GmkBgmCondInfo* matched = nullptr;
    for (int i = 0; i < 4; i++) {
        if (m_condInfos[i].isCondMatched()) {
            matched = &m_condInfos[i];
            break;
        }
    }
    if (m_activeCondInfo != matched) {
        if (m_activeCondInfo == nullptr) {
            const GmkSet* set = getSet();
            if (set == nullptr || !set->m_createInfo.m_flag) {
                m_phantom.create(*this, this, false);
            }
        } else if (matched == nullptr) {
            m_phantom.dispose();
        }
        GmkBgmCondInfoManager::removeInfo(m_activeCondInfo);
        m_activeCondInfo = matched;
    }
    if (m_activeCondInfo != nullptr && !m_activeCondInfo->intoNode() && m_phantom.m_isInside) {
        GmkBgmCondInfoManager::sys()->m_list.push_front(m_activeCondInfo);
        GmkBgmCondInfoManager::sys()->m_current = GmkBgmCondInfoManager::sys()->m_list.front();
        GmkBgmCondInfoManager::sys()->applyFieldBgm();
    }
}

void GmkAreaBgm::onLeavePhantom(const IGmkPhantomEventListener::OnLeaveInfo&) {
    for (int i = 0; i < 4; i++) {
        m_condInfos[i].dispose();
    }
}

GmkSe::GmkSe() : m_phantom(nullptr) {}

void GmkSe::dispose() {
    if (m_seHandle != fw::SoundManager::kNoHandle) {
        mm::mtl::PtrSingleton<fw::SoundManager>::sys()->stopSe(m_seHandle, 1.0f);
        m_seHandle = fw::SoundManager::kNoHandle;
        TGmkActiveList<GmkSe>::removeGmk(this);
    }
    AGmkBase::dispose();
}

// its phantom follows the row's conditions (made for shapes 2..4); the sound plays while they hold and the player is
// inside the phantom (or it has none), and stops otherwise
void GmkSe::update(float) {
    debugUpdateMmf();
    if (!isValid()) {
        return;
    }
    bool matched = getBdatInfo()->isPopCondMatched();
    if (m_popCondMatched != matched) {
        if (matched) {
            const GmkSet* set = getSet();
            if (set == nullptr || !set->m_createInfo.m_flag) {
                if (!(m_info->m_shape < 2 || m_info->m_shape > 4)) {
                    m_phantom.create(*this, nullptr, false);
                }
            }
        } else {
            m_phantom.dispose();
        }
        m_popCondMatched = matched;
    }
    if (m_seHandle == fw::SoundManager::kNoHandle) {
        if (m_popCondMatched && (m_phantom.m_coliObject == nullptr || m_phantom.m_isInside)) {
            createInst();
            return;
        }
        if (m_seHandle == fw::SoundManager::kNoHandle) {
            return;
        }
    }
    if (m_popCondMatched && (m_phantom.m_coliObject == nullptr || m_phantom.m_isInside)) {
        return;
    }
    if (m_seHandle != fw::SoundManager::kNoHandle) {
        mm::mtl::PtrSingleton<fw::SoundManager>::sys()->stopSe(m_seHandle, 1.0f);
        m_seHandle = fw::SoundManager::kNoHandle;
        TGmkActiveList<GmkSe>::removeGmk(this);
    }
}

void GmkSe::createInst() {
    const GmkSet* set = getSet();
    if (set != nullptr && set->m_createInfo.m_flag) {
        return;
    }
    if (m_seHandle != fw::SoundManager::kNoHandle) {
        mm::mtl::PtrSingleton<fw::SoundManager>::sys()->stopSe(m_seHandle, 1.0f);
        m_seHandle = fw::SoundManager::kNoHandle;
        TGmkActiveList<GmkSe>::removeGmk(this);
    }
    const BdatInfo* info = getBdatInfo();
    if (info->m_playOnce == 1 && (m_isPlayedOnce & 1)) {
        return;
    }
    fw::SoundPack* pack = info->m_seType ? mm::mtl::PtrSingleton<gf::GfFieldSound>::sys()->getMapPack()
                                         : mm::mtl::PtrSingleton<gf::GfFieldSound>::sys()->getCommonPack();
    m_seHandle = mm::mtl::PtrSingleton<fw::SoundManager>::sys()->playSe(info->m_seName, pack, info->m_volumeMin * 0.01f,
                                                                         fw::SoundCategory(7));
    if (m_seHandle == fw::SoundManager::kNoHandle) {
        dispose();
        return;
    }
    mm::mtl::PtrSingleton<fw::SoundManager>::sys()->setVolume(m_seHandle, info->m_volumeMin * 0.01f, 1.0f);
    m_playTime = 0;
    m_isPlayedOnce = 1;
    TGmkActiveList<GmkSe>::addGmk(this);
}

// a second after it starts, its volume by the player's distance: volumeMIN beyond the data's m_outerRange, volumeMAX
// within m_innerRange, in between from the one to the other (scaled by InRoom_volume in a room)
void GmkSe::updateInActiveList(float dt) {
    if (m_seHandle == fw::SoundManager::kNoHandle) {
        return;
    }
    m_playTime += dt;
    if (m_playTime < 1.0f || pad_100) {
        return;
    }
    const Data* data = getData();
    if (data->m_outerRange <= 0.0f || !isPlayerExist()) {
        return;
    }
    const mm::Vec3& playerPos = getPlayerPos();
    float dist = (*m_pos - playerPos).length();
    m_playerDist = dist;
    const BdatInfo* info = getBdatInfo();
    float volume;
    if (data->m_outerRange <= dist) {
        volume = info->m_volumeMin * 0.01f;
    } else if (dist <= data->m_innerRange) {
        volume = info->m_volumeMax * 0.01f;
    } else {
        float rate = 0.0f;
        if (data->m_innerRange < data->m_outerRange) {
            rate = (data->m_outerRange - dist) / (data->m_outerRange - data->m_innerRange);
        }
        float range = (info->m_volumeMax - info->m_volumeMin) * 0.01f;
        mm::clampSelf(range, 0.0f, 1.0f);
        volume = info->m_volumeMin * 0.01f + rate * range;
    }
    if (gf::GfGameManager::isRoom()) {
        volume *= info->m_inRoomVolume * 0.01f;
    }
    mm::mtl::PtrSingleton<fw::SoundManager>::sys()->setVolume(m_seHandle, volume, 0.0f);
}

void GmkSe::debugDraw() const {
    if (isValid() && m_popCondMatched) {
        mm::Mat44 mtx;
        mtx.setTrans(*m_pos);
        const Data* data = getData();
        fw::debug::drawCircleLine(mtx, data->m_innerRange, mm::Col4::blue);
        fw::debug::drawCircleLine(mtx, data->m_outerRange, mm::Col4::red);
    }
}

void GmkSeLine::dispose() {
    if (m_seHandle != fw::SoundManager::kNoHandle) {
        mm::mtl::PtrSingleton<fw::SoundManager>::sys()->stopSe(m_seHandle, 1.0f);
        m_seHandle = fw::SoundManager::kNoHandle;
        TGmkActiveList<GmkSeLine>::removeGmk(this);
    }
    AGmkBase::dispose();
}

void GmkSeLine::update(float) {
    debugUpdateMmf();
    if (!isValid()) {
        return;
    }
    m_popCondMatched = getBdatInfo()->isPopCondMatched();
    if (m_seHandle == fw::SoundManager::kNoHandle) {
        if (m_popCondMatched && isPlayerInsideAabb()) {
            createInst();
            return;
        }
        if (m_seHandle == fw::SoundManager::kNoHandle) {
            return;
        }
    }
    if (m_popCondMatched && isPlayerInsideAabb()) {
        return;
    }
    if (m_seHandle != fw::SoundManager::kNoHandle) {
        mm::mtl::PtrSingleton<fw::SoundManager>::sys()->stopSe(m_seHandle, 1.0f);
        m_seHandle = fw::SoundManager::kNoHandle;
        TGmkActiveList<GmkSeLine>::removeGmk(this);
    }
}

void GmkSeLine::createInst() {
    if (m_seHandle != fw::SoundManager::kNoHandle) {
        mm::mtl::PtrSingleton<fw::SoundManager>::sys()->stopSe(m_seHandle, 1.0f);
        m_seHandle = fw::SoundManager::kNoHandle;
        TGmkActiveList<GmkSeLine>::removeGmk(this);
    }
    const GmkSe::BdatInfo* info = getBdatInfo();
    if (info->m_playOnce && m_played) {
        return;
    }
    fw::SoundPack* pack = info->m_seType ? mm::mtl::PtrSingleton<gf::GfFieldSound>::sys()->getMapPack()
                                         : mm::mtl::PtrSingleton<gf::GfFieldSound>::sys()->getCommonPack();
    m_seHandle = mm::mtl::PtrSingleton<fw::SoundManager>::sys()->playSe(info->m_seName, pack, info->m_volumeMin * 0.01f,
                                                                         fw::SoundCategory(7));
    if (m_seHandle == fw::SoundManager::kNoHandle) {
        dispose();
        return;
    }
    mm::mtl::PtrSingleton<fw::SoundManager>::sys()->setVolume(m_seHandle, info->m_volumeMin * 0.01f, 1.0f);
    pad_60 = 0;
    m_played = true;
    TGmkActiveList<GmkSeLine>::addGmk(this);
}

bool GmkSeLine::isPlayerInsideAabb() const {
    if (!isPlayerExist()) {
        return false;
    }
    const mm::Vec3& pos = getPlayerPos();
    const Data* data = getData();
    return data->m_aabbMin[0] <= pos.x && pos.x < data->m_aabbMax[0] && data->m_aabbMin[1] <= pos.y &&
           pos.y < data->m_aabbMax[1] && data->m_aabbMin[2] <= pos.z && pos.z < data->m_aabbMax[2];
}

void GmkTrigger::create(const CreateInfo& info) {
    AGmkBase::create(info);
    const GmkSet* set = getSet();
    if (set == nullptr || !set->m_createInfo.m_flag) {
        m_phantom.create(*this, nullptr, false);
    }
    applyPopCondMatched(false);
    m_seq = &GmkTrigger::seqWaitToValidLinkGmkList;
}

GmkTrigger::GmkTrigger() : m_phantom(nullptr) {}

void GmkTrigger::dispose() {
    m_seq = nullptr;
    m_phantom.dispose();
    AGmkBase::dispose();
}

void GmkEvent::disposeGmkPhantom() {
    TGmkActiveList<GmkEvent>::removeGmk(this);
    m_phantom.dispose();
}

// starts its tutorial once: every gimmick of its list showing the same tutorial (name and number) is marked as seen
// with it
void GmkTutorial::beginTutorial() {
    if (m_isTutorialStarted) {
        return;
    }
    const Data* data = getData();
    if (data->m_scriptName != nullptr) {
        IGmkList* list = m_list;
        unsigned int num = list->getInstNum();
        for (unsigned int i = 0; i < num; i++) {
            GmkTutorial* gmk = static_cast<GmkTutorial*>(list->getInst(i));
            if (gmk != nullptr && gmk->isValid()) {
                const Data* other = gmk->getData();
                if (other->m_scriptName != nullptr && strcmp(data->m_scriptName, other->m_scriptName) == 0 &&
                    data->m_scriptId == other->m_scriptId) {
                    gf::GfGameFlag::setLocal(1, gmk->getGameFlagId(), 1);
                }
            }
        }
    }
    gf::GfGameFlag::setLocal(1, getGameFlagId(), 1);
    m_isTutorialStarted = true;
    gf::GfPlayFactory::createGmkTutorial(getData()->m_scriptName, getData()->m_scriptId);
}

void GmkTutorial::disposeGmkPhantom() {
    TGmkActiveList<GmkTutorial>::removeGmk(this);
    m_phantom.dispose();
}

void GmkEvent::updateInActiveList(float) {
    if (!m_phantom.m_isInside) {
        return;
    }
    if (!getBdatInfo()->isCondMatched()) {
        return;
    }
    if (!gf::GfGameManager::isPlayEventOK() || gf::GfManager::isExecModeThater() || pad_f1) {
        return;
    }
    if (gf::GfPlayFactory::createOneEventForGimmick(getBdatInfo()->m_eventId)) {
        pad_f1 = true;
        pad_f2 = false;
        gf::SCOM_QUEST_REACH::createArrivePlace(m_createInfo.m_bdatId);
    }
}

void GmkEvent::dispose() {
    pad_f2 = false;
    pad_f1 = false;
    m_isCondMatched = false;
    disposeGmkPhantom();
    AGmkBase::dispose();
}

void GmkTutorial::dispose() {
    m_isTutorialStarted = false;
    disposeGmkPhantom();
    AGmkBase::dispose();
}

void GmkTutorial::update(float) {
    debugUpdateMmf();
    if (!isValid()) {
        return;
    }
    const BdatInfo* info = static_cast<const BdatInfo*>(m_createInfo.m_bdatInfo);
    bool matched = info == nullptr || info->isCondMatched();
    if (m_phantom.m_coliObject != nullptr) {
        if (!matched || gf::GfGameFlag::getLocal(1, getGameFlagId()) != 0) {
            disposeGmkPhantom();
        }
    } else if (matched && gf::GfGameFlag::getLocal(1, getGameFlagId()) == 0) {
        const GmkSet* set = getSet();
        if (set == nullptr || !set->m_createInfo.m_flag) {
            m_phantom.create(*this, nullptr, false);
            TGmkActiveList<GmkTutorial>::addGmk(this);
        }
    }
    if (m_isTutorialStarted && gf::GfFieldGmkTutorial::sys()->isEnd()) {
        m_isTutorialStarted = false;
    }
}

static inline bool getDebugScreenPos(float& x, float& y, const mm::Vec3& pos) {
    mm::Vec3 screenPos;
    if (!ml::ScnCamUtil::getScreenPos(screenPos, mm::mtl::PtrSingleton<ml::Scn>::sys()->getCam(-1), true, pos)) {
        return false;
    }
    x = screenPos.x;
    y = screenPos.y;
    return true;
}

void GmkTutorial::debugDraw() const {
    if (!isValid()) {
        return;
    }
    mm::Col4 color = m_isTutorialStarted ? mm::Col4::red : mm::Col4::white;
    float x, y;
    if (getDebugScreenPos(x, y, *m_pos)) {
        mm::mtl::FixStr<256> str;
        str.format("%s:%d", getData()->m_scriptName, getData()->m_scriptId);
        fw::debug::drawFont(static_cast<int>(x), static_cast<int>(y) + 16, color, str.m_str);
    }
}

void GmkMapObj::onGobEvent(gf::IGfObjListener::OBJEVT evt, gf::GF_OBJ_HANDLE* handle) {
    AGmkBase::onGobEvent(evt, handle);
    if (evt == gf::IGfObjListener::OBJEVT(3)) {
        disposeGobInst(false);
    }
}

void GmkMapObj::dispose() {
    disposeGobInst(false);
    AGmkBase::dispose();
}

void GmkMapObj::disposeGobInst(bool req) {
    gf::GF_OBJ_HANDLE* gob = m_gobInst;
    if (gob == reinterpret_cast<gf::GF_OBJ_HANDLE*>(-1)) {
        return;
    }
    if (req && m_disposeWait > 0.0f) {
        float wait = m_disposeWait;
        unsigned int arg = m_disposeArg;
        gf::GfObjAcc acc(gob);
        if (acc.getObj() != nullptr && !acc.isDestroy() && !acc.testFlag(0x11)) {
            gf::SCOM_DESTROY_GAME_OBJ::create(gob, wait, arg);
        }
        m_disposeWait = 0.0f;
    } else {
        {
            gf::GfObjAcc acc(gob);
            if (acc.m_obj != nullptr) {
                acc.setUserData(gf::GfObjUserData(0), 0);
            }
        }
        gmk::disposeGobInst(m_gobInst, 0.0f);
        m_gobInst = reinterpret_cast<gf::GF_OBJ_HANDLE*>(-1);
    }
}

void GmkMapObj::update(float dt) {
    AGmkBase::update(dt);
    if (!isValid() || !isInterestPosExist()) {
        return;
    }
    if (canPopGobInst()) {
        createGobInst();
    } else if (canDepopGobInst()) {
        disposeGobInst(true);
    }
}

bool GmkMapObj::canPopGobInst() const {
    return m_gobInst == reinterpret_cast<gf::GF_OBJ_HANDLE*>(-1) &&
           getBdatInfo()->isPopCondMatched(*m_pos) && (!m_gimmickLinked || m_gimmickUnsolved);
}

bool GmkMapObj::canDepopGobInst() const {
    if (m_gobInst == reinterpret_cast<gf::GF_OBJ_HANDLE*>(-1)) {
        return false;
    }
    if (getBdatInfo()->isDepopCondMatched(*m_pos)) {
        return true;
    }
    if (m_gimmickLinked && !m_gimmickUnsolved) {
        return true;
    }
    return false;
}

void GmkMapObj::createGobInst() {
    const GmkSet* set = getSet();
    if (set != nullptr && set->m_createInfo.m_flag) {
        return;
    }
    disposeGobInst(false);
    {
        CBdatWrapper bdat(m_list->getBindedBdatFp());
        m_gobInst = gf::GfObjFactory::createGmkMapObj(bdat, m_createInfo.m_bdatId);
        setGobUserData(m_gobInst, this);
        gf::GF_OBJ_HANDLE* handle = m_gobInst;
        if (handle != reinterpret_cast<gf::GF_OBJ_HANDLE*>(-1)) {
            bool disp = m_isDisp;
            if (disp) {
                getGmkType();
            }
            gf::GfObjAcc acc(handle);
            if (acc.m_obj != nullptr) {
                acc.setDisp(gf::OBJDISP(8), disp);
            }
        }
    }
    gf::GfObjSetupGimmick* setup = getSetupOf<gf::GfObjSetupGimmick>(gf::GfObjManager::getObjInfo(m_gobInst), 8);
    const mm::Vec3* xform = m_pos;
    setup->m_initialPos = xform[0];
    setup->m_initialRot = xform[1];
    setup->setInitialScale(m_pos[2].x);
}

GmkCollision::GmkCollision(const CreateInfo* info)
    : m_name(nullptr), m_coliObject(nullptr), m_leaderEntered(false), m_leaderLeft(false), m_leaderInside(false) {
    if (info != nullptr) {
        create(*info);
    }
}

void GmkCollision::create(const CreateInfo& info) {
    dispose();
    m_info = info;
    if (m_info.pad_30 && m_info.m_type != 2 && m_info.m_type != 3) {
        m_info.m_type = 2;
        m_info.m_size[1] = m_info.m_size[0];
    }
    fw::ColiCharacterInfo coliInfo;
    coliInfo.m_followType = fw::ColiType(0);
    coliInfo.m_priority = 799;
    coliInfo.pad_14 = 0x200000;
    coliInfo.m_stateFlags = 2;
    coliInfo.m_listener = this;
    coliInfo.m_userData = this;
    coliInfo.m_eventMask = 5;
    switch (info.m_type) {
    case 1: {
        fw::ColiShapeSphere shape(info.m_size[0]);
        coliInfo.m_shape = &shape;
        m_coliObject = fw::ColiObject::createColiCharacter(coliInfo, mm::mtl::IntrusivePtr<fw::ReferenceFrame>());
        break;
    }
    case 2: {
        fw::ColiShapeCapsule shape(info.m_size[0], info.m_size[1]);
        shape.m_flag = info.pad_30;
        coliInfo.m_shape = &shape;
        m_coliObject = fw::ColiObject::createColiCharacter(coliInfo, mm::mtl::IntrusivePtr<fw::ReferenceFrame>());
        break;
    }
    case 3: {
        fw::ColiShapeBox shape(mm::Vec3(info.m_size[0], info.m_size[1], info.m_size[2]));
        shape.m_flag = info.pad_30;
        coliInfo.m_shape = &shape;
        m_coliObject = fw::ColiObject::createColiCharacter(coliInfo, mm::mtl::IntrusivePtr<fw::ReferenceFrame>());
        break;
    }
    }
    mm::Mat44 mat;
    mat.setRotXYZ(info.m_rot);
    mat.addTrans(info.m_pos);
    m_coliObject->setMatrix(mat);
}

void GmkBattleLock::dispose() {
    if (m_effectHandle != 0) {
        mm::mtl::PtrSingleton<fw::EffectManager>::sys()->remove(m_effectHandle);
        m_effectHandle = 0;
    }
    m_collision.dispose();
    AGmkBase::dispose();
}

void GmkBattleLock::update(float) {
    debugUpdateMmf();
    if (!isValid()) {
        return;
    }
    if (m_enemyCount > 0) {
        if (m_collision.m_coliObject == nullptr && gf::GfGameManager::isEnableCreateBattleLock()) {
            createGmkCollision();
            createEffect();
        }
    } else if (m_collision.m_coliObject != nullptr) {
        if (!(gf::GfDataUtil::getScenarioFlag() == 7039 && gf::GfGameManager::isBattle())) {
            m_collision.dispose();
            if (m_effectHandle != 0) {
                if (mm::mtl::PtrSingleton<fw::EffectManager>::sys()->getDeadFlag(m_effectHandle)) {
                    mm::mtl::PtrSingleton<fw::EffectManager>::sys()->dead(m_effectHandle);
                } else {
                    mm::mtl::PtrSingleton<fw::EffectManager>::sys()->fadeOutDead(m_effectHandle, 5);
                }
                m_effectHandle = 0;
            }
        }
    }
    if (m_effectHandle != 0) {
        bool disp = !gf::GfGameManager::isPlayEvent();
        mm::mtl::PtrSingleton<fw::EffectManager>::sys()->setDisp(m_effectHandle, disp);
    }
}

void GmkBattleLock::createEffect() {
    const GmkSet* set = getSet();
    if (set != nullptr && set->m_createInfo.m_flag) {
        return;
    }
    if (m_effectHandle != 0) {
        mm::mtl::PtrSingleton<fw::EffectManager>::sys()->remove(m_effectHandle);
        m_effectHandle = 0;
    }
    const unsigned char* data = m_createInfo.m_data;
    switch (m_info->m_shape) {
    case 3:
        m_effectHandle = mm::mtl::PtrSingleton<fw::EffectManager>::sys()->create(
            data[0] ? "cmn_204_001" : "cmn_204_011", nullptr, true);
        break;
    case 4:
        m_effectHandle = mm::mtl::PtrSingleton<fw::EffectManager>::sys()->create(
            data[0] ? "cmn_204_000" : "cmn_204_010", nullptr, true);
        break;
    default:
        return;
    }
    if (m_effectHandle != 0) {
        mm::mtl::PtrSingleton<fw::EffectManager>::sys()->setCategory(m_effectHandle, fw::EF_CATEGORY(1));
        applyEffectParam();
    }
}

void GmkFieldLock::dispose() {
    m_collision.dispose();
    AGmkBase::dispose();
}

void GmkFieldLock::update(float dt) {
    debugUpdateMmf();
    if (!isValid()) {
        return;
    }
    if (m_collision.m_leaderEntered && pad_c0 > 2.0f && gf::GfGameManager::isFieldLockMsgOK()) {
        unsigned short msgId = getBdatInfo()->m_txtId;
        gf::MenuCommonWindowParam param;
        param.m_bdat = gf::GfDataBdat::getFP(gf::BDAT_fld_helpms);
        param.m_msgId = msgId;
        gf::GfPlayFactory::createCommonMessage(param);
    }
    if (m_collision.m_coliObject != nullptr) {
        m_collision.m_leaderEntered = false;
        m_collision.m_leaderLeft = false;
    }
    pad_c0 = m_collision.m_leaderInside ? 0.0f : pad_c0 + dt;
    const BdatInfo* info = getBdatInfo();
    if ((info->m_scenarioFlag.m_scenarioFlagMax == 0 || info->m_scenarioFlag.isMatch()) &&
        (!info->m_questFlag.isSet() || info->m_questFlag.isMatch()) &&
        (info->m_condition == 0 || gf::GfGameCond::isGameCond(info->m_condition))) {
        if (m_collision.m_coliObject == nullptr) {
            createGmkCollision();
        }
    } else if (m_collision.m_coliObject != nullptr) {
        m_collision.dispose();
    }
}
void GmkEffect::getLocatorPosRotXYZ(mm::Vec3& pos, mm::Vec3& rot) const {
    pos = m_pos[0];
    rot = m_pos[1];
    const Data* data = getData();
    if (data->m_locatorId >= 0) {
        const IGmkList* list = getSet()->m_gmkLists[GmkEffectLocator::TYPE];
        if (list != nullptr && list->isValid()) {
            const AGmkBase* locator = list->getInst(data->m_locatorId);
            pos = locator->m_pos[0];
            rot = locator->m_pos[1];
        }
    }
}

// the gimmick data's show conditions into its conditions (bytes 0x14..0x22)
void GmkEffect::create(const CreateInfo& info) {
    if (info.m_bdatInfo == nullptr) {
        return;
    }
    AGmkBase::create(info);
    const Data* data = getData();
    int time = data->m_time0;
    if (data->m_time1) {
        time |= 2;
    }
    if (data->m_time2) {
        time |= 4;
    }
    if (data->m_time3) {
        time |= 8;
    }
    if (data->m_time4) {
        time |= 0x10;
    }
    if (data->m_time5) {
        time |= 0x20;
    }
    m_popTime.m_time = time;
    unsigned char weather = 0;
    if (data->m_weather0) {
        weather |= 0x10;
    }
    if (data->m_weather1) {
        weather |= 1;
    }
    if (data->m_weather2) {
        weather |= 2;
    }
    if (data->m_weather3) {
        weather |= 4;
    }
    if (data->m_weather4) {
        weather |= 8;
    }
    m_popWeather.m_weather = weather;
    m_popInOutDoor = InOutDoorCond(data->m_inOutDoor0, data->m_inOutDoor1);
    if (data->m_cloud[0]) {
        if (!data->m_cloud[1]) {
            m_popCloud.m_cloudSea = 0;
        }
    } else if (data->m_cloud[1]) {
        m_popCloud.m_cloudSea = 1;
    }
    m_seq = &GmkEffect::seqValidateResHandle;
}

void GmkEffect::seqValidateResHandle(float) {
    fw::EffectPack* pack = gf::GfFieldManager::getEffectPack();
    if (pack == nullptr) {
        return;
    }
    const char* name = getData()->m_effectName;
    m_resHandle = mm::mtl::PtrSingleton<fw::EffectManager>::sys()->search(name, pack);
    if (m_resHandle == nullptr) {
        return;
    }
    m_hasCamAxis = mm::mtl::PtrSingleton<fw::EffectManager>::sys()->containsCamAxis(m_resHandle);
    m_seq = &GmkEffect::seqUpdate;
}

void GmkEffect::seqUpdate(float) {
    if (m_effectHandle == 0 && !(gf::GfGameManager::isGameTypeIra() && pad_b1 && !pad_b2) && m_flags.test(0) &&
        m_flags.test(1)) {
        const GmkSet* set = getSet();
        if (set != nullptr && set->m_createInfo.m_flag) {
            return;
        }
        m_effectHandle = mm::mtl::PtrSingleton<fw::EffectManager>::sys()->create(m_resHandle, true);
        mm::mtl::PtrSingleton<fw::EffectManager>::sys()->setCategory(m_effectHandle, fw::EF_CATEGORY(1));
        applyEffectParam(false);
        return;
    }
    if (m_effectHandle != 0 && ((gf::GfGameManager::isGameTypeIra() && pad_b1 && !pad_b2) ||
                                !(m_flags.test(0) && !m_flags.test(2)))) {
        if (m_effectHandle != 0) {
            if (pad_c1) {
                mm::mtl::PtrSingleton<fw::EffectManager>::sys()->remove(m_effectHandle);
            } else if (mm::mtl::PtrSingleton<fw::EffectManager>::sys()->getDeadFlag(m_effectHandle)) {
                mm::mtl::PtrSingleton<fw::EffectManager>::sys()->dead(m_effectHandle);
            } else {
                mm::mtl::PtrSingleton<fw::EffectManager>::sys()->fadeOutDead(m_effectHandle, 5);
            }
            m_effectHandle = 0;
        }
    }
}

void GmkEffect::dispose() {
    m_flags.reset();
    if (m_effectHandle != 0) {
        mm::mtl::PtrSingleton<fw::EffectManager>::sys()->remove(m_effectHandle);
        m_effectHandle = 0;
    }
    AGmkBase::dispose();
    m_seq = nullptr;
    m_resHandle = nullptr;
}

void GmkEffect::update(float dt) {
    AGmkBase::update(dt);
    if (isValid()) {
        updatePopDepopCond();
        if (m_seq) {
            (this->*m_seq)(dt);
        }
    }
}

// getYSnapPos with the pop finders' line test (all four build the same config inline; the name is not the
// original's)
static inline bool getYSnapPosForPop(mm::Vec3& pos, const mm::Vec3& from, float length) {
    fw::ColiCheckConfig config;
    config.m_mode = 2;
    config.m_flags = 9;
    config.m_mask = 0x80000020;
    return getYSnapPos(pos, from, length, config);
}

// the row's pop conditions (the flag, time and condition columns only for a row with no group); the gimmick is
// not read
void GmkMobInsts::BdatInfo::create(CBdatWrapper bdat, int row, const AGmkBase& gmk) {
    m_group = (unsigned short)Bdat::getValCheck(bdat.m_fp, "Group", row, 2);
    m_squadId = (unsigned short)Bdat::getValCheck(bdat.m_fp, "squadId", row, 2);
    if (m_group == 0) {
        m_scenarioFlag = ScenarioFlagCond(bdat, row, gmk);
        m_questFlag = QuestFlagCond(bdat, row, gmk);
        m_timeRange.m_time = (unsigned short)Bdat::getValCheck(bdat.m_fp, "TimeRange", row, 2);
        m_condition = (unsigned short)Bdat::getValCheck(bdat.m_fp, "Condition", row, 2);
    }
    m_mot = (unsigned short)Bdat::getValCheck(bdat.m_fp, "Mot", row, 2);
    m_collision = (unsigned short)Bdat::getValCheck(bdat.m_fp, "Collision", row, 2);
    m_reactionRange = (unsigned short)Bdat::getValCheck(bdat.m_fp, "ReactionRange", row, 2);
    m_reactionPercent = (unsigned short)Bdat::getValCheck(bdat.m_fp, "ReactionPercent", row, 2);
    m_reactionMot = (unsigned short)Bdat::getValCheck(bdat.m_fp, "ReactionMot", row, 2);
    m_battleReaction = (unsigned short)Bdat::getValCheck(bdat.m_fp, "BattleReaction", row, 2);
    unsigned int visibleXZ = Bdat::getValCheckU16(bdat.m_fp, "Visible_XZ", row);
    unsigned short visibleY = Bdat::getValCheckU16(bdat.m_fp, "Visible_Y", row);
    m_visible.m_horizontalSq = (float)visibleXZ * (float)visibleXZ;
    m_visible.m_verticalSq = (float)visibleY * (float)visibleY;
    unsigned short invisibleXZ = Bdat::getValCheckU16(bdat.m_fp, "Invisible_XZ", row);
    if (invisibleXZ <= visibleXZ) {
        invisibleXZ = visibleXZ + 1;
    }
    unsigned short invisibleY = Bdat::getValCheckU16(bdat.m_fp, "Invisible_Y", row);
    if (invisibleY <= visibleY) {
        invisibleY = visibleY + 1;
    }
    m_invisible.m_horizontalSq = (float)invisibleXZ * (float)invisibleXZ;
    m_invisible.m_verticalSq = (float)invisibleY * (float)invisibleY;
    if (gf::GfGameManager::fn_7100305E50() && Bdat::getMember(bdat.m_fp, "MissionID") != nullptr) {
        m_missionId = Bdat::getValCheck(bdat.m_fp, "MissionID", row, 2);
    }
}

// a squad with room places the objects; else the gimmick's position (m_popInfo.m_popNum 1) or a point in its
// shape; the rotation is the gimmick's; snapped on the ground when its data's first byte says so
bool GmkMob::PopXformFinder::findPosRot(mm::Vec3& pos, mm::Vec3& rot) const {
    GmkSquad* squad = m_gmk->m_insts.m_squad;
    unsigned int num;
    if (squad != nullptr && (num = m_gmk->getGobInstNum()) != 0 && num < squad->m_memberNum) {
        gf::GfObjAcc acc(m_gmk->getGobInst(0));
        if (!acc.isValidTransform()) {
            return false;
        }
        squad->getPosRotY(pos, rot.y, m_gmk->getGobInstNum());
        rot.z = 0.0f;
        rot.x = 0.0f;
    } else if (m_gmk->m_insts.m_popInfo.m_popNum == 1) {
        pos = *m_gmk->m_pos;
    } else {
        m_gmk->getPositionInShape(pos, false);
    }
    rot = m_gmk->m_pos[1];
    if (*m_gmk->m_createInfo.m_data != 0) {
        float half = m_gmk->getYSnapRayLength() * 0.5f;
        mm::Vec3 from;
        from.x = pos.x;
        from.y = pos.y + half;
        from.z = pos.z;
        if (!getYSnapPosForPop(pos, from, half + half)) {
            return false;
        }
    }
    return true;
}

void GmkMobInsts::create(const CreateInfo& info) {
    dispose();
    m_createInfo = info;
    m_bdatInfo.create(info.m_bdat, info.m_bdatId, *info.m_gmk);
#line 513 "D:/Monolithsoft/BF2/prog/application/BF2\\gmk/gmk_mob/gmk_mob_impl.h"
    m_gobInsts = new (gf::getAllocator(gf::ALLOCATOR(0)), GF_NEW_FILE, GF_NEW_LINE, 8)
        mm::mtl::Vector<gf::GF_OBJ_HANDLE*>(gf::getAllocator(gf::ALLOCATOR(0)));
    createSquad(m_bdatInfo.m_squadId);
    m_seq = &GmkMobInsts::seqUpdatePopDepop;
}

// with a row: the insts from the list's table and the row
void GmkMob::create(const AGmkBase::CreateInfo& info) {
    if (info.m_bdatInfo != nullptr) {
        AGmkBase::create(info);
        GmkMobInsts::CreateInfo insts;
        insts.m_gmk = this;
        insts.m_bdat = CBdatWrapper(m_list->getBindedBdatFp());
        insts.m_bdatId = info.m_bdatId;
        m_insts.create(insts);
    }
}

void GmkMob::dispose() {
    m_insts.dispose();
    AGmkBase::dispose();
}

GmkMob::~GmkMob() { dispose(); }

// the insts pop and depop around the gimmick's position
void GmkMob::update(float dt) {
    AGmkBase::update(dt);
    if (isValid()) {
        GmkMobInsts::UpdateInfo updateInfo;
        PopXformFinder finder(this);
        updateInfo.m_dt = dt;
        updateInfo.m_pos = m_pos;
        updateInfo.m_finder = &finder;
        if (m_insts.isValid()) {
            if (m_insts.m_seq) {
                (m_insts.*m_insts.m_seq)(updateInfo);
            }
        }
    }
}

// a destroyed object leaves the insts' objects
void GmkMob::onGobEvent(gf::IGfObjListener::OBJEVT evt, gf::GF_OBJ_HANDLE* handle) {
    AGmkBase::onGobEvent(evt, handle);
    if (evt == gf::IGfObjListener::OBJEVT(3) && handle != reinterpret_cast<gf::GF_OBJ_HANDLE*>(-1)) {
        m_insts.removeGobInst(handle);
    }
}

GmkMobInsts::GmkMobInsts() {}

void GmkMobInsts::validateDisp(gf::GF_OBJ_HANDLE* handle) const {
    if (AGmkBase* gmk = getBindedGmkInst(handle)) {
        gmk->getGmkType();
        bool disp = pad_a0;
        gf::GfObjAcc acc(handle);
        if (acc.m_obj != nullptr) {
            acc.setDisp(gf::OBJDISP(8), disp);
        }
    }
}

// the squad released, the objects destroyed and their list freed; the sequence and flag bits 0..2 cleared
void GmkMobInsts::dispose() {
    m_seq = nullptr;
    m_flags &= ~7UL;
    if (m_squad != nullptr) {
        m_squad->release();
        m_squad = nullptr;
    }
    disposeGobInsts(false);
    if (m_gobInsts != nullptr) {
        delete m_gobInsts;
        m_gobInsts = nullptr;
    }
    m_createInfo = CreateInfo();
}

// a squad for the row's squadId (its gimmick set's row and the id less one)
void GmkMobInsts::createSquad(unsigned short squadId) {
    if (m_squad != nullptr) {
        m_squad->release();
        m_squad = nullptr;
    }
    if (squadId != 0) {
        GmkSquad::CreateInfo info;
        info.m_gmkSetId = static_cast<const GmkSet*>(m_createInfo.m_gmk->m_list->getCreateInfo().m_param)->m_createInfo.m_bdatId;
        info.m_leaderIndx = squadId - 1;
#line 716 "D:/Monolithsoft/BF2/prog/application/BF2\\gmk/gmk_mob/gmk_mob_impl.h"
        GmkSquad* squad = new (gf::getAllocator(gf::ALLOCATOR(0)), GF_NEW_FILE, GF_NEW_LINE, 8) GmkSquad(&info);
        m_squad = squad;
        squad->addRef();
    }
}

// while the interest position exists: the objects pop when the row's conditions hold within the visible range and
// fade out when the conditions fail or the position leaves the invisible range; one more pops while it is in range
void GmkMobInsts::seqUpdatePopDepop(const UpdateInfo& info) {
    if (!isInterestPosExist()) {
        return;
    }
    updatePopDepopCond(info);
    if (!hasGobInst() && (m_flags & 3) == 3) {
        createGobInsts();
        unsigned int capacity = m_gobInsts->capacity();
        info.m_finder->onCreateGobInsts(capacity);
    } else if (hasGobInst() && (m_flags & 5) != 5) {
        disposeGobInsts(true);
    }
    if (m_flags & 2) {
        m_popInfo.update(*this, *m_gobInsts, *info.m_finder);
    }
}

// fade: the live objects fade out and the sequence waits for them; else they are destroyed at once and the list is
// freed
void GmkMobInsts::disposeGobInsts(bool fade) {
    if (hasGobInst()) {
        unsigned long num = m_gobInsts->size();
        for (unsigned long i = 0; i < num; i++) {
            gf::GF_OBJ_HANDLE* handle = (*m_gobInsts)[i];
            if (handle != reinterpret_cast<gf::GF_OBJ_HANDLE*>(-1)) {
                gf::GfObjAcc acc(handle);
                if (fade) {
                    if (acc.getObj() != nullptr && !acc.isDestroy() && !acc.testFlag(0x11)) {
                        gf::SCOM_DESTROY_GAME_OBJ::create(handle, 1.0f, 0);
                    }
                } else {
                    if (acc.m_obj != nullptr) {
                        acc.setUserData(gf::GfObjUserData(0), 0);
                    }
                    gf::GfObjUtil::destroy(handle);
                }
            }
        }
        if (fade) {
            m_seq = &GmkMobInsts::seqWaitToFadeOutOfGobInst;
            return;
        }
        m_gobInsts->clear();
        m_popInfo.m_popNum = 0;
        m_popInfo.m_mobIds.clear();
    }
}

// the pop row read again and the list made room for its count
void GmkMobInsts::createGobInsts() {
    disposeGobInsts(false);
    m_popInfo.create(m_createInfo.m_bdat, m_createInfo.m_bdatId);
    m_gobInsts->destroy();
    m_gobInsts->setAllocator(gf::getAllocator(gf::ALLOCATOR(0)));
    m_gobInsts->reserve(static_cast<unsigned int>(m_popInfo.m_popNum));
}

// back to popping once every object has faded out
void GmkMobInsts::seqWaitToFadeOutOfGobInst(const UpdateInfo& info) {
    if (getGobInstNum() == 0) {
        m_gobInsts->clear();
        m_popInfo.m_popNum = 0;
        m_popInfo.m_mobIds.clear();
        m_seq = &GmkMobInsts::seqUpdatePopDepop;
    }
}

// within its visible distances of the interest position, and that within the mob slots' pop distance limit
bool GmkMobInsts::BdatInfo::isPopDistCondMatched(const mm::Vec3& pos) const {
    if (!m_visible.isMatch(pos)) {
        return false;
    }
    if (!isInterestPosExist()) {
        return false;
    }
    mm::Vec3 d = getInterestPos() - pos;
    float distSq = d.dot(d);
    gf::GfFieldGimmick* fieldGimmick = mm::mtl::PtrSingleton<gf::GfFieldGimmick>::sys();
    float limit = fieldGimmick != nullptr ? fieldGimmick->m_mobSlotMgr.m_popDistSqLimit : 1.0e12f;
    return !(limit < distSq);
}

void GmkMobInsts::validateDisp() const {
    if (isValid()) {
        unsigned int num = getGobInstNum();
        for (unsigned int i = 0; i < num; i++) {
            validateDisp((*m_gobInsts)[i]);
        }
    }
}

void GmkRoutedMob::PopXformFinder::onPopGob(gf::GF_OBJ_HANDLE* handle) const {
    if (m_navi != nullptr) {
        m_gmk->bindRouteNavi(handle, *m_navi);
    }
}

void GmkRoutedMob::bindRouteNavi(gf::GF_OBJ_HANDLE* handle, GmkRouteNavi& navi) {
    if (handle != reinterpret_cast<gf::GF_OBJ_HANDLE*>(-1)) {
        for (std::pair<gf::GF_OBJ_HANDLE*, GmkRouteNavi>* it = m_navis.begin(); it != m_navis.end(); ++it) {
            if (it->first == handle) {
                it->first = reinterpret_cast<gf::GF_OBJ_HANDLE*>(-1);
                it->second.dispose();
                break;
            }
        }
    }
    for (std::pair<gf::GF_OBJ_HANDLE*, GmkRouteNavi>* it = m_navis.begin(); it != m_navis.end(); ++it) {
        if (&it->second == &navi) {
            it->first = handle;
            return;
        }
    }
}

// with a row: the route, then the insts from the list's table and the row
void GmkRoutedMob::create(const AGmkBase::CreateInfo& info) {
    if (info.m_bdatInfo != nullptr) {
        GmkRoute::create(info);
        GmkMobInsts::CreateInfo insts;
        insts.m_gmk = this;
        insts.m_bdat = CBdatWrapper(m_list->getBindedBdatFp());
        insts.m_bdatId = info.m_bdatId;
        m_insts.create(insts);
    }
}

// Switch 2 clears the navis and keeps their memory (vector::__clear after an empty() test); Switch 1 destroyed them
void GmkRoutedMob::dispose() {
    if (!m_navis.empty()) {
        m_navis.clear();
    }
    m_insts.dispose();
    GmkRoute::dispose();
}

GmkRoutedMob::~GmkRoutedMob() { dispose(); }

// the insts pop and depop by the route position nearest to the player
void GmkRoutedMob::update(float dt) {
    AGmkBase::update(dt);
    if (isValid() && isPlayerExist()) {
        mm::Vec3 pos;
        if (getNearestPos(pos, getPlayerPos())) {
            GmkMobInsts::UpdateInfo updateInfo;
            PopXformFinder finder(this);
            updateInfo.m_dt = dt;
            updateInfo.m_pos = &pos;
            updateInfo.m_finder = &finder;
            if (m_insts.isValid()) {
                if (m_insts.m_seq) {
                    (m_insts.*m_insts.m_seq)(updateInfo);
                }
            }
        }
    }
}

void GmkRoutedMob::debugDraw() const {
    if (isValid()) {
        bool popped = m_insts.m_flags & 1;
        if (isValid()) {
            if (popped) {
                debugDrawRoute(mm::Col4(mm::Col4::yellow));
            } else {
                debugDrawRoute(mm::Col4(mm::Col4::gray));
            }
        }
    }
}

void GmkRoutedMob::createRouteNavis(unsigned int num) {
    if (m_navis.size() != 0) {
        m_navis.destroy();
    }
    m_navis.setAllocator(gf::getAllocator(gf::ALLOCATOR(0)));
    m_navis.reserve(num);
    m_navis.resize(num);
    if (m_navis.size() != 0) {
        for (std::pair<gf::GF_OBJ_HANDLE*, GmkRouteNavi>* it = m_navis.begin(); it != m_navis.end(); ++it) {
            it->first = reinterpret_cast<gf::GF_OBJ_HANDLE*>(-1);
        }
    }
}

// a destroyed object leaves its route navigator and the insts' objects
void GmkRoutedMob::onGobEvent(gf::IGfObjListener::OBJEVT evt, gf::GF_OBJ_HANDLE* handle) {
    AGmkBase::onGobEvent(evt, handle);
    if (evt == gf::IGfObjListener::OBJEVT(3) && handle != reinterpret_cast<gf::GF_OBJ_HANDLE*>(-1)) {
        for (std::pair<gf::GF_OBJ_HANDLE*, GmkRouteNavi>* it = m_navis.begin(); it != m_navis.end(); ++it) {
            if (it->first == handle) {
                it->first = reinterpret_cast<gf::GF_OBJ_HANDLE*>(-1);
                it->second.dispose();
                break;
            }
        }
        m_insts.removeGobInst(handle);
    }
}

void GmkLandmark::dispose() {
    disposeGmkPhantom();
    AGmkBase::dispose();
}

void GmkLandmark::disposeGmkPhantom() {
    m_phantom.dispose();
    if (!m_isInPhantom) {
        return;
    }
    m_isInPhantom = false;
    gf::GfMenuObjLocationTelop::cancel();
    if (GmkLandmarkManager::sys() != nullptr) {
        GmkLandmarkManager::sys()->m_list.remove(this);
        if (GmkLandmarkManager::sys()->m_list.empty()) {
            GmkLandmarkManager::sys()->m_currentLandmark = nullptr;
        } else {
            GmkLandmarkManager::sys()->m_currentLandmark = GmkLandmarkManager::sys()->m_list.front();
        }
    }
}

void GmkLandmark::update(float) {
    debugUpdateMmf();
    if (!isValid()) {
        return;
    }
    bool matched = getBdatInfo()->isCondMatched();
    if (m_isCondMatched != matched) {
        if (matched) {
            const GmkSet* set = getSet();
            if (set == nullptr || !set->m_createInfo.m_flag) {
                m_phantom.create(*this, this, false);
            }
        } else {
            disposeGmkPhantom();
        }
        m_isCondMatched = matched;
    }
    if (m_phantom.m_isInside && gf::GfGameManager::isLandmarkUiOK()) {
        beginEvent();
    }
}

GmkLandmark::~GmkLandmark() { dispose(); }

unsigned char* GmkNpc::getBindedBdatFp() const { return m_list->getBindedBdatFp(); }

int GmkNpc::getBindedBdatId() const { return m_createInfo.m_bdatId; }

void GmkNpc::debugDraw() const {
    if (isValid()) {
        getBdatInfo()->isPopCommonCondMatched(*this);
    }
}

// clears the game object's user data (the object stays)
void GmkNpc::unbindToGameObj(gf::GF_OBJ_HANDLE* handle) const {
    if (handle != reinterpret_cast<gf::GF_OBJ_HANDLE*>(-1)) {
        gf::GfObjAcc acc(handle);
        if (acc.m_obj != nullptr) {
            acc.setUserData(gf::GfObjUserData(0), 0);
        }
    }
}


void GmkNpc::BdatInfo::create(CBdatWrapper bdat, int row, const AGmkBase& gmk) {
    m_group = (unsigned short)Bdat::getValCheck(bdat.m_fp, "Group", row, 2);
    m_battleReaction = (unsigned short)Bdat::getValCheck(bdat.m_fp, "BattleReaction", row, 2);
    if (m_group == 0) {
        m_scenarioFlag = ScenarioFlagCond(bdat, row, gmk);
        m_questFlag = QuestFlagCond(bdat, row, gmk);
        m_timeRange.m_time = (unsigned short)Bdat::getValCheck(bdat.m_fp, "TimeRange", row, 2);
        m_condition = (unsigned short)Bdat::getValCheck(bdat.m_fp, "Condition", row, 2);
    }
    unsigned int visibleXZ = Bdat::getValCheckU16(bdat.m_fp, "Visible_XZ", row);
    unsigned short visibleY = Bdat::getValCheckU16(bdat.m_fp, "Visible_Y", row);
    m_visibleXZSq = (float)visibleXZ * (float)visibleXZ;
    m_visibleYSq = (float)visibleY * (float)visibleY;
    unsigned short invisibleXZ = Bdat::getValCheckU16(bdat.m_fp, "Invisible_XZ", row);
    if (invisibleXZ <= visibleXZ) {
        invisibleXZ = visibleXZ + 1;
    }
    unsigned short invisibleY = Bdat::getValCheckU16(bdat.m_fp, "Invisible_Y", row);
    if (invisibleY <= visibleY) {
        invisibleY = visibleY + 1;
    }
    m_invisibleXZSq = (float)invisibleXZ * (float)invisibleXZ;
    m_invisibleYSq = (float)invisibleY * (float)invisibleY;
    if (gf::GfGameManager::fn_7100305E50() && Bdat::getMember(bdat.m_fp, "MissionID") != nullptr) {
        m_missionId = Bdat::getValCheck(bdat.m_fp, "MissionID", row, 2);
    }
}


unsigned char* GmkRoutedNpc::getBindedBdatFp() const { return m_list->getBindedBdatFp(); }

int GmkRoutedNpc::getBindedBdatId() const { return m_createInfo.m_bdatId; }

// the count it is given is not used: the list updates none a frame (GmkNpcManager updates the NPCs)
GmkNpcList::GmkNpcList(unsigned int) : TGmkList(0) {}

void GmkNpcList::createGmk(void* data) {
    TGmkList::createGmk(data);
    GmkSet* set = static_cast<GmkSet*>(getCreateInfo().m_param);
    unsigned int num = getInstNum();
    for (unsigned int i = 0; i < num; i++) {
        set->m_npcManager.addGmkNpc(&m_gmks[i]);
    }
}

void GmkNpcList::disposeGmk() {
    GmkSet* set = static_cast<GmkSet*>(getCreateInfo().m_param);
    if (set != nullptr) {
        unsigned int num = getInstNum();
        for (unsigned int i = 0; i < num; i++) {
            set->m_npcManager.removeGmkNpc(&m_gmks[i]);
        }
    }
    TGmkList::disposeGmk();
}

GmkNpcList::~GmkNpcList() {
    dispose();
}

void GmkRoutedNpcList::createGmk(void* data) {
    TGmkList::createGmk(data);
    GmkSet* set = static_cast<GmkSet*>(getCreateInfo().m_param);
    unsigned int num = getInstNum();
    for (unsigned int i = 0; i < num; i++) {
        set->m_npcManager.addGmkNpc(&m_gmks[i]);
    }
}

void GmkRoutedNpcList::disposeGmk() {
    GmkSet* set = static_cast<GmkSet*>(getCreateInfo().m_param);
    if (set != nullptr) {
        unsigned int num = getInstNum();
        for (unsigned int i = 0; i < num; i++) {
            set->m_npcManager.removeGmkNpc(&m_gmks[i]);
        }
    }
    TGmkList::disposeGmk();
}

GmkRoutedNpcList::~GmkRoutedNpcList() {
    dispose();
}

GmkManager::GmkManager()
    : m_bdat(nullptr), m_bdatFp(nullptr), m_interestMode(0), m_gmkSets(fw::FrameworkMemory::getAllocator(5)), m_seq(nullptr) {}

void GmkCollision::enter(const fw::IColiEventListener::EnterInfo& info) {
    fw::ColiUserData* userData = info.m_other->m_userData;
    if (userData != nullptr && userData->getRTTI()->isKindOf(&gf::GfComCollider::UserData::m_rtti)) {
        gf::GfComCollider* collider = static_cast<gf::GfComCollider::UserData*>(userData)->m_owner;
        if (static_cast<gf::GfObj*>(collider->m_owner)->m_handle == gf::GfGameManager::getPartyLeader()) {
            m_leaderEntered = true;
            m_leaderInside = true;
        }
    }
}

void GmkCollision::leave(const fw::IColiEventListener::LeaveInfo& info) {
    fw::ColiUserData* userData = info.m_other->m_userData;
    if (userData != nullptr && userData->getRTTI()->isKindOf(&gf::GfComCollider::UserData::m_rtti)) {
        gf::GfComCollider* collider = static_cast<gf::GfComCollider::UserData*>(userData)->m_owner;
        if (static_cast<gf::GfObj*>(collider->m_owner)->m_handle == gf::GfGameManager::getPartyLeader()) {
            m_leaderLeft = true;
            m_leaderInside = false;
        }
    }
}

GmkPhantom::~GmkPhantom() {
    if (GmkPhantomManager* manager = GmkPhantomManager::sys()) {
        manager->m_phantoms.remove(this);
    }
    dispose();
}

GmkManager::~GmkManager() {
    dispose();
}

GmkPhantomManager::GmkPhantomManager() {}

GmkPhantomManager::~GmkPhantomManager() {}

GmkForm::GmkForm(const CreateInfo* info) : pad_0(0) {
    for (int i = 0; i < 6; i++) {
        pad_10[i] = mm::Vec3::zero;
        pad_70[i] = 0.0f;
    }
    if (info != nullptr) {
        create(*info);
    }
}

bool GmkForm::create(const CreateInfo& info) {
    bool kind26 = info.pad_c;
    const GmkSet* set = info.m_set;
    unsigned int index = info.m_index;
    if (kind26) {
        typedef TGmkFormPc<GmkType(26), TGmkFormPcnpc<GmkType(27)> > FormPc;
        const IGmkList* list = set->m_gmkLists[FormPc::TYPE];
        if (list == nullptr || list->getInstNum() <= index) {
            return false;
        }
        const AGmkBase* gmk = list->getInst(index);
        if (gmk == nullptr || !create<FormPc, TGmkFormPcnpc<GmkType(27)> >(*static_cast<const FormPc*>(gmk))) {
            return false;
        }
    } else {
        typedef TGmkFormPc<GmkType(24), TGmkFormPcnpc<GmkType(25)> > FormPc;
        const IGmkList* list = set->m_gmkLists[FormPc::TYPE];
        if (list == nullptr || list->getInstNum() <= index) {
            return false;
        }
        const AGmkBase* gmk = list->getInst(index);
        if (gmk == nullptr || !create<FormPc, TGmkFormPcnpc<GmkType(25)> >(*static_cast<const FormPc*>(gmk))) {
            return false;
        }
    }
    validatePosRotY();
    return true;
}

void GmkForm::getPosRotY(mm::Vec3& pos, float& rotY, unsigned int index) const {
    pos = pad_10[index];
    rotY = pad_70[index];
}

bool GmkForm::create(const mm::Vec3& pos, float rotY) {
    pad_0 = 1;
    pad_10[0] = pos;
    pad_70[0] = rotY;
    validatePosRotY();
    return true;
}

void GmkForm::dispose() { pad_0 = 0; }

void GmkBdat::seqWaitResourceLoaded(float) {
    if (m_resource->valid()) {
        m_assetData = m_resource->getAssetData();
        if (m_assetData == nullptr || fw::BdatManager::isExistBdat(m_createInfo.m_param)) {
            dispose();
            return;
        }
        fw::BdatManager::loadBdatFromMemory(m_createInfo.m_param, m_assetData);
        m_seq = nullptr;
    }
}

void GmkLandmark::onLeavePhantom(const IGmkPhantomEventListener::OnLeaveInfo&) {
    if (gf::GfGameManager::isGameTypeIra() && gf::GfGameManager::getControlMoverForGimmick() == reinterpret_cast<gf::GF_OBJ_HANDLE*>(-1)) {
        return;
    }
    if (!m_isInPhantom) {
        return;
    }
    m_isInPhantom = false;
    gf::GfMenuObjLocationTelop::cancel();
    if (GmkLandmarkManager::sys() != nullptr) {
        GmkLandmarkManager::sys()->m_list.remove(this);
        if (GmkLandmarkManager::sys()->m_list.empty()) {
            GmkLandmarkManager::sys()->m_currentLandmark = nullptr;
        } else {
            GmkLandmarkManager::sys()->m_currentLandmark = GmkLandmarkManager::sys()->m_list.front();
        }
    }
}

void GmkLandmarkManager::addGmkLandmark(GmkLandmark* landmark) {
    unsigned char category = landmark->getBdatInfo()->m_category;
    GmkLandmarkManager* manager = sys();
    mm::mtl::IntrusiveList<GmkLandmark>::iterator it = manager->m_list.begin();
    for (; it != manager->m_list.end(); ++it) {
        if (it->getBdatInfo()->m_category >= category) {
            manager->m_list.insert_before(it, landmark);
            goto inserted;
        }
    }
    manager->m_list.push_back(landmark);
inserted:
    sys()->m_currentLandmark = sys()->m_list.front();
}

GmkLandmarkManager::GmkLandmarkManager() : m_currentLandmark(nullptr) {}

void GmkLandmarkManager::dispose() {
    m_currentLandmark = nullptr;
    m_list.clear();
}

// releases every squad's reference, then empties the list (clear(): the explicit erase loop lays the size check out
// the other way)
void GmkSquadManager::clearGmkSquads() {
    for (mm::mtl::IntrusiveList<GmkSquad>::iterator it = m_list.begin(); it != m_list.end(); ++it) {
        (*it).release();
    }
    m_list.clear();
}

// the list emptied by its own loop (written out here: the list's clear() inlined lays the size check out the other way)

void GmkTbox::BdatInfo::create(unsigned char* fp, int row, const AGmkBase& gmk) {
    m_condition = (unsigned short)Bdat::getValCheck(fp, "Condition", row, 2);
    m_dig = Bdat::getFlagVal(fp, "flag", row, "Digflg") != 0;
    m_msgVisible = (unsigned char)Bdat::getValCheck(fp, "msgVisible", row, 1);
    m_msgdigVisible = (unsigned char)Bdat::getValCheck(fp, "msgdigVisible", row, 1);
    {
        unsigned short rscId = Bdat::getValCheck(fp, "RSC_ID", row, 2);
        unsigned char* rscFp = gf::GfDataBdat::getFP(gf::BDAT_RSC_TboxList);
        unsigned short visibleR = Bdat::getValCheck(rscFp, "visible_Radius", rscId, 2);
        m_visibleRadiusSq = (float)visibleR * (float)visibleR;
        unsigned short invisibleR = Bdat::getValCheck(rscFp, "invisible_Radius", rscId, 2);
        m_invisibleRadiusSq = (float)invisibleR * (float)invisibleR;
    }
    {
        unsigned short rscId = Bdat::getValCheck(fp, "RSC_ID", row, 2);
        m_category = Bdat::getFlagVal(gf::GfDataBdat::getFP(gf::BDAT_RSC_TboxList), "flag", rscId, "TBOX_category") != 0;
    }
    if (Bdat::getMember(fp, "DigPopflg") != nullptr) {
        m_digPop = Bdat::getFlagVal(fp, "flag", row, "DigPopflg") != 0;
    }
    if (Bdat::getMember(fp, "NoponBarrel") != nullptr) {
        m_noponBarrel = Bdat::getFlagVal(fp, "flag", row, "NoponBarrel") != 0;
    }
}

bool GmkTbox::BdatInfo::isPopCondMatchedExceptDist() const {
    if (m_condition != 0 && !gf::GfGameCond::isGameCond(m_condition)) {
        return false;
    }
    return true;
}

bool GmkTbox::BdatInfo::isPopCondMatched(const mm::Vec3& pos) const {
    if (!isPopCondMatchedExceptDist() || !DistCond::isMatch(m_visibleRadiusSq, pos)) {
        return false;
    }
    return true;
}

bool GmkTbox::BdatInfo::isDepopCondMatched(const mm::Vec3& pos) const {
    if (isPopCondMatchedExceptDist() && DistCond::isMatch(m_invisibleRadiusSq, pos)) {
        return false;
    }
    return true;
}

void GmkTbox::successToAccess() {
    unsigned int progress;
    if (getBdatInfo()->m_dig && getProgress() == 0) {
        progress = 2;
    } else {
        setTargetable(false);
        progress = 1;
    }
    gf::GfGameFlag::setLocal(2, m_createInfo.m_bdatId + 31765, progress);
    if (gf::GfGameManager::isGameTypeIra() && getBdatInfo()->m_noponBarrel) {
        gf::GfGameFlag::setLocal(1, m_createInfo.m_bdatId + 54134, 1);
    }
}

// gmk::disposeGobInst unless there is no object (the name is not the original's)
static inline void disposeGobInstIfAny(gf::GF_OBJ_HANDLE* gob, float time) {
    if (gob != reinterpret_cast<gf::GF_OBJ_HANDLE*>(-1)) {
        gmk::disposeGobInst(gob, time);
    }
}

void GmkTbox::update(float dt) {
    AGmkBase::update(dt);
    if (!isValid()) {
        return;
    }
    if (!(getBdatInfo()->m_visibleRadiusSq > 0.0f) || !(getBdatInfo()->m_invisibleRadiusSq > 0.0f)) {
        return;
    }
    if (isInterestPosExist()) {
        if (m_gob == reinterpret_cast<gf::GF_OBJ_HANDLE*>(-1) && !(getBdatInfo()->m_category && getProgress() == 1) &&
            getBdatInfo()->isPopCondMatched(*m_pos)) {
            createGobInst();
        } else if (m_gob != reinterpret_cast<gf::GF_OBJ_HANDLE*>(-1) && getBdatInfo()->isDepopCondMatched(*m_pos)) {
            disposeGobInstIfAny(m_gob, 1.0f);
        }
    }
    if (getBdatInfo()->m_category && getProgress() == 1 && m_gob != reinterpret_cast<gf::GF_OBJ_HANDLE*>(-1)) {
        if (pad_58 < pad_54) {
            pad_58 += dt;
            if (pad_54 <= pad_58) {
                disposeGobInstIfAny(m_gob, 1.0f);
            }
        }
    }
}

void GmkAreaWeather::create(const CreateInfo& info) {
    AGmkBase::create(info);
    const GmkSet* set = getSet();
    if (set == nullptr || !set->m_createInfo.m_flag) {
        m_phantom.create(*this, nullptr, false);
    }
}

void GmkAreaWeather::dispose() {
    m_phantom.dispose();
    AGmkBase::dispose();
}

bool GmkLandmark::BdatInfo::isCondMatched() const {
    if (m_cndId != 0 && !gf::GfGameCond::isGameCond(m_cndId)) {
        return false;
    }
    return true;
}

bool GmkSalvage::BdatInfo::isCondMatched() const {
    if (m_condition != 0 && !gf::GfGameCond::isGameCond(m_condition)) {
        return false;
    }
    return true;
}

bool GmkKizunaTalk::BdatInfo::isCondMatched() const {
    if (m_conditionId != 0 && !gf::GfGameCond::isGameCond(m_conditionId)) {
        return false;
    }
    return true;
}

bool GmkJump::BdatInfo::isPopCondMatched() const {
    if (m_condition != 0 && !gf::GfGameCond::isGameCond(m_condition)) {
        return false;
    }
    return true;
}

// the squared ene_disp/ene_release distances of the current map's row of BDAT 0x5D and the icon's squared distance;
// no row for the map: disposed again
void GmkJump::create(const CreateInfo& info) {
    AGmkBase::create(info);
    unsigned char* fp = gf::GfDataBdat::getFP(gf::BDAT_FLD_maplist);
    if (fp != nullptr) {
        int mapId = gf::GfGameManager::getMapID();
        if (mapId >= Bdat::getIdTop(fp) && Bdat::getIdTop(fp) + Bdat::getIdCount(fp) > mapId) {
            unsigned char dispR = Bdat::getValCheck(fp, "ene_disp_r", mapId, 1);
            unsigned char dispH = Bdat::getValCheck(fp, "ene_disp_h", mapId, 1);
            m_eneDisp.m_horizontalSq = (float)dispR * (float)dispR;
            m_eneDisp.m_verticalSq = (float)dispH * (float)dispH;
            unsigned char releaseR = Bdat::getValCheck(fp, "ene_release_r", mapId, 1);
            unsigned char releaseH = Bdat::getValCheck(fp, "ene_release_h", mapId, 1);
            float r = (float)(dispR + releaseR);
            float h = (float)(dispH + releaseH);
            m_eneRelease.m_horizontalSq = r * r;
            m_eneRelease.m_verticalSq = h * h;
            Bdat::uVal iconDist;
            iconDist.ulong = Bdat::getValCheck(gf::GfDataBdat::getFP(gf::BDAT_FLD_wildcardData), 0, 1, 8);
            m_iconDistSq = iconDist.real * iconDist.real;
            return;
        }
    }
    dispose();
}

void GmkJump::dispose() {
    if (m_effectHandle != 0) {
        mm::mtl::PtrSingleton<fw::EffectManager>::sys()->remove(m_effectHandle);
        m_effectHandle = 0;
    }
    if (m_gob != reinterpret_cast<gf::GF_OBJ_HANDLE*>(-1)) {
        gf::GfObjAcc acc(m_gob);
        if (acc.m_obj != nullptr) {
            acc.setUserData(gf::GfObjUserData(0), 0);
        }
        gf::GfObjUtil::destroy(m_gob);
        m_gob = reinterpret_cast<gf::GF_OBJ_HANDLE*>(-1);
    }
    AGmkBase::dispose();
}

// pops or fades out its game object by the distance conditions; shows the icon near the start position
void GmkJump::update(float dt) {
    AGmkBase::update(dt);
    if (!isValid()) {
        return;
    }
    pad_50 = getBdatInfo()->isPopCondMatched();
    if (!isInterestPosExist()) {
        return;
    }
    if (canPopGobInst()) {
        createGobInst();
    } else if (canDepopGobInst()) {
        gf::GF_OBJ_HANDLE* gob = m_gob;
        if (gob != reinterpret_cast<gf::GF_OBJ_HANDLE*>(-1)) {
            gf::GfObjAcc acc(gob);
            if (acc.getObj() != nullptr && !acc.isDestroy() && !acc.testFlag(17)) {
                gf::SCOM_DESTROY_GAME_OBJ::create(gob, 1.0f, 0);
            }
        }
    }
    if (pad_78) {
        return;
    }
    if (pad_50 && DistCond::isMatch(m_iconDistSq, getData()->m_startPos)) {
        if (m_effectHandle == 0) {
            createIcon();
        }
    } else if (m_effectHandle != 0) {
        mm::mtl::PtrSingleton<fw::EffectManager>::sys()->fadeOutDead(m_effectHandle, 5);
        m_effectHandle = 0;
    }
}

bool GmkJump::canPopGobInst() const {
    bool result = false;
    if (m_gob == reinterpret_cast<gf::GF_OBJ_HANDLE*>(-1) && pad_50) {
        if (m_eneDisp.isMatch(getData()->m_startPos)) {
            result = true;
        }
    }
    return result;
}

void GmkJump::createGobInst() {
    const GmkSet* set = getSet();
    if (set != nullptr && set->m_createInfo.m_flag) {
        return;
    }
    if (m_gob != reinterpret_cast<gf::GF_OBJ_HANDLE*>(-1)) {
        gf::GfObjAcc acc(m_gob);
        if (acc.m_obj != nullptr) {
            acc.setUserData(gf::GfObjUserData(0), 0);
        }
        gf::GfObjUtil::destroy(m_gob);
        m_gob = reinterpret_cast<gf::GF_OBJ_HANDLE*>(-1);
    }
    {
        CBdatWrapper bdat(m_list->getBindedBdatFp());
        m_gob = gf::GfObjFactory::createGmkCollection(bdat, m_createInfo.m_bdatId);
        setGobUserData(m_gob, this);
        fn_7100682930(m_gob, true);
        {
            gf::GF_OBJ_HANDLE* gob = m_gob;
            // the original calls getGmkType here and drops its answer
            getGmkType();
            gf::GfObjAcc acc(gob);
            if (acc.m_obj != nullptr) {
                acc.setDisp(gf::OBJDISP(8), true);
            }
        }
    }
    gf::GfObjSetupGimmick* setup = mm::mtl::rttiCast<gf::GfObjSetupGimmick>(gf::GfObjManager::getObjInfo(m_gob)->m_setup);
    const Data* data = getData();
    setup->m_initialPos.x = data->m_startPos.x;
    setup->m_initialPos.y = data->m_startPos.y;
    setup->m_initialPos.z = data->m_startPos.z;
}

bool GmkJump::canDepopGobInst() const {
    if (m_gob != reinterpret_cast<gf::GF_OBJ_HANDLE*>(-1)) {
        if (!pad_50 || !m_eneRelease.isMatch(getData()->m_startPos)) {
            return true;
        }
    }
    return false;
}

// the icon effect: "cmn_100_103" for a jump of type 0, "cmn_100_106" (or the field pack's "ma40a_01_100_dlc" in
// the Ira game) for type 1
void GmkJump::createIcon() {
    const GmkSet* set = getSet();
    if (set != nullptr && set->m_createInfo.m_flag) {
        return;
    }
    if (m_effectHandle != 0) {
        mm::mtl::PtrSingleton<fw::EffectManager>::sys()->remove(m_effectHandle);
        m_effectHandle = 0;
    }
    const char* name;
    fw::EffectPack* pack;
    if (getBdatInfo()->m_type == 1) {
        bool ira = gf::GfGameManager::isGameTypeIra();
        name = ira ? "ma40a_01_100_dlc" : "cmn_100_106";
        pack = ira ? gf::GfFieldManager::getEffectPack() : nullptr;
    } else {
        pack = nullptr;
        name = "cmn_100_103";
    }
    void* efb = mm::mtl::PtrSingleton<fw::EffectManager>::sys()->search(name, pack);
    if (efb == nullptr) {
        return;
    }
    m_effectHandle = mm::mtl::PtrSingleton<fw::EffectManager>::sys()->create(efb, true);
    if (m_effectHandle != 0) {
        mm::mtl::PtrSingleton<fw::EffectManager>::sys()->setCategory(m_effectHandle, fw::EF_CATEGORY(1));
        validateIconPos();
    }
}

// places the icon: type 1 on the ground under the start position (getYSnapPos from 3 above, 6 down), type 0 at
// the start position raised by BDAT 0x7B member 0x25 and turned by the data's rotation
void GmkJump::validateIconPos() {
    if (m_effectHandle == 0) {
        return;
    }
    effect::SendParam param;
    const Data* data = getData();
    mm::Vec3 pos;
    float rotY;
    if (getBdatInfo()->m_type == 1) {
        mm::Vec3 from = data->m_startPos;
        from.y += 3.0f;
        if (!getYSnapPosForPop(pos, from, 6.0f)) {
            pos = data->m_startPos;
        }
        rotY = 0.0f;
    } else {
        pos = data->m_startPos;
        Bdat::uVal height;
        height.ulong = Bdat::getValCheck(gf::GfDataBdat::getFP(gf::BDAT_FLD_wildcardData), 0, 0x25, 8);
        pos.y += height.real;
        rotY = data->m_rotY;
    }
    // read before the rotation (the original loads the position before its sinf/cosf calls)
    mm::Vec3 trans = pos;
    param.m_mtx.setRotY(rotY);
    param.m_mtx.addTrans(trans);
    bool flag;
    if (pad_79) {
        // the original calls getGmkType here and drops its answer
        getGmkType();
        flag = true;
    } else {
        flag = false;
    }
    param.m_flagB = flag;
    mm::mtl::PtrSingleton<fw::EffectManager>::sys()->setParam(m_effectHandle, &param);
}

void GmkJump::onGobEvent(gf::IGfObjListener::OBJEVT evt, gf::GF_OBJ_HANDLE* handle) {
    AGmkBase::onGobEvent(evt, handle);
    if (evt == gf::IGfObjListener::OBJEVT(3) && m_gob != reinterpret_cast<gf::GF_OBJ_HANDLE*>(-1)) {
        gf::GfObjAcc acc(m_gob);
        if (acc.m_obj != nullptr) {
            acc.setUserData(gf::GfObjUserData(0), 0);
        }
        gf::GfObjUtil::destroy(m_gob);
        m_gob = reinterpret_cast<gf::GF_OBJ_HANDLE*>(-1);
    }
}

void GmkJump::onFsSucceeded() const {
    if (gf::GfGameManager::isGameTypeIra() && getBdatInfo()->m_type == 1) {
        suceededBigJump();
    }
}

void GmkLandmark::BdatInfo::create(CBdatWrapper bdat, int row, const AGmkBase& gmk) {
    m_nameId = (unsigned short)Bdat::getValCheck(bdat.m_fp, "MSGID", row, 2);
    m_category = (unsigned char)Bdat::getValCheck(bdat.m_fp, "category", row, 1);
    m_cndId = (unsigned short)Bdat::getValCheck(bdat.m_fp, "cndID", row, 2);
    m_noTelop = Bdat::getFlagVal(bdat.m_fp, "flag", row, "noTelop") != 0;
    if (m_nameId != 0) {
        m_name = Bdat::getMSText(gf::GfDataBdat::getFP(gf::BDAT_fld_landmark), m_nameId);
    }
}

void GmkEvent::BdatInfo::create(CBdatWrapper bdat, int row, const AGmkBase& gmk) {
    m_scenarioFlag = ScenarioFlagCond(bdat, row, gmk);
    m_questFlag = QuestFlagCond(bdat, row, gmk);
    m_condition = (unsigned short)Bdat::getValCheck(bdat.m_fp, "Condition", row, 2);
    m_eventId = (unsigned short)Bdat::getValCheck(bdat.m_fp, "EventID", row, 2);
    m_iconBdatId = (unsigned short)Bdat::getValCheck(bdat.m_fp, "Icon", row, 2);
}

void GmkFieldLock::BdatInfo::create(CBdatWrapper bdat, int row, const AGmkBase& gmk) {
    m_scenarioFlag = ScenarioFlagCond(bdat, row, gmk);
    m_questFlag = QuestFlagCond(bdat, row, gmk);
    m_condition = (unsigned short)Bdat::getValCheck(bdat.m_fp, "Condition", row, 2);
    m_rockType = (unsigned char)Bdat::getValCheck(bdat.m_fp, "rockTYPE", row, 1);
    m_txtId = (unsigned short)Bdat::getValCheck(bdat.m_fp, "txtID", row, 2);
}

void GmkPrecious::BdatInfo::create(CBdatWrapper bdat, int row, const AGmkBase& gmk) {
    m_itmId = 0;
    m_itmId = (unsigned short)Bdat::getValCheck(bdat.m_fp, "itmID", row, 2);
    gf::GfItemUtil::isPrecious(m_itmId);
    m_condition = (unsigned short)Bdat::getValCheck(bdat.m_fp, "Condition", row, 2);
    m_questId = (unsigned short)Bdat::getValCheck(bdat.m_fp, "QuestID", row, 2);
    m_scenarioFlag = ScenarioFlagCond(bdat, row, gmk);
    m_questFlag = QuestFlagCond(bdat, row, gmk);
    m_popTime.m_time = (unsigned int)Bdat::getValCheck(bdat.m_fp, "POP_TIME", row, 3);
    m_popWeather.m_weather = (unsigned char)Bdat::getValCheck(bdat.m_fp, "popWeather", row, 1);
}

void GmkTutorial::BdatInfo::create(CBdatWrapper bdat, int row, const AGmkBase& gmk) {
    ScenarioFlagCond scenarioFlag((unsigned short)Bdat::getValCheck(bdat.m_fp, "ScenarioFlagMin", row, 2), 0xFFFF);
    if (scenarioFlag.m_scenarioFlagMin != 0) {
        m_scenarioFlag = scenarioFlag;
    }
    m_questFlag = QuestFlagCond(bdat, row, gmk);
    m_sysMultiFlag = (unsigned char)Bdat::getValCheck(bdat.m_fp, "SysMultiFlag", row, 1);
}

void GmkElevator::BdatInfo::create(CBdatWrapper bdat, int row, const AGmkBase& gmk) {
    m_opCondition = (unsigned short)Bdat::getValCheck(bdat.m_fp, "OP_Condition", row, 2);
    m_callnameRadius = (unsigned short)Bdat::getValCheck(bdat.m_fp, "callnameRadius", row, 2);
    m_liftnameRadius = (unsigned short)Bdat::getValCheck(bdat.m_fp, "liftnameRadius", row, 2);
    m_liftLod = (unsigned short)Bdat::getValCheck(bdat.m_fp, "LIFTLOD", row, 2);
    m_shtALod = (unsigned short)Bdat::getValCheck(bdat.m_fp, "shtALOD", row, 2);
    m_shtBLod = (unsigned short)Bdat::getValCheck(bdat.m_fp, "shtBLOD", row, 2);
    m_switchALod = (unsigned short)Bdat::getValCheck(bdat.m_fp, "switchALOD", row, 2);
    m_switchBLod = (unsigned short)Bdat::getValCheck(bdat.m_fp, "switchBLOD", row, 2);
    m_switchSe = (unsigned short)Bdat::getValCheck(bdat.m_fp, "switchSE", row, 2);
    m_shutterSe = (unsigned short)Bdat::getValCheck(bdat.m_fp, "shutterSE", row, 2);
    m_liftStartSe = (unsigned short)Bdat::getValCheck(bdat.m_fp, "LiftStartSE", row, 2);
    m_liftLoopSe = (unsigned short)Bdat::getValCheck(bdat.m_fp, "LiftLoopSE", row, 2);
    m_liftStopSe = (unsigned short)Bdat::getValCheck(bdat.m_fp, "LiftStopSE", row, 2);
    m_liftMinVolDist = (unsigned char)Bdat::getValCheck(bdat.m_fp, "LiftMinVolDist", row, 1);
    m_liftMaxVolDist = (unsigned char)Bdat::getValCheck(bdat.m_fp, "LiftMaxVolDist", row, 1);
    m_liftReverse = Bdat::getFlagVal(bdat.m_fp, "flag", row, "lift_reverse") != 0;
    Bdat::uVal liftspeed;
    liftspeed.uint = (unsigned int)Bdat::getValCheck(bdat.m_fp, "call_liftspeed", row, 8);
    m_callLiftspeed = liftspeed.real;
    m_missMsgId = (unsigned short)Bdat::getValCheck(bdat.m_fp, "missMSG_ID", row, 2);
    m_elevatorNextwait = (short)Bdat::getValCheck(bdat.m_fp, "elevator_nextwait", row, 5);
    m_liftAMapJumpId = (unsigned short)Bdat::getValCheck(bdat.m_fp, "liftAMapJumpId", row, 2);
    m_liftBMapJumpId = (unsigned short)Bdat::getValCheck(bdat.m_fp, "liftBMapJumpId", row, 2);
}

GmkElevator::GmkElevator()
    : m_lodAnimGob(reinterpret_cast<gf::GF_OBJ_HANDLE*>(-1)), m_seq(nullptr), m_accessed0(false), m_accessed2(false),
      m_accessed3(false), m_accessed1(false), m_nextWait(0.0f) {
    for (int i = 0; i < 4; i++) {
        m_gobs[i] = reinterpret_cast<gf::GF_OBJ_HANDLE*>(-1);
    }
}

const AGmkBase* GmkElevator::getGmkBaseByItemType(ItemType type) const {
    const AGmkBase* gmk = nullptr;
    switch (type) {
    case 0:
        gmk = this;
        break;
    case 1: {
        const IGmkList* list = getSet()->m_gmkLists[GmkElevatorLocator::TYPE];
        if (list->isValid()) {
            const Data* data = getData();
            gmk = list->getInst(data->m_locatorId);
        }
        break;
    }
    case 2: {
        const IGmkList* list = getSet()->m_gmkLists[GmkElevatorLocator::TYPE];
        if (list->isValid()) {
            const Data* data = getData();
            gmk = list->getInst(data->m_locatorId + 1);
        }
        break;
    }
    case 3: {
        const IGmkList* list = getSet()->m_gmkLists[GmkElevatorLocator::TYPE];
        if (list->isValid()) {
            const Data* data = getData();
            gmk = list->getInst(data->m_locatorId + 2);
        }
        break;
    }
    }
    return gmk;
}

bool GmkElevator::getPosForCompass(mm::Vec3& pos) const {
    const BdatInfo* info = getBdatInfo();
    if (info->m_liftAMapJumpId != 0) {
        if (&GmkElevator::seqDownIdle == m_seq) {
            const AGmkBase* gmk = getGmkBaseByItemType(ItemType(2));
            if (gmk == nullptr) {
                return false;
            }
            pos = *gmk->m_pos;
        } else if (&GmkElevator::seqUpIdle == m_seq) {
            const AGmkBase* gmk = getGmkBaseByItemType(ItemType(3));
            if (gmk == nullptr) {
                return false;
            }
            pos = *gmk->m_pos;
        } else if (&GmkElevator::seqWaitToArriveDownFloor == m_seq) {
            pos = *getGmkBaseByItemType(ItemType(1))->m_pos;
        } else {
            return false;
        }
    } else if (info->m_liftBMapJumpId != 0) {
        if (&GmkElevator::seqUpIdle == m_seq) {
            pos = *getGmkBaseByItemType(ItemType(0))->m_pos;
        } else if (&GmkElevator::seqDownIdle == m_seq) {
            const AGmkBase* gmk = getGmkBaseByItemType(ItemType(1));
            if (gmk == nullptr) {
                return false;
            }
            pos = *gmk->m_pos;
        } else if (&GmkElevator::seqWaitToArriveUpFloor == m_seq) {
            pos = *getGmkBaseByItemType(ItemType(3))->m_pos;
        } else {
            return false;
        }
    } else if (info->m_liftReverse) {
        pos = *getGmkBaseByItemType(ItemType(3))->m_pos;
    } else {
        pos = *getGmkBaseByItemType(ItemType(1))->m_pos;
    }
    return true;
}

void GmkElevator::seqDownIdle(float) {
    if (!m_accessed2) {
        if (!m_accessed1 || !isValid() ||
            !gf::GfGameManager::isElevatorMoveOK(getBdatInfo()->m_liftLod)) {
            return;
        }
    }
    const BdatInfo* info = getBdatInfo();
    if (m_accessed2) {
        mm::mtl::PtrSingleton<gf::GfFieldLod>::get()->setPlaySpeed(info->m_liftLod, info->m_callLiftspeed);
        m_accessed2 = false;
    }
    if (m_accessed1) {
        m_accessed1 = false;
    }
    fn_710069D2C0();
    if (info->m_shtALod == 0) {
        mm::mtl::PtrSingleton<gf::GfFieldLod>::get()->setAnimReverse(info->m_liftLod, false, false);
        m_seq = &GmkElevator::seqWaitToArriveUpFloor;
        gf::GfFieldLod* lod = mm::mtl::PtrSingleton<gf::GfFieldLod>::get();
        mm::Mat44 mtx;
        if (lod != nullptr && lod->m_initialized &&
            lod->findTransform(mtx, getBdatInfo()->m_liftLod)) {
            mm::Vec3 pos = mtx.getTrans();
            createSe(SeType(2), pos);
            createSe(SeType(3), pos);
        }
    } else {
        mm::mtl::PtrSingleton<gf::GfFieldLod>::get()->setAnimReverse(info->m_shtALod, true, false);
        gf::GfFieldLod* lod = mm::mtl::PtrSingleton<gf::GfFieldLod>::get();
        mm::Mat44 mtx;
        if (lod != nullptr && lod->m_initialized &&
            lod->findTransform(mtx, getBdatInfo()->m_shtALod)) {
            mm::Vec3 pos = mtx.getTrans();
            createSe(SeType(1), pos);
        }
        m_seq = &GmkElevator::seqWaitToCloseDownShutter;
    }
}

void GmkElevator::seqUpIdle(float) {
    if (!m_accessed0) {
        if (!m_accessed3 || !isValid() ||
            !gf::GfGameManager::isElevatorMoveOK(getBdatInfo()->m_liftLod)) {
            return;
        }
    }
    const BdatInfo* info = getBdatInfo();
    if (m_accessed0) {
        mm::mtl::PtrSingleton<gf::GfFieldLod>::get()->setPlaySpeed(info->m_liftLod, info->m_callLiftspeed);
        m_accessed0 = false;
    }
    if (m_accessed3) {
        m_accessed3 = false;
    }
    fn_710069D2C0();
    if (info->m_shtBLod == 0) {
        mm::mtl::PtrSingleton<gf::GfFieldLod>::get()->setAnimReverse(info->m_liftLod, true, false);
        m_seq = &GmkElevator::seqWaitToArriveDownFloor;
        gf::GfFieldLod* lod = mm::mtl::PtrSingleton<gf::GfFieldLod>::get();
        mm::Mat44 mtx;
        if (lod != nullptr && lod->m_initialized &&
            lod->findTransform(mtx, getBdatInfo()->m_liftLod)) {
            mm::Vec3 pos = mtx.getTrans();
            createSe(SeType(2), pos);
            createSe(SeType(3), pos);
        }
    } else {
        mm::mtl::PtrSingleton<gf::GfFieldLod>::get()->setAnimReverse(info->m_shtBLod, true, false);
        gf::GfFieldLod* lod = mm::mtl::PtrSingleton<gf::GfFieldLod>::get();
        mm::Mat44 mtx;
        if (lod != nullptr && lod->m_initialized &&
            lod->findTransform(mtx, getBdatInfo()->m_shtBLod)) {
            mm::Vec3 pos = mtx.getTrans();
            createSe(SeType(1), pos);
        }
        m_seq = &GmkElevator::seqWaitToCloseUpShutter;
    }
}

void GmkElevator::seqWaitToArriveDownFloor(float) {
    gf::GfFieldLod* lod = mm::mtl::PtrSingleton<gf::GfFieldLod>::get();
    if (!lod->isColiAnimCreated()) {
        return;
    }
    const BdatInfo* info = getBdatInfo();
    if (!lod->isPlayAnimEnd(info->m_liftLod)) {
        return;
    }
    {
        gf::GfFieldLod* lod = mm::mtl::PtrSingleton<gf::GfFieldLod>::get();
        mm::Mat44 mtx;
        if (lod != nullptr && lod->m_initialized &&
            lod->findTransform(mtx, getBdatInfo()->m_liftLod)) {
            mm::Vec3 pos = mtx.getTrans();
            createSe(SeType(2), pos);
        }
    }
    m_ctrlVolSes[3].dispose();
    mm::mtl::PtrSingleton<gf::GfFieldLod>::get()->setPlaySpeed(info->m_liftLod, 1.0f);
    if (info->m_shtALod != 0) {
        mm::mtl::PtrSingleton<gf::GfFieldLod>::get()->setAnimReverse(info->m_shtALod, false, false);
        gf::GfFieldLod* lod = mm::mtl::PtrSingleton<gf::GfFieldLod>::get();
        mm::Mat44 mtx;
        if (lod != nullptr && lod->m_initialized &&
            lod->findTransform(mtx, getBdatInfo()->m_shtALod)) {
            mm::Vec3 pos = mtx.getTrans();
            createSe(SeType(1), pos);
        }
    }
    fn_710069CF60();
    if (info->m_liftBMapJumpId == 0) {
        sendGfComQuest();
    }
}

void GmkElevator::seqWaitToArriveUpFloor(float) {
    gf::GfFieldLod* lod = mm::mtl::PtrSingleton<gf::GfFieldLod>::get();
    if (!lod->isColiAnimCreated()) {
        return;
    }
    const BdatInfo* info = getBdatInfo();
    if (!lod->isPlayAnimEnd(info->m_liftLod)) {
        return;
    }
    {
        gf::GfFieldLod* lod = mm::mtl::PtrSingleton<gf::GfFieldLod>::get();
        mm::Mat44 mtx;
        if (lod != nullptr && lod->m_initialized &&
            lod->findTransform(mtx, getBdatInfo()->m_liftLod)) {
            mm::Vec3 pos = mtx.getTrans();
            createSe(SeType(2), pos);
        }
    }
    m_ctrlVolSes[3].dispose();
    mm::mtl::PtrSingleton<gf::GfFieldLod>::get()->setPlaySpeed(info->m_liftLod, 1.0f);
    if (info->m_shtBLod != 0) {
        mm::mtl::PtrSingleton<gf::GfFieldLod>::get()->setAnimReverse(info->m_shtBLod, false, false);
        gf::GfFieldLod* lod = mm::mtl::PtrSingleton<gf::GfFieldLod>::get();
        mm::Mat44 mtx;
        if (lod != nullptr && lod->m_initialized &&
            lod->findTransform(mtx, getBdatInfo()->m_shtBLod)) {
            mm::Vec3 pos = mtx.getTrans();
            createSe(SeType(1), pos);
        }
    }
    fn_710069D110();
    if (info->m_liftBMapJumpId == 0) {
        sendGfComQuest();
    }
}

// ---- GmkElevator
bool GmkElevator::isCallSwitch(gf::GF_OBJ_HANDLE* gob) const {
    int index = getGobIndex(gob);
    return index == 0 || index == 2;
}

bool GmkElevator::isLiftSwitch(gf::GF_OBJ_HANDLE* gob) const {
    int index = getGobIndex(gob);
    return index == 1 || index == 3;
}

void GmkElevator::seqWaitToValidate_GfFieldLod(float) {
    gf::GfFieldLod* lod = mm::mtl::PtrSingleton<gf::GfFieldLod>::get();
    if (lod == nullptr || !lod->m_initialized || !lod->isColiAnimCreated()) {
        return;
    }
    const BdatInfo* info = getBdatInfo();
    if (const gf::GfFieldLod::BdatInfo* lodInfo = lod->findBdatInfo(info->m_liftLod)) {
        unsigned short lodId = lodInfo->m_lodId;
        mm::mtl::FixedList<gf::GF_OBJ_HANDLE*, 1024>& list = *gf::GfGameObj::getList(2);
        for (mm::mtl::FixedList<gf::GF_OBJ_HANDLE*, 1024>::iterator it = list.begin(); it != list.end(); ++it) {
            gf::GfObjSetupMapLodAnim* setup =
                mm::mtl::rttiCast<gf::GfObjSetupMapLodAnim>(gf::GfObjManager::getObjInfo(*it)->m_setup);
            if (setup->m_lodId == lodId) {
                m_lodAnimGob = *it;
            }
        }
    }
    bool reverse;
    const BdatInfo* bdatInfo = getBdatInfo();
    gf::GfFieldGimmick* gimmick = mm::mtl::PtrSingleton<gf::GfFieldGimmick>::get();
    if (gimmick != nullptr && (gimmick->m_unknownFlag1 || gimmick->m_reserved0)) {
        reverse = mm::mtl::PtrSingleton<gf::GfFieldLod>::get()->isAnimReverse(bdatInfo->m_liftLod);
    } else {
        reverse = !bdatInfo->m_liftReverse;
    }
    if (gf::GfDataUtil::getScenarioFlag() == 8030 && m_info->m_name != nullptr) {
        if (strcmp("ma18a_elv_01", m_info->m_name) == 0) {
            reverse = true;
        }
    }
    mm::mtl::PtrSingleton<gf::GfFieldLod>::get()->setAnimReverse(info->m_liftLod, reverse, true);
    mm::mtl::PtrSingleton<gf::GfFieldLod>::get()->setPlaySpeed(info->m_liftLod, 1.0f);
    if (info->m_shtALod != 0) {
        mm::mtl::PtrSingleton<gf::GfFieldLod>::get()->setAnimReverse(info->m_shtALod, !reverse, true);
    }
    if (info->m_shtBLod != 0) {
        mm::mtl::PtrSingleton<gf::GfFieldLod>::get()->setAnimReverse(info->m_shtBLod, reverse, true);
    }
    m_seq = &GmkElevator::seqInit;
}

void GmkElevator::create(const AGmkBase::CreateInfo& info) {
    AGmkBase::create(info);
    if (isValid()) {
        const Data* data = reinterpret_cast<const Data*>(m_createInfo.m_data);
        if (static_cast<unsigned short>(data->m_locatorEnd - data->m_locatorId) == 3) {
            m_nextWait = getBdatInfo()->m_elevatorNextwait;
            void (GmkElevator::*seq)(float) = &GmkElevator::seqWaitToValidate_GfFieldLod;
            const GmkSet* set = getSet();
            if (set != nullptr && set->m_createInfo.m_flag) {
                seq = &GmkElevator::seqInit;
            }
            m_seq = seq;
            return;
        }
    }
    dispose();
}

void GmkElevator::dispose() {
    m_accessed0 = false;
    m_accessed2 = false;
    m_accessed3 = false;
    m_accessed1 = false;
    m_lodAnimGob = reinterpret_cast<gf::GF_OBJ_HANDLE*>(-1);
    m_seq = nullptr;
    clearGobInsts();
    for (int i = 0; i < 4; i++) {
        m_ctrlVolSes[i].dispose();
    }
    bool valid = isValid();
    gf::GfFieldLod* lod = mm::mtl::PtrSingleton<gf::GfFieldLod>::get();
    if (lod != nullptr && valid) {
        gf::GfFieldGimmick* gimmick = mm::mtl::PtrSingleton<gf::GfFieldGimmick>::get();
        if (gimmick == nullptr || (!gimmick->m_unknownFlag1 && !gimmick->m_reserved0)) {
            const BdatInfo* info = getBdatInfo();
            if (info->m_liftAMapJumpId != 0) {
                lod->setAnimReverse(info->m_liftLod, true, true);
            } else if (info->m_liftBMapJumpId != 0) {
                lod->setAnimReverse(info->m_liftLod, false, true);
            }
        }
    }
    AGmkBase::dispose();
}

void GmkElevator::clearGobInsts() {
    for (int i = 0; i < 4; i++) {
        if (m_gobs[i] != reinterpret_cast<gf::GF_OBJ_HANDLE*>(-1)) {
            gf::GfObjAcc acc(m_gobs[i]);
            if (acc.m_obj != nullptr) {
                acc.setUserData(gf::GfObjUserData(0), 0);
            }
            gf::GfObjUtil::destroy(m_gobs[i]);
            m_gobs[i] = reinterpret_cast<gf::GF_OBJ_HANDLE*>(-1);
        }
    }
}

void GmkElevator::update(float dt) {
    debugUpdateMmf();
    if (isValid() && m_seq) {
        (this->*m_seq)(dt);
    }
}

// inline on Switch 2: no out-of-line copy, the three state helpers below inline it four times each
inline void GmkElevator::setTargetableByItemType(ItemType type, bool targetable) {
    if (m_gobs[type] == reinterpret_cast<gf::GF_OBJ_HANDLE*>(-1)) {
        return;
    }
    const GmkSet* set = getSet();
    if (set == nullptr || !set->m_createInfo.m_flag) {
        const BdatInfo* info = getBdatInfo();
        unsigned int switchId;
        if (info->m_opCondition == 0 || gf::GfGameCond::isGameCond(info->m_opCondition)) {
            switchId = targetable ? 1 : 2;
        } else {
            switchId = 2;
        }
        info = getBdatInfo();
        switch (type) {
        case 0:
            if (info->m_switchALod != 0) {
                mm::mtl::PtrSingleton<gf::GfFieldLod>::get()->setLodSwitchId(info->m_switchALod, switchId);
            }
            break;
        case 2:
            if (info->m_switchBLod != 0) {
                mm::mtl::PtrSingleton<gf::GfFieldLod>::get()->setLodSwitchId(info->m_switchBLod, switchId);
            }
            break;
        }
    }
    fn_7100682930(m_gobs[type], targetable);
}

// makes no item targetable (seqDownIdle and seqUpIdle call it before the lift moves; name unknown)
void GmkElevator::fn_710069D2C0() {
    setTargetableByItemType(ItemType(0), false);
    setTargetableByItemType(ItemType(1), false);
    setTargetableByItemType(ItemType(2), false);
    setTargetableByItemType(ItemType(3), false);
}

// enters the down idle state (seqWaitToArriveDownFloor and seqInit; name unknown)
void GmkElevator::sendGfComQuest() const {
    unsigned int id = m_createInfo.m_bdatId;
    float wait = gf::GfQuestUtil::getGimmickTaskEndCheck(TYPE, id) == 1 ? getBdatInfo()->m_elevatorNextwait : 0.0f;
    gf::SCOM_QUEST_GIMMICK::createElevator(id, wait);
}

void GmkElevator::fn_710069CF60() {
    setTargetableByItemType(ItemType(0), false);
    setTargetableByItemType(ItemType(1), true);
    setTargetableByItemType(ItemType(2), true);
    setTargetableByItemType(ItemType(3), false);
    m_accessed0 = false;
    m_accessed2 = false;
    m_accessed3 = false;
    m_accessed1 = false;
    m_seq = &GmkElevator::seqDownIdle;
}

// enters the up idle state (seqWaitToArriveUpFloor and seqInit; name unknown)
void GmkElevator::fn_710069D110() {
    setTargetableByItemType(ItemType(0), true);
    setTargetableByItemType(ItemType(1), false);
    setTargetableByItemType(ItemType(2), false);
    setTargetableByItemType(ItemType(3), true);
    m_accessed0 = false;
    m_accessed2 = false;
    m_accessed3 = false;
    m_accessed1 = false;
    m_seq = &GmkElevator::seqUpIdle;
}

void GmkElevator::seqWaitToCloseDownShutter(float) {
    gf::GfFieldLod* lod = mm::mtl::PtrSingleton<gf::GfFieldLod>::get();
    if (!lod->isColiAnimCreated()) {
        return;
    }
    const BdatInfo* info = getBdatInfo();
    if (!lod->isPlayAnimEnd(info->m_shtALod)) {
        return;
    }
    mm::mtl::PtrSingleton<gf::GfFieldLod>::get()->setAnimReverse(info->m_liftLod, false, false);
    m_seq = &GmkElevator::seqWaitToArriveUpFloor;
    gf::GfFieldLod* lod2 = mm::mtl::PtrSingleton<gf::GfFieldLod>::get();
    mm::Mat44 mtx;
    if (lod2 != nullptr && lod2->m_initialized &&
        lod2->findTransform(mtx, getBdatInfo()->m_liftLod)) {
        mm::Vec3 pos = mtx.getTrans();
        createSe(SeType(2), pos);
        createSe(SeType(3), pos);
    }
}

void GmkElevator::seqWaitToCloseUpShutter(float) {
    gf::GfFieldLod* lod = mm::mtl::PtrSingleton<gf::GfFieldLod>::get();
    if (!lod->isColiAnimCreated()) {
        return;
    }
    const BdatInfo* info = getBdatInfo();
    if (!lod->isPlayAnimEnd(info->m_shtBLod)) {
        return;
    }
    mm::mtl::PtrSingleton<gf::GfFieldLod>::get()->setAnimReverse(info->m_liftLod, true, false);
    m_seq = &GmkElevator::seqWaitToArriveDownFloor;
    gf::GfFieldLod* lod2 = mm::mtl::PtrSingleton<gf::GfFieldLod>::get();
    mm::Mat44 mtx;
    if (lod2 != nullptr && lod2->m_initialized &&
        lod2->findTransform(mtx, getBdatInfo()->m_liftLod)) {
        mm::Vec3 pos = mtx.getTrans();
        createSe(SeType(2), pos);
        createSe(SeType(3), pos);
    }
}

void GmkElevator::onGobEvent(gf::IGfObjListener::OBJEVT evt, gf::GF_OBJ_HANDLE* handle) {
    AGmkBase::onGobEvent(evt, handle);
    if (evt == gf::IGfObjListener::OBJEVT(3)) {
        for (gf::GF_OBJ_HANDLE** it = m_gobs; it != m_gobs + 4; ++it) {
            if (*it == handle) {
                *it = reinterpret_cast<gf::GF_OBJ_HANDLE*>(-1);
                break;
            }
        }
    }
}

void GmkElevator::onPlayerAccessed(gf::GF_OBJ_HANDLE* gob) {
    const BdatInfo* info = getBdatInfo();
    if (info->m_opCondition != 0 && !gf::GfGameCond::isGameCond(info->m_opCondition)) {
        unsigned short msgId = info->m_missMsgId;
        gf::MenuCommonWindowParam param;
        param.m_bdat = gf::GfDataBdat::getFP(gf::BDAT_fld_helpms);
        param.m_msgId = msgId;
        gf::GfPlayFactory::createCommonMessage(param);
        return;
    }
    ItemType type;
    if (m_gobs[0] == gob) {
        type = ItemType(0);
        m_accessed0 = true;
    } else if (m_gobs[1] == gob) {
        type = ItemType(1);
        m_accessed1 = true;
    } else if (m_gobs[2] == gob) {
        m_accessed2 = true;
        type = ItemType(2);
    } else if (m_gobs[3] == gob) {
        type = ItemType(3);
        m_accessed3 = true;
    } else {
        return;
    }
    if (const AGmkBase* gmk = getGmkBaseByItemType(type)) {
        createSe(SeType(0), *gmk->m_pos);
    }
}


bool ScenarioFlagCond::isMatch() const {
    unsigned short flag = gf::GfDataUtil::getScenarioFlag();
    if (m_scenarioFlagMin > flag) {
        return false;
    }
    return flag <= m_scenarioFlagMax;
}
bool QuestFlagCond::isMatch() const {
    unsigned char state = gf::GfQuestInfo::getState(m_questFlag);
    return (m_questFlagMin <= state) & (state <= m_questFlagMax);
}
bool TimeCond::isMatch() const {
    bool match = false;
    if (gf::GfFieldTime* time = mm::mtl::PtrSingleton<gf::GfFieldTime>::sys()) {
        match = (time->getTimeRangeBits() & m_time) != 0;
    }
    return match;
}
bool WeatherCond::isMatch() const {
    return (gf::GfFieldWeather::getCurrentMapWeatherBit(false) & m_weather) != 0;
}
bool GmkEvent::BdatInfo::isCondMatched() const {
    if (m_scenarioFlag.m_scenarioFlagMax != 0 && !m_scenarioFlag.isMatch()) {
        return false;
    }
    // Switch 2 tests both halves at once (both bytes read, one branch)
    if ((m_questFlag.m_questFlag != 0) & (m_questFlag.m_questFlagMin <= m_questFlag.m_questFlagMax) &&
        !m_questFlag.isMatch()) {
        return false;
    }
    if (m_condition != 0 && !gf::GfGameCond::isGameCond(m_condition)) {
        return false;
    }
    return true;
}
bool GmkTutorial::BdatInfo::isCondMatched() const {
    if (m_scenarioFlag.m_scenarioFlagMax != 0 && !m_scenarioFlag.isMatch()) {
        return false;
    }
    // Switch 2 tests both halves at once (both bytes read, one branch)
    if ((m_questFlag.m_questFlag != 0) & (m_questFlag.m_questFlagMin <= m_questFlag.m_questFlagMax) &&
        !m_questFlag.isMatch()) {
        return false;
    }
    if (m_sysMultiFlag != 0 && gf::GfGameFlag::getLocal(1, m_sysMultiFlag + 0x89FA) == 0) {
        return false;
    }
    return true;
}
bool GmkPrecious::BdatInfo::isPopCondMatched() const {
    if (m_scenarioFlag.m_scenarioFlagMax != 0 && !m_scenarioFlag.isMatch()) {
        return false;
    }
    // Switch 2 tests both halves at once (both bytes read, one branch)
    if ((m_questFlag.m_questFlag != 0) & (m_questFlag.m_questFlagMin <= m_questFlag.m_questFlagMax) &&
        !m_questFlag.isMatch()) {
        return false;
    }
    if (m_popTime.m_time != 0 && !m_popTime.isMatch()) {
        return false;
    }
    if (m_popWeather.m_weather != 0 && !m_popWeather.isMatch()) {
        return false;
    }
    if (m_condition != 0 && !gf::GfGameCond::isGameCond(m_condition)) {
        return false;
    }
    return true;
}

bool GmkDoor::BdatInfo::isPopCondMatched() const {
    if (m_condition != 0 && !gf::GfGameCond::isGameCond(m_condition)) {
        return false;
    }
    if (m_bootedGmk.isSet() && !m_bootedGmk.isMatch()) {
        return false;
    }
    return true;
}

void GmkDoor::BdatInfo::create(CBdatWrapper bdat, int row, const AGmkBase& gmk) {
    m_condition = (unsigned short)Bdat::getValCheck(bdat.m_fp, "Condition", row, 2);
    m_bootedGmk = BootedGmkCond(bdat, row, nullptr);
    m_bootedGmk2 = BootedGmkCond(bdat, row, "OP_");
    m_responseType = (unsigned char)Bdat::getValCheck(bdat.m_fp, "response_type", row, 1);
    m_responseChr = (unsigned char)Bdat::getValCheck(bdat.m_fp, "response_CHR", row, 1);
    m_nameRadius = (unsigned short)Bdat::getValCheck(bdat.m_fp, "nameRadius", row, 2);
    m_lodModel = (unsigned short)Bdat::getValCheck(bdat.m_fp, "LODmodel", row, 2);
    m_missMsgId = (unsigned short)Bdat::getValCheck(bdat.m_fp, "missMSG_ID", row, 2);
    m_openLodAnime = Bdat::getFlagVal(bdat.m_fp, "flag", row, "open_LODanime") != 0;
    m_openSeType = Bdat::getFlagVal(bdat.m_fp, "flag", row, "open_SE_type") != 0;
    m_openSe = (unsigned short)Bdat::getValCheck(bdat.m_fp, "open_SE", row, 2);
    m_openSeSize = (unsigned char)Bdat::getValCheck(bdat.m_fp, "open_SE_size", row, 1);
    m_openCamGimId = reinterpret_cast<const char*>(Bdat::getValCheck(bdat.m_fp, "open_camGim_ID", row, 7));
    m_openCamGimAtr = (unsigned char)Bdat::getValCheck(bdat.m_fp, "open_camGim_ATR", row, 1);
    m_closeLodAnime = Bdat::getFlagVal(bdat.m_fp, "flag", row, "close_LODanime") != 0;
    m_closeSeType = Bdat::getFlagVal(bdat.m_fp, "flag", row, "close_SE_type") != 0;
    m_closeSe = (unsigned short)Bdat::getValCheck(bdat.m_fp, "close_SE", row, 2);
    m_closeSeSize = (unsigned char)Bdat::getValCheck(bdat.m_fp, "close_SE_size", row, 1);
    m_closeCamGimId = reinterpret_cast<const char*>(Bdat::getValCheck(bdat.m_fp, "close_camGim_ID", row, 7));
    m_closeCamGimAtr = (unsigned char)Bdat::getValCheck(bdat.m_fp, "close_camGim_ATR", row, 1);
    Bdat::uVal nextwait;
    nextwait.ulong = Bdat::getValCheck(bdat.m_fp, "door_nextwait", row, 8);
    m_doorNextwait = nextwait.real;
    m_spCloseCamGimId = reinterpret_cast<const char*>(Bdat::getValCheck(bdat.m_fp, "sp_close_camGim_ID", row, 7));
    m_spCloseCamGimAtr = (unsigned char)Bdat::getValCheck(bdat.m_fp, "sp_close_camGim_ATR", row, 1);
    m_bootedGmk3 = BootedGmkCond(bdat, row, "SPOP_");
    m_gmkCamPos = Bdat::getFlagVal(bdat.m_fp, "flag", row, "gmkCamPos") != 0;
}

bool GmkDoor::BdatInfo::isLoadSaveData() const {
    gf::GfFieldGimmick* gimmick = mm::mtl::PtrSingleton<gf::GfFieldGimmick>::get();
    if (gimmick != nullptr && gimmick->m_unknownFlag1) {
        return true;
    }
    if (m_lodModel == 0) {
        return false;
    }
    switch (m_responseType) {
    case 2:
    case 4:
    case 5:
        return true;
    default:
        return false;
    }
}

bool GmkDoor::isSeLoop(bool mapPack, unsigned short se) const {
    gf::GfFieldSound* sound = mm::mtl::PtrSingleton<gf::GfFieldSound>::get();
    fw::SoundPack* pack = mapPack ? sound->getMapPack() : sound->getCommonPack();
    return fw::SoundManager::get()->isLoop(se, pack);
}

void GmkDoor::seqDoor_BeforeBoot(float) { pollBootGmk(); }

void GmkDoor::seqDoor_Booted(float dt) {
    const BdatInfo* info = getBdatInfo();
    if (m_doorWait < info->m_doorNextwait) {
        m_doorWait += dt;
    }
    if (info->m_bootedGmk3.isSet() && info->m_bootedGmk3.isMatch()) {
        spBootGmk(false, false);
    }
    pollBootGmk();
}

void GmkDoor::seqDoor_Shutdowned(float dt) { seqDoor_Booted(dt); }

void GmkDoor::seqDoor_SpBooted(float dt) {
    if (m_doorWait < getBdatInfo()->m_doorNextwait) {
        m_doorWait += dt;
    }
}

void GmkDoor::validateLocSwitchState() {
    LodSwitch lodSwitch = LodSwitch(0);
    switch (getProgress()) {
    case 0:
    case 2:
        lodSwitch = isLocked() ? LodSwitch(0) : LodSwitch(2);
        break;
    case 1:
        lodSwitch = isSpLocked() ? LodSwitch(1) : LodSwitch(2);
        break;
    case 3:
        lodSwitch = LodSwitch(2);
        break;
    }
    setLodSwitch(lodSwitch);
}

void GmkDoor::setLodSwitch(LodSwitch lodSwitch) {
    const GmkSet* set = getSet();
    if (set == nullptr || !set->m_createInfo.m_flag) {
        unsigned int switchId;
        switch (lodSwitch) {
        case 0:
            switchId = 2;
            break;
        case 1:
            switchId = 2;
            break;
        case 2:
            switchId = 1;
            break;
        default:
            switchId = 0;
            break;
        }
        gf::GfFieldLod* lod = mm::mtl::PtrSingleton<gf::GfFieldLod>::get();
        // both read before the test (Switch 2 tests them with one ccmp)
        ml::ScnObjModel* model = lod->m_coliAnim.m_info.m_model;
        const gf::GfFieldLod* owner = lod->m_coliAnim.m_info.m_lod;
        if (model == nullptr || owner == nullptr) {
            return;
        }
        unsigned short lodId = lod->m_lodIds[getBdatInfo()->m_lodModel - lod->m_idTop];
        ml::ScnObjAccSeamPos seam(model);
        int max = seam.getMax();
        for (int i = 0; i < max; i++) {
            ml::ScnObjAccPartsPos parts = seam.getObj(i);
            if (lodId == parts.getID()) {
                parts.setSwitchID(switchId);
            }
        }
    }
}

void GmkDoor::openDoor(bool anim) {
    const GmkSet* set = getSet();
    if (set != nullptr && set->m_createInfo.m_flag) {
        return;
    }
    const BdatInfo* info = getBdatInfo();
    mm::mtl::PtrSingleton<gf::GfFieldLod>::get()->setAnimReverse(info->m_lodModel, false, anim);
    if (m_gob != reinterpret_cast<gf::GF_OBJ_HANDLE*>(-1)) {
        fn_7100682930(m_gob, false);
    }
    if (info->m_openSe != 0) {
        if (anim && !isSeLoop(info->m_openSeType, info->m_openSe)) {
            return;
        }
        createSe(info->m_openSeType, info->m_openSe, info->m_openSeSize);
    }
    if (!anim) {
        unsigned int id = m_createInfo.m_bdatId;
        float time;
        if (gf::GfQuestUtil::getGimmickTaskEndCheck(TYPE, id) == 1) {
            const BdatInfo* bdat = getBdatInfo();
            time = mm::mtl::PtrSingleton<gf::GfFieldLod>::get()->getAnimEndTime(bdat->m_lodModel) + bdat->m_doorNextwait;
        } else {
            time = 0.0f;
        }
        gf::SCOM_QUEST_GIMMICK::createDoor(id, time);
    }
}

void GmkDoor::closeDoor(bool anim) {
    const GmkSet* set = getSet();
    if (set != nullptr && set->m_createInfo.m_flag) {
        return;
    }
    const BdatInfo* info = getBdatInfo();
    mm::mtl::PtrSingleton<gf::GfFieldLod>::get()->setAnimReverse(info->m_lodModel, true, anim);
    if (m_gob != reinterpret_cast<gf::GF_OBJ_HANDLE*>(-1)) {
        fn_7100682930(m_gob, true);
    }
    if (info->m_closeSe != 0) {
        if (anim && !isSeLoop(info->m_closeSeType, info->m_closeSe)) {
            return;
        }
        createSe(info->m_closeSeType, info->m_closeSe, info->m_closeSeSize);
    }
}

void GmkDoor::bootGmk(bool anim, bool camera) {
    if (getProgress() == 1) {
        return;
    }
    const BdatInfo* info = getBdatInfo();
    if (info->m_openLodAnime) {
        closeDoor(anim);
    } else {
        openDoor(anim);
    }
    unsigned short lodModel = info->m_lodModel;
    if (const gf::GfFieldLod::BdatInfo* lodInfo = mm::mtl::PtrSingleton<gf::GfFieldLod>::get()->findBdatInfo(lodModel)) {
        if (lodInfo->m_fadeInTime > 0.0f) {
            mm::mtl::PtrSingleton<gf::GfFieldLod>::get()->setFade(lodModel, true, anim);
        } else if (lodInfo->m_fadeOutTime > 0.0f) {
            mm::mtl::PtrSingleton<gf::GfFieldLod>::get()->setFade(lodModel, false, anim);
        }
    }
    createGmkCamera(info->m_openCamGimId, info->m_openCamGimAtr, camera);
    if (!info->m_bootedGmk3.isSet()) {
        float wait = info->m_doorNextwait;
        m_doorWait = anim ? wait : 0.0f;
    }
    setProgress(Progress(1));
}

void GmkDoor::spBootGmk(bool anim, bool camera) {
    if (getProgress() == 3) {
        return;
    }
    const BdatInfo* info = getBdatInfo();
    if (!info->m_openLodAnime) {
        closeDoor(anim);
    } else {
        openDoor(anim);
    }
    createGmkCamera(info->m_spCloseCamGimId, info->m_spCloseCamGimAtr, camera);
    float wait = info->m_doorNextwait;
    m_doorWait = anim ? wait : 0.0f;
    setProgress(Progress(3));
}

void GmkDoor::dispose() {
    disposeGmkPhantom();
    m_camera.dispose();
    if (m_gob != reinterpret_cast<gf::GF_OBJ_HANDLE*>(-1)) {
        gf::GfObjAcc acc(m_gob);
        if (acc.m_obj != nullptr) {
            acc.setUserData(gf::GfObjUserData(0), 0);
        }
        gf::GfObjUtil::destroy(m_gob);
        m_gob = reinterpret_cast<gf::GF_OBJ_HANDLE*>(-1);
    }
    m_ctrlVolSe.dispose();
    AGmkBase::dispose();
}

void GmkDoor::disposeGmkPhantom() {
    m_phantomSimple.dispose();
    m_phantom.dispose();
}

void GmkDoor::update(float dt) {
    AGmkBase::update(dt);
    if (!isValid()) {
        return;
    }
    if (m_isInRange != m_isInRangeNext) {
        if (m_isInRange && !m_isInRangeNext) {
            switch (getBdatInfo()->m_responseType) {
            case 6:
            case 7:
                shutdownGmk(false, true);
                break;
            }
        }
        m_isInRange = m_isInRangeNext;
    }
    const BdatInfo* info = getBdatInfo();
    m_isInRangeNext = false;
    if (info->isPopCondMatched()) {
        if (m_gob == reinterpret_cast<gf::GF_OBJ_HANDLE*>(-1) && info->isGfObjMustExist()) {
            createGfObjHandle();
        }
        if (m_phantom.m_coliObject == nullptr && m_phantomSimple.m_coliObject == nullptr && info->isPhantomMustExist()) {
            createGmkPhantom();
        }
    } else {
        disposeGfObjHandle();
        if (m_phantom.m_coliObject != nullptr || m_phantomSimple.m_coliObject != nullptr) {
            disposeGmkPhantom();
        }
    }
    m_camera.update(dt);
    if (m_seq) {
        (this->*m_seq)(dt);
    }
}

void GmkDoor::shutdownGmk(bool anim, bool camera) {
    if (getProgress() == 2) {
        return;
    }
    const BdatInfo* info = getBdatInfo();
    if (info->m_closeLodAnime) {
        closeDoor(anim);
    } else {
        openDoor(anim);
    }
    createGmkCamera(info->m_closeCamGimId, info->m_closeCamGimAtr, camera);
    setProgress(Progress(2));
}

void GmkDoor::createGfObjHandle() {
    const GmkSet* set = getSet();
    if (set != nullptr && set->m_createInfo.m_flag) {
        return;
    }
    disposeGfObjHandle();
    {
        CBdatWrapper bdat(m_list->getBindedBdatFp());
        m_gob = gf::GfObjFactory::createGmkEvent(bdat, m_createInfo.m_bdatId);
        setGobUserData(m_gob, this);
    }
    gf::GfObjSetupGimmick* setup = mm::mtl::rttiCast<gf::GfObjSetupGimmick>(gf::GfObjManager::getObjInfo(m_gob)->m_setup);
    const mm::Vec3* xform = m_pos;
    setup->m_initialPos.x = xform[0].x;
    setup->m_initialPos.y = xform[0].y;
    setup->m_initialPos.z = xform[0].z;
    setup->m_initialRot.x = xform[1].x;
    setup->m_initialRot.y = xform[1].y;
    setup->m_initialRot.z = xform[1].z;
    bool closed = mm::mtl::PtrSingleton<gf::GfFieldLod>::get()->isAnimReverse(getBdatInfo()->m_lodModel);
    fn_7100682930(m_gob, closed);
}

void GmkDoor::createGmkPhantom() {
    const GmkSet* set = getSet();
    if (set != nullptr && set->m_createInfo.m_flag) {
        return;
    }
    switch (m_info->m_shape) {
    case 2:
    case 3:
    case 4:
        break;
    default:
        return;
    }
    if (getBdatInfo()->m_responseChr & 2) {
        GmkPhantomSimple::CreateInfo info;
        info.validateByAGmkBase(*this);
        m_phantomSimple.create(info);
        m_phantomSimple.m_coliObject->setUserData(this);
    } else {
        m_phantom.create(*this, this, true);
    }
}

bool GmkDoor::createGmkCamera(const char* name, unsigned char attr, bool play) {
    m_camera.dispose();
    GmkCamera::CreateInfo info;
    info.m_name = name;
    info.m_attr = attr;
    info.m_usePlayFactory = play;
    const BdatInfo* bdatInfo = getBdatInfo();
    if (bdatInfo->m_gmkCamPos) {
        info.validateTransform(bdatInfo->m_lodModel);
    }
    if (info.m_name.length() > 0) {
        m_camera.create(info);
        return true;
    }
    return false;
}

void GmkDoor::debugDraw() const {
    if (!isValid()) {
        return;
    }
    if (getBdatInfo()->m_responseType == 5) {
        const mm::Vec3* xform = m_pos;
        mm::Vec3 dir = mm::Vec3::unitZ;
        mm::Mat44 rot;
        rot.setRotXYZ(xform[1]);
        mm::Vec3 end = xform[0] + mm::Vec3(dir.x * rot.m[0][0] + dir.y * rot.m[1][0] + dir.z * rot.m[2][0] + rot.m[3][0],
                                           dir.x * rot.m[0][1] + dir.y * rot.m[1][1] + dir.z * rot.m[2][1] + rot.m[3][1],
                                           dir.x * rot.m[0][2] + dir.y * rot.m[1][2] + dir.z * rot.m[2][2] + rot.m[3][2]);
        const mm::Col3& col = mm::Col3::yellow;
        fw::debug::drawArrow(xform[0], end, mm::Col4(col.r, col.g, col.b, 1.0f));
    }
    mm::mtl::PtrSingleton<gf::GfFieldLod>::get()->isAnimReverse(getBdatInfo()->m_lodModel);
}

void GmkDoor::createSe(bool mapPack, unsigned short se, unsigned char size) {
    m_ctrlVolSe.dispose();
    gf::GfFieldSound* sound = mm::mtl::PtrSingleton<gf::GfFieldSound>::get();
    fw::SoundPack* pack = mapPack ? sound->getMapPack() : sound->getCommonPack();
    if (se == 0 || pack == nullptr) {
        return;
    }
    GmkCtrlVolSe::CreateInfo info;
    info.m_pack = pack;
    info.m_seId = se;
    info.m_minDist = size;
    info.m_maxDist = size;
    info.m_pos = *m_pos;
    m_ctrlVolSe.create(info);
}

void GmkDoor::onPlayerAccessed(gf::GF_OBJ_HANDLE*) {
    const BdatInfo* info = getBdatInfo();
    if (info->m_responseType == 5) {
        if (gf::GfGameManager::getControlMoverForGimmick() == reinterpret_cast<gf::GF_OBJ_HANDLE*>(-1)) {
            return;
        }
        const mm::Vec3* player;
        if (gf::GfGameManager::isGameTypeIra()) {
            player = &gf::GfGameManager::getControlMoverPosition();
        } else {
            gf::GfObj* obj = gf::GfObjUtil::getObj(gf::GfGameManager::getControlMoverForGimmick());
            player = &obj->getComponent<gf::GfComTransform>(gf::GFCOM_SLOT_TRANSFORM)->getPosition();
        }
        mm::Vec3 diff;
        diff.x = player->x - m_pos[0].x;
        diff.y = player->y - m_pos[0].y;
        diff.z = player->z - m_pos[0].z;
        mm::Mat44 rot;
        rot.setRotXYZ(m_pos[1]);
        // in front of the door: opens it
        if (diff.x * rot.m[2][0] + diff.y * rot.m[2][1] + diff.z * rot.m[2][2] < 0.0f) {
            bootGmk(false, false);
            setLodSwitch(LodSwitch(2));
            return;
        }
    } else if (!info->m_bootedGmk2.isSet() || info->m_bootedGmk2.isMatch()) {
        bootGmk(false, false);
        return;
    }
    unsigned short msgId = info->m_missMsgId;
    gf::MenuCommonWindowParam param;
    param.m_bdat = gf::GfDataBdat::getFP(gf::BDAT_fld_helpms);
    param.m_msgId = msgId;
    gf::GfPlayFactory::createCommonMessage(param);
}

void GmkDoor::onEnterPhantom(const IGmkPhantomEventListener::OnEnterInfo& info) {
    // only in seqDoor_BeforeBoot, seqDoor_Booted or seqDoor_Shutdowned
    if (&GmkDoor::seqDoor_BeforeBoot != m_seq && &GmkDoor::seqDoor_Booted != m_seq &&
        &GmkDoor::seqDoor_Shutdowned != m_seq) {
        return;
    }
    pollBootGmk();
}

void GmkDoor::onLeavePhantom(const IGmkPhantomEventListener::OnLeaveInfo& info) {
    const BdatInfo* bdatInfo = getBdatInfo();
    if (bdatInfo->m_responseType == 6 || bdatInfo->m_responseType == 7) {
        shutdownGmk(false, true);
    }
}

void GmkDoor::onGobEvent(gf::IGfObjListener::OBJEVT evt, gf::GF_OBJ_HANDLE* handle) {
    AGmkBase::onGobEvent(evt, handle);
    if (evt == gf::IGfObjListener::OBJEVT(3)) {
        m_gob = reinterpret_cast<gf::GF_OBJ_HANDLE*>(-1);
    }
}

// Switch 2 takes the allocator in the member's constructor; create only empties the vector before reserving
GmkDoorPhantomManager::GmkDoorPhantomManager() : m_targets(gf::getAllocator(gf::ALLOCATOR(0))) {
    gf::GfObjManager::addListener(this, gf::IGfObjListener::OBJEVT(0));
    create();
}

void GmkDoorPhantomManager::create() {
    m_targets.clear();
    int capacity = gf::GfObjManager::getGfObjCapacity(5);
    m_targets.reserve(capacity > 0 ? static_cast<unsigned int>(capacity + 3) : 3u);
}

GmkDoorPhantomManager::~GmkDoorPhantomManager() {
    m_targets.clear();
    gf::GfObjManager::removeListener(this);
}

// whether an object of the given type is one the door phantoms watch: objects of types 3 and 4, and enemies with
// the flag (inlined; the name is not the original's)
static bool isDoorPhantomTarget(gf::GF_OBJ_HANDLE* handle, unsigned int type) {
    gf::GfObjAcc acc(handle);
    switch (type) {
    case 3:
    case 4:
        return true;
    case 5: {
        gf::DataParamAcc param(handle);
        const gf::SDataEnemy* enemy = param.getSDataEnemy();
        if (enemy == nullptr) {
            return false;
        }
        return enemy->m_flags5bit2;
    }
    default:
        return false;
    }
}

void GmkDoorPhantomManager::listenerGfObj(gf::IGfObjListener::OBJEVT evt, gf::GF_OBJ_HANDLE* handle, unsigned int type) {
    if (!isDoorPhantomTarget(handle, type)) {
        return;
    }
    switch (evt) {
    case gf::IGfObjListener::OBJEVT(2):
        if (m_targets.capacity() > m_targets.size()) {
            m_targets.push_back(GmkDoorPhantomTargetInfo(handle));
        }
        break;
    case gf::IGfObjListener::OBJEVT(3):
        if (handle != reinterpret_cast<gf::GF_OBJ_HANDLE*>(-1)) {
            for (GmkDoorPhantomTargetInfo* it = m_targets.begin(); it != m_targets.end(); ++it) {
                if (it->m_gob == handle) {
                    m_targets.erase(it);
                    break;
                }
            }
        }
        break;
    }
}
void GmkMapGimmick::BdatInfo::create(CBdatWrapper bdat, int row, const AGmkBase& gmk) {
    m_popTime.m_time = (unsigned short)Bdat::getValCheck(bdat.m_fp, "popTime", row, 3);
    m_popWeather.m_weather = (unsigned char)Bdat::getValCheck(bdat.m_fp, "popWeather", row, 1);
    m_bootedGmk = BootedGmkCond(bdat, row, nullptr);
    m_condition = (unsigned short)Bdat::getValCheck(bdat.m_fp, "Condition", row, 2);
    m_nameRadius = (unsigned short)Bdat::getValCheck(bdat.m_fp, "nameRadius", row, 2);
    m_mapobjId = (unsigned short)Bdat::getValCheck(bdat.m_fp, "mapobjID", row, 2);
    m_effectId = gf::GfGameManager::isGameTypeIra() ? (unsigned short)Bdat::getValCheck(bdat.m_fp, "effectID", row, 2) : 0;
    m_msgRay = Bdat::getFlagVal(bdat.m_fp, "flag", row, "MSG_ray") != 0;
}

void GmkWarp::BdatInfo::create(CBdatWrapper bdat, int row, const AGmkBase& gmk) {
    m_condition = (unsigned short)Bdat::getValCheck(bdat.m_fp, "Condition", row, 2);
    m_bootedGmk = BootedGmkCond(bdat, row, nullptr);
    m_nameRadius = (unsigned short)Bdat::getValCheck(bdat.m_fp, "nameRadius", row, 2);
    unsigned char* fp = gf::GfDataBdat::getFP(gf::BDAT_FLD_maplist);
    if (fp != nullptr) {
        int mapId = gf::GfGameManager::getMapID();
        if (mapId >= Bdat::getIdTop(fp) && Bdat::getIdTop(fp) + Bdat::getIdCount(fp) > mapId) {
            unsigned char dispR = Bdat::getValCheck(fp, "ene_disp_r", mapId, 1);
            unsigned char dispH = Bdat::getValCheck(fp, "ene_disp_h", mapId, 1);
            m_eneDisp.m_horizontalSq = (float)dispR * (float)dispR;
            m_eneDisp.m_verticalSq = (float)dispH * (float)dispH;
            unsigned char releaseR = Bdat::getValCheck(fp, "ene_release_r", mapId, 1);
            unsigned char releaseH = Bdat::getValCheck(fp, "ene_release_h", mapId, 1);
            float r = (float)(dispR + releaseR);
            float h = (float)(dispH + releaseH);
            m_eneRelease.m_horizontalSq = r * r;
            m_eneRelease.m_verticalSq = h * h;
        }
    }
}

bool GmkWarp::BdatInfo::isPopCondCommonMatched() const {
    if (m_condition != 0 && !gf::GfGameCond::isGameCond(m_condition)) {
        return false;
    }
    if (m_bootedGmk.isSet() && !m_bootedGmk.isMatch()) {
        return false;
    }
    return true;
}

bool GmkWarp::BdatInfo::isPopCondMatched(const mm::Vec3& pos) const {
    if (!isPopCondCommonMatched()) {
        return false;
    }
    if (!m_eneDisp.isMatch(pos)) {
        return false;
    }
    return true;
}

bool GmkWarp::BdatInfo::isDepopCondMatched(const mm::Vec3& pos) const {
    if (!isPopCondCommonMatched()) {
        return true;
    }
    if (!m_eneRelease.isMatch(pos)) {
        return true;
    }
    return false;
}

GmkWarp::GmkWarp() {
    m_pointHandles[0] = reinterpret_cast<gf::GF_OBJ_HANDLE*>(-1);
    m_pointHandles[1] = reinterpret_cast<gf::GF_OBJ_HANDLE*>(-1);
    for (unsigned int i = 0; i < 2; i++) {
        m_iconEffects[i] = 0;
    }
}

void GmkWarp::create(const CreateInfo& info) {
    AGmkBase::create(info);
    Bdat::uVal popDist;
    popDist.ulong = Bdat::getValCheck(gf::GfDataBdat::getFP(gf::BDAT_FLD_wildcardData), 0, 1, 8);
    m_popDistSq = popDist.real * popDist.real;
}

void GmkWarp::dispose() {
    for (unsigned int i = 0; i < 2; i++) {
        if (m_iconEffects[i] != 0) {
            mm::mtl::PtrSingleton<fw::EffectManager>::sys()->remove(m_iconEffects[i]);
            m_iconEffects[i] = 0;
        }
    }
    clearGobInsts();
    AGmkBase::dispose();
}

void GmkWarp::onGobEvent(gf::IGfObjListener::OBJEVT evt, gf::GF_OBJ_HANDLE* handle) {
    AGmkBase::onGobEvent(evt, handle);
    if (evt == gf::IGfObjListener::OBJEVT(3)) {
        for (unsigned int i = 0; i < 2; i++) {
            if (m_pointHandles[i] == handle) {
                m_pointHandles[i] = reinterpret_cast<gf::GF_OBJ_HANDLE*>(-1);
                break;
            }
        }
    }
}

// the icon effect "cmn_100_100" of the point at index
void GmkWarp::createIcon(unsigned int index) {
    const GmkSet* set = getSet();
    if (set != nullptr && set->m_createInfo.m_flag) {
        return;
    }
    unsigned int& effect = m_iconEffects[index];
    if (effect != 0) {
        mm::mtl::PtrSingleton<fw::EffectManager>::sys()->remove(effect);
        effect = 0;
    }
    void* efb = mm::mtl::PtrSingleton<fw::EffectManager>::sys()->search("cmn_100_100", nullptr);
    if (efb == nullptr) {
        return;
    }
    effect = mm::mtl::PtrSingleton<fw::EffectManager>::sys()->create(efb, true);
    if (effect != 0) {
        mm::mtl::PtrSingleton<fw::EffectManager>::sys()->setCategory(effect, fw::EF_CATEGORY(1));
        validateIconPos();
    }
}

void GmkWarp::validateDisp() const {
    bool disp = m_isDisp;
    if (disp) {
        // the original calls getGmkType here and drops its answer
        getGmkType();
    }
    if (m_pointHandles[0] != reinterpret_cast<gf::GF_OBJ_HANDLE*>(-1)) {
        gf::GfObjAcc acc(m_pointHandles[0]);
        if (acc.m_obj != nullptr) {
            acc.setDisp(gf::OBJDISP(8), disp);
        }
    }
    if (m_pointHandles[1] != reinterpret_cast<gf::GF_OBJ_HANDLE*>(-1)) {
        gf::GfObjAcc acc(m_pointHandles[1]);
        if (acc.m_obj != nullptr) {
            acc.setDisp(gf::OBJDISP(8), disp);
        }
    }
    for (unsigned int i = 0; i < 2; i++) {
        if (m_iconEffects[i] != 0) {
            mm::mtl::PtrSingleton<fw::EffectManager>::sys()->setDisp(m_iconEffects[i], disp);
        }
    }
}

GmkSquad::GmkSquad(const CreateInfo* info)
    : m_vec3s(fw::FrameworkMemory::getAllocator(5)),
      m_floats(fw::FrameworkMemory::getAllocator(5)),
      m_bools(fw::FrameworkMemory::getAllocator(5)) {
    if (info != nullptr) {
        create(*info);
    }
}

void GmkSquad::create(const CreateInfo& info) {
    dispose();
    if (GmkManager::sys()->findGmkSet(info.m_gmkSetId) == nullptr) {
        return;
    }
    m_info = info;
    GmkAcc::CreateInfo accInfo;
    accInfo.m_bdatId = info.m_gmkSetId;
    accInfo.m_type = GmkSquadLeader::TYPE;
    accInfo.m_indx = info.m_leaderIndx;
    m_acc.create(accInfo);
    m_seq = &GmkSquad::seqInit;
    mm::mtl::IntrusiveList<GmkSquad>& list = GmkSquadManager::sys()->m_list;
    if (list.end() == list.find(this)) {
        list.push_back(this);
    }
}

void GmkSquad::seqInit(float) {
    if (!m_acc.isValid()) {
        return;
    }
    GmkSquadLeader* leader = static_cast<GmkSquadLeader*>(m_acc.m_gmk);
    if (leader == nullptr) {
        return;
    }
    IGmkList* members = leader->getBindedSquadMemberList();
    if (members == nullptr || members->getInstNum() == 0) {
        return;
    }
    const GmkSquadLeader::Data* data = leader->getData();
    if (data->m_memberDefType == 1) {
        m_memberNum = data->m_lastMember + 1 - data->m_firstMember;
    } else if (data->m_memberDefType == 2) {
        m_memberNum = m_info.m_memberNum;
    }
    m_vec3s.destroy();
    m_vec3s.setAllocator(fw::FrameworkMemory::getAllocator(5));
    m_vec3s.reserve(m_memberNum);
    for (unsigned int i = 0; i < m_memberNum; ++i) {
        m_vec3s.push_back(mm::Vec3::zero);
    }
    m_floats.destroy();
    m_floats.setAllocator(fw::FrameworkMemory::getAllocator(5));
    m_floats.reserve(m_memberNum);
    for (unsigned int i = 0; i < m_memberNum; ++i) {
        m_floats.push_back(0.0f);
    }
    updatePosRotY(false);
    m_bools.destroy();
    m_bools.setAllocator(fw::FrameworkMemory::getAllocator(5));
    m_bools.reserve(m_memberNum);
    for (unsigned int i = 0; i < m_memberNum; ++i) {
        m_bools.push_back(false);
    }
    m_seq = &GmkSquad::seqUpdate;
}

}  // namespace gmk

// instantiated for mm::mtl::Vector<mm::Vec3>::resize (not written yet), gmk::GmkSquad::seqInit
template void mm::mtl::Vector<mm::Vec3>::push_back(mm::Vec3 const&);

namespace gmk {

void GmkWarp::clearGobInsts() {
    if (m_pointHandles[0] != reinterpret_cast<gf::GF_OBJ_HANDLE*>(-1)) {
        gf::GfObjAcc acc(m_pointHandles[0]);
        if (acc.m_obj != nullptr) {
            acc.setUserData(gf::GfObjUserData(0), 0);
        }
        gf::GfObjUtil::destroy(m_pointHandles[0]);
        m_pointHandles[0] = reinterpret_cast<gf::GF_OBJ_HANDLE*>(-1);
    }
    if (m_pointHandles[1] != reinterpret_cast<gf::GF_OBJ_HANDLE*>(-1)) {
        gf::GfObjAcc acc(m_pointHandles[1]);
        if (acc.m_obj != nullptr) {
            acc.setUserData(gf::GfObjUserData(0), 0);
        }
        gf::GfObjUtil::destroy(m_pointHandles[1]);
        m_pointHandles[1] = reinterpret_cast<gf::GF_OBJ_HANDLE*>(-1);
    }
}

void GmkWarp::reqDeadIcon() {
    if (!m_iconDead) {
        m_iconDead = true;
        for (unsigned int i = 0; i < 2; i++) {
            if (m_iconEffects[i] != 0) {
                mm::mtl::PtrSingleton<fw::EffectManager>::sys()->dead(m_iconEffects[i]);
                m_iconEffects[i] = 0;
            }
        }
    }
}

void GmkWarp::reqRecreateIcon() {
    if (m_iconDead) {
        m_iconDead = false;
        for (unsigned int i = 0; i < 2; i++) {
            if (m_iconEffects[i] == 0) {
                createIcon(i);
            }
        }
    }
}

GmkDoor::GmkDoor()
    : m_camera(nullptr), m_phantom(nullptr), m_phantomSimple(nullptr), m_isInRangeNext(false), m_isInRange(false),
      m_gob(reinterpret_cast<gf::GF_OBJ_HANDLE*>(-1)), m_doorWait(0.0f), m_seq(nullptr) {}

GmkDoor::~GmkDoor() { dispose(); }
void GmkClimbing::BdatInfo::create(CBdatWrapper bdat, int row, const AGmkBase& gmk) {
    m_scenarioFlag = ScenarioFlagCond(bdat, row, gmk);
    m_questFlag = QuestFlagCond(bdat, row, gmk);
    m_condition = (unsigned short)Bdat::getValCheck(bdat.m_fp, "Condition", row, 2);
    m_bootedGmk = BootedGmkCond(bdat, row, "OP_");
    m_climiconRadius = (unsigned short)Bdat::getValCheck(bdat.m_fp, "climiconRadius", row, 2);
}

bool GmkClimbing::BdatInfo::isPopCondMatched() const {
    if (m_scenarioFlag.m_scenarioFlagMax != 0 && !m_scenarioFlag.isMatch()) {
        return false;
    }
    // Switch 2 tests both halves at once (both bytes read, one branch)
    if ((m_questFlag.m_questFlag != 0) & (m_questFlag.m_questFlagMin <= m_questFlag.m_questFlagMax) &&
        !m_questFlag.isMatch()) {
        return false;
    }
    if (m_condition != 0 && !gf::GfGameCond::isGameCond(m_condition)) {
        return false;
    }
    if (m_bootedGmk.isSet() && !m_bootedGmk.isMatch()) {
        return false;
    }
    return true;
}

void GmkClimbing::create(const CreateInfo& info) {
    m_iconPos = *m_pos;
    unsigned int height = Bdat::getValCheck(gf::GfDataBdat::getFP(gf::BDAT_FLD_wildcardData), 0, 0x25, 8);
    m_iconPos.y += __builtin_bit_cast(float, height);
    AGmkBase::create(info);
}

void GmkClimbing::dispose() {
    if (m_iconContext != nullptr) {
        gf::GfMenuObjFieldIcon::close(m_iconContext);
        if (m_iconContext != nullptr) {
            m_iconContext->release();
            m_iconContext = nullptr;
        }
    }
    AGmkBase::dispose();
}

// opens the icon while the row's conditions hold and the interest position is within its climiconRadius, closes
// it otherwise
void GmkClimbing::update(float dt) {
    AGmkBase::update(dt);
    if (!isValid()) {
        return;
    }
    if (isInterestPosExist()) {
        const BdatInfo* info = getBdatInfo();
        bool inside = false;
        if (info->isPopCondMatched()) {
            mm::Vec3 d = getInterestPos() - *m_pos;
            inside = d.dot(d) < info->m_climiconRadius * info->m_climiconRadius;
        }
        if (inside) {
            if (m_iconContext == nullptr) {
                createIcon();
            }
        } else if (m_iconContext != nullptr) {
            gf::GfMenuObjFieldIcon::close(m_iconContext);
            if (m_iconContext != nullptr) {
                m_iconContext->release();
                m_iconContext = nullptr;
            }
        }
    }
    updateIcon();
}

void GmkClimbing::createIcon() {
    const GmkSet* set = getSet();
    if (set != nullptr && set->m_createInfo.m_flag) {
        return;
    }
    if (m_iconContext != nullptr) {
        gf::GfMenuObjFieldIcon::close(m_iconContext);
        if (m_iconContext != nullptr) {
            m_iconContext->release();
            m_iconContext = nullptr;
        }
    }
    m_iconContext = gf::GfMenuCallContext::create();
    gf::GfMenuObjFieldIcon::OpenParam param;
    param.m_offset.m_offset = mm::Vec3(0.0f, 0.0f, 0.0f);
    param.m_offset.m_bone = nullptr;
    param.m_icon = (unsigned short)Bdat::getValCheck(gf::GfDataBdat::getFP(gf::BDAT_FLD_wildcardData), 1, 0x26, 2);
    param.m_pos.x = m_iconPos.x;
    param.m_pos.y = m_iconPos.y;
    param.m_pos.z = m_iconPos.z;
    gf::GfMenuObjFieldIcon::open(m_iconContext, param);
}

// shows the icon while nothing stands between the camera and it
void GmkClimbing::updateIcon() {
    if (m_iconContext == nullptr) {
        return;
    }
    bool hit = false;
    const mm::Vec3& iconPos = m_iconPos;
    ml::Scn* scn = ml::Scn::sys();
    if (scn != nullptr && scn->getCam(-1) != nullptr) {
        fw::TColiCheckResult<256> result;
        result.clear();
        mm::Vec3 eye = ml::Scn::sys()->getCam(-1)->m_info.m_render->m_value.m_transform.m_posGbl;
        fw::ColiCheckConfig config;
        config.m_mode = 0;
        config.m_option = false;
        config.m_flags = 9;
        config.m_mask = 0x80000020;
        hit = fw::ColiCheck::testLineChara(result, eye, iconPos, config);
    }
    gf::GfMenuObjFieldIcon::disp(m_iconContext, !hit);
}

void GmkBlade::BdatInfo::create(CBdatWrapper bdat, int row, const AGmkBase& gmk) {
    m_kind = (unsigned char)Bdat::getValCheck(bdat.m_fp, "BladeSizeCheck", row, 1);
    m_scenarioFlag = ScenarioFlagCond(bdat, row, gmk);
    m_timeRange.m_time = (unsigned short)Bdat::getValCheck(bdat.m_fp, "TimeRange", row, 2);
    m_condition = (unsigned short)Bdat::getValCheck(bdat.m_fp, "Condition", row, 2);
    m_battleReaction = (unsigned short)Bdat::getValCheck(bdat.m_fp, "BattleReaction", row, 2);
    unsigned int visibleXZ = Bdat::getValCheckU16(bdat.m_fp, "Visible_XZ", row);
    unsigned short visibleY = Bdat::getValCheckU16(bdat.m_fp, "Visible_Y", row);
    m_visibleXZSq = (float)visibleXZ * (float)visibleXZ;
    m_visibleYSq = (float)visibleY * (float)visibleY;
    unsigned short invisibleXZ = Bdat::getValCheckU16(bdat.m_fp, "Invisible_XZ", row);
    if (invisibleXZ <= visibleXZ) {
        invisibleXZ = visibleXZ + 1;
    }
    unsigned short invisibleY = Bdat::getValCheckU16(bdat.m_fp, "Invisible_Y", row);
    if (invisibleY <= visibleY) {
        invisibleY = visibleY + 1;
    }
    m_invisibleXZSq = (float)invisibleXZ * (float)invisibleXZ;
    m_invisibleYSq = (float)invisibleY * (float)invisibleY;
}

bool GmkBlade::BdatInfo::isPopCommonCondMatched() const {
    if (m_scenarioFlag.m_scenarioFlagMax != 0 && !m_scenarioFlag.isMatch()) {
        return false;
    }
    if (m_timeRange.m_time != 0 && !m_timeRange.isMatch()) {
        return false;
    }
    if (m_condition != 0 && !gf::GfGameCond::isGameCond(m_condition)) {
        return false;
    }
    if (gf::GfGameManager::isBattle() && m_battleReaction == 1) {
        return false;
    }
    return true;
}

bool GmkBlade::BdatInfo::isPopCondMatched(const mm::Vec3& pos) const {
    if (!isPopCommonCondMatched() || !isInsideVisibleDist(pos, this)) {
        return false;
    }
    return !gf::GfGameManager::isBattle() || m_battleReaction != 0;
}

void GmkBlade::update(float) {
    debugUpdateMmf();
    if (!isValid()) {
        return;
    }
    if (!isInterestPosExist()) {
        return;
    }
    if (m_gob == reinterpret_cast<gf::GF_OBJ_HANDLE*>(-1) && m_bladeId != 0 && getBdatInfo()->isPopCondMatched(*m_pos)) {
        createGobInst();
    } else if (pad_54 || (m_gob != reinterpret_cast<gf::GF_OBJ_HANDLE*>(-1) &&
                          (m_bladeId == 0 || getBdatInfo()->isDepopCondMatched(*m_pos)))) {
        gf::GF_OBJ_HANDLE* gob = m_gob;
        if (gob != reinterpret_cast<gf::GF_OBJ_HANDLE*>(-1)) {
            gf::GfObjAcc acc(gob);
            if (acc.getObj() != nullptr && !acc.isDestroy() && !acc.testFlag(17)) {
                gf::SCOM_DESTROY_GAME_OBJ::create(gob, 1.0f, 0);
            }
        }
    }
    pad_54 = 0;
}

void GmkBlade::createGobInst() {
    const GmkSet* set = getSet();
    if (set != nullptr && set->m_createInfo.m_flag) {
        return;
    }
    if (m_gob != reinterpret_cast<gf::GF_OBJ_HANDLE*>(-1)) {
        gf::GfObjAcc acc(m_gob);
        if (acc.m_obj != nullptr) {
            acc.setUserData(gf::GfObjUserData(0), 0);
        }
        gf::GfObjUtil::destroy(m_gob);
        m_gob = reinterpret_cast<gf::GF_OBJ_HANDLE*>(-1);
    }
    CBdatWrapper bdat(m_list->getBindedBdatFp());
    m_gob = gf::GfObjFactory::createGmkBlade(bdat, m_createInfo.m_bdatId, m_bladeId);
    if (m_gob == reinterpret_cast<gf::GF_OBJ_HANDLE*>(-1)) {
        return;
    }
    bindToGameObj(m_gob);
    gf::GF_OBJ_HANDLE* handle = m_gob;
    if (handle != reinterpret_cast<gf::GF_OBJ_HANDLE*>(-1)) {
        bool disp;
        if (pad_55) {
            // the original calls getGmkType here and drops its answer
            getGmkType();
            disp = true;
        } else {
            disp = false;
        }
        gf::GfObjAcc acc(handle);
        if (acc.m_obj != nullptr) {
            acc.setDisp(gf::OBJDISP(8), disp);
        }
    }
    gf::GfObjSetupNpc* setup = mm::mtl::rttiCast<gf::GfObjSetupNpc>(gf::GfObjManager::getObjInfo(m_gob)->m_setup);
    const mm::Vec3* xform = m_pos;
    setup->m_initialPos.x = xform[0].x;
    setup->m_initialPos.y = xform[0].y;
    setup->m_initialPos.z = xform[0].z;
    setup->m_initialRot.x = xform[1].x;
    setup->m_initialRot.y = xform[1].y;
    setup->m_initialRot.z = xform[1].z;
}

void GmkBlade::onGobEvent(gf::IGfObjListener::OBJEVT evt, gf::GF_OBJ_HANDLE* handle) {
    AGmkBase::onGobEvent(evt, handle);
    if (evt == gf::IGfObjListener::OBJEVT(3)) {
        AGmkBase::onGobEvent(evt, handle);
        if (m_gob == handle && m_gob != reinterpret_cast<gf::GF_OBJ_HANDLE*>(-1)) {
            gf::GfObjAcc acc(m_gob);
            if (acc.m_obj != nullptr) {
                acc.setUserData(gf::GfObjUserData(0), 0);
            }
            gf::GfObjUtil::destroy(m_gob);
            m_gob = reinterpret_cast<gf::GF_OBJ_HANDLE*>(-1);
        }
    }
}

void GmkDmgGimmick::BdatInfo::create(CBdatWrapper bdat, int row, const AGmkBase& gmk) {
    m_condition = (unsigned short)Bdat::getValCheck(bdat.m_fp, "Condition", row, 2);
    m_bootedGmk = BootedGmkCond(bdat, row, "DEPOP_");
    m_depopCondition = (unsigned short)Bdat::getValCheck(bdat.m_fp, "DEPOP_Condition", row, 2);
    Bdat::uVal interval;
    interval.ulong = Bdat::getValCheck(bdat.m_fp, "DMG_interval", row, 8);
    m_dmgInterval = interval.real;
    m_pcDmg = (unsigned char)Bdat::getValCheck(bdat.m_fp, "Pc_dmg", row, 1);
    m_enDmg = (unsigned char)Bdat::getValCheck(bdat.m_fp, "EN_dmg", row, 1);
    m_effectName = reinterpret_cast<const char*>(Bdat::getValCheck(bdat.m_fp, "effect_name", row, 7));
    m_seName = (unsigned char)Bdat::getValCheck(bdat.m_fp, "SE_name", row, 1);
    m_volumeMax = (unsigned char)Bdat::getValCheck(bdat.m_fp, "volumeMAX", row, 1);
    m_volumeMin = (unsigned char)Bdat::getValCheck(bdat.m_fp, "volumeMIN", row, 1);
    unsigned short dispR = Bdat::getValCheck(bdat.m_fp, "effect_disp_r", row, 2);
    m_effectDispRSq = (float)dispR * (float)dispR;
    unsigned char releaseR = Bdat::getValCheck(bdat.m_fp, "effect_release_r", row, 1);
    float r = (float)(dispR + releaseR);
    m_effectReleaseRSq = r * r;
}
bool GmkMapGimmick::BdatInfo::isPopCondMatched() const {
    if (m_popTime.m_time != 0 && !m_popTime.isMatch()) {
        return false;
    }
    if (m_popWeather.m_weather != 0 && !m_popWeather.isMatch()) {
        return false;
    }
    if (m_bootedGmk.isSet() && !m_bootedGmk.isMatch()) {
        return false;
    }
    if (m_condition != 0 && !gf::GfGameCond::isGameCond(m_condition)) {
        return false;
    }
    return true;
}

void GmkMapGimmick::setSolved() const { gf::GfGameFlag::setLocal(1, m_createInfo.m_bdatId + 43878, 1); }

bool GmkMapGimmick::isNotSolved() const {
    GameFlagCond cond(1, m_createInfo.m_bdatId + 43878);
    return cond.isMatch(0);
}

void GmkMapGimmick::create(const CreateInfo& info) {
    AGmkBase::create(info);
    if (isValid()) {
        float dist = getBdatInfo()->m_nameRadius + 10.0f;
        m_nameDistSq = dist * dist;
        m_seq = &GmkMapGimmick::seqInit;
    }
}

// links the map objects and the effect its row names (the GmkMapObj link fields, the GmkEffect fields
// 0xb1/0xb2: set, and whether the gimmick is still unsolved), puts the LOD models in their state, then updates
void GmkMapGimmick::seqInit(float) {
    const BdatInfo* info = getBdatInfo();
    if (info->m_mapobjId != 0) {
        AGmkBase* gmk = GmkManager::sys()->findFirstGmkInstByBdatId(GmkMapObj::TYPE, info->m_mapobjId);
        if (gmk == nullptr) {
            gmk = GmkManager::sys()->findFirstGmkInstByBdatId(GmkRoutedMapObj::TYPE, info->m_mapobjId);
            if (gmk == nullptr) {
                return;
            }
        }
        // the original writes the GmkMapObj fields for a GmkRoutedMapObj too
        GmkMapObj* mapObj = static_cast<GmkMapObj*>(gmk);
        bool notSolved = isNotSolved();
        mapObj->m_gimmickLinked = true;
        mapObj->m_gimmickUnsolved = notSolved;
    }
    if (gf::GfGameManager::isGameTypeIra() && info->m_effectId != 0) {
        GmkEffect* effect =
            static_cast<GmkEffect*>(GmkManager::sys()->findFirstGmkInstByBdatId(GmkEffect::TYPE, info->m_effectId));
        if (effect == nullptr) {
            return;
        }
        bool notSolved = isNotSolved();
        effect->pad_b1 = 1;
        effect->pad_b2 = notSolved;
    }
    const GmkSet* set = getSet();
    if (set == nullptr || !set->m_createInfo.m_flag) {
        validateLodState();
    }
    m_seq = &GmkMapGimmick::seqUpdate;
}

void GmkMapGimmick::dispose() {
    m_seq = nullptr;
    if (m_gob != reinterpret_cast<gf::GF_OBJ_HANDLE*>(-1)) {
        gf::GfObjAcc acc(m_gob);
        if (acc.m_obj != nullptr) {
            acc.setUserData(gf::GfObjUserData(0), 0);
        }
        gf::GfObjUtil::destroy(m_gob);
        m_gob = reinterpret_cast<gf::GF_OBJ_HANDLE*>(-1);
    }
    AGmkBase::dispose();
}

void GmkMapGimmick::update(float dt) {
    AGmkBase::update(dt);
    if (isValid() && m_seq) {
        (this->*m_seq)(dt);
    }
}

void GmkMapGimmick::debugDraw() const {
    if (isValid()) {
        isNotSolved();
    }
}

bool GmkMapGimmick::canPopGobInst() const {
    if (m_gob != reinterpret_cast<gf::GF_OBJ_HANDLE*>(-1)) {
        return false;
    }
    bool result = false;
    if (isNotSolved() && getBdatInfo()->isPopCondMatched() && (!m_isWaveLinked || m_isWavePopCondMatched)) {
        if (!(m_nameDistSq > 0.0f) || DistCond::isMatch(m_nameDistSq, *m_pos)) {
            result = true;
        }
    }
    return result;
}

// true while it has a game object and the gimmick is solved, its row's conditions fail or the interest position
// is beyond the name distance
bool GmkMapGimmick::canDepopGobInst() const {
    if (m_gob != reinterpret_cast<gf::GF_OBJ_HANDLE*>(-1)) {
        if (!isNotSolved() || !getBdatInfo()->isPopCondMatched()) {
            return true;
        }
        if (m_nameDistSq > 0.0f && !DistCond::isMatch(m_nameDistSq, *m_pos)) {
            return true;
        }
    }
    return false;
}

bool GmkMapGimmick::validateEffectWithoutLodControl(int lodId, bool flag) const {
    const GmkSet* set = getSet();
    if (set != nullptr && set->m_createInfo.m_flag) {
        return false;
    }
    m_lodEffect.createAsset(lodId);
    if (!m_lodEffect.m_hasAsset) {
        return false;
    }
    if (m_lodEffect.getAsset(gf::LOD_STATE_ANIM) == nullptr) {
        return false;
    }
    if (flag) {
        void* asset = m_lodEffect.getAsset(gf::LOD_STATE_ANIM);
        if (!mm::mtl::PtrSingleton<fw::EffectManager>::sys()->isLoop(asset)) {
            return false;
        }
    }
    gf::GfFieldLod* fieldLod = gf::GfFieldLod::sys();
    if (fieldLod->isColiAnimCreated()) {
        unsigned short id = fieldLod->m_lodIds[lodId - fieldLod->m_idTop];
        ml::ScnObjAccSeamPos seam(fieldLod->m_coliAnim.m_info.m_model);
        int max = seam.getMax();
        for (int i = 0; i < max; i++) {
            ml::ScnObjAccPartsPos parts = seam.getObj(i);
            if (id == parts.getID() && m_lodEffect.m_handle == 0) {
                m_lodEffect.createInst(gf::LOD_STATE_ANIM, parts, false);
            }
        }
    }
    return true;
}

void GmkMapGimmick::onGobEvent(gf::IGfObjListener::OBJEVT evt, gf::GF_OBJ_HANDLE* handle) {
    AGmkBase::onGobEvent(evt, handle);
    if (evt == gf::IGfObjListener::OBJEVT(3)) {
        m_gob = reinterpret_cast<gf::GF_OBJ_HANDLE*>(-1);
    }
}

void GmkMapObj::BdatInfo::create(CBdatWrapper bdat, int row, const AGmkBase& gmk) {
    m_condition = Bdat::getValCheckU16(bdat.m_fp, "Condition", row);
    unsigned int visibleXZ = Bdat::getValCheckU16(bdat.m_fp, "Visible_XZ", row);
    unsigned short visibleY = Bdat::getValCheckU16(bdat.m_fp, "Visible_Y", row);
    m_visibleXZSq = (float)visibleXZ * (float)visibleXZ;
    m_visibleYSq = (float)visibleY * (float)visibleY;
    unsigned short invisibleXZ = Bdat::getValCheckU16(bdat.m_fp, "Invisible_XZ", row);
    if (invisibleXZ <= visibleXZ) {
        invisibleXZ = visibleXZ + 1;
    }
    unsigned short invisibleY = Bdat::getValCheckU16(bdat.m_fp, "Invisible_Y", row);
    if (invisibleY <= visibleY) {
        invisibleY = visibleY + 1;
    }
    m_invisibleXZSq = (float)invisibleXZ * (float)invisibleXZ;
    m_invisibleYSq = (float)invisibleY * (float)invisibleY;
    if (Bdat::getMember(bdat.m_fp, "Priority") != nullptr) {
        m_priority = (unsigned char)Bdat::getValCheck(bdat.m_fp, "Priority", row, 1);
    }
    if (gf::GfGameManager::fn_7100305E50() && Bdat::getMember(bdat.m_fp, "MissionID") != nullptr) {
        m_missionId = (unsigned short)Bdat::getValCheck(bdat.m_fp, "MissionID", row, 2);
    }
}

void GmkSe::BdatInfo::create(CBdatWrapper bdat, int row, const AGmkBase& gmk) {
    m_seType = Bdat::getFlagVal(bdat.m_fp, "flag", row, "se_type") != 0;
    m_playOnce = Bdat::getFlagVal(bdat.m_fp, "flag", row, "play_once") != 0;
    m_seName = (unsigned short)Bdat::getValCheck(bdat.m_fp, "seName", row, 2);
    m_volumeMax = (unsigned char)Bdat::getValCheck(bdat.m_fp, "volumeMAX", row, 1);
    m_volumeMin = (unsigned char)Bdat::getValCheck(bdat.m_fp, "volumeMIN", row, 1);
    m_scenarioFlag = ScenarioFlagCond(bdat, row, gmk);
    m_questFlag = QuestFlagCond(bdat, row, gmk);
    m_condition = (unsigned short)Bdat::getValCheck(bdat.m_fp, "Condition", row, 2);
    m_popTime.m_time = (unsigned short)Bdat::getValCheck(bdat.m_fp, "SEpopTime", row, 2);
    m_weather.m_weather = (unsigned char)Bdat::getValCheck(bdat.m_fp, "wtrSEType", row, 1);
    m_bootedGmk = BootedGmkCond(bdat, row, nullptr);
    m_bootedGmkNot = BootedGmkCond(bdat, row, "OP_");
    m_inRoomVolume = (unsigned char)Bdat::getValCheck(bdat.m_fp, "InRoom_volume", row, 1);
}

void GmkCollection::BdatInfo::create(CBdatWrapper bdat, int row, const AGmkBase& gmk) {
    m_popTime.m_time = (unsigned int)Bdat::getValCheck(bdat.m_fp, "POP_TIME", row, 3);
    m_popWeather.m_weather = (unsigned char)Bdat::getValCheck(bdat.m_fp, "popWeather", row, 1);
    m_nameRadius = (unsigned short)Bdat::getValCheck(bdat.m_fp, "nameRadius", row, 2);
    m_condition = (unsigned short)Bdat::getValCheck(bdat.m_fp, "Condition", row, 2);
    Bdat::uVal popDist;
    popDist.ulong = Bdat::getValCheck(gf::GfDataBdat::getFP(gf::BDAT_FLD_wildcardData), 0, 1, 8);
    m_popDist.m_distSq = popDist.real * popDist.real;
    if (gf::GfGameManager::isGameTypeIra()) {
        m_rarity = (unsigned char)Bdat::getValCheck(bdat.m_fp, "rarity", row, 1);
        m_collectionTable = Bdat::getValCheckU16(bdat.m_fp, "CollectionTable", row);
        if (m_collectionTable != 0) {
            unsigned char* fp = gf::GfDataBdat::getFP(gf::BDAT_FLD_CollectionTable);
            if (Bdat::getValCheckU8(fp, "randitmPopMin", m_collectionTable) == 1 &&
                Bdat::getValCheckU8(fp, "randitmPopMax", m_collectionTable) == 1) {
                unsigned short itemId = Bdat::getValCheckU16(fp, "itm1ID", m_collectionTable);
                unsigned char per = Bdat::getValCheckU8(fp, "itm1Per", m_collectionTable);
                if (gf::GfItemUtil::isPrecious(itemId) && per == 100) {
                    m_itemId = itemId;
                }
            }
        }
    }
}

bool GmkSe::BdatInfo::isPopCondMatched() const {
    if (m_scenarioFlag.m_scenarioFlagMax != 0 && !m_scenarioFlag.isMatch()) {
        return false;
    }
    // Switch 2 tests both halves at once (both bytes read, one branch)
    if ((m_questFlag.m_questFlag != 0) & (m_questFlag.m_questFlagMin <= m_questFlag.m_questFlagMax) &&
        !m_questFlag.isMatch()) {
        return false;
    }
    if (m_condition != 0 && !gf::GfGameCond::isGameCond(m_condition)) {
        return false;
    }
    if (m_popTime.m_time != 0 && !m_popTime.isMatch()) {
        return false;
    }
    if (m_weather.m_weather != 0 && !m_weather.isMatch()) {
        return false;
    }
    if (m_bootedGmk.isSet() && !m_bootedGmk.isMatch()) {
        return false;
    }
    if (m_bootedGmkNot.isSet() && m_bootedGmkNot.isMatch()) {
        return false;
    }
    return true;
}

GmkCtrlVolSe::GmkCtrlVolSe() : m_seHandle(fw::SoundManager::kNoHandle), m_dist(0.0f), m_isPaused(false) {}

void GmkCtrlVolSe::dispose() {
    if (m_seHandle != fw::SoundManager::kNoHandle) {
        if (intoNode()) {
            if (GmkCtrlVolSeManager::sys() != nullptr) {
                GmkCtrlVolSeManager::sys()->m_list.remove(this);
            }
        }
        if (mm::mtl::PtrSingleton<fw::SoundManager>::sys()->isLoop(m_seHandle)) {
            fw::SoundManager::Handle seHandle = m_seHandle;
            mm::mtl::PtrSingleton<fw::SoundManager>::sys()->stopSe(seHandle, 1.0f);
        }
        m_seHandle = fw::SoundManager::kNoHandle;
    }
    m_info = CreateInfo();
}

void GmkCtrlVolSe::createInst() {
    if (m_seHandle != fw::SoundManager::kNoHandle) {
        if (intoNode()) {
            if (GmkCtrlVolSeManager::sys() != nullptr) {
                GmkCtrlVolSeManager::sys()->m_list.remove(this);
            }
        }
        if (mm::mtl::PtrSingleton<fw::SoundManager>::sys()->isLoop(m_seHandle)) {
            fw::SoundManager::Handle seHandle = m_seHandle;
            mm::mtl::PtrSingleton<fw::SoundManager>::sys()->stopSe(seHandle, 1.0f);
        }
        m_seHandle = fw::SoundManager::kNoHandle;
    }
    m_seHandle = mm::mtl::PtrSingleton<fw::SoundManager>::sys()->playSe(
        m_info.m_seId, m_info.m_pack, m_info.m_volume * 0.01f, m_info.m_category);
    if (m_seHandle == fw::SoundManager::kNoHandle) {
        dispose();
        return;
    }
    mm::mtl::PtrSingleton<fw::SoundManager>::sys()->setVolume(m_seHandle, m_info.m_volume * 0.01f, 1.0f);
    mm::mtl::IntrusiveList<GmkCtrlVolSe>& list = GmkCtrlVolSeManager::sys()->m_list;
    if (list.end() == list.find(this)) {
        list.push_back(this);
    }
}

bool GmkCtrlVolSe::isPlayEnd() const {
    return !mm::mtl::PtrSingleton<fw::SoundManager>::sys()->isPlaying(m_seHandle);
}

void GmkCtrlVolSe::create(const CreateInfo& info) {
    dispose();
    m_info = info;
    m_curPos = info.m_pos;
    createInst();
}

bool DistHvCond::isMatch(const mm::Vec3& pos) const {
    if (!isInterestPosExist()) {
        return false;
    }
    mm::Vec3 d = getInterestPos() - pos;
    float vSq = d.y * d.y;
    float hSq = d.x * d.x + d.z * d.z;
    if (m_verticalSq < vSq) {
        return false;
    }
    return !(m_horizontalSq < hSq);
}

bool DistCond::isMatch(float distSq, const mm::Vec3& pos) {
    GmkManager* manager = GmkManager::sys();
    if (manager != nullptr && manager->m_interestMode != 1) {
        if (manager->m_interestMode != 0) {
            return false;
        }
        if (!gf::GfGameManager::isGameTypeIra() && !isPlayerExist()) {
            return false;
        }
    } else {
        ml::Scn* scn = ml::Scn::sys();
        if (scn == nullptr || scn->getCam(-1) == nullptr) {
            return false;
        }
    }
    mm::Vec3 d = getInterestPos() - pos;
    return !(d.dot(d) > distSq);
}

ScenarioFlagCond::ScenarioFlagCond(const CBdatWrapper& bdat, int row, const AGmkBase& gmk) {
    unsigned short min = Bdat::getValCheck(bdat.m_fp, "ScenarioFlagMin", row, 2);
    unsigned short max = Bdat::getValCheck(bdat.m_fp, "ScenarioFlagMax", row, 2);
    if (max >= min) {
        m_scenarioFlagMin = min;
        m_scenarioFlagMax = max;
    }
}

ScenarioFlagCond::ScenarioFlagCond(const CBdatWrapper& bdat, int row, const char* prefix) {
    unsigned short min;
    unsigned short max;
    if (prefix == nullptr) {
        min = Bdat::getValCheck(bdat.m_fp, "ScenarioFlagMin", row, 2);
        max = Bdat::getValCheck(bdat.m_fp, "ScenarioFlagMax", row, 2);
    } else {
        mm::mtl::FixStr<32> column;
        column.format("%s%s", prefix, "ScenarioFlagMin");
        min = Bdat::getValCheck(bdat.m_fp, column.m_str, row, 2);
        column.format("%s%s", prefix, "ScenarioFlagMax");
        max = Bdat::getValCheck(bdat.m_fp, column.m_str, row, 2);
    }
    if (max >= min) {
        m_scenarioFlagMin = min;
        m_scenarioFlagMax = max;
    }
}

QuestFlagCond::QuestFlagCond(const CBdatWrapper& bdat, int row, const AGmkBase& gmk) {
    unsigned short flag = Bdat::getValCheck(bdat.m_fp, "QuestFlag", row, 2);
    unsigned char min = Bdat::getValCheck(bdat.m_fp, "QuestFlagMin", row, 1);
    unsigned char max = Bdat::getValCheck(bdat.m_fp, "QuestFlagMax", row, 1);
    if (max >= min) {
        m_questFlag = flag;
        m_questFlagMin = min;
        m_questFlagMax = max;
    }
}

QuestFlagCond::QuestFlagCond(const CBdatWrapper& bdat, int row, const char* prefix) {
    unsigned short flag;
    unsigned char min;
    unsigned char max;
    if (prefix == nullptr) {
        flag = Bdat::getValCheck(bdat.m_fp, "QuestFlag", row, 2);
        min = Bdat::getValCheck(bdat.m_fp, "QuestFlagMin", row, 1);
        max = Bdat::getValCheck(bdat.m_fp, "QuestFlagMax", row, 1);
    } else {
        mm::mtl::FixStr<32> column;
        column.format("%s%s", prefix, "QuestFlag");
        flag = Bdat::getValCheck(bdat.m_fp, column.m_str, row, 2);
        column.format("%s%s", prefix, "QuestFlagMin");
        min = Bdat::getValCheck(bdat.m_fp, column.m_str, row, 1);
        column.format("%s%s", prefix, "QuestFlagMax");
        max = Bdat::getValCheck(bdat.m_fp, column.m_str, row, 1);
    }
    if (max >= min) {
        m_questFlag = flag;
        m_questFlagMin = min;
        m_questFlagMax = max;
    }
}

bool GameFlagCond::isMatch(unsigned int value) const {
    switch (m_flagType) {
    case 1:
        return gf::GfGameFlag::getLocal(0x1, m_flagIndex) == value;
    case 2:
        return gf::GfGameFlag::getLocal(0x2, m_flagIndex) == value;
    case 3:
        return gf::GfGameFlag::getLocal(0x4, m_flagIndex) == value;
    case 4:
        return gf::GfGameFlag::getLocal(0x8, m_flagIndex) == value;
    case 5:
        return gf::GfGameFlag::getLocal(0x10, m_flagIndex) == value;
    case 6:
        return gf::GfGameFlag::getLocal(0x20, m_flagIndex) == value;
    default:
        return false;
    }
}

PopPosSafeCond::PopPosSafeCond(const CreateInfo* info) : m_isValid(false) {
    if (info != nullptr) {
        // the original stores the defaults again before the copy
        m_info = CreateInfo();
        m_info = *info;
        m_isValid = true;
    }
}

BootedGmkCond::BootedGmkCond(unsigned char type, unsigned short id) : m_gimmickType(0), m_gimmickId(0) {
    set(type, id);
}

BootedGmkCond::BootedGmkCond(const CBdatWrapper& bdat, int row, const char* prefix) : m_gimmickType(0), m_gimmickId(0) {
    mm::mtl::FixStr<32> column;
    if (prefix == nullptr) {
        column = "gimmickType";
    } else {
        column.format("%sgimmickType", prefix);
    }
    unsigned char type = Bdat::getValCheck(bdat.m_fp, column.m_str, row, 1);
    if (prefix == nullptr) {
        column = "gimmickID";
    } else {
        column.format("%sgimmickID", prefix);
    }
    unsigned short id = Bdat::getValCheck(bdat.m_fp, column.m_str, row, 2);
    set(type, id);
}

bool BootedGmkCond::isMatch() const {
    GmkAcc::CreateInfoByBdatId info;
    switch (m_gimmickType) {
    case 1:
        info.m_type = GmkMapGimmick::TYPE;
        break;
    case 2:
        info.m_type = GmkDoor::TYPE;
        break;
    case 3:
        info.m_type = GmkType(0x2A);
        break;
    case 4:
        info.m_type = GmkType(0x26);
        break;
    case 5:
        info.m_type = GmkType(0x25);
        break;
    case 6:
        info.m_type = GmkType(0x30);
        break;
    default:
        return false;
    }
    info.m_bdatId = m_gimmickId;
    GmkAcc acc(info);
    bool result = false;
    if (acc.isValid()) {
        switch (m_gimmickType) {
        case 1:
            result = !static_cast<const GmkMapGimmick*>(acc.m_gmk)->isNotSolved();
            break;
        case 2: {
            const GmkDoor* door = static_cast<const GmkDoor*>(acc.m_gmk);
            GmkDoor::Progress progress = door->getProgress();
            if (progress != 0 && !(door->m_doorWait < door->getBdatInfo()->m_doorNextwait)) {
                // the original tests the condition's fields off the row, not through isSet
                const BootedGmkCond& sp = door->getBdatInfo()->m_bootedGmk3;
                if (sp.m_gimmickType != 0 && sp.m_gimmickId != 0) {
                    result = progress == 3;
                } else {
                    result = progress == 1;
                }
            }
            break;
        }
        }
    }
    return result;
}

void GmkEnemyInstsWaveExtension::setBattleStateEnemy(gf::GF_OBJ_HANDLE* handle, unsigned char popActType) const {
    if (!(m_flags & 1)) {
        return;
    }
    const GmkEnemy* enemy = static_cast<const GmkEnemy*>(getBindedGmkInst(handle));
    const GmkEnemyInsts::BdatInfo& bdat = enemy->m_insts.m_bdatInfo;
    if (bdat.m_mutekiCondition != 0 || bdat.m_mutekiQuestFlag.isSet()) {
        return;
    }
    gf::GfObjAcc acc(handle);
    gf::GfObj* obj = acc.getObj();
    if (obj == nullptr) {
        return;
    }
    gf::GfComBehaviorEnemy* behavior = obj->getComponent<gf::GfComBehaviorEnemy>(gf::GFCOM_SLOT_BEHAVIOR);
    if (behavior == nullptr) {
        return;
    }
    if (popActType != 0) {
        behavior->reqChangeBattleAfterIdle();
    } else if (behavior->m_battleDelayDuration > 0.0f) {
        behavior->reqChangeBattle();
    } else {
        behavior->setStateId(gf::enemy::STATE_ID(0));
    }
    behavior->m_waveBattleSet = true;
}

void GmkEnemyInstsWaveExtension::createPopupEffect(gf::GF_OBJ_HANDLE* handle, unsigned char popActType,
                                                   const mm::Vec3& pos) const {
    bool ira = gf::GfGameManager::isGameTypeIra();
    if (handle == reinterpret_cast<gf::GF_OBJ_HANDLE*>(-1) || (popActType >= 3 && popActType <= 6) || !ira) {
        return;
    }
    AGmkBase* gmk = getBindedGmkInst(handle);
    if (gmk == nullptr || gmk->getGmkType() != GmkEnemy::TYPE) {
        return;
    }
    const GmkEnemy* enemy = static_cast<const GmkEnemy*>(gmk);
    if (!(enemy->m_insts.m_waveExt.m_flags & 2)) {
        return;
    }
    const GmkEnemyInsts::BdatInfo& bdat = enemy->m_insts.m_bdatInfo;
    if (bdat.m_mutekiCondition != 0 || bdat.m_mutekiQuestFlag.isSet()) {
        return;
    }
    if (enemy->m_list == nullptr) {
        return;
    }
    static_cast<GmkEnemyList*>(enemy->m_list)->m_waveExt.createPopEffect(pos);
}

bool GmkEnemyInsts::BdatInfo::isPopCondMatched() const {
    if (m_smnGroups != 0) {
        return false;
    }
    if (isInvincibleCondMatched()) {
        return true;
    }
    if (m_scenarioFlag.m_scenarioFlagMax != 0 && !m_scenarioFlag.isMatch()) {
        return false;
    }
    if (m_questFlag.isSet() && !m_questFlag.isMatch()) {
        return false;
    }
    if (m_condition != 0 && !gf::GfGameCond::isGameCond(m_condition)) {
        return false;
    }
    if (!m_popTime.isMatch()) {
        return false;
    }
    if (m_popWeather.m_weather != 0 && !m_popWeather.isMatch()) {
        return false;
    }
    if (!m_popCloud.isMatch()) {
        return false;
    }
    return !gf::GfManager::isExecModeThater();
}

bool GmkEnemyInsts::BdatInfo::isInvincibleCondMatched() const {
    bool matched = false;
    if (m_mutekiCondition != 0) {
        if (!gf::GfGameCond::isGameCond(m_mutekiCondition)) {
            return false;
        }
        matched = true;
    }
    if (m_mutekiQuestFlag.isSet()) {
        if (!m_mutekiQuestFlag.isMatch()) {
            return false;
        }
        matched = true;
    }
    return matched;
}

bool GmkEnemyInsts::BdatInfo::isPopCondMatchedOfSmn() const {
    if (m_scenarioFlag.m_scenarioFlagMax != 0 && !m_scenarioFlag.isMatch()) {
        return false;
    }
    return true;
}

bool GmkEnemyInsts::PopInfo::hasEneID(unsigned short id, bool popped) const {
    for (unsigned int i = 0; i < 4; i++) {
        const PopEnemyInfo& info = m_enemyInfos[i];
        if (!info.isCreated()) {
            continue;
        }
        if (popped && info.m_popRate < 100) {
            continue;
        }
        if (info.m_eneId == id) {
            return true;
        }
    }
    return false;
}

bool GmkEnemyInsts::PopInfo::hasTypeGenus(unsigned char genus, bool popped) const {
    for (unsigned int i = 0; i < 4; i++) {
        const PopEnemyInfo& info = m_enemyInfos[i];
        if (!info.isCreated()) {
            continue;
        }
        if (popped && info.m_popRate < 100) {
            continue;
        }
        if (info.m_typeGenus == genus) {
            return true;
        }
    }
    return false;
}

GmkEnemyInsts::PopInfo::PopInfo() {
    m_enePriority = false;
    m_popActType = 0;
    m_created = false;
    m_isMplusWaveImmediate = false;
}

unsigned int GmkEnemyInsts::PopInfo::getGobInstNum() const {
    unsigned int num = 0;
    for (unsigned int i = 0; i < 4; i++) {
        num += m_enemyInfos[i].getGobInstNum();
    }
    return num;
}

void GmkEnemyInsts::PopInfo::PopEnemyInfo::dispose() {
    if (m_gobInsts0 != nullptr) {
        delete m_gobInsts0;
        m_gobInsts0 = nullptr;
    }
    if (m_gobInsts1 != nullptr) {
        delete m_gobInsts1;
        m_gobInsts1 = nullptr;
    }
    pad_24 = 0;
}

bool GmkEnemyInsts::PopInfo::isPopFinished() const {
    unsigned char* fp = gf::GfDataBdat::getFP(gf::BDAT_CHR_EnArrange);
    for (unsigned int i = 0; i < 4; i++) {
        const PopEnemyInfo& info = m_enemyInfos[i];
        if (info.m_eneId != 0 && Bdat::getFlagVal(fp, "Flag", info.m_eneId, "Named") != 0 &&
            gf::GfDataEnemy::getEnemySuppress(info.m_eneId) != 0) {
            continue;
        }
        if (info.m_popNum != info.getGobInstNum() + info.m_deadNum + info.m_escapeNum) {
            return false;
        }
    }
    return true;
}

void GmkEnemyInsts::PopInfo::removeDefeatedNamedEnemyInfo() {
    unsigned char* fp = gf::GfDataBdat::getFP(gf::BDAT_CHR_EnArrange);
    for (unsigned int i = 0; i < 4; i++) {
        PopEnemyInfo& info = m_enemyInfos[i];
        if (info.isCreated() && Bdat::getFlagVal(fp, "Flag", info.m_eneId, "Named") != 0 &&
            gf::GfDataEnemy::getEnemySuppress(info.m_eneId) != 0) {
            info.dispose();
        }
    }
}

GmkEnemyInsts::GmkEnemyInsts() {}

gf::GF_OBJ_HANDLE* GmkEnemyInsts::getGobInst(unsigned int index) const {
    for (unsigned int i = 0; i < 4; i++) {
        const PopInfo::PopEnemyInfo& info = m_popInfo.m_enemyInfos[i];
        unsigned int num = info.getGobInstNum();
        if (index < num) {
            if (index < info.m_gobInsts1->size()) {
                return info.m_gobInsts1->at(index);
            }
            return info.m_gobInsts0->at(index - info.m_gobInsts1->size());
        }
        index -= num;
    }
    return reinterpret_cast<gf::GF_OBJ_HANDLE*>(-1);
}

bool GmkEnemyInsts::isQuestDead() const {
    for (unsigned int i = 0; i < 4; i++) {
        const PopInfo::PopEnemyInfo& info = m_popInfo.m_enemyInfos[i];
        if (info.m_escapeNum != info.m_popNum) {
            return false;
        }
    }
    return true;
}

void GmkEnemyInsts::createSquad(unsigned short squadId, unsigned int num, float scale) {
    if (m_squad != nullptr) {
        m_squad->release();
        m_squad = nullptr;
    }
    if (squadId != 0) {
        GmkSquad::CreateInfo info;
        info.m_gmkSetId = static_cast<const GmkSet*>(m_createInfo.m_gmk->m_list->getCreateInfo().m_param)->m_createInfo.m_bdatId;
        info.m_leaderIndx = squadId - 1;
        info.m_memberNum = num;
#line 1311 "D:/Monolithsoft/BF2/prog/application/BF2\\gmk/gmk_enemy/gmk_enemy_impl.h"
        GmkSquad* squad = new (gf::getAllocator(gf::ALLOCATOR(0)), GF_NEW_FILE, GF_NEW_LINE, 8) GmkSquad;
        squad->create(info);
        m_squad = squad;
        squad->addRef();
        m_squad->m_scale = scale;
    }
}

void GmkEnemyInsts::validateDisp(gf::GF_OBJ_HANDLE* handle) const {
    if (AGmkBase* gmk = getBindedGmkInst(handle)) {
        gmk->getGmkType();
        bool disp = pad_140;
        gf::GfObjAcc acc(handle);
        if (acc.m_obj != nullptr) {
            acc.setDisp(gf::OBJDISP(8), disp);
        }
    }
}

void GmkEnemyInsts::validateDisp() const {
    unsigned int num = m_popInfo.getGobInstNum();
    for (unsigned int i = 0; i < num; i++) {
        validateDisp(getGobInst(i));
    }
}

bool GmkEnemyInsts::reqForcePopGobInst(const ForcePopEnemyInfo& info) const {
    if (m_popInfo.getGobInstNum() != 0) {
        return false;
    }
    if (m_bdatInfo.m_smnGroups != 0 && !(m_flags & 4)) {
        return false;
    }
    pad_141 = true;
    m_forcePopInfo = info;
    return true;
}

bool GmkEnemyInsts::reqClearRepopCounter() const {
    if (&GmkEnemyInsts::seqUpdateRepopCounter == m_seq) {
        m_clearRepopCounterReq = true;
        return true;
    }
    return false;
}

void GmkEnemyInsts::seqUpdateRepopCounter(const UpdateInfo& info) {
    const int id = m_createInfo.m_bdatId;
    if (id == 40012 || id == 40013) {
        return;
    }
    if (m_clearRepopCounterReq) {
        m_clearRepopCounterReq = false;
        m_popWait = 0.0f;
    }
    if (!pad_141) {
        m_popWait -= info.m_dt;
        if (m_popWait > 0.0f) {
            return;
        }
    }
    m_popInfo.removeDefeatedNamedEnemyInfo();
    m_seq = &GmkEnemyInsts::seqUpdatePopDepop;
}

// back to popping once every object has faded out (fn_71006766C0: disposeGobInsts installs it)
void GmkEnemyInsts::seqWaitToFadeOutOfGobInst(const UpdateInfo& info) {
    if (m_popInfo.getGobInstNum() == 0) {
        m_seq = &GmkEnemyInsts::seqUpdatePopDepop;
    }
}

bool GmkEnemyInsts::canDepopGobInst() const {
    if (!isValid()) {
        return false;
    }
    const PopInfo::PopEnemyInfo* infos = m_popInfo.m_enemyInfos.data();
    if (infos[0].getGobInstNum() + infos[1].getGobInstNum() + infos[2].getGobInstNum() + infos[3].getGobInstNum() == 0) {
        return false;
    }
    if (m_bdatInfo.m_smnGroups == 0) {
        if (!(m_flags & 1) && pad_180 == 0) {
            return true;
        }
    } else if (m_bdatInfo.m_scenarioFlag.m_scenarioFlagMax != 0 && !m_bdatInfo.m_scenarioFlag.isMatch()) {
        return true;
    }
    return !(m_flags & 4);
}

void GmkEnemyInsts::onEnemyDead(gf::GF_OBJ_HANDLE* handle) {
    if (handle != reinterpret_cast<gf::GF_OBJ_HANDLE*>(-1)) {
        gf::GfObjAcc acc(handle);
        if (acc.m_obj != nullptr) {
            acc.setUserData(gf::GfObjUserData(0), 0);
        }
    }
    m_popInfo.removeGobInst(handle, true);
    if (m_popInfo.getGobInstNum() == 0) {
        m_isPopCondMatched = 0;
        if (m_bdatInfo.m_smnGroups == 0) {
            m_popWait = m_createInfo.m_repopTime;
            m_seq = &GmkEnemyInsts::seqUpdateRepopCounter;
        }
    }
}

void GmkEnemyInsts::dispose() {
    m_flags &= ~7UL;
    disposeGobInsts(false, false);
    if (m_squad != nullptr) {
        m_squad->release();
        m_squad = nullptr;
    }
    m_createInfo = CreateInfo();
}

GmkEnemyInsts::~GmkEnemyInsts() { dispose(); }

void GmkEnemy::dispose() {
    m_insts.dispose();
    AGmkBase::dispose();
}
}  // namespace gmk

// instantiated for gmk::GmkManager::create, gmk::GmkManager::createGmkSet
template void mm::mtl::Vector<gmk::GmkSet*>::expand(unsigned long, unsigned long);

namespace gmk {

// Switch 2 clears the navis and keeps their memory (vector::__clear after an empty() test); Switch 1 destroyed them
void GmkRoutedEnemy::dispose() {
    if (!m_navis.empty()) {
        m_navis.clear();
    }
    m_insts.dispose();
    GmkRoute::dispose();
}

void GmkEnemy::BdatInfo::create(CBdatWrapper bdat, int row, const AGmkBase& gmk) {
    m_targetPointName = static_cast<unsigned short>(Bdat::getValCheck(bdat.m_fp, "tagetpoint_name", row, 2));
    m_smnGroups = GmkEnemyInsts::BdatInfo::fn_71006732C0(bdat, row);
    m_dispR = Bdat::getVarType(bdat.m_fp, "ene_disp_r") == 2
                  ? static_cast<unsigned short>(Bdat::getValCheck(bdat.m_fp, "ene_disp_r", row, 2))
                  : static_cast<unsigned char>(Bdat::getValCheck(bdat.m_fp, "ene_disp_r", row, 1));
    m_dispH = Bdat::getVarType(bdat.m_fp, "ene_disp_h") == 2
                  ? static_cast<unsigned short>(Bdat::getValCheck(bdat.m_fp, "ene_disp_h", row, 2))
                  : static_cast<unsigned char>(Bdat::getValCheck(bdat.m_fp, "ene_disp_h", row, 1));
}

// a squad member other than the leader takes its place in the squad once the leader's object stands (false before);
// any other object the gimmick's position and rotation (a point shape) or a point in its shape facing at random;
// snapped on the ground, and kept only on the navigation mesh, when the slot and the gimmick data say so
bool GmkEnemy::PopXformFinder::findPosRot(mm::Vec3& pos, mm::Vec3& rot, gf::GF_OBJ_HANDLE* handle,
                                          const GmkEnemyInsts::PopInfo::PopEnemyInfo& info) const {
    const gf::GfComBehaviorEnemy* behavior = nullptr;
    {
        gf::GfObjAcc acc(handle);
        if (gf::GfObj* obj = acc.getObj()) {
            behavior = obj->getComponent<gf::GfComBehaviorEnemy>(gf::GFCOM_SLOT_BEHAVIOR);
        }
    }
    if (behavior != nullptr && behavior->getSquadNavi().isInSquad() && behavior->getSquadNavi().m_index != 0) {
        int index = behavior->getSquadNavi().m_index;
        bool found = false;
        unsigned int num = m_gmk->getGobInstNum();
        for (unsigned int i = 0; i < num; i++) {
            gf::GfObjAcc leaderAcc(m_gmk->getGobInst(i));
            gf::GfObj* leaderObj = leaderAcc.getObj();
            const gf::GfComBehaviorEnemy* leader =
                leaderObj != nullptr ? leaderObj->getComponent<gf::GfComBehaviorEnemy>(gf::GFCOM_SLOT_BEHAVIOR) : nullptr;
            if (leader != nullptr && leader->getSquadNavi().isInSquad() && leader->getSquadNavi().m_index == 0 &&
                leaderAcc.isValidTransform()) {
                m_gmk->m_insts.m_squad->getPosRotY(pos, rot.y, index);
                found = true;
                break;
            }
        }
        if (!found) {
            return false;
        }
        rot.z = 0.0f;
        rot.x = 0.0f;
    } else if (m_gmk->m_info->m_shape == 1) {
        pos = m_gmk->m_pos[0];
        rot = m_gmk->m_pos[1];
    } else {
        m_gmk->getPositionInShape(pos, false);
        rot.y = ml::mtRandf1(-3.14159274f, 3.14159274f);
        rot.z = 0.0f;
        rot.x = 0.0f;
    }
    if (info.pad_c && m_gmk->getData()->m_ySnap) {
        if (!m_gmk->getPositionAppliedYSnap(pos, pos, false)) {
            return false;
        }
        if (!isNaviMeshExist(pos)) {
            return false;
        }
    }
    return true;
}

// with no row only disposes; else keeps the CreateInfo and creates the insts from the row's distances (the list's
// defaults where the row has none)
void GmkEnemy::create(const AGmkBase::CreateInfo& info) {
    if (info.m_bdatInfo == nullptr) {
        dispose();
        return;
    }
    AGmkBase::create(info);
    GmkEnemyInsts::CreateInfo createInfo;
    const BdatInfo* bdat = static_cast<const BdatInfo*>(info.m_bdatInfo);
    const GmkEnemyList* list = static_cast<const GmkEnemyList*>(m_list);
    createInfo.m_gmk = this;
    createInfo.m_bdat = list->getBindedBdatFp();
    createInfo.m_bdatId = m_createInfo.m_bdatId;
    createInfo.m_popHeight = bdat->m_dispH != 0 ? bdat->m_dispH : list->m_bdatInfo.m_dispH;
    createInfo.m_depopHeight = createInfo.m_popHeight + list->m_bdatInfo.m_releaseH;
    createInfo.m_popRange = bdat->m_dispR != 0 ? bdat->m_dispR : list->m_bdatInfo.m_dispR;
    createInfo.m_depopRange = createInfo.m_popRange + list->m_bdatInfo.m_releaseR;
    createInfo.m_repopTime = list->m_bdatInfo.m_repopTime * 60.0f;
    m_insts.create(createInfo);
}

// the insts pop and depop by the gimmick's position
void GmkEnemy::update(float dt) {
    AGmkBase::update(dt);
    if (isValid()) {
        GmkEnemyInsts::UpdateInfo updateInfo;
        PopXformFinder finder(this);
        updateInfo.m_dt = dt;
        updateInfo.m_pos = m_pos;
        updateInfo.m_finder = &finder;
        if (m_insts.isValid()) {
            m_insts.updatePopDepopCond(updateInfo);
            if (m_insts.m_seq) {
                (m_insts.*m_insts.m_seq)(updateInfo);
            }
        }
    }
}

// a point at a random angle in [angleMin, angleMax) and a random share in [rateMin, rateMax) of the random walk
// radius around the gimmick's position (StateFieldAreaWalk::getGoalPosRandom; the parameter names are not the
// original's)
mm::Vec3& GmkEnemy::getPositionInRandomWalk(mm::Vec3& out, float angleMin, float angleMax, float rateMin,
                                            float rateMax) const {
    mm::Mat44 rot;
    rot.setRotY(ml::mtRandf1(angleMin, angleMax));
    mm::Vec3 in(0.0f, 0.0f, getData()->m_randomWalkRadius * ml::mtRandf1(rateMin, rateMax));
    mm::Vec3 v;
    v.z = in.x * rot.m[0][2] + in.y * rot.m[1][2] + in.z * rot.m[2][2];
    v.y = in.x * rot.m[0][1] + in.y * rot.m[1][1] + in.z * rot.m[2][1];
    v.x = in.x * rot.m[0][0] + in.y * rot.m[1][0] + in.z * rot.m[2][0];
    out = v;
    out += *m_pos;
    return out;
}

bool GmkEnemy::isPointInsideRandomWalk(const mm::Vec3& pos) const {
    mm::Vec3 d = *m_pos - pos;
    return d.dot(d) <= getData()->m_randomWalkRadius * getData()->m_randomWalkRadius;
}

// on Ira the wave extension leaves a sealed energy effect where the object died
void GmkEnemy::onEnemyDead(gf::GF_OBJ_HANDLE* handle) {
    if (gf::GfGameManager::isGameTypeIra()) {
        pad_1d0.createSealedEnergyEffect(handle);
    }
    m_insts.onEnemyDead(handle);
}

void GmkEnemy::onGobEvent(gf::IGfObjListener::OBJEVT evt, gf::GF_OBJ_HANDLE* handle) {
    AGmkBase::onGobEvent(evt, handle);
    bool ira = gf::GfGameManager::isGameTypeIra();
    if (evt == gf::IGfObjListener::OBJEVT(3) && ira) {
        m_insts.m_waveExt.m_flags |= 4;
    }
    if (evt == gf::IGfObjListener::OBJEVT(3)) {
        m_insts.m_popInfo.removeGobInst(handle, false);
        if (m_insts.m_popInfo.getGobInstNum() == 0) {
            m_insts.m_isPopCondMatched = 0;
        }
    }
}

bool GmkCollection::BdatInfo::isPopCondMatchedExceptDist() const {
    if (m_condition != 0 && !gf::GfGameCond::isGameCond(m_condition)) {
        return false;
    }
    if (m_popTime.m_time != 0 && !m_popTime.isMatch()) {
        return false;
    }
    if (m_popWeather.m_weather != 0 && !m_popWeather.isMatch()) {
        return false;
    }
    unsigned short itemId = m_itemId;
    if (itemId != 0) {
        unsigned int enableStock = gf::GfItemUtil::getEnableStock(itemId);
        if ((unsigned int)gf::GfItemUtil::getItemBoxCount(itemId) >= enableStock) {
            return false;
        }
    }
    return true;
}

bool GmkCollection::isFound() const {
    if (gf::GfGameManager::isGameTypeIra()) {
        unsigned int id = m_createInfo.m_bdatId;
        if (id >= 4401 && id - 4401 < 500) {
            return gf::GfGameFlag::getLocal(1, id + 51429) != 0;
        }
    }
    return true;
}

bool GmkCollection::isSameTableID(unsigned short collectionId) const {
    return isValid() && getBdatInfo()->m_collectionTable == collectionId;
}

unsigned int GmkCollection::getCategoryName_fld_gmkname() const {
    if (isValid()) {
        const BdatInfo* info = getBdatInfo();
        if (info->m_collectionTable != 0) {
            unsigned char* fp = gf::GfDataBdat::getFP(gf::BDAT_FLD_CollectionTable);
            if (fp != nullptr) {
                return Bdat::getValCheck(fp, "categoryName", info->m_collectionTable, 2);
            }
        }
    }
    return 0;
}

bool GmkCollection::isWaitRepop() const { return gf::GfGameFlag::getLocal(1, m_createInfo.m_bdatId + 29020) != 0; }

void GmkCollection::disposeIcon(bool flag) {
    if (m_iconEffect != 0) {
        if (flag) {
            mm::mtl::PtrSingleton<fw::EffectManager>::sys()->fadeOutDead(m_iconEffect, 5);
        } else {
            mm::mtl::PtrSingleton<fw::EffectManager>::sys()->remove(m_iconEffect);
        }
        m_iconEffect = 0;
    }
}

void GmkCollection::createGfObjHandle() {
    const GmkSet* set = getSet();
    if (set != nullptr && set->m_createInfo.m_flag) {
        return;
    }
    if (m_gob != reinterpret_cast<gf::GF_OBJ_HANDLE*>(-1)) {
        gf::GfObjAcc acc(m_gob);
        if (acc.m_obj != nullptr) {
            acc.setUserData(gf::GfObjUserData(0), 0);
        }
        gf::GfObjUtil::destroy(m_gob);
        m_gob = reinterpret_cast<gf::GF_OBJ_HANDLE*>(-1);
    }
    {
        CBdatWrapper bdat(m_list->getBindedBdatFp());
        m_gob = gf::GfObjFactory::createGmkCollection(bdat, m_createInfo.m_bdatId);
        setGobUserData(m_gob, this);
        bool disp = m_isDisp;
        if (disp == true) {
            // the original calls getGmkType here and drops its answer
            getGmkType();
        }
        gf::GF_OBJ_HANDLE* handle = m_gob;
        if (handle != reinterpret_cast<gf::GF_OBJ_HANDLE*>(-1)) {
            gf::GfObjAcc acc(handle);
            if (acc.m_obj != nullptr) {
                acc.setDisp(gf::OBJDISP(8), disp);
            }
        }
        if (m_iconEffect != 0) {
            mm::mtl::PtrSingleton<fw::EffectManager>::sys()->setDisp(m_iconEffect, disp);
        }
    }
    gf::GfObjSetupGimmick* setup = mm::mtl::rttiCast<gf::GfObjSetupGimmick>(gf::GfObjManager::getObjInfo(m_gob)->m_setup);
    const mm::Vec3* xform = m_pos;
    setup->m_initialPos = xform[0];
    setup->m_initialRot = xform[1];
    setTargetable(!isWaitRepop());
}

void GmkCollection::setTargetable(bool targetable) {
    gf::GfGameFlag::setLocal(1, m_createInfo.m_bdatId + 29020, !targetable);
    if (m_gob != reinterpret_cast<gf::GF_OBJ_HANDLE*>(-1)) {
        fn_7100682930(m_gob, targetable);
        gf::GfObjAcc acc(m_gob);
        if (gf::GfObj* obj = acc.getObj()) {
            if (gf::GfComBehaviorGmk* behavior = obj->getComponent<gf::GfComBehaviorGmk>(gf::GFCOM_SLOT_BEHAVIOR)) {
                behavior->createMenuObj();
            }
        }
    }
    if (targetable) {
        m_repopCounter = 0.0f;
        m_seq = &GmkCollection::seqUpdatePopDepop;
    } else {
        if (m_repopCounter == 0.0f) {
            m_repopCounter = static_cast<const GmkCollectionList*>(m_list)->m_bdatInfo.m_repopTime * 60.0f;
        }
        m_seq = &GmkCollection::seqUpdateRepopCounter;
    }
}

// the icon effect: "cmn_200_000", in the Ira game one per rarity ("cmn_700_100".."cmn_700_102")
void GmkCollection::createIcon() {
    const GmkSet* set = getSet();
    if (set != nullptr && set->m_createInfo.m_flag) {
        return;
    }
    if (m_iconEffect != 0) {
        mm::mtl::PtrSingleton<fw::EffectManager>::sys()->remove(m_iconEffect);
        m_iconEffect = 0;
    }
    const BdatInfo* info = getBdatInfo();
    const char* name = "cmn_200_000";
    if (gf::GfGameManager::isGameTypeIra()) {
        const char* names[] = {gf::GfGameManager::isGameTypeIra() ? "cmn_700_100" : "cmn_200_000", "cmn_700_101",
                               "cmn_700_102"};
        name = names[std::min<unsigned int>(info->m_rarity, 3)];
    }
    void* efb = mm::mtl::PtrSingleton<fw::EffectManager>::sys()->search(name, nullptr);
    if (efb == nullptr) {
        return;
    }
    m_iconEffect = mm::mtl::PtrSingleton<fw::EffectManager>::sys()->create(efb, true);
    if (m_iconEffect != 0) {
        mm::mtl::PtrSingleton<fw::EffectManager>::sys()->setCategory(m_iconEffect, fw::EF_CATEGORY(1));
        validateIconPos();
    }
}

void GmkCollection::seqUpdatePopDepop(float) {
    if (!isValid()) {
        return;
    }
    if (m_gob == reinterpret_cast<gf::GF_OBJ_HANDLE*>(-1) && getBdatInfo()->isPopCondMatched(*this)) {
        createGfObjHandle();
        if (gf::GfGameManager::isGameTypeIra()) {
            unsigned int id = m_createInfo.m_bdatId;
            if (id >= 4401 && id - 4401 < 500) {
                gf::GfGameFlag::setLocal(1, id + 51429, 1);
            }
        }
    } else if (m_gob != reinterpret_cast<gf::GF_OBJ_HANDLE*>(-1) && !getBdatInfo()->isPopCondMatched(*this)) {
        if (m_gob != reinterpret_cast<gf::GF_OBJ_HANDLE*>(-1)) {
            gf::GfObjAcc acc(m_gob);
            if (acc.m_obj != nullptr) {
                acc.setUserData(gf::GfObjUserData(0), 0);
            }
            gf::GfObjUtil::destroy(m_gob);
            m_gob = reinterpret_cast<gf::GF_OBJ_HANDLE*>(-1);
        }
        disposeIcon(true);
        return;
    }
    if (m_gob != reinterpret_cast<gf::GF_OBJ_HANDLE*>(-1)) {
        const mm::Vec3* pos = m_pos;
        float distSq = m_popDistSq;
        if (DistCond::isMatch(distSq, *pos)) {
            if (m_iconEffect == 0) {
                createIcon();
            }
            return;
        }
    }
    disposeIcon(true);
}

void GmkCollection::seqUpdateRepopCounter(float dt) {
    m_repopCounter -= dt;
    if (m_repopCounter > 0.0f) {
        return;
    }
    setTargetable(true);
}

void GmkCollection::onPlayerAccessed(gf::GF_OBJ_HANDLE*) { setTargetable(false); }

void GmkCollection::debugDraw() const {
    AGmkBase::debugDraw();
    if (isValid() && m_repopCounter > 0.0f) {
        float x, y;
        if (getDebugScreenPos(x, y, *m_pos)) {
            mm::mtl::FixStr<128> str;
            str.format("repop-time=%.1f", m_repopCounter);
            fw::debug::drawFont(static_cast<int>(x), static_cast<int>(y) + 24, mm::Col4::green, str.m_str);
        }
    }
}

void GmkPrecious::debugDraw() const {
    if (isValid()) {
        isPopCondMatched();
    }
}

// the item is not obtained, its row's conditions hold and the interest position lies within the pop distance
bool GmkPrecious::isPopCondMatched() const {
    const BdatInfo* info = getBdatInfo();
    if (isObtained()) {
        return false;
    }
    if (!info->isPopCondMatched()) {
        return false;
    }
    const mm::Vec3* pos = m_pos;
    float distSq = m_popDistSq;
    // isInterestPosExist with the player test that also accepts Ira's control mover
    GmkManager* manager = GmkManager::sys();
    if (manager != nullptr && manager->m_interestMode != 1) {
        if (manager->m_interestMode != 0) {
            return false;
        }
        if (!gf::GfGameManager::isGameTypeIra() &&
            gf::GfGameManager::getControlMoverForGimmick() == reinterpret_cast<gf::GF_OBJ_HANDLE*>(-1)) {
            return false;
        }
    } else {
        ml::Scn* scn = ml::Scn::sys();
        if (scn == nullptr || scn->getCam(-1) == nullptr) {
            return false;
        }
    }
    mm::Vec3 d = getInterestPos() - *pos;
    return !(d.dot(d) > distSq);
}

// the player takes the item when it stands within the item_get param's heights and radius of it
void GmkPrecious::updateInActiveList(float) {
    if (!isPlayerExist() || isObtained() || gf::GfGameManager::isBattle() ||
        !gf::GfGameManager::isEnableGetFieldPrecious()) {
        return;
    }
    const mm::Vec3& player = getPlayerPos();
    mm::Vec3 diff = *m_pos - player;
    // list 5's entry 5 read directly (no count check, unlike getAdapter)
    const gf::ItemGetParam* param =
        static_cast<const gf::ItemGetParam*>(fw::ParamManager::get()->m_paramLists[5]->m_entries[5].m_data);
    if (diff.y >= -param->lower && diff.y <= param->upper) {
        diff.y = 0.0f;
        if (diff.dot(diff) <= param->radius * param->radius) {
            gf::GfGameFlag::setLocal(1, m_createInfo.m_bdatId + 47087, 1);
            const BdatInfo* info = getBdatInfo();
            gf::SCOM_ADD_ITEM::create(info->m_itmId, 1);
            gf::GfPlayFactory::createMenuPrecious(info->m_itmId, true);
        }
    }
}

void GmkPrecious::dispose() {
    if (m_menuIcon != nullptr) {
        gf::GfMenuObjFieldIcon::close(m_menuIcon);
        if (m_menuIcon != nullptr) {
            m_menuIcon->release();
            m_menuIcon = nullptr;
        }
    }
    if (m_effectHandle != 0) {
        mm::mtl::PtrSingleton<fw::EffectManager>::sys()->remove(m_effectHandle);
        m_effectHandle = 0;
    }
    disposeGobInst(false);
    AGmkBase::dispose();
}

// leaves the active list; with fade, the game object fades out (destroy command), otherwise it is destroyed now
void GmkPrecious::disposeGobInst(bool fade) {
    if (m_gob == reinterpret_cast<gf::GF_OBJ_HANDLE*>(-1)) {
        return;
    }
    TGmkActiveList<GmkPrecious>::removeGmk(this);
    if (fade) {
        gf::GF_OBJ_HANDLE* gob = m_gob;
        gf::GfObjAcc acc(gob);
        if (acc.getObj() != nullptr && !acc.isDestroy() && !acc.testFlag(17)) {
            gf::SCOM_DESTROY_GAME_OBJ::create(gob, 1.0f, 0);
        }
    } else {
        if (m_gob != reinterpret_cast<gf::GF_OBJ_HANDLE*>(-1)) {
            gf::GfObjAcc acc(m_gob);
            if (acc.m_obj != nullptr) {
                acc.setUserData(gf::GfObjUserData(0), 0);
            }
        }
        gf::GfObjUtil::destroy(m_gob);
        m_gob = reinterpret_cast<gf::GF_OBJ_HANDLE*>(-1);
    }
}

// pops while the pop conditions hold, fades out when they stop holding or once the item is obtained
void GmkPrecious::update(float dt) {
    AGmkBase::update(dt);
    if (!isValid() || !gf::GfGameManager::isControlFree()) {
        return;
    }
    if (m_effectHandle == 0) {
        if (isPopCondMatched()) {
            createGobInst();
            createEffectIcon();
            validateXform();
        }
    } else if (!isPopCondMatched()) {
        disposeGobInst(true);
        if (m_effectHandle != 0) {
            mm::mtl::PtrSingleton<fw::EffectManager>::sys()->fadeOutDead(m_effectHandle, 5);
            m_effectHandle = 0;
        }
        if (m_menuIcon != nullptr) {
            gf::GfMenuObjFieldIcon::close(m_menuIcon);
            if (m_menuIcon != nullptr) {
                m_menuIcon->release();
                m_menuIcon = nullptr;
            }
        }
    }
    if (m_gob != reinterpret_cast<gf::GF_OBJ_HANDLE*>(-1) && m_menuIcon == nullptr) {
        createMenuIcon();
    }
    updateMenuIcon();
    if (m_effectHandle != 0 && isObtained()) {
        disposeGobInst(true);
        if (m_effectHandle != 0) {
            mm::mtl::PtrSingleton<fw::EffectManager>::sys()->fadeOutDead(m_effectHandle, 5);
            m_effectHandle = 0;
        }
        if (m_menuIcon != nullptr) {
            gf::GfMenuObjFieldIcon::close(m_menuIcon);
            if (m_menuIcon != nullptr) {
                m_menuIcon->release();
                m_menuIcon = nullptr;
            }
        }
    }
}

// the icon effect over the item (cmn_700_110 in Ira, cmn_202_000 otherwise)
void GmkPrecious::createEffectIcon() {
    const GmkSet* set = getSet();
    if (set != nullptr && set->m_createInfo.m_flag) {
        return;
    }
    if (m_effectHandle != 0) {
        mm::mtl::PtrSingleton<fw::EffectManager>::sys()->remove(m_effectHandle);
        m_effectHandle = 0;
    }
    const char* name = gf::GfGameManager::isGameTypeIra() ? "cmn_700_110" : "cmn_202_000";
    void* efb = mm::mtl::PtrSingleton<fw::EffectManager>::sys()->search(name, nullptr);
    if (efb == nullptr) {
        return;
    }
    m_effectHandle = mm::mtl::PtrSingleton<fw::EffectManager>::sys()->create(efb, true);
    if (m_effectHandle != 0) {
        mm::mtl::PtrSingleton<fw::EffectManager>::sys()->setCategory(m_effectHandle, fw::EF_CATEGORY(1));
    }
}

// the quest target icon over the item's object, when its quest gives one
void GmkPrecious::createMenuIcon() {
    const GmkSet* set = getSet();
    if (set != nullptr && set->m_createInfo.m_flag) {
        return;
    }
    if (m_menuIcon != nullptr) {
        gf::GfMenuObjFieldIcon::close(m_menuIcon);
        if (m_menuIcon != nullptr) {
            m_menuIcon->release();
            m_menuIcon = nullptr;
        }
    }
    gf::GF_OBJ_HANDLE* gob = m_gob;
    if (gob == reinterpret_cast<gf::GF_OBJ_HANDLE*>(-1)) {
        return;
    }
    int icon = fn_7100669B50(gob, getBdatInfo()->m_questId);
    if (icon < 0) {
        return;
    }
    m_menuIcon = gf::GfMenuCallContext::create();
    gf::GfMenuObjFieldIcon::OpenParam param;
    param.m_offset.m_offset = mm::Vec3(0.0f, 0.0f, 0.0f);
    param.m_offset.m_bone = nullptr;
    param.m_icon = icon;
    param.m_pos.x = m_pos->x;
    param.m_pos.y = m_pos->y;
    param.m_pos.z = m_pos->z;
    unsigned char* fp = gf::GfDataBdat::getFP(gf::BDAT_FLD_wildcardData);
    gf::GfMenuBdat::getMenuOffset((unsigned short)Bdat::getValCheck(fp, 1, 0x2a, 2), param.m_offset);
    gf::GfMenuObjFieldIcon::open(m_menuIcon, param);
}

void GmkPrecious::updateMenuIcon() {
    if (m_gob == reinterpret_cast<gf::GF_OBJ_HANDLE*>(-1) || m_menuIcon == nullptr) {
        return;
    }
    gf::GfObjAcc acc(m_gob);
    bool render = false;
    if (gf::GfObj* obj = acc.getObj()) {
        if (gf::GfComModel* model = obj->getComponent<gf::GfComModel>(gf::GFCOM_SLOT_MODEL)) {
            render = model->isRender();
        }
    }
    gf::GfMenuObjFieldIcon::disp(m_menuIcon, render);
}

void GmkPrecious::onGobEvent(gf::IGfObjListener::OBJEVT evt, gf::GF_OBJ_HANDLE* handle) {
    AGmkBase::onGobEvent(evt, handle);
    if (evt == gf::IGfObjListener::OBJEVT(3)) {
        disposeGobInst(false);
    }
}

bool GmkPrecious::isObtained() const { return gf::GfGameFlag::getLocal(1, m_createInfo.m_bdatId + 47087) != 0; }

unsigned int GmkPrecious::getGameFlagId(unsigned int bdatId) { return bdatId + 47087; }

void GmkSalvageList::disposeGmk() {
    m_gmkSet.dispose();
    TGmkList::disposeGmk();
}

void GmkSalvageList::createGmk(void* data) {
    TGmkList::createGmk(data);
    m_gmkSet.create(static_cast<const GmkSet*>(getCreateInfo().m_param)->m_createInfo);
}

void GmkTbox::disposeGobInst(bool fade) {
    gf::GF_OBJ_HANDLE* gob = m_gob;
    if (gob != reinterpret_cast<gf::GF_OBJ_HANDLE*>(-1)) {
        if (fade) {
            gf::GfObjAcc acc(gob);
            if (acc.getObj() != nullptr && !acc.isDestroy() && !acc.testFlag(0x11)) {
                gf::SCOM_DESTROY_GAME_OBJ::create(gob, 1.0f, 0);
            }
        } else {
            gf::GfObjAcc acc(gob);
            if (acc.m_obj != nullptr) {
                acc.setUserData(gf::GfObjUserData(0), 0);
            }
            gf::GfObjUtil::destroy(m_gob);
            m_gob = reinterpret_cast<gf::GF_OBJ_HANDLE*>(-1);
        }
    }
}

bool GmkRoutedEnemy::PopXformFinder::isYSnap() const { return false; }

bool GmkEnemyList::BdatInfo::create() {
    unsigned char* fp = gf::GfDataBdat::getFP(gf::BDAT_FLD_maplist);
    if (fp == nullptr) {
        m_row = -1;
        return false;
    }
    int mapId = gf::GfGameManager::getMapID();
    m_row = mapId;
    if (mapId < Bdat::getIdTop(fp) || Bdat::getIdTop(fp) + Bdat::getIdCount(fp) <= m_row) {
        m_row = -1;
        return false;
    }
    m_dispR = static_cast<unsigned char>(Bdat::getValCheck(fp, "ene_disp_r", m_row, 1));
    m_dispH = static_cast<unsigned char>(Bdat::getValCheck(fp, "ene_disp_h", m_row, 1));
    m_releaseR = static_cast<unsigned char>(Bdat::getValCheck(fp, "ene_release_r", m_row, 1));
    m_releaseH = static_cast<unsigned char>(Bdat::getValCheck(fp, "ene_release_h", m_row, 1));
    m_repopTime = static_cast<unsigned char>(Bdat::getValCheck(fp, "e_repoptime", m_row, 1));
    return true;
}

void GmkCtrlVolSe::update(float) {
    if ((m_info.m_pack == nullptr || m_info.m_seId == 0) ||
        m_seHandle == fw::SoundManager::kNoHandle || m_isPaused) {
        return;
    }
    if (gf::GfGameManager::getControlMoverForGimmick() == reinterpret_cast<gf::GF_OBJ_HANDLE*>(-1)) {
        return;
    }
    if (m_info.m_gob != -1) {
        gf::GfObjAcc acc(reinterpret_cast<gf::GF_OBJ_HANDLE*>(m_info.m_gob));
        if (acc.isValidTransform()) {
            m_curPos.setV(acc.getWorldTransformNoSync().position);
        }
    }
    mm::Vec3 diff = m_curPos - getPlayerPos();
    m_dist = ::sqrtf(diff.dot(diff));
    float vol = 1.0f;
    if (m_info.m_minDist > 0.0f) {
        if (m_info.m_minDist <= m_dist) {
            vol = m_info.m_volume * 0.01f;
        } else if (m_dist <= m_info.m_maxDist) {
            vol = m_info.m_nearVolume * 0.01f;
        } else {
            float t = 0.0f;
            if (m_info.m_maxDist < m_info.m_minDist) {
                t = (m_info.m_minDist - m_dist) / (m_info.m_minDist - m_info.m_maxDist);
            }
            float rate = (m_info.m_nearVolume - m_info.m_volume) * 0.01f;
            if (rate < 0.0f) {
                rate = 0.0f;
            } else if (rate > 1.0f) {
                rate = 1.0f;
            }
            vol = m_info.m_volume * 0.01f + t * rate;
        }
        if (gf::GfGameManager::isRoom()) {
            vol *= m_info.m_roomVolume * 0.01f;
        }
    }
    mm::mtl::PtrSingleton<fw::SoundManager>::sys()->setVolume(m_seHandle, vol, 0.0f);
}

void GmkDmgPhantom::createGmkPhantom(fw::ColiUserData* userData) const {
    const GmkSet* set = getSet();
    if (set != nullptr && set->m_createInfo.m_flag) {
        return;
    }
    m_phantom.dispose();
    GmkPhantomSimple::CreateInfo info;
    info.validateByAGmkBase(*this);
    m_phantom.create(info);
    m_phantom.m_coliObject->setUserData(userData);
}

void GmkMobInsts::updatePopDepopCond(const UpdateInfo& info) {
    if (m_bdatInfo.isPopCommonCondMatched(*m_createInfo.m_gmk)) {
        m_flags |= 1;
    } else {
        m_flags &= ~1ul;
    }
    if (m_bdatInfo.isPopDistCondMatched(*info.m_pos)) {
        m_flags |= 2;
    } else {
        m_flags &= ~2ul;
    }
    if (m_bdatInfo.m_invisible.isMatch(*info.m_pos)) {
        m_flags |= 4;
    } else {
        m_flags &= ~4ul;
    }
}

bool GmkBlade::BdatInfo::isDepopCondMatched(const mm::Vec3& pos) const {
    if (!isPopCommonCondMatched()) {
        return true;
    }
    return isOutsideInvisibleDist(pos, this);
}

}  // namespace gmk
