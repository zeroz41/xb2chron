// Switch 2 only: the wave battle's twin of btl::Utility's AI helpers (free functions with no names in any build;
// each keeps its placeholder, see unit_7100568D60.h)
#include "unit_7100568D60.h"
#include "gf/FileStaticVec3.h"  // Switch 2: this unit constructs its two constants
#include "classes/gf/unit_710054C580.h"
#include "classes/gf/unit_71005B6980.h"
#include "classes/gf/unit_71005BA290.h"
#include "classes/gf/unit_71005BF9A0.h"
#include "btl/Misc.h"
#include "gf/GfGameUtil.h"
#include "gf/GfTargetProperty.h"
#include "fw/Allocator.h"
#include "gf/GfObjAcc.h"
#include "gf/GfObjUtil.h"
#include "classes/gf/GfObj.h"
#include "classes/gf/GfComSlot.h"
#include "classes/gf/unit_71005B9C90.h"
#include "mm/Quat.h"
#include "mm/mtl/FixedVector.h"
#include "classes/gf/WaveChrData.h"
#include "classes/gf/WaveAttrChange.h"

using namespace gf;

typedef std::vector<GfWaveBattleObjWatcher::Slot*, mm::mtl::StlAllocator<GfWaveBattleObjWatcher::Slot*> > SlotList;

int fn_7100568D60(gf::GF_OBJ_HANDLE* handle) {
    return GfGameWaveBattle::sys()->fn_710054D630()->fn_7100556E20(handle);
}

gf::GF_OBJ_HANDLE* fn_7100568DA0(int id) {
    GfWaveBattleObjWatcher::Slot* slot = GfGameWaveBattle::sys()->fn_710054D630()->fn_7100556F50(id);
    if (slot) {
        return slot->m_handle;
    }
    return reinterpret_cast<gf::GF_OBJ_HANDLE*>(-1);
}

bool fn_7100568DF0(int id) {
    GfWaveBattleObjWatcher::Slot* slot = GfGameWaveBattle::sys()->fn_710054D630()->fn_7100556F50(id);
    return slot && slot->m_handle != reinterpret_cast<gf::GF_OBJ_HANDLE*>(-1);
}

bool fn_7100568E40(gf::GF_OBJ_HANDLE* handle, mm::Vec3& pos) {
    return btl::Misc::GetObjectTransform(handle, pos, btl::Misc::TRANS_TYPE(0));
}

// the slot index of the target of the object in handle's slot (-1 when it has no slot or no property)
int fn_7100568E50(gf::GF_OBJ_HANDLE* handle) {
    GfWaveBattleObjWatcher::Slot* slot = GfGameWaveBattle::sys()->fn_710054D630()->fn_7100556EE0(handle);
    if (!slot || !slot->m_property) {
        return -1;
    }
    GfTargetProperty* target = slot->m_property->m_target.get();
    return GfGameWaveBattle::sys()->fn_710054D630()->fn_7100556E20(target->m_target);
}

float fn_7100568EC0(gf::GF_OBJ_HANDLE* handle, gf::GF_OBJ_HANDLE* target) {
    mm::Vec3 pos;
    mm::Vec3 targetPos;
    if (!btl::Misc::GetObjectTransform(handle, pos, btl::Misc::TRANS_TYPE(0)) ||
        !btl::Misc::GetObjectTransform(target, targetPos, btl::Misc::TRANS_TYPE(0))) {
        return 3.4028235e+38f;
    }
    return targetPos.y - pos.y;
}

int fn_7100568F40() {
    SlotList slots(fw::Allocator::getProcAllocator());
    slots.reserve(30);
    GfGameWaveBattle::sys()->fn_710054D630()->fn_7100557260(slots);
    int count = 0;
    for (GfWaveBattleObjWatcher::Slot* slot : slots) {
        if (slot->m_property) {
            count += static_cast<GfComPropertyWaveEnemy*>(slot->m_property)->fn_71005B8800();
        }
    }
    return count;
}

// inline (the name is not the original's): the enemy in handle's slot, none for a party member's or an empty one
static GfComPropertyWaveEnemy* getSlotEnemy(gf::GF_OBJ_HANDLE* handle) {
    GfWaveBattleObjWatcher::Slot* slot = GfGameWaveBattle::sys()->fn_710054D630()->fn_7100556EE0(handle);
    if (slot == nullptr || !slot->isEnemy()) {
        return nullptr;
    }
    return static_cast<GfComPropertyWaveEnemy*>(slot->m_property);
}

