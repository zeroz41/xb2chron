// Switch 2 only: the playerData script class, mpAiData's companion for the wave battle's party members
// (unit_710074FFF0.cpp): the methods a player script calls on its object (a gf::GfWaveBattleAiData whose handle
// is a party member), its constructor function (playerData(id, index) hands the script the GfWaveBattleAiList's
// data) and its registration with the VM (fn_7100752270, which pluginRegist calls). The method names are the
// table's strings; the functions are file statics nothing names (fn_ placeholders). Switch 1 has no playerData
// (no string, table or callee of it in archive/switch1 or 2.0.0). Most methods ask the member's property
// (gf::TUnk_E3FD40) through the battle's object watcher.
#include "vm/yvm2.h"
#include "plugin/PluginRegist.h"
#include "classes/gf/unit_710053D8D0.h"
#include "classes/gf/unit_710053DA00.h"
#include "classes/gf/unit_710054C580.h"
#include "classes/gf/unit_71005BA290.h"
#include "gf/GfTargetProperty.h"
#include "mm/Vec3.h"
#include "unit_7100568D60.h"

// Helpers for the methods' arguments and return values (as in unit_710074FFF0.cpp; the names are not the
// original's).
static inline int argInt(VMThread* th, int no) {
    return vmArgIntGet(no, vmArgPtrGet(th, no));
}
static inline float argFixed(VMThread* th, int no) {
    return vmArgFixedGet(no, vmArgPtrGet(th, no));
}
static inline void retBool(VMThread* th, bool value) {
    VMData ret = {};
    ret.type = value ? VMDATA_TRUE : VMDATA_FALSE;
    vmRetValSet(th, &ret);
}
static inline void retInt(VMThread* th, int value) {
    VMData ret = {};
    ret.type = VMDATA_INT;
    ret.v.i = value;
    vmRetValSet(th, &ret);
}
static inline void retFixed(VMThread* th, float value) {
    VMData ret = {};
    ret.type = VMDATA_FIXED;
    ret.v.f = value;
    vmRetValSet(th, &ret);
}

static inline gf::GfGameWaveBattle* waveBattle() {
    return mm::mtl::PtrSingleton<gf::GfGameWaveBattle>::sys();
}

// The party member's property: its object watcher slot's (the name is not the original's).
static inline gf::TUnk_E3FD40* playerProperty(gf::GfWaveBattleAiData* data) {
    return static_cast<gf::TUnk_E3FD40*>(waveBattle()->fn_710054D630()->fn_7100556EE0(data->getHandle())->m_property);
}

// The way from the member to its target on the ground (the height dropped; the name is not the original's).
static inline mm::Vec3 targetOffsetXZ(gf::GfWaveBattleAiData* data) {
    const mm::Vec3& pos = data->getPosition();
    mm::Vec3 offset = data->getPositionTarget() - pos;
    offset.y = 0.0f;
    return offset;
}

// playerData.calculateDistanceToTarget
static int fn_7100751510(VMThread* th, gf::GfWaveBattleAiData* data) {
    retFixed(th, targetOffsetXZ(data).length());
    return 1;
}

// playerData.canAttack
static int fn_71007515C0(VMThread* th, gf::GfWaveBattleAiData* data) {
    retBool(th, playerProperty(data)->m_state & 2);
    return 1;
}

// playerData.canUseRoleArts: the role arts trigger is ready
static int fn_7100751650(VMThread* th, gf::GfWaveBattleAiData* data) {
    retBool(th, playerProperty(data)->m_soundTriggers[0].m_ready);
    return 1;
}

// playerData.getAttackRadius
static int fn_71007516E0(VMThread* th, gf::GfWaveBattleAiData* data) {
    retFixed(th, playerProperty(data)->fn_71005BC350());
    return 1;
}

// playerData.getDestinationType
static int fn_7100751770(VMThread* th, gf::GfWaveBattleAiData* data) {
    retInt(th, playerProperty(data)->m_destinationType);
    return 1;
}

// playerData.getId
static int fn_7100751800(VMThread* th, gf::GfWaveBattleAiData* data) {
    retInt(th, fn_7100568D60(data->getHandle()));
    return 1;
}

// playerData.getLowHitPointRatio
static int fn_7100751860(VMThread* th, gf::GfWaveBattleAiData* data) {
    retFixed(th, playerProperty(data)->fn_71005BC3B0());
    return 1;
}

