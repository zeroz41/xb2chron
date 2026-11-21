// Script VM plugins btl_ai, deb, evt, evt_bgm and evt_cam (their tables, entries and Regist functions). The entries are static and nothing names
// them: they keep placeholder fn_ names.
#include "classes/event/UIManager.h"
#include "vm/yvm2.h"
#include "btl/Utility.h"
#include "classes/ai/AiManager.h"
#include "classes/gf/GfGameParty.h"
#include "ml/MTRand.h"
#include "classes/gf/GfDataBdat.h"
#include "plugin/Bdat.h"
#include "classes/event/Manager.h"
#include "classes/event/FrameManager.h"
#include "classes/mm/mtl/Singleton.h"
#include "classes/event/Param.h"
#include "classes/event/TodoManager.h"
#include "classes/event/BgmManager.h"
#include "classes/event/ScriptCamCut.h"
#include "classes/event/ScriptCamFollowPos.h"
#include "classes/event/ScriptCamFollowTar.h"
#include "classes/event/ScriptCamFov.h"
#include "classes/event/ScriptCamMotion.h"
#include "classes/event/ScriptCamMoveFov.h"
#include "classes/event/ScriptCamMovePos.h"
#include "classes/event/ScriptCamMoveRotZ.h"
#include "classes/event/ScriptCamMoveTar.h"
#include "classes/event/ScriptCamNearfar.h"
#include "classes/event/ScriptCamPos.h"
#include "classes/event/ScriptCamRotZ.h"
#include "classes/event/ScriptCamTar.h"
#include "classes/event/DataManager.h"
#include "classes/event/PosAxis.h"
#include "classes/event/SeamlessManager.h"
#include "classes/event/ScriptCharaAction.h"
#include "classes/event/ScriptCharaFacial.h"
#include "classes/event/ScriptCharaFade.h"
#include "classes/event/ScriptCharaHead.h"
#include "classes/event/ScriptCharaLinerPos.h"
#include "classes/event/ScriptCharaLinerRot.h"
#include "classes/event/ScriptCharaMotion.h"
#include "classes/event/ScriptCharaMotionABC.h"
#include "classes/event/ScriptCharaMount.h"
#include "classes/event/ScriptCharaSetIdle.h"
#include "classes/event/ScriptCharaTalk.h"
#include "classes/event/ScriptCharaTgt.h"
#include "classes/event/ScriptCharaTurnRot.h"
#include "classes/event/ScriptCharaWalkPos.h"
#include "classes/event/ScriptCharaWink.h"
#include "classes/event/ObjectManager.h"
#include "classes/event/ObjectChara.h"
#include "classes/event/CharaObj.h"
#include "gf/GfDataBlade.h"
#include "classes/event/ScriptUtil.h"
#include "classes/event/ObjectList.h"
#include "mm/Vec3.h"
#include "classes/event/SkipManager.h"
#include "classes/event/ScriptEffectAnim.h"
#include "classes/event/ScriptEffectCast.h"
#include "classes/event/ScriptEffectColor.h"
#include "classes/event/ScriptEffectKill.h"
#include "classes/event/ScriptEffectMount.h"
#include "classes/event/ScriptEffectMove.h"
#include "classes/event/ScriptEffectPlay.h"
#include "classes/event/ScriptEffectScale.h"
#include "classes/event/ScriptEffectTurn.h"
#include "classes/event/AttachActorBase.h"
#include "classes/event/EnvManager.h"
#ifdef XC2_SW2
#include "gf/FileStaticVec3.h"   // Switch 2: these units construct its two constants
#endif

// The plugins' return-value setters. Inferred: the names are not the original's (the original may have spelled
// these out in every function).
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

// btl_ai.aiSize
static int fn_71006576E0(VMThread* pThread) {
    int id = vmArgIntGet(1, vmArgPtrGet(pThread, 1));
    vmRetIntSet(pThread, ai::AiManager::getPtr()->getNumFromId(id));
    return 1;
}

// btl_ai.getTargetPlayerId
static int fn_71006577E0(VMThread* pThread) {
    vmRetIntSet(pThread, btl::Utility::AI_GetTargetedCharacterID(btl::Utility::GetLeader()));
    return 1;
}

