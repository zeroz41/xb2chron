#include "classes/gf/GfSound.h"
#include "classes/gf/GfWeapon.h"
#include "classes/gf/GfArenaBattle.h"
#include "classes/gf/GfArenaJingle.h"
#include "classes/gf/GfArenaParty.h"
#include "gf/GfItemUtil.h"
#include "classes/gf/GfBdatChrBl.h"
#include "classes/gf/GfEvent.h"
#include "gf/GfDataBlade.h"
#include "classes/gf/GfGameArena.h"
#include "gf/GfArenaUtil.h"
#include "classes/gf/GfMenuObjBtlchTelop.h"
#include "btl/Utility.h"
#include "classes/gf/GfBdatBtl.h"
#include "classes/gf/GfGameParty.h"
#include "gf/GfDataParty.h"
#include "classes/gf/GfGameCond.h"
#include "classes/gf/GfPlayComStartTutorial.h"
#include "classes/gmk/GmkBattleChallenge.h"
#include "classes/gf/GfMenuObjBtlTime.h"
#include "classes/gf/GfAppendWire.h"
#include "classes/anm/Skeleton.h"
#include "classes/fw/ModelObject.h"
#include "classes/gf/GfComModel.h"
#include "classes/gmk/AGmkBase.h"
#include "fw/Transform.h"
#include "fw/UpdateInfo.h"
#include "gf/GfDataDriver.h"
#include "gf/GfObjAcc.h"
#include "gf/GfObjUtil.h"
#include "classes/gf/DataParamAcc.h"
#include "gf/GfUtil.h"
#include "ml/ScnObjAccResNode.h"
#include <string.h>
#include "gf/GfGameUtilDiff.h"
#include "gf/GfGameUtil.h"
#include "gf/GfKizunaringBlade.h"
#include "gf/GfPlayFactory.h"
#include "gf/MapJumpForBattleStart.h"
#include "classes/gf/SCOM_FADE.h"
#include "classes/gf/GfBdatChrDr.h"
#include "classes/gf/GfReqManager.h"
#include "gf/GfReqCommand.h"
#include "gf/SDataBlade.h"
#include "gf/FileStaticVec3.h"   // Switch 2: these units construct its two constants

