// GfWaveBattleValueTable's getters and GfWaveBattleCountList (Switch 2 only; the class names are not the original's).
// The count list's other functions (fn_7100540B20..fn_7100540CD0) follow in unit_7100540B20.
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

}  // namespace gf
