#include "classes/gf/unit_710054C580.h"
#include "classes/gf/GfAllocator.h"
#include "classes/gf/GfObj.h"
#include "classes/gf/GfComTransform.h"
#include "gf/GfObjUtil.h"

namespace gf {

GfWaveBattleHashTable::GfWaveBattleHashTable(GfAllocator* allocator)
    : m_dropItems(::mm::mtl::StlAllocator<GF_OBJ_HANDLE*>(allocator)),
      m_kind3DropItems(::mm::mtl::StlAllocator<GF_OBJ_HANDLE*>(allocator)),
      m_otherDropItems(::mm::mtl::StlAllocator<GF_OBJ_HANDLE*>(allocator)) {
    m_dropItems.reserve(256);
    m_kind3DropItems.reserve(256);
    m_otherDropItems.reserve(256);
}

GfWaveBattleHashTable::~GfWaveBattleHashTable() {
    m_dropItems.clear();
    m_kind3DropItems.clear();
}

void GfWaveBattleHashTable::fn_7100548470(GF_OBJ_HANDLE* handle) { m_dropItems.insert(handle); }

void GfWaveBattleHashTable::fn_71005484A0(GF_OBJ_HANDLE* handle) { m_kind3DropItems.insert(handle); }

void GfWaveBattleHashTable::fn_71005484D0(GF_OBJ_HANDLE* handle) { m_otherDropItems.insert(handle); }

void GfWaveBattleHashTable::fn_7100548500(GF_OBJ_HANDLE* handle) { m_dropItems.erase(handle); }

void GfWaveBattleHashTable::fn_7100548570(GF_OBJ_HANDLE* handle) { m_kind3DropItems.erase(handle); }

void GfWaveBattleHashTable::fn_71005485E0(GF_OBJ_HANDLE* handle) { m_otherDropItems.erase(handle); }

GfWaveBattleHashTable::HandleSet& GfWaveBattleHashTable::fn_7100548650() { return m_dropItems; }

GfWaveBattleHashTable::HandleSet& GfWaveBattleHashTable::fn_7100548660() { return m_kind3DropItems; }

GfWaveBattleHashTable::HandleSet& GfWaveBattleHashTable::fn_7100548670() { return m_otherDropItems; }

bool GfWaveBattleHashTable::fn_7100548680(const ::mm::Vec3& pos, GF_OBJ_HANDLE*& handle, float& distanceSq) {
    handle = reinterpret_cast<GF_OBJ_HANDLE*>(-1);
    distanceSq = 0.0f;
    float nearest = 3.4028235e+38f;
    for (HandleSet::iterator it = m_dropItems.begin(); it != m_dropItems.end(); ++it) {
        GfObj* obj = GfObjUtil::getObj(*it);
        if (obj == nullptr) {
            continue;
        }
        GfComTransform* transform = obj->getComponent<GfComTransform>(GFCOM_SLOT_TRANSFORM);
        if (transform == nullptr) {
            continue;
        }
        ::mm::Vec3 d = transform->getPosition() - pos;
        float lenSq = d.dot(d);
        if (lenSq <= nearest) {
            handle = *it;
            distanceSq = lenSq;
            nearest = lenSq;
        }
    }
    return handle != reinterpret_cast<GF_OBJ_HANDLE*>(-1);
}

bool GfWaveBattleHashTable::fn_7100548780(const ::mm::Vec3& pos, GF_OBJ_HANDLE*& handle, float& distanceSq) {
    handle = reinterpret_cast<GF_OBJ_HANDLE*>(-1);
    distanceSq = 0.0f;
    float nearest = 3.4028235e+38f;
    for (HandleSet::iterator it = m_kind3DropItems.begin(); it != m_kind3DropItems.end(); ++it) {
        GfObj* obj = GfObjUtil::getObj(*it);
        if (obj == nullptr) {
            continue;
        }
        GfComTransform* transform = obj->getComponent<GfComTransform>(GFCOM_SLOT_TRANSFORM);
        if (transform == nullptr) {
            continue;
        }
        ::mm::Vec3 d = transform->getPosition() - pos;
        float lenSq = d.dot(d);
        if (lenSq <= nearest) {
            handle = *it;
            distanceSq = lenSq;
            nearest = lenSq;
        }
    }
    return handle != reinterpret_cast<GF_OBJ_HANDLE*>(-1);
}

}  // namespace gf
