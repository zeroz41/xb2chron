// Switch 2 only (Mercenaries Plus): GfWaveBattleEffectWorks, the wave party's effect works, their bond modifiers,
// listeners and kizuna lines (see its header). No symbol, RTTI or donor names the class or this unit.
#include "classes/gf/unit_710054C580.h"
#include "classes/gf/unit_71005519A0.h"
#include "classes/gf/unit_71005BA290.h"

namespace gf {

GfWaveBattleEffectWorks::GfWaveBattleEffectWorks(::mm::mtl::IAllocator* allocator)
    : m_allocator(allocator),
      m_bonds(::mm::mtl::StlAllocator<Bond>(allocator)),
      m_works(::mm::mtl::StlAllocator<WorkMap::value_type>(allocator)),
      m_modifierLists(::mm::mtl::StlAllocator<ModifierListMap::value_type>(allocator)),
      m_links(::mm::mtl::StlAllocator<Link*>(allocator)),
      m_listeners(::mm::mtl::StlAllocator<ListenerMap::value_type>(allocator)),
      m_linkLists(::mm::mtl::StlAllocator<LinkListMap::value_type>(allocator)) {
    m_works.reserve(8);
    m_modifierLists.reserve(8);
    m_links.reserve(32);
    m_listeners.reserve(8);
    m_linkLists.reserve(8);
}

GfWaveBattleEffectWorks::~GfWaveBattleEffectWorks() {
    fn_7100552600();
}

void GfWaveBattleEffectWorks::fn_7100552600() {
    for (LinkListMap::value_type& entry : m_linkLists) {
        if (entry.second != nullptr) {
            delete entry.second;
            entry.second = nullptr;
        }
    }
    m_linkLists.clear();
    m_listeners.clear();
    for (Link*& link : m_links) {
        if (link != nullptr) {
            delete link;
            link = nullptr;
        }
    }
    m_links.clear();
    for (ModifierListMap::value_type& entry : m_modifierLists) {
        if (entry.second != nullptr) {
            delete entry.second;
            entry.second = nullptr;
        }
    }
    m_modifierLists.clear();
    for (WorkMap::value_type& entry : m_works) {
        if (entry.second != nullptr) {
            delete entry.second;
            entry.second = nullptr;
        }
    }
    m_works.clear();
    m_bonds.clear();
}

void GfWaveBattleEffectWorks::fn_7100552B60() {
    for (Link* link : m_links) {
        link->fn_7100551F90();
    }
}

WaveEffectWork* GfWaveBattleEffectWorks::fn_71005533C0(unsigned short id, const WaveEffectParam& param,
                                                       IWaveEffectListener* listener) {
    return fn_71005533E0(id, param, listener);
}

void GfWaveBattleEffectWorks::addListener(unsigned short id, IWaveEffectListener* listener) {
    m_listeners.emplace(id, listener);
    listener->fn_71005BCEA0();
}

WaveEffectWork* GfWaveBattleEffectWorks::fn_71005533E0(unsigned short id, const WaveEffectParam& param,
                                                       IWaveEffectListener* listener) {
    WorkMap::iterator found = m_works.find(id);
    if (found != m_works.end()) {
        return found->second;
    }
    WaveEffectWork* work = new (m_allocator, 16, MM_NEW_FILE, MM_NEW_LINE) WaveEffectWork(m_allocator, param);
    m_works.emplace(id, work);
    for (const Bond& bond : m_bonds) {
        if (bond.m_id != id) {
            continue;
        }
        WaveEffectWork::Modifier* modifier = work->fn_71005511F0(bond.m_type, bond.m_value, bond.m_coefficient);
        for (unsigned short blade : bond.m_blades) {
            if (blade == 0) {
                continue;
            }
            ModifierList* list = nullptr;
            ModifierListMap::iterator it = m_modifierLists.find(blade);
            if (it != m_modifierLists.end()) {
                list = it->second;
            } else {
                list = new (m_allocator, 16, MM_NEW_FILE, MM_NEW_LINE)
                    ModifierList(::mm::mtl::StlAllocator<WaveEffectWork::Modifier*>(m_allocator));
                list->reserve(32);
                m_modifierLists.emplace(blade, list);
            }
            list->push_back(modifier);
        }
        addListener(id, listener);
        fn_7100553D20(id, bond.m_blades);
    }
    return work;
}

void GfWaveBattleEffectWorks::fn_71005538C0(unsigned short id) {
    ModifierListMap::iterator it = m_modifierLists.find(id);
    if (it != m_modifierLists.end()) {
        for (WaveEffectWork::Modifier* modifier : *it->second) {
            modifier->m_on = false;
        }
    }
    fn_7100553A20(id);
    fn_7100553B80();
}

void GfWaveBattleEffectWorks::fn_7100553A20(unsigned short id) {
    LinkListMap::iterator it = m_linkLists.find(id);
    if (it != m_linkLists.end()) {
        for (Link* link : *it->second) {
            link->fn_7100551F40();
        }
    }
}

void GfWaveBattleEffectWorks::fn_7100553B80() {
    for (WorkMap::iterator work = m_works.begin(); work != m_works.end(); ++work) {
        if (!work->second->fn_7100551BE0()) {
            ListenerMap::iterator it = m_listeners.find(work->first);
            if (it != m_listeners.end()) {
                it->second->fn_71005BCF30();
                m_listeners.erase(it);
            }
        }
    }
}

void GfWaveBattleEffectWorks::fn_7100553D20(unsigned short id, const unsigned short (&blades)[3]) {
    for (unsigned short other : blades) {
        if (other == 0 || other == id) {
            continue;
        }
        Link* link = nullptr;
        for (Link* candidate : m_links) {
            if (candidate->joins(id, other)) {
                link = candidate;
                break;
            }
        }
        if (link == nullptr) {
            link = new (m_allocator, 16, MM_NEW_FILE, MM_NEW_LINE) Link(this, id, other);
            link->fn_7100551D70();
            m_links.push_back(link);
        }
        LinkList* list = nullptr;
        LinkListMap::iterator it = m_linkLists.find(id);
        if (it != m_linkLists.end()) {
            list = it->second;
        } else {
            list = new (m_allocator, 16, MM_NEW_FILE, MM_NEW_LINE)
                LinkList(::mm::mtl::StlAllocator<Link*>(m_allocator));
            list->reserve(32);
            m_linkLists.emplace(id, list);
        }
        list->push_back(link);
    }
}

IWaveEffectListener* GfWaveBattleEffectWorks::fn_7100554160(unsigned short id) {
    ListenerMap::iterator it = m_listeners.find(id);
    if (it != m_listeners.end()) {
        return it->second;
    }
    return nullptr;
}

}  // namespace gf
