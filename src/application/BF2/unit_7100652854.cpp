// The aiData script class: the methods an AI script calls on its object (ai::AiData), its constructor function
// (aiData(id, index) hands the script the AiManager's data, or a default one) and its registration with the VM
// (ocAiDataRegist, which pluginRegist calls). The method names are the table's strings; the functions are file
// statics the symbols leave unnamed (fn_ placeholders).
#include "gf/FileStaticVec3.h"
#include "vm/yvm2.h"
#include "btl/Misc.h"
#include "btl/Utility.h"
#include "classes/ai/AiData.h"
#include "classes/ai/AiManager.h"
#include "classes/gf/DataParamAcc.h"
#include "gf/GfObjAcc.h"
#include "mm/Vec3.h"
#include "mm/mtl/FixedVector.h"

using namespace btl;

// the handle the AI's getters give for no object
#define INVALID_HANDLE reinterpret_cast<gf::GF_OBJ_HANDLE*>(-1)

// Helpers for the methods' arguments and return values (the names are not the original's).
static inline int argInt(VMThread* th, int no) {
    return vmArgIntGet(no, vmArgPtrGet(th, no));
}
static inline float argFixed(VMThread* th, int no) {
    return vmArgFixedGet(no, vmArgPtrGet(th, no));
}
static inline void retBool(VMThread* th, bool value) {
    VMData ret;
    ret.type = value ? VMDATA_TRUE : VMDATA_FALSE;
    vmRetValSet(th, &ret);
}
static inline void retInt(VMThread* th, int value) {
    VMData ret;
    ret.type = VMDATA_INT;
    ret.v.i = value;
    vmRetValSet(th, &ret);
}
static inline void retFixed(VMThread* th, float value) {
    VMData ret;
    ret.type = VMDATA_FIXED;
    ret.v.f = value;
    vmRetValSet(th, &ret);
}

// aiData.IsValid
static int fn_71007499F0(VMThread* th, ai::AiData* data) {
    retBool(th, data->isValid());
    return 1;
}

// aiData.GetParam
static int fn_7100749A40(VMThread* th, ai::AiData* data) {
    retInt(th, data->getParam(argInt(th, 1)));
    return 1;
}

// aiData.SetParam
static int fn_7100749AB0(VMThread* th, ai::AiData* data) {
    int index = argInt(th, 1);
    int value = argInt(th, 2);
    data->setParam(index, value);
    return 0;
}

// aiData.setFrameCount
static int fn_7100749B20(VMThread* th, ai::AiData* data) {
    data->setFrameCount(argInt(th, 1));
    return 0;
}

// aiData.setBladeArtsPower
static int fn_7100749B70(VMThread* th, ai::AiData* data) {
    int power = argInt(th, 1);
    Utility::AI_AddBladeArtsRecast(data->getHandle(), power, false);
    return 0;
}

// aiData.setSuperArmor
static int fn_7100749BC0(VMThread* th, ai::AiData* data) {
    float time = argFixed(th, 1);
    Utility::AI_SetSuperArmor(data->getHandle(), time);
    return 0;
}

// aiData.getTargetMeId
static int fn_7100749C20(VMThread* th, ai::AiData* data) {
    retInt(th, Utility::AI_GetTargetedCharacterID(data->getHandle()));
    return 1;
}

// aiData.getLinkEnemyId
static int fn_7100749C70(VMThread* th, ai::AiData* data) {
    retInt(th, Utility::AI_GetLinkCharacterID(data->getHandle()));
    return 1;
}

// aiData.getDiffHeightTarget
static int fn_7100749CC0(VMThread* th, ai::AiData* data) {
    gf::GF_OBJ_HANDLE* target = data->getHandleTarget();
    retFixed(th, target != INVALID_HANDLE ? Utility::AI_GetVertDiff(data->getHandle(), target) : 0.0f);
    return 1;
}

// aiData.getEatEnemyId
static int fn_7100749D40(VMThread* th, ai::AiData* data) {
    retInt(th, Utility::AI_GetEatTargetCharacterID(data->getHandle(), 20.0f));
    return 1;
}

// aiData.getTargetMeNum
static int fn_7100749DA0(VMThread* th, ai::AiData* data) {
    retInt(th, Utility::AI_GetAimCharacterNum(data->getHandle()));
    return 1;
}

// aiData.getFightComboTarget
static int fn_7100749DF0(VMThread* th, ai::AiData* data) {
    gf::GF_OBJ_HANDLE* target = data->getHandleTarget();
    retInt(th, target != INVALID_HANDLE ? Utility::AI_GetFightComboID(target) : -1);
    return 1;
}

// aiData.getElemComboTarget
static int fn_7100749E50(VMThread* th, ai::AiData* data) {
    gf::GF_OBJ_HANDLE* target = data->getHandleTarget();
    retInt(th, target != INVALID_HANDLE ? Utility::AI_GetElementalComboID(target) : -1);
    return 1;
}

// aiData.getStampTarget
static int fn_7100749EB0(VMThread* th, ai::AiData* data) {
    gf::GF_OBJ_HANDLE* target = data->getHandleTarget();
    retInt(th, target != INVALID_HANDLE ? Utility::AI_GetStamp(target) : -1);
    return 1;
}

// aiData.getFightCombo
static int fn_7100749F10(VMThread* th, ai::AiData* data) {
    retInt(th, Utility::AI_GetFightComboID(data->getHandle()));
    return 1;
}

// aiData.getElemCombo
static int fn_7100749F60(VMThread* th, ai::AiData* data) {
    retInt(th, Utility::AI_GetElementalComboID(data->getHandle()));
    return 1;
}

