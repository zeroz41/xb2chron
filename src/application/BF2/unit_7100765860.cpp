// The pt (party) script plugin: its entries, its table and pluginPartyRegist. The entries are static and nothing
// names them: they keep placeholder fn_ names (their Switch 1 addresses).
// Switch 2: the unit starts with the mplus_ai plugin (fifteen entries, its table and fn_7100765ED0 registering it),
// which Switch 1 lacks: the wave-battle twin of btl_ai, answered by GfGameWaveBattle and unit_7100568D60.
#include "gf/FileStaticVec3.h"   // Switch 2: this unit constructs its two constants
#include "vm/yvm2.h"
#include "plugin/PluginRegist.h"
#include "classes/gf/GfBdatChrDr.h"
#include "classes/gf/GfGameManager.h"
#include "classes/gf/GfGameMercenaries.h"
#include "classes/gf/GfGameParty.h"
#include "classes/gf/SCOM_CURRENT_BLADE.h"
#include "classes/gf/SCOM_PARTY_ADD.h"
#include "classes/gf/SCOM_SOLO_REX.h"
#include "gf/GfDataBlade.h"
#include "gf/GfDataDriver.h"
#include "gf/GfDataHana.h"
#include "gf/GfDataMercenaries.h"
#include "gf/GfDataUtil.h"
#include "gf/GfGameUtil.h"
#include "gf/GfPlayFactory.h"
#include "classes/gf/unit_710054C580.h"
#include "classes/gf/unit_710053DA00.h"
#include "unit_7100568D60.h"
#include "ml/MTRand.h"
#include "classes/gf/GfDataBdat.h"
#include "plugin/Bdat.h"
#include <cstring>


// The plugins' return-value setters (as in ScriptCamMotion_7100752330.cpp). Inferred: the names are not the
// original's.
static inline void vmRetIntSet(VMThread* pThread, int value) {
    VMData ret;
    ret.type = VMDATA_INT;
    ret.v.i = value;
    vmRetValSet(pThread, &ret);
}

static inline void vmRetFixedSet(VMThread* pThread, float value) {
    VMData ret;
    ret.type = VMDATA_FIXED;
    ret.v.f = value;
    vmRetValSet(pThread, &ret);
}

static inline void vmRetBoolSet(VMThread* pThread, bool value) {
    VMData ret;
    ret.type = value ? VMDATA_TRUE : VMDATA_FALSE;
    vmRetValSet(pThread, &ret);
}

// mplus_ai.aiSize
static int fn_7100765860(VMThread* pThread) {
    int id = vmArgIntGet(1, vmArgPtrGet(pThread, 1));
    vmRetIntSet(pThread, mm::mtl::PtrSingleton<gf::GfGameWaveBattle>::sys()->fn_710054D600()->fn_710053E780(id));
    return 1;
}

// mplus_ai.isValidId
static int fn_71007658E0(VMThread* pThread) {
    vmRetBoolSet(pThread, fn_7100568DF0(vmArgIntGet(1, vmArgPtrGet(pThread, 1))));
    return 1;
}

// mplus_ai.getEnemyAttackType
static int fn_7100765940(VMThread* pThread) {
    vmRetIntSet(pThread, fn_710056AB00(vmArgIntGet(1, vmArgPtrGet(pThread, 1))));
    return 1;
}

// mplus_ai.havePlayersWithLowHitPoint
static int fn_71007659A0(VMThread* pThread) {
    vmRetBoolSet(pThread, fn_710056AB80(vmArgFixedGet(1, vmArgPtrGet(pThread, 1))));
    return 1;
}

// mplus_ai.isFeverTime
static int fn_7100765A00(VMThread* pThread) {
    vmRetBoolSet(pThread, fn_710056AC90());
    return 1;
}

// mplus_ai.isTankUsingRoleArts
static int fn_7100765A50(VMThread* pThread) {
    vmRetBoolSet(pThread, fn_710056ACC0());
    return 1;
}

// mplus_ai.getHpRateById
static int fn_7100765AA0(VMThread* pThread) {
    vmRetFixedSet(pThread, fn_7100569450(fn_7100568DA0(vmArgIntGet(1, vmArgPtrGet(pThread, 1)))));
    return 1;
}

// mplus_ai.getLevelById
static int fn_7100765B00(VMThread* pThread) {
    vmRetIntSet(pThread, fn_71005694E0(fn_7100568DA0(vmArgIntGet(1, vmArgPtrGet(pThread, 1)))));
    return 1;
}

