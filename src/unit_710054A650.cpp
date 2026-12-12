// Switch 2 only (Mercenaries Plus): GfWaveBattleObjLink and its Impl (see the header). No symbol, RTTI or donor names
// this unit. Its code starts at 0x71005491C0 (the template instances after fn_710054A660 are the ones Impl's code
// makes), so the split's 0x71005491C0..0x710054A650 belongs to this file.
#include "classes/gf/unit_710054C580.h"
#include "classes/gf/GfAllocator.h"
#include "gf/FileStaticVec3.h"  // Switch 2: this unit constructs its two constants

namespace gf {

GfWaveBattleObjLink::GfWaveBattleObjLink(GfAllocator* allocator, GfWaveBattleObjWatcher* watcher,
                                         GfWaveBattleHashTable* table) {
    m_impl = new (allocator, 16, MM_NEW_FILE, MM_NEW_LINE) Impl(allocator, watcher, table);
}

// Impl's constructor (fn_7100549230) is in wip: 2 words apart (the timers' zero stores are scheduled after the goals'
// stores; the original stores them first). Its reserve(6) calls make the two __do_rehash<true> instances.

GfWaveBattleObjLink::~GfWaveBattleObjLink() {
    if (m_impl != nullptr) {
        delete m_impl;
        m_impl = nullptr;
    }
}

GfWaveBattleObjLink::Impl::~Impl() { fn_7100549740(); }

void GfWaveBattleObjLink::fn_7100549720() { m_impl->fn_7100549740(); }

void GfWaveBattleObjLink::Impl::fn_7100549740() {
    m_groups.clear();
    for (TargetMap::value_type& entry : m_targets) {
        delete entry.second;
    }
    m_targets.clear();
    for (Member* member : m_members) {
        delete member;
    }
    m_members.clear();
    m_slots.clear();
}

void GfWaveBattleObjLink::fn_71005499F0() {
    for (bool& moving : m_impl->m_moving) {
        moving = false;
    }
}

void GfWaveBattleObjLink::fn_7100549A00(const ::fw::UpdateInfo& info) { m_impl->fn_7100549A20(info); }

const ::mm::Vec3& GfWaveBattleObjLink::fn_710054A650(int slot) { return m_impl->m_goals[slot]; }

bool GfWaveBattleObjLink::fn_710054A660(int slot) { return m_impl->m_moving[slot]; }

}  // namespace gf