// aiData.getId
static int fn_7100749FB0(VMThread* th, ai::AiData* data) {
    retInt(th, Utility::AI_GetCharacterAIID(data->getHandle()));
    return 1;
}

// aiData.getIdTarget
static int fn_710074A000(VMThread* th, ai::AiData* data) {
    retInt(th, Utility::AI_GetTargetCharacterID(data->getHandle()));
    return 1;
}

// aiData.getIdVoiceCode
static int fn_710074A050(VMThread* th, ai::AiData* data) {
    retInt(th, Utility::AI_SearchVoiceCodeCharacter(argInt(th, 1)));
    return 1;
}

// aiData.getRescueTargetId
static int fn_710074A0B0(VMThread* th, ai::AiData* data) {
    retInt(th, Utility::AI_GetRescueTargetCharacterID(data->getHandle()));
    return 1;
}

// aiData.getCounterBackTargetId
static int fn_710074A100(VMThread* th, ai::AiData* data) {
    retInt(th, Utility::AI_GetBackAttackerCharacterID(data->getHandle()));
    return 1;
}

// aiData.getDistanceTargetRadiusSub
static int fn_710074A150(VMThread* th, ai::AiData* data) {
    float radius = data->getRadius();
    float radiusTarget = data->getRadiusTarget();
    mm::Vec3 pos = data->getPosition();
    mm::Vec3 posTarget = data->getPositionTarget();
    float distance = (posTarget - pos).length();
    float value = distance - (radius + radiusTarget);
    VMData ret;
    ret.type = VMDATA_FIXED;
    ret.v.f = value;
    vmRetValSet(th, &ret);
    return 1;
}

// aiData.getRadius
static int fn_710074A210(VMThread* th, ai::AiData* data) {
    retFixed(th, data->getRadius());
    return 1;
}

// aiData.getRadiusTarget
static int fn_710074A260(VMThread* th, ai::AiData* data) {
    retFixed(th, data->getRadiusTarget());
    return 1;
}

// aiData.getTargetDirection
static int fn_710074A2B0(VMThread* th, ai::AiData* data) {
    gf::GF_OBJ_HANDLE* target = data->getHandleTarget();
    retInt(th, target != INVALID_HANDLE ? Utility::AI_GetTargetDirection(target, data->getHandle()) : 0);
    return 1;
}

// aiData.getTargetDirectionCount
static int fn_710074A330(VMThread* th, ai::AiData* data) {
    int num = argInt(th, 1);
    gf::GfObjAcc acc(data->getHandle());
    gf::GfObjAcc accTarget(data->getHandleTarget());
    int count;
    if (accTarget.m_obj == NULL) {
        count = 0;
    } else {
        int mode;
        int type = acc.getType();
        if (type == 3) {
            int typeTarget = accTarget.getType();
            mode = typeTarget == 3 ? 1 : typeTarget != 5;
        } else if (type == 5) {
            mode = accTarget.getType() != 3;
        } else {
            mode = 1;
        }
        count = Utility::AI_CheckCharacterNum(accTarget.getHandle(), num, static_cast<Utility::CHECK_CHR_NUM_MODE>(mode));
    }
    int value = count;
    VMData ret;
    ret.type = VMDATA_INT;
    ret.v.i = value;
    vmRetValSet(th, &ret);
    return 1;
}

// aiData.getDirectionCount
static int fn_710074A420(VMThread* th, ai::AiData* data) {
    int num = argInt(th, 1);
    int mode = 1;
    if (!vmArgOmitChk(th, 2)) {
        mode = argInt(th, 2);
    }
    retInt(th, Utility::AI_CheckCharacterNum(data->getHandle(), num, static_cast<Utility::CHECK_CHR_NUM_MODE>(mode)));
    return 1;
}

// aiData.getDirectionTarget
static int fn_710074A4D0(VMThread* th, ai::AiData* data) {
    gf::GF_OBJ_HANDLE* target = data->getHandleTarget();
    retInt(th, target != INVALID_HANDLE ? Utility::AI_GetTargetDirection(data->getHandle(), target) : 0);
    return 1;
}

// aiData.getPartyId
static int fn_710074A550(VMThread* th, ai::AiData* data) {
    gf::GfObjAcc acc(data->getHandle());
    int partyId = acc.getPartyID();
    VMData ret;
    ret.type = VMDATA_INT;
    ret.v.i = partyId;
    vmRetValSet(th, &ret);
    return 1;
}

// aiData.getKizuna
static int fn_710074A5B0(VMThread* th, ai::AiData* data) {
    retInt(th, Utility::AI_GetKizunaStage(data->getHandle()));
    return 1;
}

// aiData.getWeaponType
static int fn_71007507C0(VMThread* th, ai::AiData* data) {
    gf::DataParamAcc acc(data->getHandle());
    int weaponType = acc.getWeaponType(-1, false);
    VMData ret;
    ret.type = VMDATA_INT;
    ret.v.i = weaponType;
    vmRetValSet(th, &ret);
    return 1;
}

// aiData.getBladeArtsLevel
static int fn_710074A670(VMThread* th, ai::AiData* data) {
    retInt(th, Utility::AI_GetSpAttackLevel(data->getHandle()));
    return 1;
}

// aiData.getArtsId
static int fn_710074A6C0(VMThread* th, ai::AiData* data) {
    int index = argInt(th, 1);
    gf::DataParamAcc acc(data->getHandle());
    int arts = acc.DataParamAcc::getDriverArts(acc.getWeaponType(-1, false), index, static_cast<gf::PTPOS>(0));
    VMData ret;
    ret.type = VMDATA_INT;
    ret.v.i = arts;
    vmRetValSet(th, &ret);
    return 1;
}