// inline (the name is not the original's): the property of handle's object as a wave enemy's, none for another kind
static GfComPropertyWaveEnemy* getObjEnemy(gf::GF_OBJ_HANDLE* handle) {
    if (handle == reinterpret_cast<gf::GF_OBJ_HANDLE*>(-1)) {
        return nullptr;
    }
    GfObj* obj = GfObjUtil::getObj(handle);
    if (obj == nullptr) {
        return nullptr;
    }
    return obj->getComponent<GfComPropertyWaveEnemy>(GFCOM_SLOT_PROPERTY);
}

// inline (the name is not the original's): whether the slot's object is down (its id picks the property kind: the
// party's six, the 30 enemies, the gimmick at 66)
static bool isSlotDown(GfWaveBattleObjWatcher::Slot* slot) {
    unsigned int id = slot->m_id;
    if (id < 6) {
        return !static_cast<TUnk_E3FD40*>(slot->m_property)->fn_71005BC0F0();
    }
    if (id - 6 < 30) {
        return !static_cast<GfComPropertyWaveEnemy*>(slot->m_property)->fn_71005B8800();
    }
    if (id == 66) {
        return static_cast<TUnk_E3FD08*>(slot->m_property)->fn_71005BA150();
    }
    return false;
}

// AI_GetAimCharacterNum's twin: how many on the other side target handle
int fn_7100569020(gf::GF_OBJ_HANDLE* handle) {
    int num = 0;
    SlotIndexList list;
    if (fn_7100569120(list, handle, 0, 2) > 0) {
        for (unsigned char index : list) {
            GfWaveBattleObjWatcher::Slot* slot = GfGameWaveBattle::sys()->fn_710054D630()->fn_7100556F50(index);
            if (slot && slot->isUsed() && slot->m_property->m_target.get() &&
                slot->m_property->m_target->m_target == handle) {
                num++;
            }
        }
    }
    return num;
}

// btl::Utility::GetCharacterList's twin: the slot indices of one side (mode 0 the other side's, 1 handle's own, 2 the
// party's) into list; flags 0x2 skips the downed, 0x40 handle itself
int fn_7100569120(SlotIndexList& list, gf::GF_OBJ_HANDLE* handle, int mode, unsigned int flags) {
    int begin = 0;
    int end = 5;
    if (mode != 2) {
        bool isEnemy = GfObjUtil::getObj(handle)->getComponent<TUnk_E3FD40>(GFCOM_SLOT_PROPERTY) == nullptr;
        if (!(mode == 1 && !isEnemy) && !(mode == 0 && isEnemy)) {
            bool other = (mode == 0 && !isEnemy) || (mode == 1 && isEnemy);
            begin = other ? 6 : 0;
            end = other ? 35 : 0;
        }
    }
    for (int i = begin; i <= end; i++) {
        GfWaveBattleObjWatcher::Slot* slot = GfGameWaveBattle::sys()->fn_710054D630()->fn_7100556F50(i);
        if (slot == nullptr || !slot->isUsed()) {
            continue;
        }
        if ((flags & 0x2) && isSlotDown(slot)) {
            continue;
        }
        if ((flags & 0x40) && slot->m_handle == handle) {
            continue;
        }
        list.push_back(i);
    }
    return list.size();
}

// AI_GetHpPercent's twin (a party member's is not asked here)
float fn_7100569450(gf::GF_OBJ_HANDLE* handle) {
    GfWaveBattleObjWatcher::Slot* slot = GfGameWaveBattle::sys()->fn_710054D630()->fn_7100556EE0(handle);
    if (slot && slot->isUsed()) {
        if (slot->m_id < 6) {
            static_cast<TUnk_E3FD40*>(slot->m_property)->fn_71005BC0F0();
        } else {
            GfComPropertyWaveEnemy* enemy = static_cast<GfComPropertyWaveEnemy*>(slot->m_property);
            if (enemy->fn_71005B8800()) {
                return enemy->fn_71005B8720();
            }
        }
    }
    return 0.0f;
}

