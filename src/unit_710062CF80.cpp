// Switch 2 only: TUnk_E43D70 (see its header). No symbol, RTTI or donor names the class or this unit.
#include "classes/gf/TUnk_E43D70.h"
#include "classes/gf/GfAllocator.h"
#include "classes/gf/GfAllocatorManager.h"
#include "gf/GfObjFactory.h"

namespace gf {

TUnk_E43D70::Group::Group(mm::mtl::IAllocator* allocator, const mm::mtl::Vector<int>& sets)
    : m_current(-1), m_selected(-1), m_third(-1), m_members(allocator), m_sets(sets) {
    m_members.reserve(m_sets.size() + 1);
}

// out of line: TUnk_E43D70's destructor and constructor call it
TUnk_E43D70::Group::~Group() {}

void TUnk_E43D70::Group::fn_710062D1A0(const Member& member) {
    m_members.push_back(member);
}

bool TUnk_E43D70::Group::fn_710062D620(unsigned int blade,
                                       std::vector<unsigned int, mm::mtl::StlAllocator<unsigned int> >& list) {
    if (blade != 0) {
        for (Member& member : m_members) {
            if (member.m_id == blade) {
                list.reserve(m_members.size());
                for (Member& each : m_members) {
                    unsigned int id = each.m_id;
                    list.push_back(id);
                }
                return true;
            }
        }
    }
    return false;
}

void TUnk_E43D70::fn_710062D820() {
    new (getAllocator(ALLOCATOR(1)), GF_NEW_FILE, GF_NEW_LINE, 8) TUnk_E43D70(getAllocator(ALLOCATOR(0)));
}

void TUnk_E43D70::fn_710062D880() {
    if (s_instance != nullptr) {
        delete s_instance;
    }
}

TUnk_E43D70::TUnk_E43D70(GfAllocator* allocator) : m_allocator(allocator), m_groups(allocator) {
    mm::mtl::Vector<int> sets(allocator);
    sets.push_back(5);
    Group group(m_allocator, sets);
    group.fn_710062D1A0(Member(1113));
    group.fn_710062D1A0(Member(1114));
    m_groups.push_back(group);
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

// The id / handle test sits in the group loop: clang hoists it behind the loop's empty test (cmp; ccmp), which an
// early return ahead of the loop does not give.
int TUnk_E43D70::fn_710062DC80(unsigned int id) {
    for (Group& group : m_groups) {
        if (id != 0) {
            for (Member& member : group.m_members) {
                if (member.m_id == id) {
                    return group.m_members.size();
                }
            }
        }
    }
    return 0;
}

int TUnk_E43D70::fn_710062DD00(GF_OBJ_HANDLE* handle) {
    for (Group& group : m_groups) {
        if (handle != reinterpret_cast<GF_OBJ_HANDLE*>(-1)) {
            for (Member& member : group.m_members) {
                if (member.m_handle == handle) {
                    return group.m_members.size();
                }
            }
        }
    }
    return 0;
}

bool TUnk_E43D70::fn_710062DD80(unsigned int index, int set, unsigned int id, GF_OBJ_HANDLE* handle, bool flag) {
    for (Group& group : m_groups) {
        if (id != 0) {
            for (Member& member : group.m_members) {
                if (member.m_id == id) {
                    group.fn_710062D300(index, set, id, handle, flag);
                    return true;
                }
            }
        }
    }
    return false;
}

bool TUnk_E43D70::fn_710062DE20(GF_OBJ_HANDLE* handle) {
    for (Group& group : m_groups) {
        if (handle != reinterpret_cast<GF_OBJ_HANDLE*>(-1)) {
            for (Member& member : group.m_members) {
                if (member.m_handle == handle) {
                    for (Member& created : group.m_members) {
                        if (created.m_created == true) {
                            GfObjFactory::destroyObj(created.m_handle);
                            created.m_handle = reinterpret_cast<GF_OBJ_HANDLE*>(-1);
                            created.m_created = false;
                        }
                    }
                    group.m_current = -1;
                    group.m_selected = -1;
                    group.m_third = -1;
                    return true;
                }
            }
        }
    }
    return false;
}

bool TUnk_E43D70::fn_710062DF00(unsigned int id) {
    for (Group& group : m_groups) {
        if (id != 0) {
            for (Member& member : group.m_members) {
                if (member.m_id == id) {
                    return true;
                }
            }
        }
    }
    return false;
}

bool TUnk_E43D70::fn_710062E100(GF_OBJ_HANDLE* handle) {
    for (Group& group : m_groups) {
        if (handle != reinterpret_cast<GF_OBJ_HANDLE*>(-1)) {
            for (Member& member : group.m_members) {
                if (member.m_handle == handle) {
                    if (group.m_current >= 0) {
                        group.m_selected = group.m_current;
                        group.m_third = group.m_current;
                        return true;
                    }
                    break;
                }
            }
        }
    }
    return false;
}

bool TUnk_E43D70::fn_710062E180(unsigned int id, GF_OBJ_HANDLE*& handle, int& set) {
    for (Group& group : m_groups) {
        for (Member& member : group.m_members) {
            if (member.m_id == id) {
                handle = member.m_handle;
                set = member.m_set;
                return true;
            }
        }
    }
    return false;
}

bool TUnk_E43D70::fn_710062E1E0(unsigned int id) {
    for (Group& group : m_groups) {
        for (Member& member : group.m_members) {
            if (member.m_id == id) {
                if (member.m_set > 4) {
                    return true;
                }
                break;
            }
        }
    }
    return false;
}

bool TUnk_E43D70::fn_710062E240(unsigned int id, int set, unsigned int& out) {
    for (Group& group : m_groups) {
        if (id != 0) {
            for (Member& member : group.m_members) {
                if (member.m_id == id) {
                    for (Member& other : group.m_members) {
                        if (other.m_set == set) {
                            out = other.m_id;
                            return true;
                        }
                    }
                    break;
                }
            }
        }
    }
    return false;
}

bool TUnk_E43D70::fn_710062E2E0(unsigned int blade, std::vector<unsigned int, mm::mtl::StlAllocator<unsigned int> >& list) {
    bool found = false;
    for (Group& group : m_groups) {
        found = group.fn_710062D620(blade, list);
        if (found) {
            break;
        }
    }
    return found;
}

bool TUnk_E43D70::fn_710062E360(GF_OBJ_HANDLE* handle, int set, GF_OBJ_HANDLE*& out) {
    for (Group& group : m_groups) {
        if (handle != reinterpret_cast<GF_OBJ_HANDLE*>(-1)) {
            for (Member& member : group.m_members) {
                if (member.m_handle == handle) {
                    for (Member& other : group.m_members) {
                        if (other.m_set == set) {
                            out = other.m_handle;
                            return true;
                        }
                    }
                    break;
                }
            }
        }
    }
    return false;
}

bool TUnk_E43D70::fn_710062E400(unsigned int id, int index, unsigned int& out) {
    for (Group& group : m_groups) {
        if (id != 0) {
            for (Member& member : group.m_members) {
                if (member.m_id == id) {
                    out = group.m_members[index].m_id;
                    return true;
                }
            }
        }
    }
    return false;
}

bool TUnk_E43D70::fn_710062E480(unsigned int id, int index, unsigned int& out, int& outSet) {
    for (Group& group : m_groups) {
        if (id != 0) {
            for (Member& member : group.m_members) {
                if (member.m_id == id) {
                    Member& indexed = group.m_members[index];
                    out = indexed.m_id;
                    outSet = indexed.m_set;
                    return true;
                }
            }
        }
    }
    return false;
}

bool TUnk_E43D70::fn_710062E500(GF_OBJ_HANDLE* handle, int index, GF_OBJ_HANDLE*& out, int& outSet) {
    for (Group& group : m_groups) {
        if (handle != reinterpret_cast<GF_OBJ_HANDLE*>(-1)) {
            for (Member& member : group.m_members) {
                if (member.m_handle == handle) {
                    Member& indexed = group.m_members[index];
                    out = indexed.m_handle;
                    outSet = indexed.m_set;
                    return true;
                }
            }
        }
    }
    return false;
}

bool TUnk_E43D70::fn_710062E580(unsigned int id, unsigned int& out) {
    for (Group& group : m_groups) {
        if (id != 0 && group.m_selected >= 0) {
            for (Member& member : group.m_members) {
                if (member.m_id == id) {
                    out = group.m_members[group.m_selected].m_id;
                    return true;
                }
            }
        }
    }
    return false;
}

bool TUnk_E43D70::fn_710062E600(GF_OBJ_HANDLE* handle, GF_OBJ_HANDLE*& out) {
    for (Group& group : m_groups) {
        if (handle != reinterpret_cast<GF_OBJ_HANDLE*>(-1) && group.m_selected >= 0) {
            for (Member& member : group.m_members) {
                if (member.m_handle == handle) {
                    out = group.m_members[group.m_selected].m_handle;
                    return true;
                }
            }
        }
    }
    return false;
}

bool TUnk_E43D70::fn_710062E680(unsigned int id, unsigned int& out, int& outSet) {
    for (Group& group : m_groups) {
        if (id != 0 && group.m_selected >= 0) {
            for (Member& member : group.m_members) {
                if (member.m_id == id) {
                    Member& selected = group.m_members[group.m_selected];
                    out = selected.m_id;
                    outSet = selected.m_set;
                    return true;
                }
            }
        }
    }
    return false;
}

bool TUnk_E43D70::fn_710062E700(GF_OBJ_HANDLE* handle, GF_OBJ_HANDLE*& out, int& outSet) {
    for (Group& group : m_groups) {
        if (handle != reinterpret_cast<GF_OBJ_HANDLE*>(-1) && group.m_selected >= 0) {
            for (Member& member : group.m_members) {
                if (member.m_handle == handle) {
                    Member& selected = group.m_members[group.m_selected];
                    out = selected.m_handle;
                    outSet = selected.m_set;
                    return true;
                }
            }
        }
    }
    return false;
}

bool TUnk_E43D70::fn_710062E780(GF_OBJ_HANDLE* handle, GF_OBJ_HANDLE*& out) {
    for (Group& group : m_groups) {
        if (handle != reinterpret_cast<GF_OBJ_HANDLE*>(-1) && group.m_third >= 0) {
            for (Member& member : group.m_members) {
                if (member.m_handle == handle) {
                    out = group.m_members[group.m_third].m_handle;
                    return true;
                }
            }
        }
    }
    return false;
}

bool TUnk_E43D70::fn_710062E800(unsigned int id, unsigned int& out) {
    for (Group& group : m_groups) {
        if (id != 0 && group.m_current >= 0) {
            for (Member& member : group.m_members) {
                if (member.m_id == id) {
                    out = group.m_members[group.m_current].m_id;
                    return true;
                }
            }
        }
    }
    return false;
}

bool TUnk_E43D70::fn_710062E880(GF_OBJ_HANDLE* handle, GF_OBJ_HANDLE*& out) {
    for (Group& group : m_groups) {
        if (handle != reinterpret_cast<GF_OBJ_HANDLE*>(-1) && group.m_current >= 0) {
            for (Member& member : group.m_members) {
                if (member.m_handle == handle) {
                    out = group.m_members[group.m_current].m_handle;
                    return true;
                }
            }
        }
    }
    return false;
}

bool TUnk_E43D70::fn_710062E900(int set, int& outSet) {
    if (set >= 5) {
        for (Group& group : m_groups) {
            if (group.m_current < 0) {
                continue;
            }
            for (Member& member : group.m_members) {
                if (member.m_set == set) {
                    outSet = group.m_members[group.m_current].m_set;
                    return true;
                }
            }
        }
    }
    return false;
}

bool TUnk_E43D70::fn_710062E980(int set, unsigned int& out, int& outSet) {
    if (set >= 5) {
        for (Group& group : m_groups) {
            if (group.m_current < 0) {
                continue;
            }
            for (Member& member : group.m_members) {
                if (member.m_set == set) {
                    Member& current = group.m_members[group.m_current];
                    out = current.m_id;
                    outSet = current.m_set;
                    return true;
                }
            }
        }
    }
    return false;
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