// aiData.getTargetReaction
static int fn_710074A770(VMThread* th, ai::AiData* data) {
    gf::GF_OBJ_HANDLE* target = data->getHandleTarget();
    retInt(th, target != INVALID_HANDLE ? Utility::AI_GetReactionID(target) : -1);
    return 1;
}

// aiData.getNumPartyByHpRate
static int fn_710074A7D0(VMThread* th, ai::AiData* data) {
    int rate = argInt(th, 1);
    gf::GfObjAcc acc(data->getHandle());
    int value = Utility::AI_CheckHpRateCharacterNum(data->getHandle(), rate, static_cast<Utility::CHECK_CHR_NUM_MODE>(1));
    VMData ret;
    ret.type = VMDATA_INT;
    ret.v.i = value;
    vmRetValSet(th, &ret);
    return 1;
}

// aiData.getTargetAiId
static int fn_710074A860(VMThread* th, ai::AiData* data) {
    gf::GfObjAcc acc(data->getHandle());
    ai::AiData* target = ai::AiManager::getPtr()->getDataFromHandle(data->getHandleTarget());
    int value = target != NULL ? target->getId() : -1;
    VMData ret;
    ret.type = VMDATA_INT;
    ret.v.i = value;
    vmRetValSet(th, &ret);
    return 1;
}

// aiData.getTargetDriverId
static int fn_710074A970(VMThread* th, ai::AiData* data) {
    int id = Utility::AI_GetBdatID(data->getHandleTarget());
    retInt(th, id != 0 ? id : -1);
    return 1;
}

// aiData.getTargetBladeId
static int fn_710074A9D0(VMThread* th, ai::AiData* data) {
    int id = Utility::AI_GetBladeBdatID(data->getHandleTarget());
    retInt(th, id != 0 ? id : -1);
    return 1;
}

// aiData.getDistancePoint
static int fn_710074AA30(VMThread* th, ai::AiData* data) {
    int pointId = -1;
    if (!vmArgOmitChk(th, 1)) {
        pointId = argInt(th, 1);
    }
    int toTarget = 0;
    if (!vmArgOmitChk(th, 2)) {
        toTarget = vmArgBoolGet(2, vmArgPtrGet(th, 2));
    }
    mm::Vec3 point = mm::Vec3::zero;
    bool found;
    if (pointId >= 0) {
        found = Utility::AI_GetGimmickPoint(point, pointId);
    } else {
        found = Utility::AI_GetCharacterGimmickPoint(data->getHandle(), point);
    }
    float distance = -1.0f;
    if (found) {
        mm::Vec3 pos;
        bool valid = true;
        if (toTarget > 0) {
            int targetId = Utility::AI_GetTargetCharacterID(data->getHandle());
            valid = Utility::AI_GetObjectPosition(Utility::AI_GetCharacterHandle(targetId), pos);
        } else {
            pos = data->getPosition();
        }
        if (valid) {
            distance = (point - pos).length();
        }
    }
    retFixed(th, distance);
    return 1;
}

// aiData.getEatTargetId
static int fn_710074ABC0(VMThread* th, ai::AiData* data) {
    float range = 20.0f;
    if (!vmArgOmitChk(th, 1)) {
        range = argFixed(th, 1);
    }
    retInt(th, Utility::AI_GetEatTargetCharacterID(data->getHandle(), range));
    return 1;
}

// aiData.getIdByBuffId
static int fn_710074AC60(VMThread* th, ai::AiData* data) {
    int buff = argInt(th, 1);
    int enemy = 1;
    if (!vmArgOmitChk(th, 2)) {
        enemy = vmArgBoolGet(2, vmArgPtrGet(th, 2));
    }
    gf::GfObjAcc acc(data->getHandle());
    mm::Vec3 pos = data->getPosition();
    int mode;
    int type = acc.getType();
    if (type == 3) {
        mode = enemy > 0;
    } else if (type == 5) {
        mode = enemy < 1;
    } else {
        mode = 1;
    }
    mm::mtl::FixedVector<unsigned char, CharacterManager::CHARACTER_NUM> list;
    Utility::GetCharacterList(list, data->getHandle(), static_cast<Utility::CHECK_CHR_NUM_MODE>(mode), 75);
    int id = -1;
    float nearest = -1.0f;
    for (unsigned char index : list) {
        gf::GF_OBJ_HANDLE* handle = Utility::AI_GetCharacterHandle(index);
        if (handle != INVALID_HANDLE && Utility::AI_IsBuff(handle, buff)) {
            mm::Vec3 target = data->getPosition(handle);
            float distance = (target - pos).length();
            if (nearest <= -1.0f || distance < nearest) {
                nearest = distance;
                id = index;
            }
        }
    }
    VMData ret;
    ret.type = VMDATA_INT;
    ret.v.i = id;
    vmRetValSet(th, &ret);
    return 1;
}

// aiData.getScoutStartHp
static int fn_710074AE80(VMThread* th, ai::AiData* data) {
    retInt(th, data->getScoutStartHp());
    return 1;
}

// aiData.getAutoAttackState
static int fn_710074AED0(VMThread* th, ai::AiData* data) {
    retInt(th, Utility::AI_GetAutoAttackState(data->getHandle()));
    return 1;
}

