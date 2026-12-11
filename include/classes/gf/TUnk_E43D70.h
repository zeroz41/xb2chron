#ifndef CLASSES_GF_TUNK_E43D70_H
#define CLASSES_GF_TUNK_E43D70_H

#include "mm/mtl/Vector.h"

namespace gf { class GfAllocator; }

namespace gf {

class GF_OBJ_HANDLE;

// table lbl_7100E43D90 (slots fn_710062EAD0, fn_710062EAF0, an 8-byte object): the base of a class with one instance
// in T::s_instance; its destructor clears it. Its destructors are emitted with the derived class's code (weak, a
// template's), and the GOT loads of s_instance in them are the derived class's (the name is not the original's).
template <typename T>
class GfInstanceHolder {
public:
    virtual ~GfInstanceHolder() { T::s_instance = nullptr; }
};

// table 0x7100E43D70. Placeholder name: a class new in Switch 2 (unit_710062D300), vtable lbl_7100E43D70 (no RTTI; slots fn_710062DB20,
// fn_710062DC50). Its constructor fn_710062D8A0 stores this in s_instance, stores the vtable and an allocator (+0x8,
// +0x28) and clears the group list (+0x10-+0x20: 0x50-byte groups); fn_710062DB20 resets the vtable and frees each
// group's list, so it is the destructor. fn_710062EAF0 clears s_instance.
class TUnk_E43D70 : public GfInstanceHolder<TUnk_E43D70> {
public:
    // one of a group's 0x18-byte members (the destructor destroys the object of each member with m_created; the
    // names are not the original's)
    struct Member {
        unsigned int m_id;  // 0x0: what fn_710062DF00 / fn_710062E580 look up
        int m_set;  // 0x4: what fn_710062E360 / fn_710062EA20 look up
        bool m_created;  // 0x8: the destructor destroys m_handle's object (GfObjFactory::destroyObj) when set
        GF_OBJ_HANDLE* m_handle;  // 0x10
    };
    // one of its 0x50-byte groups (destructor fn_710062D120; the names are not the original's)
    struct Group {
        ~Group();
        int m_current;  // 0x0: an index into m_members, -1 for none (fn_710062EA20)
        int m_selected;  // 0x4: an index into m_members, -1 for none (fn_710062E580 / fn_710062E600)
        int m_third;  // 0x8: an index into m_members, -1 for none (fn_710062E780)
        mm::mtl::Vector<Member> m_members;  // 0x10
        unsigned char pad_30[0x20];
    };

    // fn_710062D8A0 (not written): sets s_instance, keeps the allocator and builds the groups
    explicit TUnk_E43D70(GfAllocator* allocator);
    // fn_710062DB20: destroys the objects the groups created, then the groups
    ~TUnk_E43D70() override;
    // Placeholder name. What it does: for the first group with a selected member (+0x4 >= 0) that lists id (its
    // 0x18-byte members from +0x10 to +0x18 start with an id), writes the selected member's id to out and answers
    // true; false for id 0 or no such group. gf::DataObjDriver's blade getters run the driver's blade through it.
    bool fn_710062E580(unsigned int id, unsigned int& out);
    // Placeholder name (unit_710062D300, 0x80 bytes; DataParamAcc::fn_71002A5040 calls it). What it does: like
    // fn_710062E580, also writing the selected member's set (its +0x4) to outSet
    bool fn_710062E680(unsigned int id, unsigned int& out, int& outSet);
    // Placeholder name (unit_710062D300, 0x64 bytes). What it does: true when any group lists id (one of its 0x18-byte
    // members from +0x10 to +0x18 starts with it); false for id 0 or no groups. SCOM_ACHIEV_INC::fn_710064E540 asks it
    // before fn_710062E580 for each blade it counts.
    bool fn_710062DF00(unsigned int id);
    // Placeholder names (GfGameParty::getHandleBlade calls them). What they do: fn_710062EA20, for a blade set above 4:
    // the first group with a current member (+0 >= 0) that lists the set (a member's +0x4) writes that current
    // member's handle (+0x10) and set and answers true. fn_710062E360: the first group that lists handle writes its
    // member of the set. fn_710062E600: the first group with a selected member (+0x4 >= 0) that lists handle writes
    // the selected member's handle. Each answers false (out untouched) when nothing is found.
    bool fn_710062EA20(int set, GF_OBJ_HANDLE*& handle, int& handleSet);
    bool fn_710062E360(GF_OBJ_HANDLE* handle, int set, GF_OBJ_HANDLE*& out);
    bool fn_710062E600(GF_OBJ_HANDLE* handle, GF_OBJ_HANDLE*& out);
    // Placeholder name (GfGameParty::gevChangeBlade calls it on the blade getHandleBlade gives, then mounts what it
    // wrote). What it does: like fn_710062E600 with the group's member at +0x8 (>= 0): the first such group that lists
    // handle writes that member's handle and answers true; false (out untouched) when nothing is found.
    bool fn_710062E780(GF_OBJ_HANDLE* handle, GF_OBJ_HANDLE*& out);
    // Placeholder name (GfGameParty::fn_7100316D90 calls it). What it does: like fn_710062E600 (the group's member at
    // +0x4, >= 0), also writing that member's set (+0x4) to outSet
    bool fn_710062E700(GF_OBJ_HANDLE* handle, GF_OBJ_HANDLE*& out, int& outSet);

    // Placeholder names (GfManager::initialize calls fn_710062D820 right after GfObjManager::build, and
    // GfManager::finalize calls fn_710062D880 right after GfSound::destroy). What they do: fn_710062D820 constructs
    // the instance (0x30 bytes from allocator 1, handed allocator 0); fn_710062D880 deletes it when there is one.
    static void fn_710062D820();
    static void fn_710062D880();

    // proposed name (lbl_7100E9A2E0): the one instance, set by the constructor
    static TUnk_E43D70* s_instance;

    void* m_allocator;  // 0x8: the constructor's allocator (the name is not the original's)
    mm::mtl::Vector<Group> m_groups;  // 0x10 (its allocator at 0x28 is the constructor's; the name is not the original's)
};

}  // namespace gf

#endif
