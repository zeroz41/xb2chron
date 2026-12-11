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

using namespace gf;

typedef std::vector<GfWaveBattleObjWatcher::Slot*, mm::mtl::StlAllocator<GfWaveBattleObjWatcher::Slot*> > SlotList;

int fn_7100568D60(GF_OBJ_HANDLE* handle) {
    return GfGameWaveBattle::sys()->fn_710054D630()->fn_7100556E20(handle);
}

GF_OBJ_HANDLE* fn_7100568DA0(int id) {
    GfWaveBattleObjWatcher::Slot* slot = GfGameWaveBattle::sys()->fn_710054D630()->fn_7100556F50(id);
    if (slot) {
        return slot->m_handle;
    }
    return reinterpret_cast<GF_OBJ_HANDLE*>(-1);
}

bool fn_7100568DF0(int id) {
    GfWaveBattleObjWatcher::Slot* slot = GfGameWaveBattle::sys()->fn_710054D630()->fn_7100556F50(id);
    return slot && slot->m_handle != reinterpret_cast<GF_OBJ_HANDLE*>(-1);
}

bool fn_7100568E40(GF_OBJ_HANDLE* handle, mm::Vec3& pos) {
    return btl::Misc::GetObjectTransform(handle, pos, btl::Misc::TRANS_TYPE(0));
}

// the slot index of the target of the object in handle's slot (-1 when it has no slot or no property)
int fn_7100568E50(GF_OBJ_HANDLE* handle) {
    GfWaveBattleObjWatcher::Slot* slot = GfGameWaveBattle::sys()->fn_710054D630()->fn_7100556EE0(handle);
    if (!slot || !slot->m_property) {
        return -1;
    }
    GfTargetProperty* target = slot->m_property->m_target.get();
    return GfGameWaveBattle::sys()->fn_710054D630()->fn_7100556E20(target->m_target);
}

float fn_7100568EC0(GF_OBJ_HANDLE* handle, GF_OBJ_HANDLE* target) {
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

bool fn_710056AAE0(GF_OBJ_HANDLE* handle, mm::Vec3& point) {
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