// aiData.getElemBall
static int fn_710074AF20(VMThread* th, ai::AiData* data) {
    retInt(th, Utility::AI_GetResistantAttrNum(data->getHandle()));
    return 1;
}

// aiData.actionRescue
static int fn_710074AF70(VMThread* th, ai::AiData* data) {
    int arg = argInt(th, 1);
    retBool(th, Utility::AI_StartActionRescue(data->getHandle(), arg));
    return 1;
}

// aiData.actionHoming
static int fn_710074AFF0(VMThread* th, ai::AiData* data) {
    retBool(th, Utility::AI_StartActionEscape(data->getHandle()));
    return 1;
}

// aiData.actionArts
static int fn_710074B050(VMThread* th, ai::AiData* data) {
    int arts = argInt(th, 1);
    int arg = -1;
    if (!vmArgOmitChk(th, 2)) {
        arg = argInt(th, 2);
    }
    retBool(th, Utility::AI_StartActionArts(data->getHandle(), arts, arg));
    return 1;
}

// aiData.actionNormalAttack
static int fn_710074B110(VMThread* th, ai::AiData* data) {
    retBool(th, Utility::AI_StartActionAttack(data->getHandle()));
    return 1;
}

// aiData.actionTalentArts
static int fn_710074B170(VMThread* th, ai::AiData* data) {
    retBool(th, Utility::AI_StartActionTalentArts(data->getHandle()));
    return 1;
}

// aiData.actionAngry
static int fn_710074B1D0(VMThread* th, ai::AiData* data) {
    int time = argInt(th, 1);
    retBool(th, Utility::AI_SetAngry(data->getHandle(), time));
    return 1;
}

// aiData.actionBladeChange
static int fn_710074B250(VMThread* th, ai::AiData* data) {
    int arg = argInt(th, 1);
    retBool(th, Utility::AI_StartActionBladeChange(data->getHandle(), arg));
    return 1;
}

// aiData.actionBladeArts
static int fn_710074B2D0(VMThread* th, ai::AiData* data) {
    retBool(th, Utility::AI_StartSpAttack(data->getHandle()));
    return 1;
}

// aiData.actionDriverArts
static int fn_710074B330(VMThread* th, ai::AiData* data) {
    int id = argInt(th, 1);
    int arg = -1;
    if (!vmArgOmitChk(th, 2)) {
        arg = argInt(th, 2);
    }
    retBool(th, Utility::AI_StartActionArtsByID(data->getHandle(), id, arg));
    return 1;
}

// aiData.moveSideTarget
static int fn_710074B3F0(VMThread* th, ai::AiData* data) {
    gf::GF_OBJ_HANDLE* target = data->getHandleTarget();
    if (target != INVALID_HANDLE) {
        int targetId = Utility::AI_GetCharacterAIID(target);
        if (Utility::AI_StartMoveSide(data->getHandle(), targetId, 2.0f, 10.0f)) {
            retBool(th, true);
            return 1;
        }
    }
    retBool(th, false);
    return 1;
}

// aiData.moveBackTarget
static int fn_710074B480(VMThread* th, ai::AiData* data) {
    gf::GF_OBJ_HANDLE* target = data->getHandleTarget();
    if (target != INVALID_HANDLE) {
        int targetId = Utility::AI_GetCharacterAIID(target);
        if (Utility::AI_StartMoveBack(data->getHandle(), targetId, 2.0f, 10.0f)) {
            retBool(th, true);
            return 1;
        }
    }
    retBool(th, false);
    return 1;
}

// aiData.moveBackFriend
static int fn_710074B510(VMThread* th, ai::AiData* data) {
    retBool(th, Utility::AI_StartMoveFriendBack(data->getHandle(), 2.0f, 10.0f));
    return 1;
}

// aiData.moveChaseTarget
static int fn_710074B570(VMThread* th, ai::AiData* data) {
    float distance = 0.0f;
    if (!vmArgOmitChk(th, 1)) {
        distance = argInt(th, 1);
    }
    gf::GF_OBJ_HANDLE* target = data->getHandleTarget();
    if (target != INVALID_HANDLE) {
        if (distance <= 0.0f) {
            distance = data->getRadius() + data->getRadiusTarget();
        }
        int targetId = Utility::AI_GetCharacterAIID(target);
        if (Utility::AI_StartMoveTarget(data->getHandle(), targetId, distance, 10.0f)) {
            retBool(th, true);
            return 1;
        }
    }
    retBool(th, false);
    return 1;
}

// aiData.moveChaseTargetById
static int fn_710074B670(VMThread* th, ai::AiData* data) {
    int targetId = argInt(th, 1);
    float distance = 0.0f;
    if (!vmArgOmitChk(th, 2)) {
        distance = argInt(th, 2);
    }
    gf::GF_OBJ_HANDLE* target = Utility::AI_GetCharacterHandle(targetId);
    if (target != INVALID_HANDLE) {
        if (distance <= 0.0f) {
            distance = data->getRadius() + data->getRadius(target);
        }
        if (Utility::AI_StartMoveTarget(data->getHandle(), targetId, distance, 10.0f)) {
            retBool(th, true);
            return 1;
        }
    }
    retBool(th, false);
    return 1;
}

