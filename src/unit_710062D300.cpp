// Switch 2 only: TUnk_E43D70 (see its header). No symbol, RTTI or donor names the class or this unit.
#include "classes/gf/TUnk_E43D70.h"

namespace gf {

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