namespace gf {

GfArenaParty::GfArenaParty(GfGameArena* owner) : m_owner(owner) {}

GfArenaParty::~GfArenaParty() {}

void GfArenaParty::addFieldBlade() {
    GfBdatChrBl* bdat = GfBdatChrBl::get();
    unsigned int start = bdat->getChrBlStart();
    unsigned int end = bdat->getChrBlEnd();
    for (unsigned int blade = start; blade < end; blade++) {
        if (bdat->isChrBlFlagOnlyChBtl(blade) && GfGameUtil::isEnableGameBlade(blade) && GfDataBlade::isActivateUnuse(blade)) {
            GfDataBlade::setActivateReserver(blade);
            GfKizunaringBlade::refreshAchievementCount(blade);
        }
    }
}

void GfArenaParty::removeFieldBlade() {
    GfBdatChrBl* bdat = GfBdatChrBl::get();
    unsigned int start = bdat->getChrBlStart();
    unsigned int end = bdat->getChrBlEnd();
    for (unsigned int blade = start; blade < end; blade++) {
        if (bdat->isChrBlFlagOnlyChBtl(blade) && GfGameUtil::isEnableGameBlade(blade) && !GfDataBlade::isActivateUnuse(blade) &&
            !((blade == 0x452 || blade == 0x453) && GfGameManager::isEnableInGameSF()) &&
            !(blade == 0x457 && GfGameManager::isEnableInGameElma())) {
            GfDataDriver::unsetBlade(blade);
            GfDataBlade::setActivateUnuse(blade);
        }
    }
    GfGameUtil::execPartyBladeFollow(false, true);
}

bool GfArenaParty::changePartyForStartBattle(const ArenaBattleStart& key) {
    GfBdatBtl* bdat = GfBdatBtl::get();
    SCOM_FADE::create(0, 0xf, mm::Col4::black);
    while (!GfGameManager::isFadeout()) {
        m_owner->sleep(0);
    }
    GfGameParty::getCurrentPartyInfo(m_party);
    if (bdat->getBTL_ChBtlDriver(key.m_id, 0) == 12 || bdat->getBTL_ChBtlDriver(key.m_id, 1) == 12 ||
        bdat->getBTL_ChBtlDriver(key.m_id, 2) == 12) {
        RQ_SETUP_PARTY party;
        party.m_drivers[0].m_driver = 12;
        party.m_drivers[0].m_blades[0] = GfBdatChrDr::get()->getChrDrDefBlade1(12);
        party.m_drivers[0].m_activeIndex = 0;
        SDataBlade* blade = GfDataBlade::getSDataBlade(0x456);
        blade->m_equipWeapon = GfBdatChrBl::get()->getChrBlDefWeapon(0x456);
        unsigned int level = GfBdatBtl::get()->getBTL_ChBtlMaxLevel(key.m_id);
        if (level != 0) {
            GfDataDriver::setLevel(12, level);
        }
        GfReqCommand::reqChangeParty(party);
        while (GfReqManager::isExistCommand(nullptr)) {
            m_owner->sleep(0);
        }
        mm::mtl::FixedVector<unsigned int, 32> blades;
        m_party.getAllBlade(blades);
        for (unsigned int id : blades) {
            GfDataBlade::setUnselect(id, true);
        }
    }
    return true;
}

void GfArenaParty::setupLevelForBattleEnd() {
    mm::mtl::FixedVector<unsigned int, 32> blades;
    m_party.getAllBlade(blades);
    for (unsigned int blade : blades) {
        GfDataBlade::setUnselect(blade, false);
    }
    for (const ArenaChanged::Entry38& entry : m_lists.m_list38) {
        GfDataDriver::setLevel(entry.m_driver, entry.m_level);
    }
    GfGameParty::setupRequestData(m_party);
    m_lists.m_list38.clear();
    m_lists.m_listE0.clear();
    m_owner->m_record.m_lists = m_lists;
}

bool GfArenaParty::checkDriver(const ArenaBattleStart& key) {
    if (key.m_id == 0) {
        return false;
    }
    GfBdatBtl* bdat = GfBdatBtl::get();
    if (bdat->getBTL_ChBtlType(key.m_id) == 3) {
        return true;
    }
    for (unsigned int slot = 0; slot < 3; slot++) {
        unsigned int driver = bdat->getBTL_ChBtlDriver(key.m_id, slot);
        if (!(driver == 0 || driver == 7 || driver == 9) && !GfDataParty::isExistDriver(driver)) {
            return false;
        }
    }
    return true;
}

bool GfArenaParty::setupParty(const ArenaBattleStart& key) {
    if (key.m_id == 0) {
        return false;
    }
    if (!key.m_flag8) {
        unsigned int cond = GfBdatBtl::get()->getBTL_ChBtlCondition(key.m_id);
        if (cond != 0 && !GfGameCond::isGameCond(cond)) {
            return false;
        }
    }
    // the code tests the id again after the condition (it reloads it)
    if (key.m_id == 0) {
        return false;
    }
    GfBdatBtl* bdat = GfBdatBtl::get();
    if (bdat->getBTL_ChBtlType(key.m_id) != 3) {
        unsigned int num = bdat->getBTL_ChBtlJoinNumber(key.m_id);
        if (num != 0 && GfGameParty::getDriverNum() > num) {
            return false;
        }
    }
    if (!checkDriver(key)) {
        return false;
    }
    changePartyForStartBattle(key);
    setupLevelForBattleStart(key);
    setupWeaponParamForBattleStart(key);
    return true;
}

unsigned int GfArenaParty::getWeaponDamage(const ArenaBattleStart& key, GF_OBJ_HANDLE* handle) const {
    DataParamAcc acc(handle);
    return GfArenaUtil::getWeaponDamage(key, acc.getBlade(-1, false));
}

}