// aiData.moveDirectionTarget
static int fn_710074B790(VMThread* th, ai::AiData* data) {
    int direction = argInt(th, 1);
    int distance = argInt(th, 2);
    int frames = argInt(th, 3);
    gf::GF_OBJ_HANDLE* handle = data->getHandle();
    int targetId = Utility::AI_GetTargetCharacterID(handle);
    bool result = false;
    if (targetId >= 0) {
        float time = frames / 30.0f;
        switch (direction) {
        case 1:
            result = Utility::AI_StartMoveFront(handle, targetId, distance, time);
            break;
        case 2:
            result = Utility::AI_StartMoveLeft(handle, targetId, distance, time);
            break;
        case 3:
            result = Utility::AI_StartMoveRight(handle, targetId, distance, time);
            break;
        case 4:
            result = Utility::AI_StartMoveBack(handle, targetId, distance, time);
            break;
        }
    }
    retBool(th, result);
    return 1;
}

// aiData.moveStepBack
static int fn_710074B8D0(VMThread* th, ai::AiData* data) {
    float time = argInt(th, 1) / 30.0f;
    retBool(th, Utility::AI_StartMoveBackward(data->getHandle(), 1000.0f, time));
    return 1;
}

// aiData.moveSatellite
static int fn_710074B970(VMThread* th, ai::AiData* data) {
    int mode = argInt(th, 1);
    int distance = argInt(th, 2);
    retBool(th, Utility::AI_StartMoveSatellite(data->getHandle(), mode == 3, distance));
    return 1;
}

// aiData.moveStop
static int fn_710074BA20(VMThread* th, ai::AiData* data) {
    retBool(th, Utility::AI_MoveStop(data->getHandle(), false));
    return 1;
}

// aiData.movePointScout
static int fn_710074BA80(VMThread* th, ai::AiData* data) {
    float frames = 300.0f;
    if (!vmArgOmitChk(th, 1)) {
        frames = argInt(th, 1);
    }
    mm::Vec3 pos = mm::Vec3::zero;
    bool result = false;
    if (Utility::AI_GetCharacterGimmickPoint(data->getHandle(), pos)) {
        float time = frames / 30.0f;
        if (time <= 0.0f) {
            time = 300.0f;
        }
        if (Utility::AI_StartMovePosition(data->getHandle(), pos, time)) {
            Utility::AI_SetScout(data->getHandle(), true);
            result = true;
        }
    }
    bool value = result;
    VMData ret;
    ret.type = value ? VMDATA_TRUE : VMDATA_FALSE;
    vmRetValSet(th, &ret);
    return 1;
}

// aiData.movePointFront
static int fn_710074BB80(VMThread* th, ai::AiData* data) {
    int point = argInt(th, 1);
    mm::Vec3 pos = mm::Vec3::zero;
    bool result = false;
    if (point >= 0 && Utility::AI_GetGimmickPoint(pos, point)) {
        Utility::AI_SetUseNavi(data->getHandle(), false);
        result = Utility::AI_StartMovePosition(data->getHandle(), pos, 10.0f);
    }
    bool value = result;
    VMData ret;
    ret.type = value ? VMDATA_TRUE : VMDATA_FALSE;
    vmRetValSet(th, &ret);
    return 1;
}

// aiData.movePointBack
static int fn_710074BC40(VMThread* th, ai::AiData* data) {
    int point = argInt(th, 1);
    bool result = false;
    if (point >= 0) {
        mm::Vec3 pos = mm::Vec3::zero;
        if (Utility::AI_GetGimmickPoint(pos, point)) {
            mm::Vec3 dir;
            if (Misc::CalcDirectionXZ(pos, data->getPosition(), dir)) {
                Utility::AI_TurnDirection(data->getHandle(), dir);
                Utility::AI_SetUseNavi(data->getHandle(), false);
                pos.y = data->getPosition().y;
                result = Utility::AI_StartMovePosBackward(data->getHandle(), pos, 10.0f);
            }
        }
    }
    retBool(th, result);
    return 1;
}

// aiData.turnTarget
static int fn_710074BD40(VMThread* th, ai::AiData* data) {
    Utility::AI_TurnTarget(data->getHandle());
    return 0;
}

// aiData.isFlightTarget
static int fn_710074BD70(VMThread* th, ai::AiData* data) {
    gf::GF_OBJ_HANDLE* target = data->getHandleTarget();
    if (target != INVALID_HANDLE && Utility::AI_IsFly(target)) {
        retBool(th, true);
        return 1;
    }
    retBool(th, false);
    return 1;
}

// aiData.isStartBattle
static int fn_710074BDD0(VMThread* th, ai::AiData* data) {
    retBool(th, Utility::IsBattleStart(data->getHandle()));
    return 1;
}

// aiData.isBladeChangeRequest
static int fn_710074BE30(VMThread* th, ai::AiData* data) {
    retInt(th, -1);
    return 1;
}

// aiData.isDestruct
static int fn_710074BE70(VMThread* th, ai::AiData* data) {
    retBool(th, Utility::AI_IsDestruct(data->getHandle()));
    return 1;
}

// aiData.isFrameCountEnd
static int fn_710074BED0(VMThread* th, ai::AiData* data) {
    retBool(th, data->isFrameCountEnd());
    return 1;
}

// aiData.isMove
static int fn_710074BF20(VMThread* th, ai::AiData* data) {
    bool a = Utility::AI_CheckState(data->getHandle(), static_cast<Utility::CHECK_STATE>(11), 0);
    bool b = Utility::AI_CheckState(data->getHandle(), static_cast<Utility::CHECK_STATE>(10), 0);
    retInt(th, b ? (a ? 1 : 2) : 0);
    return 1;
}

// aiData.isTurn
static int fn_710074BFB0(VMThread* th, ai::AiData* data) {
    retBool(th, Utility::AI_CheckState(data->getHandle(), static_cast<Utility::CHECK_STATE>(9), 0));
    return 1;
}