// mplus_ai.getUsingArtsEnemyNum
static int fn_7100765B60(VMThread* pThread) {
    vmRetIntSet(pThread, fn_7100569780());
    return 1;
}

// mplus_ai.getBattleEnemyNum
static int fn_7100765BB0(VMThread* pThread) {
    vmRetIntSet(pThread, fn_7100568F40());
    return 1;
}

// mplus_ai.isAngryById
static int fn_7100765C00(VMThread* pThread) {
    vmRetBoolSet(pThread, fn_71005695F0(fn_7100568DA0(vmArgIntGet(1, vmArgPtrGet(pThread, 1)))));
    return 1;
}

// mplus_ai.rand
static int fn_7100765C70(VMThread* pThread) {
    int rate = vmArgIntGet(1, vmArgPtrGet(pThread, 1));
    vmRetBoolSet(pThread, rate >= ml::mtRand(100));
    return 1;
}

// mplus_ai.rand2
static int fn_7100765CE0(VMThread* pThread) {
    int max = vmArgIntGet(1, vmArgPtrGet(pThread, 1));
    vmRetIntSet(pThread, (int)ml::mtRand() % max);
    return 1;
}

// mplus_ai.getElemComboStage
static int fn_7100765D50(VMThread* pThread) {
    int id = vmArgIntGet(1, vmArgPtrGet(pThread, 1));
    unsigned char* bdat = gf::GfDataBdat::getFP(gf::BDAT_BTL_ElementalCombo);
    int top = Bdat::getIdTop(bdat);
    int count = Bdat::getIdCount(bdat);
    int value = -1;
    if (top <= id && id < top + count) {
        value = (unsigned char)Bdat::getValCheck(bdat, "ComboStage", id, 1);
    }
    vmRetIntSet(pThread, value);
    return 1;
}

// mplus_ai.getElemComboAtr
static int fn_7100765E10(VMThread* pThread) {
    int id = vmArgIntGet(1, vmArgPtrGet(pThread, 1));
    unsigned char* bdat = gf::GfDataBdat::getFP(gf::BDAT_BTL_ElementalCombo);
    int top = Bdat::getIdTop(bdat);
    int count = Bdat::getIdCount(bdat);
    int value = -1;
    if (top <= id && id < top + count) {
        value = (unsigned char)Bdat::getValCheck(bdat, "Atr", id, 1);
    }
    vmRetIntSet(pThread, value);
    return 1;
}

// the table is lbl_7100E8BC40, a global like btl_ai (reached through the GOT); its name is inferred from btl_ai's
VMPluginFunc mplus_ai[] = {
    {"aiSize", fn_7100765860},
    {"isValidId", fn_71007658E0},
    {"getEnemyAttackType", fn_7100765940},
    {"havePlayersWithLowHitPoint", fn_71007659A0},
    {"isFeverTime", fn_7100765A00},
    {"isTankUsingRoleArts", fn_7100765A50},
    {"getHpRateById", fn_7100765AA0},
    {"getLevelById", fn_7100765B00},
    {"getUsingArtsEnemyNum", fn_7100765B60},
    {"getBattleEnemyNum", fn_7100765BB0},
    {"isAngryById", fn_7100765C00},
    {"rand", fn_7100765C70},
    {"rand2", fn_7100765CE0},
    {"getElemComboStage", fn_7100765D50},
    {"getElemComboAtr", fn_7100765E10},
    {nullptr, nullptr},
};

// Switch 2: registers mplus_ai; pluginRegist calls it right after pluginGmkRegist. Unnamed, it keeps its placeholder.
void fn_7100765ED0() {
    vmPluginRegist("mplus_ai", mplus_ai);
}

// pt.setBladeEnable
static int fn_7100669814(VMThread* pThread) {
    unsigned int blade = vmArgIntGet(1, vmArgPtrGet(pThread, 1));
    unsigned int driver = 0;
    if (!vmArgOmitChk(pThread, 2)) {
        driver = vmArgIntGet(2, vmArgPtrGet(pThread, 2));
    }
    if (driver == 11) {
        driver = 1;
    }
    int slot = -1;
    if (!gf::GfGameManager::isClearGame() && gf::GfDataBlade::isRegularBlade(blade)) {
        bool regular = gf::GfDataBlade::isRegularBlade(gf::GfDataDriver::getBlade(driver, 0));
        if (blade == 1003) {
            slot = 4;
        } else {
            slot = regular ? -1 : 0;
        }
    }
    unsigned int creator = gf::GfDataBlade::getCreator(blade);
    if ((gf::GfDataBlade::isRareBlade(blade) && !gf::GfDataBlade::isDummyBlade(blade) && creator != 0 &&
         gf::GfDataDriver::isActivateUnuse(creator) && !gf::GfDataBlade::isEnableEngageRex(blade) &&
         !(blade == 1042 && creator == 8 && gf::GfDataUtil::getScenarioFlag() == 1021)) ||
        (gf::GfDataHana::isValid(blade) &&
         (gf::GfDataBlade::isActivateMercenaryTeam(1005) || gf::GfDataBlade::isActivateMercenaryTeam(1006) ||
          gf::GfDataBlade::isActivateMercenaryTeam(1007)))) {
        gf::SCOM_PARTY_ADD::removeBlade(blade, true, true);
    } else {
        gf::SCOM_PARTY_ADD::addBlade(blade, driver, slot);
    }
    return 0;
}