// AI_GetLevel's twin
int fn_71005694E0(gf::GF_OBJ_HANDLE* handle) {
    GfWaveBattleObjWatcher::Slot* slot = GfGameWaveBattle::sys()->fn_710054D630()->fn_7100556EE0(handle);
    if (slot && slot->isUsed()) {
        if (slot->m_id < 6) {
            static_cast<TUnk_E3FD40*>(slot->m_property)->fn_71005BC0F0();
        } else {
            GfComPropertyWaveEnemy* enemy = static_cast<GfComPropertyWaveEnemy*>(slot->m_property);
            if (enemy->fn_71005B8800()) {
                return enemy->fn_71005B8770();
            }
        }
    }
    return 0;
}

// AI_StartActionArts's twin: takes arts entry arts (the target is not asked)
bool fn_7100569570(gf::GF_OBJ_HANDLE* handle, int arts, int arg) {
    GfComPropertyWaveEnemy* enemy = getSlotEnemy(handle);
    if (enemy == nullptr) {
        return false;
    }
    enemy->fn_71005B9940(arts);
    return true;
}

// AI_IsAngry's twin: the attribute change's 0x14
bool fn_71005695F0(gf::GF_OBJ_HANDLE* handle) {
    GfComPropertyWaveEnemy* enemy = getObjEnemy(handle);
    if (enemy) {
        return enemy->fn_71005B8840();
    }
    return false;
}

// AI_SetAngry's twin
bool fn_7100569660(gf::GF_OBJ_HANDLE* handle, float time) {
    GfComPropertyWaveEnemy* enemy = getObjEnemy(handle);
    if (enemy) {
        enemy->fn_71005B8830(time);
        return true;
    }
    return false;
}

// actionBladeSend: an enemy blade (chara data kind 1) leaves its move
bool fn_71005696F0(gf::GF_OBJ_HANDLE* handle) {
    GfComPropertyWaveEnemy* enemy = getObjEnemy(handle);
    if (enemy && enemy->m_chrData->m_kind == 1) {
        enemy->fn_71005B99C0();
        return true;
    }
    return false;
}

// AI_GetArtsEnemyNum's twin: the living enemies with m_flags bit 3
int fn_7100569780() {
    SlotList slots(fw::Allocator::getProcAllocator());
    slots.reserve(30);
    GfGameWaveBattle::sys()->fn_710054D630()->fn_7100557260(slots);
    int num = 0;
    for (GfWaveBattleObjWatcher::Slot* slot : slots) {
        if (slot->isUsed()) {
            GfComPropertyWaveEnemy* enemy = static_cast<GfComPropertyWaveEnemy*>(slot->m_property);
            if (enemy->fn_71005B8800()) {
                num += (enemy->m_flags >> 3) & 1;
            }
        }
    }
    return num;
}

// AI_TurnTarget's twin: the enemy turns to its target, flattened onto the ground plane
bool fn_7100569880(gf::GF_OBJ_HANDLE* handle) {
    GfComPropertyWaveEnemy* enemy = getSlotEnemy(handle);
    if (enemy == nullptr) {
        return false;
    }
    const mm::Vec3& pos = enemy->fn_71005B7DE0();
    GfObjAcc acc(GfObjUtil::getObj(enemy->m_target->m_target));
    mm::Vec3 offset = acc.getWorldTransform().position - pos;
    offset.y = 0.0f;
    // taken whole from the vector (vec()): the y store stays a lane insert, not a store and reload
    mm::Vec3 dir(offset.vec());
    dir.normalizeEst();
    enemy->fn_71005B9A10(dir);
    return true;
}

// AI_StartMoveTarget's twin: chase the target at distance
bool fn_7100569990(gf::GF_OBJ_HANDLE* handle, float distance, float speed) {
    GfComPropertyWaveEnemy* enemy = getSlotEnemy(handle);
    if (enemy == nullptr) {
        return false;
    }
    gf::GF_OBJ_HANDLE* target = enemy->m_target->m_target;
    enemy->m_moveType = 0;
    enemy->m_moveValue0 = distance;
    enemy->m_moveValue1 = speed;
    enemy->m_followTarget = target;
    enemy->m_followOffset = mm::Vec3::zero;
    enemy->fn_71005B9A50();
    return true;
}