// aiData.isScout
static int fn_710074C010(VMThread* th, ai::AiData* data) {
    retBool(th, Utility::AI_CheckState(data->getHandle(), static_cast<Utility::CHECK_STATE>(15), 0));
    return 1;
}

// aiData.isBattleOpenning
static int fn_710074C070(VMThread* th, ai::AiData* data) {
    retBool(th, Utility::AI_IsBattleOpening(data->getHandle()));
    return 1;
}

// aiData.isAutoAttack
static int fn_710074C0D0(VMThread* th, ai::AiData* data) {
    retBool(th, Utility::AI_IsInAttackRange(data->getHandle()));
    return 1;
}

// aiData.isArts
static int fn_710074C130(VMThread* th, ai::AiData* data) {
    int arts = argInt(th, 1);
    retBool(th, Utility::AI_IsEnableArts(data->getHandle(), arts, -1));
    return 1;
}

// aiData.isTalentArts
static int fn_710074C1B0(VMThread* th, ai::AiData* data) {
    retBool(th, Utility::AI_IsEnableTalentArts(data->getHandle(), -1));
    return 1;
}

// aiData.isDriverArts
static int fn_710074C210(VMThread* th, ai::AiData* data) {
    int id = argInt(th, 1);
    retBool(th, Utility::AI_IsEnableArtsByID(data->getHandle(), id, -1));
    return 1;
}

// aiData.isTargetArts
// The helper's name is inferred, not the original's: the target is in state 1 or state 5. Written as an inline
// helper with two early returns: its phi of constants folds into the type store (a select or || does not match).
static inline bool isArtsState(int targetId) {
    if (Utility::AI_CheckState(Utility::AI_GetCharacterHandle(targetId), static_cast<Utility::CHECK_STATE>(1), 0)) {
        return true;
    }
    if (Utility::AI_CheckState(Utility::AI_GetCharacterHandle(targetId), static_cast<Utility::CHECK_STATE>(5), 0)) {
        return true;
    }
    return false;
}

static int fn_710074C290(VMThread* th, ai::AiData* data) {
    int targetId = Utility::AI_GetTargetCharacterID(data->getHandle());
    VMData ret;
    ret.type = isArtsState(targetId) ? VMDATA_TRUE : VMDATA_FALSE;
    vmRetValSet(th, &ret);
    return 1;
}

// aiData.isWater
static int fn_710074C320(VMThread* th, ai::AiData* data) {
    retBool(th, Utility::AI_CheckState(data->getHandle(), static_cast<Utility::CHECK_STATE>(12), 0));
    return 1;
}

// aiData.isTargetDriverID
static int fn_710074C380(VMThread* th, ai::AiData* data) {
    int id = argInt(th, 1);
    gf::GF_OBJ_HANDLE* target = data->getHandleTarget();
    gf::GfObjAcc acc(target);
    bool result = false;
    if (acc.m_obj != NULL && acc.getType() == 3) {
        result = Utility::AI_GetBdatID(target) == id;
    }
    bool value = result;
    VMData ret;
    ret.type = value ? VMDATA_TRUE : VMDATA_FALSE;
    vmRetValSet(th, &ret);
    return 1;
}

// aiData.isBladeArts
static int fn_710074C430(VMThread* th, ai::AiData* data) {
    int arg = 0;
    if (!vmArgOmitChk(th, 1)) {
        arg = argInt(th, 1);
    }
    retBool(th, Utility::AI_IsEnableSpAttack(data->getHandle(), arg));
    return 1;
}

// aiData.isChainTime
static int fn_710074C4D0(VMThread* th, ai::AiData* data) {
    retBool(th, Utility::AI_CheckState(data->getHandle(), static_cast<Utility::CHECK_STATE>(13), 0));
    return 1;
}

// aiData.isValidAI
static int fn_710074C530(VMThread* th, ai::AiData* data) {
    retBool(th, Utility::AI_CheckState(data->getHandle(), static_cast<Utility::CHECK_STATE>(14), 0));
    return 1;
}

// aiData.isDead
static int fn_710074C590(VMThread* th, ai::AiData* data) {
    retBool(th, Utility::AI_CheckState(data->getHandle(), static_cast<Utility::CHECK_STATE>(3), 0));
    return 1;
}

// aiData.isAwaking
static int fn_710074C5F0(VMThread* th, ai::AiData* data) {
    retBool(th, Utility::AI_CheckState(data->getHandle(), static_cast<Utility::CHECK_STATE>(16), 0));
    return 1;
}

// aiData.playVoice
static int fn_710074C650(VMThread* th, ai::AiData* data) {
    int voice = argInt(th, 1);
    retBool(th, Utility::AI_PlayVoice(data->getHandle(), voice) != 0);
    return 1;
}

// aiData.getPlayVoice
static int fn_710074C6D0(VMThread* th, ai::AiData* data) {
    retInt(th, Utility::AI_GetPlayVoiceID(data->getHandle()));
    return 1;
}

// aiData.addKizuna
static int fn_710074C720(VMThread* th, ai::AiData* data) {
    int value = argInt(th, 1);
    Utility::AI_AddKizuna(data->getHandle(), value);
    return 0;
}

// The data the constructor function hands a script when the AiManager has none for the id (the name is not the
// original's).
static ai::AiData s_defaultData;

