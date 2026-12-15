#ifndef CLASSES_GF_TUNK_E43D70_H
#define CLASSES_GF_TUNK_E43D70_H

#include "mm/mtl/Vector.h"
#include "mm/mtl/StlAllocator.h"
#include <vector>

namespace gf { class GfAllocator; }

namespace gf {

class GF_OBJ_HANDLE;

// table lbl_7100E43D90 (slots fn_710062EAD0, fn_710062EAF0, an 8-byte object): the base of a class with one instance
// in T::s_instance; its destructor clears it. Its destructors are emitted with the derived class's code (weak, a
// template's), and the GOT loads of s_instance in them are the derived class's (the name is not the original's).
template <typename T>
class GfInstanceHolder {
public:
    // the derived constructor's first store (fn_710062D8A0 sets s_instance before its members)
    GfInstanceHolder() { T::s_instance = static_cast<T*>(this); }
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
        // a blade not yet placed: no set, no object (the constructor's two members are built field by field on one
        // stack slot, not copied from a constant)
        explicit Member(unsigned int id)
            : m_id(id), m_set(-1), m_created(false), m_handle(reinterpret_cast<GF_OBJ_HANDLE*>(-1)) {}
        // user-provided: Group::fn_710062D1A0 and the constructor move members one by one when the list grows, not
        // with memcpy (a trivially copyable member would be relocated with memcpy)
        ~Member() {}
        const unsigned int m_id;  // 0x0: what fn_710062DF00 / fn_710062E580 look up
        int m_set;  // 0x4: what fn_710062E360 / fn_710062EA20 look up
        bool m_created;  // 0x8: the destructor destroys m_handle's object (GfObjFactory::destroyObj) when set
        GF_OBJ_HANDLE* m_handle;  // 0x10
    };
    // one of its 0x50-byte groups (destructor fn_710062D120; the names are not the original's)
    struct Group {
        // fn_710062CF80 (unit_710062CF80; not written): no current, selected or third member, the members on
        // allocator, a copy of sets, room for one member more than sets holds
        Group(mm::mtl::IAllocator* allocator, const mm::mtl::Vector<int>& sets);
        ~Group();
        // Placeholder name (unit_710062D1A0, not written; the constructor adds blades 1113 and 1114 with it). What it
        // does: appends member to m_members
        void fn_710062D1A0(const Member& member);
        // Placeholder name (fn_710062DD80 runs it on the group that lists id; not written). What it does: creates the
        // group's blade objects for handle (GfGameParty::getHandleBlade(index, set), GfObjFactory::createBlade /
        // createDriverWeapon, GfMountManager::createMount) and stores set in the member that lists id
        void fn_710062D300(unsigned int index, int set, unsigned int id, GF_OBJ_HANDLE* handle, bool flag);
        // Placeholder name (fn_710062E2E0 runs it on each group until one answers true; not written). What it does:
        // fills list with the group's blade ids when the group lists blade
        bool fn_710062D620(unsigned int blade, std::vector<unsigned int, mm::mtl::StlAllocator<unsigned int> >& list);
        int m_current;  // 0x0: an index into m_members, -1 for none (fn_710062EA20)
        int m_selected;  // 0x4: an index into m_members, -1 for none (fn_710062E580 / fn_710062E600)
        int m_third;  // 0x8: an index into m_members, -1 for none (fn_710062E780)
        mm::mtl::Vector<Member> m_members;  // 0x10
        // 0x30: the sets the group's blades take (the constructor fn_710062CF80 copies a vector<int> here and reserves
        // one member more than it holds; TUnk_E43D70's constructor passes {5}; the name is not the original's)
        mm::mtl::Vector<int> m_sets;
    };

    // fn_710062D8A0: sets s_instance, keeps the allocator and builds the one group (blades 1113 and 1114, set 5)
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
    // Placeholder names, lookups over the groups (callers: btl::BattleCharacter, btl::BladeChangeManager, btl::UIManager,
    // btl::PlayerParameter, GfGameParty, GfGameUnit::destroyParty). What they do: an id lookup answers false for
    // id 0 and a handle lookup for handle -1.
    // the member count of the first group that lists id / handle, 0 for none
    int fn_710062DC80(unsigned int id);
    int fn_710062DD00(GF_OBJ_HANDLE* handle);
    // runs Group::fn_710062D300 on the first group that lists id (true), false for none
    bool fn_710062DD80(unsigned int index, int set, unsigned int id, GF_OBJ_HANDLE* handle, bool flag);
    // the first group that lists handle destroys the objects its members created and clears its current and selected
    // members (true); false for none
    bool fn_710062DE20(GF_OBJ_HANDLE* handle);
    // the first group that lists handle makes that member its selected one (fn_710062DF80) or its third one
    // (fn_710062E040), true; false for none
    bool fn_710062DF80(GF_OBJ_HANDLE* handle);
    bool fn_710062E040(GF_OBJ_HANDLE* handle);
    // the first group that lists handle makes its current member the selected and the third one when it has one (true)
    bool fn_710062E100(GF_OBJ_HANDLE* handle);
    // the first member with id writes its handle and set (true)
    bool fn_710062E180(unsigned int id, GF_OBJ_HANDLE*& handle, int& set);
    // true when the first member with id has a set above 4
    bool fn_710062E1E0(unsigned int id);
    // the first group that lists id writes the id of its member of the set (true)
    bool fn_710062E240(unsigned int id, int set, unsigned int& out);
    // runs Group::fn_710062D620 on each group until one answers true
    bool fn_710062E2E0(unsigned int blade, std::vector<unsigned int, mm::mtl::StlAllocator<unsigned int> >& list);
    // the first group that lists id / handle writes its member at index (id; id and set; handle and set)
    bool fn_710062E400(unsigned int id, int index, unsigned int& out);
    bool fn_710062E480(unsigned int id, int index, unsigned int& out, int& outSet);
    bool fn_710062E500(GF_OBJ_HANDLE* handle, int index, GF_OBJ_HANDLE*& out, int& outSet);
    // like fn_710062E580 / fn_710062E600 with the group's current member (+0x0)
    bool fn_710062E800(unsigned int id, unsigned int& out);
    bool fn_710062E880(GF_OBJ_HANDLE* handle, GF_OBJ_HANDLE*& out);
    // like fn_710062EA20, writing the current member's set (fn_710062E900) or id and set (fn_710062E980)
    bool fn_710062E900(int set, int& outSet);
    bool fn_710062E980(int set, unsigned int& out, int& outSet);
    static void fn_710062D880();

    // proposed name (lbl_7100E9A2E0): the one instance, set by the constructor
    static TUnk_E43D70* s_instance;

    GfAllocator* m_allocator;  // 0x8: the constructor's allocator (the name is not the original's)
    mm::mtl::Vector<Group> m_groups;  // 0x10 (its allocator at 0x28 is the constructor's; the name is not the original's)
};

}  // namespace gf

#endif