// AI_StartMoveFront's twin: to distance in front of the target (its matrix's z axis)
bool fn_7100569A50(gf::GF_OBJ_HANDLE* handle, float distance, float time) {
    GfComPropertyWaveEnemy* enemy = getSlotEnemy(handle);
    if (enemy == nullptr) {
        return false;
    }
    GfTargetProperty* target = enemy->m_target.get();
    GfObjAcc acc(GfObjUtil::getObj(target->m_target));
    const mm::Mat44& mtx = acc.fn_71006010E0();
    mm::Vec3 front(mtx.m[2][0], mtx.m[2][1], mtx.m[2][2]);
    enemy->m_followTarget = target->m_target;
    enemy->m_moveType = 0;
    enemy->m_moveValue0 = distance;
    enemy->m_moveValue1 = time;
    enemy->m_followOffset = front * distance;
    enemy->fn_71005B9A50();
    return true;
}

// AI_StartMoveLeft's twin: the front turned a quarter about y
bool fn_7100569B30(gf::GF_OBJ_HANDLE* handle, float distance, float time) {
    GfComPropertyWaveEnemy* enemy = getSlotEnemy(handle);
    if (enemy == nullptr) {
        return false;
    }
    GfTargetProperty* target = enemy->m_target.get();
    GfObjAcc acc(GfObjUtil::getObj(target->m_target));
    const mm::Mat44& mtx = acc.fn_71006010E0();
    mm::Vec3 front(mtx.m[2][0], mtx.m[2][1], mtx.m[2][2]);
    mm::Quat turn(0.0f, 0.70710677f, 0.0f, 0.70710677f);
    enemy->m_moveType = 0;
    enemy->m_moveValue0 = distance;
    enemy->m_moveValue1 = time;
    enemy->m_followTarget = target->m_target;
    enemy->m_followOffset = turn.rotate(front * distance);
    enemy->fn_71005B9A50();
    return true;
}

// AI_StartMoveRight's twin
bool fn_7100569C90(gf::GF_OBJ_HANDLE* handle, float distance, float time) {
    GfComPropertyWaveEnemy* enemy = getSlotEnemy(handle);
    if (enemy == nullptr) {
        return false;
    }
    GfTargetProperty* target = enemy->m_target.get();
    GfObjAcc acc(GfObjUtil::getObj(target->m_target));
    const mm::Mat44& mtx = acc.fn_71006010E0();
    mm::Vec3 front(mtx.m[2][0], mtx.m[2][1], mtx.m[2][2]);
    mm::Quat turn(0.0f, -0.70710677f, 0.0f, 0.70710677f);
    enemy->m_moveType = 0;
    enemy->m_moveValue0 = distance;
    enemy->m_moveValue1 = time;
    enemy->m_followTarget = target->m_target;
    enemy->m_followOffset = turn.rotate(front * distance);
    enemy->fn_71005B9A50();
    return true;
}

// AI_StartMoveBack's twin
bool fn_7100569DF0(gf::GF_OBJ_HANDLE* handle, float distance, float time) {
    GfComPropertyWaveEnemy* enemy = getSlotEnemy(handle);
    if (enemy == nullptr) {
        return false;
    }
    GfTargetProperty* target = enemy->m_target.get();
    GfObjAcc acc(GfObjUtil::getObj(target->m_target));
    const mm::Mat44& mtx = acc.fn_71006010E0();
    mm::Vec3 front(mtx.m[2][0], mtx.m[2][1], mtx.m[2][2]);
    enemy->m_moveType = 0;
    enemy->m_followTarget = target->m_target;
    enemy->m_moveValue0 = distance;
    enemy->m_moveValue1 = time;
    enemy->m_followOffset = front * -distance;
    enemy->fn_71005B9A50();
    return true;
}

// AI_StartMoveBackward's twin
bool fn_710056A0D0(gf::GF_OBJ_HANDLE* handle, float distance, float time) {
    GfComPropertyWaveEnemy* enemy = getSlotEnemy(handle);
    if (enemy == nullptr) {
        return false;
    }
    enemy->m_moveType = 1;
    enemy->m_moveValue0 = distance;
    enemy->m_moveValue1 = time;
    enemy->m_followTarget = enemy->m_target->m_target;
    enemy->m_followOffset = mm::Vec3::zero;
    enemy->fn_71005B9A50();
    return true;
}