// aiData(id, index): the AiManager's index-th data of that id (the parameter names are not the original's)
// the third argument is 64 bits wide (the value keeps its low 16 bits); the second is unused (the types are not
// known)
static int fn_710074C770(VMThread* th, void* unused, unsigned long ocId) {
    int id = argInt(th, 1);
    int index = argInt(th, 2);
    ai::AiData* data = ai::AiManager::getPtr()->getDataFromId(id, index);
    if (data == NULL) {
        data = &s_defaultData;
    }
    VMData ret;
    ret.type = VMDATA_OC;
    ret.hi = ocId;
    ret.v.obj = data;
    vmRetValSet(th, &ret);
    return 1;
}

// The aiData script class's properties: none. 2.0.0's symbols name it.
VMOCProperty aiData_property[1];

// The aiData script class's methods. 2.0.0's symbols name it.
VMOCMethod aiData_selector[] = {
    {"IsValid", reinterpret_cast<VMOCMethodFunc>(&fn_71007499F0), 0},
    {"GetParam", reinterpret_cast<VMOCMethodFunc>(&fn_7100749A40), 0},
    {"SetParam", reinterpret_cast<VMOCMethodFunc>(&fn_7100749AB0), 0},
    {"setFrameCount", reinterpret_cast<VMOCMethodFunc>(&fn_7100749B20), 0},
    {"setBladeArtsPower", reinterpret_cast<VMOCMethodFunc>(&fn_7100749B70), 0},
    {"setSuperArmor", reinterpret_cast<VMOCMethodFunc>(&fn_7100749BC0), 0},
    {"getTargetMeId", reinterpret_cast<VMOCMethodFunc>(&fn_7100749C20), 0},
    {"getLinkEnemyId", reinterpret_cast<VMOCMethodFunc>(&fn_7100749C70), 0},
    {"getDiffHeightTarget", reinterpret_cast<VMOCMethodFunc>(&fn_7100749CC0), 0},
    {"getEatEnemyId", reinterpret_cast<VMOCMethodFunc>(&fn_7100749D40), 0},
    {"getTargetMeNum", reinterpret_cast<VMOCMethodFunc>(&fn_7100749DA0), 0},
    {"getFightComboTarget", reinterpret_cast<VMOCMethodFunc>(&fn_7100749DF0), 0},
    {"getElemComboTarget", reinterpret_cast<VMOCMethodFunc>(&fn_7100749E50), 0},
    {"getStampTarget", reinterpret_cast<VMOCMethodFunc>(&fn_7100749EB0), 0},
    {"getFightCombo", reinterpret_cast<VMOCMethodFunc>(&fn_7100749F10), 0},
    {"getElemCombo", reinterpret_cast<VMOCMethodFunc>(&fn_7100749F60), 0},
    {"getId", reinterpret_cast<VMOCMethodFunc>(&fn_7100749FB0), 0},
    {"getIdTarget", reinterpret_cast<VMOCMethodFunc>(&fn_710074A000), 0},
    {"getIdVoiceCode", reinterpret_cast<VMOCMethodFunc>(&fn_710074A050), 0},
    {"getRescueTargetId", reinterpret_cast<VMOCMethodFunc>(&fn_710074A0B0), 0},
    {"getCounterBackTargetId", reinterpret_cast<VMOCMethodFunc>(&fn_710074A100), 0},
    {"getDistanceTargetRadiusSub", reinterpret_cast<VMOCMethodFunc>(&fn_710074A150), 0},
    {"getRadius", reinterpret_cast<VMOCMethodFunc>(&fn_710074A210), 0},
    {"getRadiusTarget", reinterpret_cast<VMOCMethodFunc>(&fn_710074A260), 0},
    {"getTargetDirection", reinterpret_cast<VMOCMethodFunc>(&fn_710074A2B0), 0},
    {"getTargetDirectionCount", reinterpret_cast<VMOCMethodFunc>(&fn_710074A330), 0},
    {"getDirectionCount", reinterpret_cast<VMOCMethodFunc>(&fn_710074A420), 0},
    {"getDirectionTarget", reinterpret_cast<VMOCMethodFunc>(&fn_710074A4D0), 0},
    {"getPartyId", reinterpret_cast<VMOCMethodFunc>(&fn_710074A550), 0},
    {"getKizuna", reinterpret_cast<VMOCMethodFunc>(&fn_710074A5B0), 0},
    {"getWeaponType", reinterpret_cast<VMOCMethodFunc>(&fn_71007507C0), 0},
    {"getBladeArtsLevel", reinterpret_cast<VMOCMethodFunc>(&fn_710074A670), 0},
    {"getArtsId", reinterpret_cast<VMOCMethodFunc>(&fn_710074A6C0), 0},
    {"getTargetReaction", reinterpret_cast<VMOCMethodFunc>(&fn_710074A770), 0},
    {"getNumPartyByHpRate", reinterpret_cast<VMOCMethodFunc>(&fn_710074A7D0), 0},
    {"getTargetAiId", reinterpret_cast<VMOCMethodFunc>(&fn_710074A860), 0},
    {"getTargetDriverId", reinterpret_cast<VMOCMethodFunc>(&fn_710074A970), 0},
    {"getTargetBladeId", reinterpret_cast<VMOCMethodFunc>(&fn_710074A9D0), 0},
    {"getDistancePoint", reinterpret_cast<VMOCMethodFunc>(&fn_710074AA30), 0},
    {"getEatTargetId", reinterpret_cast<VMOCMethodFunc>(&fn_710074ABC0), 0},
    {"getIdByBuffId", reinterpret_cast<VMOCMethodFunc>(&fn_710074AC60), 0},
    {"getScoutStartHp", reinterpret_cast<VMOCMethodFunc>(&fn_710074AE80), 0},
    {"getAutoAttackState", reinterpret_cast<VMOCMethodFunc>(&fn_710074AED0), 0},
    {"getElemBall", reinterpret_cast<VMOCMethodFunc>(&fn_710074AF20), 0},
    {"actionRescue", reinterpret_cast<VMOCMethodFunc>(&fn_710074AF70), 0},
    {"actionHoming", reinterpret_cast<VMOCMethodFunc>(&fn_710074AFF0), 0},
    {"actionArts", reinterpret_cast<VMOCMethodFunc>(&fn_710074B050), 0},
    {"actionNormalAttack", reinterpret_cast<VMOCMethodFunc>(&fn_710074B110), 0},
    {"actionTalentArts", reinterpret_cast<VMOCMethodFunc>(&fn_710074B170), 0},
    {"actionAngry", reinterpret_cast<VMOCMethodFunc>(&fn_710074B1D0), 0},
    {"actionBladeChange", reinterpret_cast<VMOCMethodFunc>(&fn_710074B250), 0},
    {"actionBladeArts", reinterpret_cast<VMOCMethodFunc>(&fn_710074B2D0), 0},
    {"actionDriverArts", reinterpret_cast<VMOCMethodFunc>(&fn_710074B330), 0},
    {"moveSideTarget", reinterpret_cast<VMOCMethodFunc>(&fn_710074B3F0), 0},
    {"moveBackTarget", reinterpret_cast<VMOCMethodFunc>(&fn_710074B480), 0},
    {"moveBackFriend", reinterpret_cast<VMOCMethodFunc>(&fn_710074B510), 0},
    {"moveChaseTarget", reinterpret_cast<VMOCMethodFunc>(&fn_710074B570), 0},
    {"moveChaseTargetById", reinterpret_cast<VMOCMethodFunc>(&fn_710074B670), 0},
    {"moveDirectionTarget", reinterpret_cast<VMOCMethodFunc>(&fn_710074B790), 0},
    {"moveStepBack", reinterpret_cast<VMOCMethodFunc>(&fn_710074B8D0), 0},
    {"moveSatellite", reinterpret_cast<VMOCMethodFunc>(&fn_710074B970), 0},
    {"moveStop", reinterpret_cast<VMOCMethodFunc>(&fn_710074BA20), 0},
    {"movePointScout", reinterpret_cast<VMOCMethodFunc>(&fn_710074BA80), 0},
    {"movePointFront", reinterpret_cast<VMOCMethodFunc>(&fn_710074BB80), 0},
    {"movePointBack", reinterpret_cast<VMOCMethodFunc>(&fn_710074BC40), 0},
    {"turnTarget", reinterpret_cast<VMOCMethodFunc>(&fn_710074BD40), 0},
    {"isFlightTarget", reinterpret_cast<VMOCMethodFunc>(&fn_710074BD70), 0},
    {"isStartBattle", reinterpret_cast<VMOCMethodFunc>(&fn_710074BDD0), 0},
    {"isBladeChangeRequest", reinterpret_cast<VMOCMethodFunc>(&fn_710074BE30), 0},
    {"isDestruct", reinterpret_cast<VMOCMethodFunc>(&fn_710074BE70), 0},
    {"isFrameCountEnd", reinterpret_cast<VMOCMethodFunc>(&fn_710074BED0), 0},
    {"isMove", reinterpret_cast<VMOCMethodFunc>(&fn_710074BF20), 0},
    {"isTurn", reinterpret_cast<VMOCMethodFunc>(&fn_710074BFB0), 0},
    {"isScout", reinterpret_cast<VMOCMethodFunc>(&fn_710074C010), 0},
    {"isBattleOpenning", reinterpret_cast<VMOCMethodFunc>(&fn_710074C070), 0},
    {"isAutoAttack", reinterpret_cast<VMOCMethodFunc>(&fn_710074C0D0), 0},
    {"isArts", reinterpret_cast<VMOCMethodFunc>(&fn_710074C130), 0},
    {"isTalentArts", reinterpret_cast<VMOCMethodFunc>(&fn_710074C1B0), 0},
    {"isDriverArts", reinterpret_cast<VMOCMethodFunc>(&fn_710074C210), 0},
    {"isTargetArts", reinterpret_cast<VMOCMethodFunc>(&fn_710074C290), 0},
    {"isWater", reinterpret_cast<VMOCMethodFunc>(&fn_710074C320), 0},
    {"isTargetDriverID", reinterpret_cast<VMOCMethodFunc>(&fn_710074C380), 0},
    {"isBladeArts", reinterpret_cast<VMOCMethodFunc>(&fn_710074C430), 0},
    {"isChainTime", reinterpret_cast<VMOCMethodFunc>(&fn_710074C4D0), 0},
    {"isValidAI", reinterpret_cast<VMOCMethodFunc>(&fn_710074C530), 0},
    {"isDead", reinterpret_cast<VMOCMethodFunc>(&fn_710074C590), 0},
    {"isAwaking", reinterpret_cast<VMOCMethodFunc>(&fn_710074C5F0), 0},
    {"playVoice", reinterpret_cast<VMOCMethodFunc>(&fn_710074C650), 0},
    {"getPlayVoice", reinterpret_cast<VMOCMethodFunc>(&fn_710074C6D0), 0},
    {"addKizuna", reinterpret_cast<VMOCMethodFunc>(&fn_710074C720), 0},
    {NULL, NULL, 0},
};

VMOC aiData = {"aiData", &fn_710074C770, aiData_property, aiData_selector};

void ocAiDataRegist() {
    vmOCRegist(&aiData);
}