// btl_ai.getBattleEnemyNum
static int fn_7100657828(VMThread* pThread) {
    vmRetIntSet(pThread, btl::Utility::AI_GetEnemyNum());
    return 1;
}

// btl_ai.getBattlePcNum
static int fn_710065786C(VMThread* pThread) {
    vmRetIntSet(pThread, btl::Utility::AI_GetPlayerNum());
    return 1;
}

// btl_ai.getTargetPlayerNum
static int fn_71006578B0(VMThread* pThread) {
    vmRetIntSet(pThread, btl::Utility::AI_GetAimCharacterNum(btl::Utility::GetLeader()));
    return 1;
}

// btl_ai.getIdByStamp
static int fn_71006578F8(VMThread* pThread) {
    vmRetIntSet(pThread, btl::Utility::AI_GetStampCharacterID(vmArgIntGet(1, vmArgPtrGet(pThread, 1))));
    return 1;
}

// btl_ai.getHpRateById
static int fn_7100657950(VMThread* pThread) {
    vmRetFixedSet(pThread, btl::Utility::AI_GetHpPercent(btl::Utility::AI_GetCharacterHandle(vmArgIntGet(1, vmArgPtrGet(pThread, 1)))));
    return 1;
}

// btl_ai.getLevelById
static int fn_71006579AC(VMThread* pThread) {
    vmRetIntSet(pThread, btl::Utility::AI_GetLevel(btl::Utility::AI_GetCharacterHandle(vmArgIntGet(1, vmArgPtrGet(pThread, 1)))));
    return 1;
}

// btl_ai.getElemById
static int fn_7100657A08(VMThread* pThread) {
    vmRetIntSet(pThread, btl::Utility::AI_GetAttribute(btl::Utility::AI_GetCharacterHandle(vmArgIntGet(1, vmArgPtrGet(pThread, 1)))));
    return 1;
}

// btl_ai.getVoiceCode
static int fn_7100657A64(VMThread* pThread) {
    vmRetIntSet(pThread, btl::Utility::AI_GetVoiceCode(btl::Utility::AI_GetCharacterHandle(vmArgIntGet(1, vmArgPtrGet(pThread, 1)))));
    return 1;
}

// btl_ai.getUsingArtsEnemyNum
static int fn_7100657AC0(VMThread* pThread) {
    vmRetIntSet(pThread, btl::Utility::AI_GetArtsEnemyNum());
    return 1;
}

// btl_ai.getUsingArtsPcNum
static int fn_7100657B04(VMThread* pThread) {
    vmRetIntSet(pThread, btl::Utility::AI_GetArtsPlayerNum());
    return 1;
}