// AI_MoveStop's twin: an enemy drops its nav goal (a party member's property is looked up but not stopped)
bool fn_710056A190(gf::GF_OBJ_HANDLE* handle, bool flag) {
    GfWaveBattleObjWatcher::Slot* slot = GfGameWaveBattle::sys()->fn_710054D630()->fn_7100556EE0(handle);
    if (slot && slot->isUsed()) {
        GfObj* obj = slot->m_property->getObj();
        if (slot->m_id > 5) {
            obj->findComponent<GfComPropertyWaveEnemy>(GFCOM_SLOT_PROPERTY)->fn_71005B99F0();
            return true;
        }
        obj->getComponent<TUnk_E3FD40>(GFCOM_SLOT_PROPERTY);
    }
    return false;
}

// AI_GetAutoAttackState's twin: whether it is attacking (an enemy's m_flags bit 3, a member's m_state bit 2)
int fn_710056A420(gf::GF_OBJ_HANDLE* handle) {
    GfWaveBattleObjWatcher::Slot* slot = GfGameWaveBattle::sys()->fn_710054D630()->fn_7100556EE0(handle);
    if (slot && slot->isUsed()) {
        GfObj* obj = slot->m_property->getObj();
        if (slot->m_id < 6) {
            return (obj->findComponent<TUnk_E3FD40>(GFCOM_SLOT_PROPERTY)->m_state & 4) != 0;
        }
        return (obj->findComponent<GfComPropertyWaveEnemy>(GFCOM_SLOT_PROPERTY)->m_flags & 8) != 0;
    }
    return false;
}

// AI_GetTargetDirection's twin: works the angle out but answers 3 for every direction
int fn_710056A4F0(gf::GF_OBJ_HANDLE* target, gf::GF_OBJ_HANDLE* handle) {
    mm::Vec3 targetPos;
    mm::Vec3 pos;
    mm::Vec3 dir;
    btl::Misc::GetObjectTransform(target, targetPos, btl::Misc::TRANS_TYPE(0));
    btl::Misc::GetObjectTransform(handle, pos, btl::Misc::TRANS_TYPE(0));
    btl::Misc::GetObjectDirection(handle, dir, true);
    mm::Vec3 toTarget = targetPos - pos;
    btl::Misc::NormalizeXZ(toTarget);
    btl::Misc::CalcAngle(dir, toTarget, true);
    return 3;
}

// AI_CheckCharacterNum's twin: how many of one side handle stands at direction of (every one at 3, as above)
int fn_710056A580(gf::GF_OBJ_HANDLE* handle, int direction, int mode) {
    int num = 0;
    SlotIndexList list;
    if (fn_7100569120(list, handle, mode, 0x42) > 0) {
        mm::Vec3 pos;
        btl::Misc::GetObjectTransform(handle, pos, btl::Misc::TRANS_TYPE(0));
        for (unsigned char index : list) {
            GfWaveBattleObjWatcher::Slot* slot = GfGameWaveBattle::sys()->fn_710054D630()->fn_7100556F50(index);
            if (slot && slot->isUsed()) {
                mm::Vec3 otherPos;
                mm::Vec3 dir;
                btl::Misc::GetObjectTransform(slot->m_handle, otherPos, btl::Misc::TRANS_TYPE(0));
                btl::Misc::GetObjectDirection(slot->m_handle, dir, true);
                mm::Vec3 toHandle = pos - otherPos;
                btl::Misc::NormalizeXZ(toHandle);
                btl::Misc::CalcAngle(dir, toHandle, true);
                num += direction == 3;
            }
        }
    }
    return num;
}

// AI_IsEnableArts's twin: a party member always may; an enemy with m_flags bit 2 when its target (or the target
// slot's) is up
bool fn_710056A6C0(gf::GF_OBJ_HANDLE* handle, int arts, int target) {
    GfWaveBattleObjWatcher::Slot* slot = GfGameWaveBattle::sys()->fn_710054D630()->fn_7100556EE0(handle);
    if (slot == nullptr || !slot->isUsed()) {
        return false;
    }
    if (slot->m_id < 6) {
        return true;
    }
    GfComPropertyWaveEnemy* enemy = static_cast<GfComPropertyWaveEnemy*>(slot->m_property);
    if (!(enemy->m_flags & 4)) {
        return false;
    }
    gf::GF_OBJ_HANDLE* targetHandle = enemy->m_target->m_target;
    if (target >= 0) {
        GfWaveBattleObjWatcher::Slot* targetSlot = GfGameWaveBattle::sys()->fn_710054D630()->fn_7100556F50(target);
        if (targetSlot) {
            if (!targetSlot->isUsed()) {
                return false;
            }
            targetHandle = targetSlot->m_property->m_target->m_target;
        }
    }
    return fn_710056A7C0(targetHandle);
}