// playerData.getSearchRadius
static int fn_71007518F0(VMThread* th, gf::GfWaveBattleAiData* data) {
    retFixed(th, playerProperty(data)->fn_71005BC3D0());
    return 1;
}

// playerData.getTargetingEnemyId
static int fn_7100751980(VMThread* th, gf::GfWaveBattleAiData* data) {
    retInt(th, fn_7100568D60(playerProperty(data)->m_target->m_target));
    return 1;
}

// playerData.isAttacking
static int fn_7100751A10(VMThread* th, gf::GfWaveBattleAiData* data) {
    retBool(th, playerProperty(data)->m_state & 4);
    return 1;
}

// playerData.isFacingTargetEnemy: the member's direction within about 20 degrees of its target's on the ground
static int fn_7100751AA0(VMThread* th, gf::GfWaveBattleAiData* data) {
    mm::Vec3 offset = targetOffsetXZ(data);
    mm::Vec3 toTarget(offset.vec());
    toTarget.normalizeEst();
    mm::Vec3 dir;
    data->fn_710053DCE0(dir);
    bool facing = dir.dot(toTarget) >= 0.93969262f;  // cos 20 degrees
    VMData ret = {};
    ret.type = facing ? VMDATA_TRUE : VMDATA_FALSE;
    vmRetValSet(th, &ret);
    return 1;
}

// playerData.isTargetedByEnemy (VMData spelled out here, not retBool: the helper call changes the original's
// register use; written inline it matches, likewise in isFacingTargetEnemy and isValid)
static int fn_7100751BA0(VMThread* th, gf::GfWaveBattleAiData* data) {
    // 0 < count, not count > 0: gives the original's cmp #1 / lt
    bool targeted = 0 < fn_7100569020(data->getHandle());
    VMData ret = {};
    ret.type = targeted ? VMDATA_TRUE : VMDATA_FALSE;
    vmRetValSet(th, &ret);
    return 1;
}

// playerData.isTargetingEnemy
static int fn_7100751C00(VMThread* th, gf::GfWaveBattleAiData* data) {
    retBool(th, fn_7100568E50(data->getHandle()) >= 0);
    return 1;
}

// playerData.isValid
static int fn_7100751C60(VMThread* th, gf::GfWaveBattleAiData* data) {
    bool valid = (waveBattle()->fn_710054D420() || waveBattle()->fn_710054D400()) && data->isValid() &&
                 (playerProperty(data)->m_state & 1) && playerProperty(data)->fn_71005BC0F0();
    VMData ret = {};
    ret.type = valid ? VMDATA_TRUE : VMDATA_FALSE;
    vmRetValSet(th, &ret);
    return 1;
}

// playerData.requestAttackCommand
static int fn_7100751D50(VMThread* th, gf::GfWaveBattleAiData* data) {
    playerProperty(data)->fn_71005BC3F0();
    return 0;
}

// playerData.requestGuardCommand
static int fn_7100751DB0(VMThread* th, gf::GfWaveBattleAiData* data) {
    playerProperty(data)->fn_71005BC450();
    return 0;
}

// playerData.requestIdleCommand
static int fn_7100751E10(VMThread* th, gf::GfWaveBattleAiData* data) {
    playerProperty(data)->fn_71005BC4B0();
    return 0;
}

// playerData.requestLookAtEnemy
static int fn_7100751E70(VMThread* th, gf::GfWaveBattleAiData* data) {
    mm::Vec3 offset = targetOffsetXZ(data);
    mm::Vec3 toTarget(offset.vec());
    toTarget.normalizeEst();
    playerProperty(data)->fn_71005BC4F0(toTarget);
    return 0;
}

// playerData.requestMoveCommand
static int fn_7100751F40(VMThread* th, gf::GfWaveBattleAiData* data) {
    playerProperty(data)->fn_71005BC550();
    return 0;
}

// playerData.requestRoleArtsCommand
static int fn_7100751FA0(VMThread* th, gf::GfWaveBattleAiData* data) {
    playerProperty(data)->fn_71005BC6A0();
    return 0;
}