// btl_ai.getElemComboStage
static int fn_7100657B48(VMThread* pThread) {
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

// btl_ai.getElemComboAtr
static int fn_7100657BF8(VMThread* pThread) {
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

// btl_ai.getElementalEffect
static int fn_7100657CA8(VMThread* pThread) {
    vmRetIntSet(pThread, btl::Utility::GetElementalEffectID());
    return 1;
}

// btl_ai.getKillEnemyNum
static int fn_7100657CEC(VMThread* pThread) {
    vmRetIntSet(pThread, btl::Utility::AI_EnemyKillNum());
    return 1;
}

// btl_ai.getPartyGaugeNum
static int fn_7100657D30(VMThread* pThread) {
    vmRetFixedSet(pThread, btl::Utility::AI_GetPartyGaugeNum());
    return 1;
}

// btl_ai.getEnemySirenGaugeRatio
static int fn_7100657D74(VMThread* pThread) {
    vmRetFixedSet(pThread, btl::Utility::AI_GetEnemySirenSpGaugeRate());
    return 1;
}

// btl_ai.addEnemySirenGaugeRatio
static int fn_7100657DB8(VMThread* pThread) {
    btl::Utility::AI_AddEnemySirenSpGaugeRate(vmArgFixedGet(1, vmArgPtrGet(pThread, 1)));
    vmRetFixedSet(pThread, btl::Utility::AI_GetEnemySirenSpGaugeRate());
    return 1;
}

// btl_ai.getWhiteSirenLevel
static int fn_7100657E14(VMThread* pThread) {
    vmRetIntSet(pThread, btl::Utility::AI_GetSirenBuffLevel(1));
    return 1;
}

// btl_ai.getBlackSirenLevel
static int fn_7100657E5C(VMThread* pThread) {
    vmRetIntSet(pThread, btl::Utility::AI_GetSirenBuffLevel(0));
    return 1;
}

// btl_ai.getChallengeID
static int fn_7100657EA4(VMThread* pThread) {
    vmRetIntSet(pThread, btl::Utility::AI_GetChallengeID());
    return 1;
}

// btl_ai.isDeadById
static int fn_7100657EE8(VMThread* pThread) {
    vmRetBoolSet(pThread, btl::Utility::AI_CheckState(btl::Utility::AI_GetCharacterHandle(vmArgIntGet(1, vmArgPtrGet(pThread, 1))), btl::Utility::CHECK_STATE(3), 0));
    return 1;
}

// btl_ai.isAngryById
static int fn_7100657F50(VMThread* pThread) {
    vmRetBoolSet(pThread, btl::Utility::AI_IsAngry(btl::Utility::AI_GetCharacterHandle(vmArgIntGet(1, vmArgPtrGet(pThread, 1)))));
    return 1;
}

// btl_ai.isValidId
static int fn_7100657FB0(VMThread* pThread) {
    vmRetBoolSet(pThread, btl::Utility::AI_IsValidID(vmArgIntGet(1, vmArgPtrGet(pThread, 1))));
    return 1;
}

// btl_ai.isBuff
static int fn_710065800C(VMThread* pThread) {
    int id = vmArgIntGet(1, vmArgPtrGet(pThread, 1));
    int buff = vmArgIntGet(2, vmArgPtrGet(pThread, 2));
    vmRetBoolSet(pThread, btl::Utility::AI_IsBuff(btl::Utility::AI_GetCharacterHandle(id), buff));
    return 1;
}

// btl_ai.isBladeArtsMax
static int fn_710065809C(VMThread* pThread) {
    vmRetBoolSet(pThread, btl::Utility::AI_IsProcSpAttack());
    return 1;
}

// btl_ai.isPartyDriverID
static int fn_71006580E4(VMThread* pThread) {
    vmRetBoolSet(pThread, btl::Utility::AI_IsPartyMember(vmArgIntGet(1, vmArgPtrGet(pThread, 1))));
    return 1;
}

// btl_ai.isBenkeiWeather
static int fn_7100658140(VMThread* pThread) {
    vmRetBoolSet(pThread, btl::Utility::AI_IsBenkeiWeather());
    return 1;
}

// btl_ai.isKillChild
static int fn_7100658188(VMThread* pThread) {
    vmRetBoolSet(pThread, btl::Utility::AI_IsKillChild());
    return 1;
}

// btl_ai.isUseSirenSp
static int fn_71006581D0(VMThread* pThread) {
    vmRetBoolSet(pThread, btl::Utility::AI_IsUseSirenSp());
    return 1;
}

// btl_ai.isPause
static int fn_7100658218(VMThread* pThread) {
    vmRetBoolSet(pThread, btl::Utility::IsPause());
    return 1;
}

// btl_ai.buttonChallange
static int fn_7100658260(VMThread* pThread) {
    vmRetBoolSet(pThread, btl::Utility::AI_RegisterButtonChallenge(vmArgIntGet(1, vmArgPtrGet(pThread, 1)), false));
    return 1;
}

// btl_ai.getButtonChallangeResult
static int fn_71006582C0(VMThread* pThread) {
    int id = vmArgOmitChk(pThread, 1) ? 0 : vmArgIntGet(1, vmArgPtrGet(pThread, 1));
    (void)id;
    vmRetIntSet(pThread, btl::Utility::AI_GetButtonChallengeResult());
    return 1;
}

// btl_ai.canButtonChallange
static int fn_7100658328(VMThread* pThread) {
    vmRetBoolSet(pThread, btl::Utility::AI_IsEnableButtonChallenge());
    return 1;
}

// btl_ai.rand
static int fn_7100658370(VMThread* pThread) {
    int rate = vmArgIntGet(1, vmArgPtrGet(pThread, 1));
    vmRetBoolSet(pThread, rate >= ml::mtRand(100));
    return 1;
}

// btl_ai.rand2
static int fn_71006583DC(VMThread* pThread) {
    int max = vmArgIntGet(1, vmArgPtrGet(pThread, 1));
    vmRetIntSet(pThread, (int)ml::mtRand() % max);
    return 1;
}

// btl_ai.setSpAttackRecast
static int fn_7100658440(VMThread* pThread) {
    int driver = vmArgIntGet(1, vmArgPtrGet(pThread, 1));
    int level = vmArgIntGet(2, vmArgPtrGet(pThread, 2));
    bool flag = vmArgOmitChk(pThread, 3) ? false : vmArgBoolGet(3, vmArgPtrGet(pThread, 3)) != 0;
    btl::Utility::AI_SetBladeArtsRecastByLevel(gf::GfGameParty::getHandleDriver(driver, static_cast<gf::PTPOS>(0)), level,
                                               flag);
    return 0;
}

// btl_ai.setResistantAttr
static int fn_71006584EC(VMThread* pThread) {
    btl::Utility::AI_SetResistantAttr(vmArgIntGet(1, vmArgPtrGet(pThread, 1)));
    return 0;
}

// btl_ai.setKizunaStage
static int fn_7100658518(VMThread* pThread) {
    int stage = vmArgOmitChk(pThread, 1) ? 6 : vmArgIntGet(1, vmArgPtrGet(pThread, 1));
    bool flag = vmArgOmitChk(pThread, 2) ? false : vmArgBoolGet(2, vmArgPtrGet(pThread, 2)) != 0;
    btl::Utility::SetPlayerKizunaStage(stage, flag);
    return 0;
}

// btl_ai.fullCoolTime
static int fn_71006585A8(VMThread* pThread) {
    btl::Utility::FullCoolTime();
    return 0;
}

// btl_ai.setBattleEndEnemyCall
static int fn_71006585C0(VMThread* pThread) {
    btl::Utility::SetBattleEndEnemyCall(vmArgIntGet(1, vmArgPtrGet(pThread, 1)));
    return 0;
}

VMPluginFunc btl_ai[] = {
    {"aiSize", fn_71006576E0},
    {"getTargetPlayerId", fn_71006577E0},
    {"getBattleEnemyNum", fn_7100657828},
    {"getBattlePcNum", fn_710065786C},
    {"getTargetPlayerNum", fn_71006578B0},
    {"getIdByStamp", fn_71006578F8},
    {"getHpRateById", fn_7100657950},
    {"getLevelById", fn_71006579AC},
    {"getElemById", fn_7100657A08},
    {"getVoiceCode", fn_7100657A64},
    {"getUsingArtsEnemyNum", fn_7100657AC0},
    {"getUsingArtsPcNum", fn_7100657B04},
    {"getElemComboStage", fn_7100657B48},
    {"getElemComboAtr", fn_7100657BF8},
    {"getElementalEffect", fn_7100657CA8},
    {"getKillEnemyNum", fn_7100657CEC},
    {"getPartyGaugeNum", fn_7100657D30},
    {"getEnemySirenGaugeRatio", fn_7100657D74},
    {"addEnemySirenGaugeRatio", fn_7100657DB8},
    {"getWhiteSirenLevel", fn_7100657E14},
    {"getBlackSirenLevel", fn_7100657E5C},
    {"getChallengeID", fn_7100657EA4},
    {"isDeadById", fn_7100657EE8},
    {"isAngryById", fn_7100657F50},
    {"isValidId", fn_7100657FB0},
    {"isBuff", fn_710065800C},
    {"isBladeArtsMax", fn_710065809C},
    {"isPartyDriverID", fn_71006580E4},
    {"isBenkeiWeather", fn_7100658140},
    {"isKillChild", fn_7100658188},
    {"isUseSirenSp", fn_71006581D0},
    {"isPause", fn_7100658218},
    {"buttonChallange", fn_7100658260},
    {"getButtonChallangeResult", fn_71006582C0},
    {"canButtonChallange", fn_7100658328},
    {"rand", fn_7100658370},
    {"rand2", fn_71006583DC},
    {"setSpAttackRecast", fn_7100658440},
    {"setResistantAttr", fn_71006584EC},
    {"setKizunaStage", fn_7100658518},
    {"fullCoolTime", fn_71006585A8},
    {"setBattleEndEnemyCall", fn_71006585C0},
    {nullptr, nullptr},
};

void pluginBtlAiRegist() {
    vmPluginRegist("btl_ai", btl_ai);
}
