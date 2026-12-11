// Switch 2 only: TUnk_E43D70 (see its header). No symbol, RTTI or donor names the class or this unit.
#include "classes/gf/TUnk_E43D70.h"
#include "classes/gf/GfAllocator.h"
#include "classes/gf/GfAllocatorManager.h"
#include "gf/GfObjFactory.h"

namespace gf {

void TUnk_E43D70::fn_710062D820() {
    new (getAllocator(ALLOCATOR(1)), GF_NEW_FILE, GF_NEW_LINE, 8) TUnk_E43D70(getAllocator(ALLOCATOR(0)));
}

void TUnk_E43D70::fn_710062D880() {
    if (s_instance != nullptr) {
        delete s_instance;
    }
}

TUnk_E43D70::~TUnk_E43D70() {
    for (Group& group : m_groups) {
        for (Member& member : group.m_members) {
            if (member.m_created == true) {
                GfObjFactory::destroyObj(member.m_handle);
                member.m_handle = reinterpret_cast<GF_OBJ_HANDLE*>(-1);
                member.m_created = false;
            }
        }
        group.m_current = -1;
        group.m_selected = -1;
        group.m_third = -1;
    }
    m_groups.clear();
}

bool TUnk_E43D70::fn_710062EA20(int set, GF_OBJ_HANDLE*& handle, int& handleSet) {
    if (set >= 5) {
        for (Group& group : m_groups) {
            if (group.m_current < 0) {
                continue;
            }
            for (Member& member : group.m_members) {
                if (member.m_set == set) {
                    Member& current = group.m_members[group.m_current];
                    handle = current.m_handle;
                    handleSet = current.m_set;
                    return true;
                }
            }
        }
    }
    return false;
}

}  // namespace gf