// playerData.searchForNearby(kind, radius)
static int fn_7100752000(VMThread* th, gf::GfWaveBattleAiData* data) {
    int kind = argInt(th, 1);
    float radius = argFixed(th, 2);
    retBool(th, playerProperty(data)->fn_71005BC860(kind, radius));
    return 1;
}

// playerData.setDestinationType(type)
static int fn_71007520E0(VMThread* th, gf::GfWaveBattleAiData* data) {
    int type = argInt(th, 1);
    playerProperty(data)->m_destinationType = type;
    return 0;
}

// playerData.updateTargetEnemy
static int fn_7100752160(VMThread* th, gf::GfWaveBattleAiData* data) {
    playerProperty(data)->fn_71005BBBC0();
    return 0;
}

// playerData(id, index): the GfWaveBattleAiList's index-th data of that id (as mpAiData's, without its default
// data; the parameter names are not the original's)
static int fn_71007521C0(VMThread* th, void* unused, unsigned long ocId) {
    int id = argInt(th, 1);
    int index = argInt(th, 2);
    gf::GfWaveBattleAiData* data = waveBattle()->fn_710054D600()->fn_710053E6E0(id, index);
    VMData ret = {};
    ret.type = VMDATA_OC;
    ret.hi = ocId;
    ret.v.obj = data;
    vmRetValSet(th, &ret);
    return 1;
}

// The playerData script class's properties (none) and methods (the names are the table's strings).
VMOCProperty playerData_property[1];

VMOCMethod playerData_selector[] = {
    {"calculateDistanceToTarget", reinterpret_cast<VMOCMethodFunc>(&fn_7100751510), 0},
    {"canAttack", reinterpret_cast<VMOCMethodFunc>(&fn_71007515C0), 0},
    {"canUseRoleArts", reinterpret_cast<VMOCMethodFunc>(&fn_7100751650), 0},
    {"getAttackRadius", reinterpret_cast<VMOCMethodFunc>(&fn_71007516E0), 0},
    {"getDestinationType", reinterpret_cast<VMOCMethodFunc>(&fn_7100751770), 0},
    {"getId", reinterpret_cast<VMOCMethodFunc>(&fn_7100751800), 0},
    {"getLowHitPointRatio", reinterpret_cast<VMOCMethodFunc>(&fn_7100751860), 0},
    {"getSearchRadius", reinterpret_cast<VMOCMethodFunc>(&fn_71007518F0), 0},
    {"getTargetingEnemyId", reinterpret_cast<VMOCMethodFunc>(&fn_7100751980), 0},
    {"isAttacking", reinterpret_cast<VMOCMethodFunc>(&fn_7100751A10), 0},
    {"isFacingTargetEnemy", reinterpret_cast<VMOCMethodFunc>(&fn_7100751AA0), 0},
    {"isTargetedByEnemy", reinterpret_cast<VMOCMethodFunc>(&fn_7100751BA0), 0},
    {"isTargetingEnemy", reinterpret_cast<VMOCMethodFunc>(&fn_7100751C00), 0},
    {"isValid", reinterpret_cast<VMOCMethodFunc>(&fn_7100751C60), 0},
    {"requestAttackCommand", reinterpret_cast<VMOCMethodFunc>(&fn_7100751D50), 0},
    {"requestGuardCommand", reinterpret_cast<VMOCMethodFunc>(&fn_7100751DB0), 0},
    {"requestIdleCommand", reinterpret_cast<VMOCMethodFunc>(&fn_7100751E10), 0},
    {"requestLookAtEnemy", reinterpret_cast<VMOCMethodFunc>(&fn_7100751E70), 0},
    {"requestMoveCommand", reinterpret_cast<VMOCMethodFunc>(&fn_7100751F40), 0},
    {"requestRoleArtsCommand", reinterpret_cast<VMOCMethodFunc>(&fn_7100751FA0), 0},
    {"searchForNearby", reinterpret_cast<VMOCMethodFunc>(&fn_7100752000), 0},
    {"setDestinationType", reinterpret_cast<VMOCMethodFunc>(&fn_71007520E0), 0},
    {"updateTargetEnemy", reinterpret_cast<VMOCMethodFunc>(&fn_7100752160), 0},
    {NULL, NULL, 0},
};

VMOC playerData = {"playerData", &fn_71007521C0, playerData_property, playerData_selector};

void fn_7100752270() {
    vmOCRegist(&playerData);
}