// pt.setBladeDisable
static int fn_7100669984(VMThread* pThread) {
    unsigned int blade = vmArgIntGet(1, vmArgPtrGet(pThread, 1));
    // an omitted second argument counts as true
    if (vmArgOmitChk(pThread, 2) || vmArgBoolGet(2, vmArgPtrGet(pThread, 2))) {
        gf::SCOM_PARTY_ADD::removeBlade(blade, true, true);
    } else {
        gf::SCOM_PARTY_ADD::removeBlade(blade, false, true);
    }
    return 0;
}

// pt.setDriverEnable
static int fn_7100669A08(VMThread* pThread) {
    unsigned int driver = vmArgIntGet(1, vmArgPtrGet(pThread, 1));
    int enable = 1;
    if (!vmArgOmitChk(pThread, 2)) {
        enable = vmArgBoolGet(2, vmArgPtrGet(pThread, 2));
    }
    if (driver == 2) {
        if (gf::GfDataBlade::isActivateMercenaryTeam(1011)) {
            gf::GfGameUtil::execEquipMercenariesBlade(0, 1011, false);
        }
        if (gf::GfDataBlade::getSetDriver(1011) == 1) {
            gf::GfDataDriver::unsetBlade(1011);
        }
        if (gf::GfDataDriver::isActivateUnuse(2)) {
            gf::GfDataDriver::setActivateReserver(2, -1, static_cast<gf::PTPOS>(0));
        }
        if (!gf::GfDataBlade::isActivateUnuse(1011)) {
            gf::GfGameUtil::equipDriverBladeForce(2);
            gf::GfDataBlade::getSetDriver(1011);
            gf::GfDataBlade::setActivateUnuse(1011);
        }
    }
    if (!enable) {
        int num = gf::GfDataDriver::getMaxSetBladeNum(driver);
        for (int i = 0; i < num; i++) {
            unsigned int blade = gf::GfDataDriver::getBlade(driver, i);
            if (blade != 0) {
                gf::SCOM_PARTY_ADD::removeBlade(blade, false, true);
            }
        }
    } else {
        if (!gf::GfDataDriver::isExistBlade(driver)) {
            unsigned int blade = gf::GfBdatChrDr::sys()->getChrDrDefBlade1(driver);
            if (blade != 0) {
                gf::SCOM_PARTY_ADD::addBlade(blade, driver, -1);
            }
        }
    }
    if (driver == 4) {
        unsigned int blade = gf::GfDataHana::getMercenary();
        if (blade != 0) {
            unsigned int team = gf::GfDataMercenaries::getTeamID(blade);
            gf::GfGameMercenaries::cancelMission(gf::GfDataMercenaries::getTeamMission(team));
            gf::GfGameMercenaries::clearTeamMember(team);
        }
    }
    gf::SCOM_PARTY_ADD::addDriver(driver, -1);
    gf::SCOM_PARTY_ADD::setToraBladeFollow();
    return 0;
}

// pt.setDriverDisable
static int fn_7100669BA4(VMThread* pThread) {
    unsigned int driver = vmArgIntGet(1, vmArgPtrGet(pThread, 1));
    // an omitted second argument counts as true
    if (vmArgOmitChk(pThread, 2) || vmArgBoolGet(2, vmArgPtrGet(pThread, 2))) {
        gf::SCOM_PARTY_ADD::removeDriver(driver, true);
    } else {
        gf::SCOM_PARTY_ADD::removeDriver(driver, false);
    }
    return 0;
}

// pt.setDriverAway
static int fn_7100669C20(VMThread* pThread) {
    unsigned int driver = vmArgIntGet(1, vmArgPtrGet(pThread, 1));
    bool mask = vmArgBoolGet(2, vmArgPtrGet(pThread, 2));
    gf::GfDataDriver::setScenarioMask(driver, mask);
    return 0;
}

