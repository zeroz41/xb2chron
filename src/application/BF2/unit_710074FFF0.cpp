// Switch 2 only: the mpAiData script class, the wave battle's twin of aiData (unit_7100652854.cpp): the methods an
// AI script calls on its object (gf::GfWaveBattleAiData), its constructor function (mpAiData(id, index) hands the
// script the GfWaveBattleAiList's data, or a default one) and its registration with the VM (fn_7100751480, which
// pluginRegist calls). The method names are the table's strings; the functions are file statics nothing names
// (fn_ placeholders). Where aiData's method asks btl::Utility, this one asks unit_7100568D60's twin.
#include "gf/FileStaticVec3.h"
#include "vm/yvm2.h"
#include "plugin/PluginRegist.h"
#include "classes/gf/DataParamAcc.h"
#include "classes/gf/unit_710053D8D0.h"
#include "classes/gf/unit_710053DA00.h"
#include "classes/gf/unit_710054C580.h"
#include "classes/gf/unit_71005B6980.h"
#include "gf/GfObjAcc.h"
#include "mm/Vec3.h"
#include "unit_7100568D60.h"

// the handle the AI's getters give for no object
#define INVALID_HANDLE reinterpret_cast<gf::GF_OBJ_HANDLE*>(-1)

// Helpers for the methods' arguments and return values (as in unit_7100652854.cpp; the names are not the
// original's).
static inline int argInt(VMThread* th, int no) {
    return vmArgIntGet(no, vmArgPtrGet(th, no));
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

static inline gf::GfGameWaveBattle* waveBattle() {
    return mm::mtl::PtrSingleton<gf::GfGameWaveBattle>::sys();
}

// mpAiData.IsValid. Not identical yet: clang threads the !valid path through the slot lookup (a second copy of the
// fn_710054D630 / fn_7100556EE0 calls) where the original runs one lookup after the merge.
static int fn_710074FFF0(VMThread* th, gf::GfWaveBattleAiData* data) {
    bool valid = data->isValid() && waveBattle()->fn_710054D420();
    gf::GfWaveBattleObjWatcher::Slot* slot = waveBattle()->fn_710054D630()->fn_7100556EE0(data->getHandle());
    bool result = false;
    if (valid) {
        gf::GfComPropertyWaveEnemy* property = static_cast<gf::GfComPropertyWaveEnemy*>(slot->m_property);
        if ((property->m_flags & 0x101) == 1) {
            result = property->fn_71005B8800();
        }
    }
    retBool(th, result);
    return 1;
}

// mpAiData.GetParam
static int fn_71007500C0(VMThread* th, gf::GfWaveBattleAiData* data) {
    retInt(th, data->getParam(argInt(th, 1)));
    return 1;
}

// mpAiData.SetParam
static int fn_7100750130(VMThread* th, gf::GfWaveBattleAiData* data) {
    int index = argInt(th, 1);
    int value = argInt(th, 2);
    data->setParam(index, value);
    return 0;
}

// mpAiData.setFrameCount
static int fn_71007501A0(VMThread* th, gf::GfWaveBattleAiData* data) {
    data->setFrameCount(argInt(th, 1));
    return 0;
}

// mpAiData.getDiffHeightTarget
static int fn_71007501F0(VMThread* th, gf::GfWaveBattleAiData* data) {
    gf::GF_OBJ_HANDLE* target = data->getHandleTarget();
    retFixed(th, target != INVALID_HANDLE ? fn_7100568EC0(data->getHandle(), target) : 0.0f);
    return 1;
}

// mpAiData.getTargetMeNum
static int fn_7100750270(VMThread* th, gf::GfWaveBattleAiData* data) {
    retInt(th, fn_7100569020(data->getHandle()));
    return 1;
}

// mpAiData.getId
static int fn_71007502C0(VMThread* th, gf::GfWaveBattleAiData* data) {
    retInt(th, fn_7100568D60(data->getHandle()));
    return 1;
}

// mpAiData.getIdTarget
static int fn_7100750310(VMThread* th, gf::GfWaveBattleAiData* data) {
    retInt(th, fn_7100568E50(data->getHandle()));
    return 1;
}

// mpAiData.getDistanceTargetRadiusSub
static int fn_7100750360(VMThread* th, gf::GfWaveBattleAiData* data) {
    float radius = data->getRadius();
    float radiusTarget = data->getRadiusTarget();
    // a 16-byte copy (the Vec3's NEON vector), not the copy constructor's three floats
    mm::Vec3 pos(data->getPosition().vec());
    float distance = (data->getPositionTarget() - pos).length();
    float value = distance - (radius + radiusTarget);
    VMData ret;
    ret.type = VMDATA_FIXED;
    ret.v.f = value;
    vmRetValSet(th, &ret);
    return 1;
}

// mpAiData.getRadius
static int fn_7100750420(VMThread* th, gf::GfWaveBattleAiData* data) {
    retFixed(th, data->getRadius());
    return 1;
}

// mpAiData.getRadiusTarget
static int fn_7100750470(VMThread* th, gf::GfWaveBattleAiData* data) {
    retFixed(th, data->getRadiusTarget());
    return 1;
}

// mpAiData.getTargetDirection
static int fn_71007504C0(VMThread* th, gf::GfWaveBattleAiData* data) {
    gf::GF_OBJ_HANDLE* target = data->getHandleTarget();
    retInt(th, target != INVALID_HANDLE ? fn_710056A4F0(target, data->getHandle()) : 0);
    return 1;
}

// mpAiData.getTargetDirectionCount
static int fn_7100750540(VMThread* th, gf::GfWaveBattleAiData* data) {
    int num = argInt(th, 1);
    gf::GfObjAcc acc(data->getHandle());
    gf::GfObjAcc accTarget(data->getHandleTarget());
    int count;
    if (accTarget.m_obj == NULL) {
        count = 0;
    } else {
        bool mode;
        int type = acc.getType();
        if (type == 3) {
            mode = accTarget.getType() != 5;
        } else if (type == 5) {
            mode = accTarget.getType() != 3;
        } else {
            mode = true;
        }
        count = fn_710056A580(accTarget.getHandle(), num, mode);
    }
    int value = count;
    VMData ret;
    ret.type = VMDATA_INT;
    ret.v.i = value;
    vmRetValSet(th, &ret);
    return 1;
}

// mpAiData.getDirectionCount
static int fn_7100750630(VMThread* th, gf::GfWaveBattleAiData* data) {
    int num = argInt(th, 1);
    int mode = 1;
    if (!vmArgOmitChk(th, 2)) {
        mode = argInt(th, 2);
    }
    retInt(th, fn_710056A580(data->getHandle(), num, mode));
    return 1;
}

// mpAiData.getDirectionTarget
static int fn_71007506E0(VMThread* th, gf::GfWaveBattleAiData* data) {
    gf::GF_OBJ_HANDLE* target = data->getHandleTarget();
    retInt(th, target != INVALID_HANDLE ? fn_710056A4F0(data->getHandle(), target) : 0);
    return 1;
}

// mpAiData.getPartyId
static int fn_7100750760(VMThread* th, gf::GfWaveBattleAiData* data) {
    gf::GfObjAcc acc(data->getHandle());
    int partyId = acc.getPartyID();
    VMData ret;
    ret.type = VMDATA_INT;
    ret.v.i = partyId;
    vmRetValSet(th, &ret);
    return 1;
}

// mpAiData.getWeaponType. The linker folded aiData's identical getWeaponType into this one (aiData's table points
// here), so the symbol at its address carries aiData's signature.
static int fn_71007507C0(VMThread* th, gf::GfWaveBattleAiData* data) {
    gf::DataParamAcc acc(data->getHandle());
    int weaponType = acc.getWeaponType(-1, false);
    VMData ret;
    ret.type = VMDATA_INT;
    ret.v.i = weaponType;
    vmRetValSet(th, &ret);
    return 1;
}

// mpAiData.getDistancePoint
static int fn_7100750830(VMThread* th, gf::GfWaveBattleAiData* data) {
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
        found = fn_710056AAF0(point, pointId);
    } else {
        found = fn_710056AAE0(data->getHandle(), point);
    }
    float distance = -1.0f;
    if (found) {
        mm::Vec3 pos;
        bool valid = true;
        if (toTarget > 0) {
            int targetId = fn_7100568E50(data->getHandle());
            valid = fn_7100568E40(fn_7100568DA0(targetId), pos);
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

// mpAiData.getScoutStartHp
static int fn_71007509B0(VMThread* th, gf::GfWaveBattleAiData* data) {
    retInt(th, data->getScoutStartHp());
    return 1;
}

// mpAiData.getAutoAttackState
static int fn_7100750A00(VMThread* th, gf::GfWaveBattleAiData* data) {
    retInt(th, fn_710056A420(data->getHandle()));
    return 1;
}

// mpAiData.actionArts
static int fn_7100750A50(VMThread* th, gf::GfWaveBattleAiData* data) {
    int arts = argInt(th, 1);
    int arg = -1;
    if (!vmArgOmitChk(th, 2)) {
        arg = argInt(th, 2);
    }
    retBool(th, fn_7100569570(data->getHandle(), arts, arg));
    return 1;
}

// mpAiData.actionAngry
static int fn_7100750B10(VMThread* th, gf::GfWaveBattleAiData* data) {
    int time = argInt(th, 1);
    retBool(th, fn_7100569660(data->getHandle(), time));
    return 1;
}

// mpAiData.actionBladeSend
static int fn_7100750B90(VMThread* th, gf::GfWaveBattleAiData* data) {
    retBool(th, fn_71005696F0(data->getHandle()));
    return 1;
}

// mpAiData.moveChaseTarget
static int fn_7100750BF0(VMThread* th, gf::GfWaveBattleAiData* data) {
    float distance = 0.0f;
    if (!vmArgOmitChk(th, 1)) {
        distance = argInt(th, 1);
    }
    gf::GF_OBJ_HANDLE* target = data->getHandleTarget();
    if (target != INVALID_HANDLE) {
        if (distance <= 0.0f) {
            distance = data->getRadius() + data->getRadiusTarget();
        }
        // the original still asks the target's id, which the move no longer takes
        fn_7100568D60(target);
        if (fn_7100569990(data->getHandle(), distance, 10.0f)) {
            retBool(th, true);
            return 1;
        }
    }
    retBool(th, false);
    return 1;
}

// mpAiData.moveChaseTargetById
static int fn_7100750CE0(VMThread* th, gf::GfWaveBattleAiData* data) {
    int targetId = argInt(th, 1);
    float distance = 0.0f;
    if (!vmArgOmitChk(th, 2)) {
        distance = argInt(th, 2);
    }
    gf::GF_OBJ_HANDLE* target = fn_7100568DA0(targetId);
    if (target != INVALID_HANDLE) {
        if (distance <= 0.0f) {
            distance = data->getRadius() + data->getRadius(target);
        }
        if (fn_7100569990(data->getHandle(), distance, 10.0f)) {
            retBool(th, true);
            return 1;
        }
    }
    retBool(th, false);
    return 1;
}

// mpAiData.moveDirectionTarget
static int fn_7100750E00(VMThread* th, gf::GfWaveBattleAiData* data) {
    int direction = argInt(th, 1);
    int distance = argInt(th, 2);
    int frames = argInt(th, 3);
    gf::GF_OBJ_HANDLE* handle = data->getHandle();
    int targetId = fn_7100568E50(handle);
    bool result = false;
    if (targetId >= 0) {
        float time = frames / 30.0f;
        switch (direction) {
        case 1:
            result = fn_7100569A50(handle, distance, time);
            break;
        case 2:
            result = fn_7100569B30(handle, distance, time);
            break;
        case 3:
            result = fn_7100569C90(handle, distance, time);
            break;
        case 4:
            result = fn_7100569DF0(handle, distance, time);
            break;
        }
    }
    retBool(th, result);
    return 1;
}

// mpAiData.moveStepBack
static int fn_7100750F40(VMThread* th, gf::GfWaveBattleAiData* data) {
    float time = argInt(th, 1) / 30.0f;
    retBool(th, fn_710056A0D0(data->getHandle(), 1000.0f, time));
    return 1;
}

// mpAiData.moveSatellite
static int fn_7100750FE0(VMThread* th, gf::GfWaveBattleAiData* data) {
    int mode = argInt(th, 1);
    int distance = argInt(th, 2);
    bool reverse = mode == 3;
    retBool(th, fn_7100569ED0(data->getHandle(), reverse, distance));
    return 1;
}

// mpAiData.moveStop
static int fn_7100751090(VMThread* th, gf::GfWaveBattleAiData* data) {
    retBool(th, fn_710056A190(data->getHandle(), false));
    return 1;
}

// mpAiData.turnTarget
static int fn_71007510F0(VMThread* th, gf::GfWaveBattleAiData* data) {
    fn_7100569880(data->getHandle());
    return 0;
}

// mpAiData.isFrameCountEnd
static int fn_7100751120(VMThread* th, gf::GfWaveBattleAiData* data) {
    retBool(th, data->isFrameCountEnd());
    return 1;
}

// mpAiData.isMove: an int (1 or 0) where aiData's tells moving and turning apart
static int fn_7100751170(VMThread* th, gf::GfWaveBattleAiData* data) {
    retInt(th, fn_710056A270(data->getHandle(), 2, 0));
    return 1;
}

// mpAiData.isTurn
static int fn_71007511D0(VMThread* th, gf::GfWaveBattleAiData* data) {
    retBool(th, fn_710056A270(data->getHandle(), 4, 0));
    return 1;
}

// mpAiData.isArts
static int fn_7100751230(VMThread* th, gf::GfWaveBattleAiData* data) {
    int arts = argInt(th, 1);
    retBool(th, fn_710056A6C0(data->getHandle(), arts, -1));
    return 1;
}

// mpAiData.isDriverArts
static int fn_71007512B0(VMThread* th, gf::GfWaveBattleAiData* data) {
    int id = argInt(th, 1);
    retBool(th, fn_710056A8A0(data->getHandle(), id, -1));
    return 1;
}

// mpAiData.isTargetArts
// The helper's name is inferred, not the original's: the target is in state 1 or state 5 (aiData's isTargetArts
// form).
static inline bool isArtsState(int targetId) {
    if (fn_710056A270(fn_7100568DA0(targetId), 1, 0)) {
        return true;
    }
    if (fn_710056A270(fn_7100568DA0(targetId), 5, 0)) {
        return true;
    }
    return false;
}
static int fn_7100751330(VMThread* th, gf::GfWaveBattleAiData* data) {
    retBool(th, isArtsState(fn_7100568E50(data->getHandle())));
    return 1;
}

// The data the constructor function hands a script when the list has none for the id (the name is not the
// original's).
static gf::GfWaveBattleAiData s_defaultData;

// mpAiData(id, index): the GfWaveBattleAiList's index-th data of that id (as aiData's; the parameter names are not
// the original's)
static int fn_71007513C0(VMThread* th, void* unused, unsigned long ocId) {
    int id = argInt(th, 1);
    int index = argInt(th, 2);
    gf::GfWaveBattleAiData* data = waveBattle()->fn_710054D600()->fn_710053E6E0(id, index);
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

// The mpAiData script class's properties (none) and methods (the names follow aiData's, which 2.0.0's symbols
// name; these are not the original's).
VMOCProperty mpAiData_property[1];

VMOCMethod mpAiData_selector[] = {
    {"IsValid", reinterpret_cast<VMOCMethodFunc>(&fn_710074FFF0), 0},
    {"GetParam", reinterpret_cast<VMOCMethodFunc>(&fn_71007500C0), 0},
    {"SetParam", reinterpret_cast<VMOCMethodFunc>(&fn_7100750130), 0},
    {"setFrameCount", reinterpret_cast<VMOCMethodFunc>(&fn_71007501A0), 0},
    {"getDiffHeightTarget", reinterpret_cast<VMOCMethodFunc>(&fn_71007501F0), 0},
    {"getTargetMeNum", reinterpret_cast<VMOCMethodFunc>(&fn_7100750270), 0},
    {"getId", reinterpret_cast<VMOCMethodFunc>(&fn_71007502C0), 0},
    {"getIdTarget", reinterpret_cast<VMOCMethodFunc>(&fn_7100750310), 0},
    {"getDistanceTargetRadiusSub", reinterpret_cast<VMOCMethodFunc>(&fn_7100750360), 0},
    {"getRadius", reinterpret_cast<VMOCMethodFunc>(&fn_7100750420), 0},
    {"getRadiusTarget", reinterpret_cast<VMOCMethodFunc>(&fn_7100750470), 0},
    {"getTargetDirection", reinterpret_cast<VMOCMethodFunc>(&fn_71007504C0), 0},
    {"getTargetDirectionCount", reinterpret_cast<VMOCMethodFunc>(&fn_7100750540), 0},
    {"getDirectionCount", reinterpret_cast<VMOCMethodFunc>(&fn_7100750630), 0},
    {"getDirectionTarget", reinterpret_cast<VMOCMethodFunc>(&fn_71007506E0), 0},
    {"getPartyId", reinterpret_cast<VMOCMethodFunc>(&fn_7100750760), 0},
    {"getWeaponType", reinterpret_cast<VMOCMethodFunc>(&fn_71007507C0), 0},
    {"getDistancePoint", reinterpret_cast<VMOCMethodFunc>(&fn_7100750830), 0},
    {"getScoutStartHp", reinterpret_cast<VMOCMethodFunc>(&fn_71007509B0), 0},
    {"getAutoAttackState", reinterpret_cast<VMOCMethodFunc>(&fn_7100750A00), 0},
    {"actionArts", reinterpret_cast<VMOCMethodFunc>(&fn_7100750A50), 0},
    {"actionAngry", reinterpret_cast<VMOCMethodFunc>(&fn_7100750B10), 0},
    {"actionBladeSend", reinterpret_cast<VMOCMethodFunc>(&fn_7100750B90), 0},
    {"moveChaseTarget", reinterpret_cast<VMOCMethodFunc>(&fn_7100750BF0), 0},
    {"moveChaseTargetById", reinterpret_cast<VMOCMethodFunc>(&fn_7100750CE0), 0},
    {"moveDirectionTarget", reinterpret_cast<VMOCMethodFunc>(&fn_7100750E00), 0},
    {"moveStepBack", reinterpret_cast<VMOCMethodFunc>(&fn_7100750F40), 0},
    {"moveSatellite", reinterpret_cast<VMOCMethodFunc>(&fn_7100750FE0), 0},
    {"moveStop", reinterpret_cast<VMOCMethodFunc>(&fn_7100751090), 0},
    {"turnTarget", reinterpret_cast<VMOCMethodFunc>(&fn_71007510F0), 0},
    {"isFrameCountEnd", reinterpret_cast<VMOCMethodFunc>(&fn_7100751120), 0},
    {"isMove", reinterpret_cast<VMOCMethodFunc>(&fn_7100751170), 0},
    {"isTurn", reinterpret_cast<VMOCMethodFunc>(&fn_71007511D0), 0},
    {"isArts", reinterpret_cast<VMOCMethodFunc>(&fn_7100751230), 0},
    {"isDriverArts", reinterpret_cast<VMOCMethodFunc>(&fn_71007512B0), 0},
    {"isTargetArts", reinterpret_cast<VMOCMethodFunc>(&fn_7100751330), 0},
    {NULL, NULL, 0},
};

VMOC mpAiData = {"mpAiData", &fn_71007513C0, mpAiData_property, mpAiData_selector};

void fn_7100751480() {
    vmOCRegist(&mpAiData);
}
