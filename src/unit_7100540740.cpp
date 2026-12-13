// GfWaveBattleValueTable's getters and GfWaveBattleCountList (Switch 2 only; the class names are not the original's).
#include "classes/gf/unit_710054C580.h"

#include "classes/mm/mtl/IAllocator.h"

namespace gf {

float GfWaveBattleValueTable::fn_7100540780() const { return m_followRadius; }
float GfWaveBattleValueTable::fn_7100540790() const { return m_followHeight; }
float GfWaveBattleValueTable::fn_71005407A0() const { return m_followAngle; }
float GfWaveBattleValueTable::fn_71005407B0() const { return m_directionRate; }
float GfWaveBattleValueTable::fn_71005407C0() const { return m_followDelay; }
float GfWaveBattleValueTable::fn_71005407D0() const { return m_followBlendTime; }
float GfWaveBattleValueTable::fn_71005407E0() const { return m_followLead; }
float GfWaveBattleValueTable::fn_71005407F0() const { return m_pitchMax; }
float GfWaveBattleValueTable::fn_7100540800() const { return m_pitchMin; }
float GfWaveBattleValueTable::fn_7100540810() const { return m_pitchSpeed; }
float GfWaveBattleValueTable::fn_7100540820() const { return m_yawSpeed; }
float GfWaveBattleValueTable::fn_7100540830() const { return m_turnBlendRate; }
float GfWaveBattleValueTable::fn_7100540840() const { return m_aimTurnBlendRate; }
float GfWaveBattleValueTable::fn_7100540850() const { return m_wallOffset; }

GfWaveBattleCountList::GfWaveBattleCountList(mm::mtl::IAllocator* allocator)
    : m_allocator(allocator), m_entries(allocator), m_needAll(false) {}

GfWaveBattleCountList::~GfWaveBattleCountList() {}

void GfWaveBattleCountList::fn_71005408A0(const GfWaveBattleObjective& objective) {
    std::vector<GfWaveBattleObjective::Condition*, mm::mtl::StlAllocator<GfWaveBattleObjective::Condition*> >
        conditions = objective.m_conditions;
    if (conditions.empty()) {
        return;
    }
    m_needAll = objective.m_needAll;
    m_entries.reserve(conditions.size());
    for (auto it = conditions.begin(); it != conditions.end(); ++it) {
        Entry* entry = new (m_allocator, 16, MM_NEW_FILE, MM_NEW_LINE) Entry((*it)->m_enemyId, (*it)->m_count);
        m_entries.push_back(entry);
    }
}

void GfWaveBattleCountList::fn_7100540B20() {
    for (Entry*& entry : m_entries) {
        if (entry != nullptr) {
            delete entry;
            entry = nullptr;
        }
    }
    m_entries.clear();
}

void GfWaveBattleCountList::fn_7100540BA0(int id, int count) {
    for (Entry* entry : m_entries) {
        if (entry->m_id == id) {
            entry->m_count += count;
        }
    }
}

bool GfWaveBattleCountList::fn_7100540BE0() const {
    return m_entries.size() != 0;
}

int GfWaveBattleCountList::fn_7100540C80(unsigned short id) const {
    for (auto it = m_entries.begin(); it != m_entries.end(); ++it) {
        if ((*it)->m_id == id) {
            return (*it)->m_count;
        }
    }
    return -1;
}

}  // namespace gf