// pt.startBattle
static int fn_7100669C80(VMThread* pThread) {
    bool flag = true;
    if (!vmArgOmitChk(pThread, 1)) {
        flag = vmArgBoolGet(1, vmArgPtrGet(pThread, 1));
    }
    gf::GfPlayFactory::createBattleStart(flag);
    return 0;
}

// pt.setBladeCreator
static int fn_7100669CD8(VMThread* pThread) {
    unsigned int blade = vmArgIntGet(1, vmArgPtrGet(pThread, 1));
    unsigned int creator = vmArgIntGet(2, vmArgPtrGet(pThread, 2));
    gf::GfDataBlade::setCreator(blade, creator);
    return 0;
}

// pt.setCurrentBlade
static int fn_7100669D34(VMThread* pThread) {
    unsigned int blade = vmArgIntGet(1, vmArgPtrGet(pThread, 1));
    // Pyra and Mythra (1001, 1002) stay as they are once the game is cleared
    if (gf::GfGameManager::isClearGame() && blade >= 1001 && blade <= 1003 &&
        (gf::GfDataBlade::isActivateMercenaryTeam(1001) || gf::GfDataBlade::isActivateMercenaryTeam(1002))) {
        return 0;
    }
    gf::SCOM_CURRENT_BLADE::create(blade);
    return 0;
}

// pt.setHomuraHikari
static int fn_7100669D9C(VMThread* pThread) {
    bool homura = vmArgBoolGet(1, vmArgPtrGet(pThread, 1));
    gf::GfGameUtil::changeHikariCurrent(!homura);
    return 0;
}

// pt.setMaxGauge
static int fn_7100669DD0(VMThread* pThread) {
    gf::GfGameUtil::setMaxPartyGauge();
    return 0;
}

// pt.setSoloRex
static int fn_7100669DE8(VMThread* pThread) {
    bool solo = vmArgBoolGet(1, vmArgPtrGet(pThread, 1));
    gf::SCOM_SOLO_REX::create(solo);
    return 0;
}

// pt.setPartyChange10010
static int fn_7100669E1C(VMThread* pThread) {
    gf::GfGameUtil::setPartyChange10010();
    return 0;
}

// pt.setPartyChange10020
static int fn_7100669E34(VMThread* pThread) {
    gf::GfGameUtil::setPartyChange10020();
    return 0;
}

// pt.changeKubira
static int fn_7100669E4C(VMThread* pThread) {
    gf::GfGameUtil::changeKubira();
    return 0;
}

// pt.setBladeLeader
static int fn_7100669E64(VMThread* pThread) {
    unsigned int blade = vmArgIntGet(1, vmArgPtrGet(pThread, 1));
    if (gf::GfDataBlade::isActivateUnuse(blade)) {
        unsigned int driver = gf::GfGameParty::getDriverBdatId(0, static_cast<gf::PTPOS>(0));
        gf::GfDataBlade::setCreator(blade, driver);
        gf::GfDataBlade::setEnableEngageRex(blade, false);
        gf::SCOM_PARTY_ADD::addBlade(blade, driver, -1);
    }
    return 0;
}

// pt.setIraParty
static int fn_7100669ED8(VMThread* pThread) {
    int id = vmArgIntGet(1, vmArgPtrGet(pThread, 1));
    gf::SCOM_PARTY_ADD::setIraParty(id);
    return 0;
}

static VMPluginFunc s_ptPlugin[] = {
    {"setBladeEnable", fn_7100669814},
    {"setBladeDisable", fn_7100669984},
    {"setDriverEnable", fn_7100669A08},
    {"setDriverDisable", fn_7100669BA4},
    {"setDriverAway", fn_7100669C20},
    {"startBattle", fn_7100669C80},
    {"setBladeCreator", fn_7100669CD8},
    {"setCurrentBlade", fn_7100669D34},
    {"setHomuraHikari", fn_7100669D9C},
    {"setMaxGauge", fn_7100669DD0},
    {"setSoloRex", fn_7100669DE8},
    {"setPartyChange10010", fn_7100669E1C},
    {"setPartyChange10020", fn_7100669E34},
    {"changeKubira", fn_7100669E4C},
    {"setBladeLeader", fn_7100669E64},
    {"setIraParty", fn_7100669ED8},
    {nullptr, nullptr},
};

void pluginPartyRegist() {
    vmPluginRegist("pt", s_ptPlugin);
}