// whether handle's object is up: true for one with no slot, by its property for the party, the enemies and the
// gimmick at 66
bool fn_710056A7C0(gf::GF_OBJ_HANDLE* handle) {
    if (handle == reinterpret_cast<gf::GF_OBJ_HANDLE*>(-1)) {
        return false;
    }
    GfWaveBattleObjWatcher::Slot* slot = GfGameWaveBattle::sys()->fn_710054D630()->fn_7100556EE0(handle);
    if (slot == nullptr) {
        return true;
    }
    if (!slot->isUsed()) {
        return false;
    }
    unsigned int id = slot->m_id;
    if (id < 6) {
        return static_cast<TUnk_E3FD40*>(slot->m_property)->fn_71005BC0F0();
    }
    if (id - 6 < 30) {
        return static_cast<GfComPropertyWaveEnemy*>(slot->m_property)->fn_71005B8800();
    }
    if (id == 66) {
        return !static_cast<TUnk_E3FD08*>(slot->m_property)->fn_71005BA150();
    }
    return false;
}

// AI_IsEnableArtsByID's twin: looks the arts id up among the enemy's 16, then asks fn_710056A6C0's question
bool fn_710056A8A0(gf::GF_OBJ_HANDLE* handle, int id, int target) {
    GfComPropertyWaveEnemy* enemy = getSlotEnemy(handle);
    if (enemy == nullptr) {
        return false;
    }
    int index;
    for (index = 0; index < 16; index++) {
        if (enemy->m_arts.fn_71005BF3B0(index).fn_71005BF3C0().m_id == id) {
            break;
        }
    }
    return fn_710056A6C0(handle, index, target);
}

bool fn_710056AAE0(gf::GF_OBJ_HANDLE* handle, mm::Vec3& point) {
    return GfGameUtil::getGmkTargetPointPos(point, handle);
}

bool fn_710056AAF0(mm::Vec3& point, int pointId) {
    return GfGameUtil::getGmkTargetPointPos(point, pointId);
}

unsigned char fn_710056AB00(int id) {
    GfWaveBattleObjWatcher::Slot* slot = GfGameWaveBattle::sys()->fn_710054D630()->fn_7100556F50(id);
    if (!slot) {
        return 0;
    }
    GfComPropertyWaveEnemy* enemy = static_cast<GfComPropertyWaveEnemy*>(slot->m_property);
    if (!(enemy->m_flags & 1) || !enemy->fn_71005B8800()) {
        return 0;
    }
    return enemy->m_reservedA;
}

// havePlayersWithLowHitPoint: whether a party member is up while the party's shared HP rate is under rate
bool fn_710056AB80(float rate) {
    SlotList slots(fw::Allocator::getProcAllocator());
    slots.reserve(6);
    GfGameWaveBattle::sys()->fn_710054D630()->fn_7100557120(slots);
    for (GfWaveBattleObjWatcher::Slot* slot : slots) {
        TUnk_E3FD40* member = static_cast<TUnk_E3FD40*>(slot->m_property);
        if (member && (member->m_state & 1) && member->fn_71005BC0F0() && member->fn_71005BC0B0() < rate) {
            return true;
        }
    }
    return false;
}

bool fn_710056AC90() {
    return GfGameWaveBattle::sys()->fn_710054D590()->m_fever->m_running;
}

bool fn_710056ACC0() {
    SlotList slots(fw::Allocator::getProcAllocator());
    slots.reserve(6);
    GfGameWaveBattle::sys()->fn_710054D630()->fn_7100557120(slots);
    for (GfWaveBattleObjWatcher::Slot* slot : slots) {
        TUnk_E3FD40* member = static_cast<TUnk_E3FD40*>(slot->m_property);
        if (member && (member->m_state & 1) && member->fn_71005BC0F0() && member->m_chrParams.fn_71005BFDA0() &&
            member->fn_71005BBFB0() == 1) {
            return true;
        }
    }
    return false;
}
