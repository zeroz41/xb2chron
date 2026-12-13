// Switch 2 only (Mercenaries Plus): the wave battle's attack table (GfWaveBattleAttackTable, see the header). No
// symbol, RTTI or donor names this unit.
#include "classes/gf/unit_710054ECC0.h"
#include "classes/gf/GfAllocator.h"

namespace gf {

GfWaveBattleAttackTable::GfWaveBattleAttackTable(GfAllocator* allocator) {
    m_infos = new (allocator, 16, MM_NEW_FILE, MM_NEW_LINE) InfoMap(allocator);
    m_attacks = new (allocator, 16, MM_NEW_FILE, MM_NEW_LINE)
        AttackSet(32, AttackSet::hasher(), AttackSet::key_equal(), AttackSet::allocator_type(allocator));
    m_lastId = 0;
}

GfWaveBattleAttackTable::~GfWaveBattleAttackTable() {
    fn_710054F2A0();
    if (m_infos != nullptr) {
        delete m_infos;
        m_infos = nullptr;
    }
    AttackSet* attacks = m_attacks;
    if (attacks != nullptr) {
        attacks->clear();
        delete attacks;
        m_attacks = nullptr;
    }
}

void GfWaveBattleAttackTable::fn_710054F2A0() {
    m_infos->clear();
    m_attacks->clear();
}

GfWaveBattleAttackTable::InfoMap::~InfoMap() { clear(); }

bool GfWaveBattleAttackTable::fn_710054F6E0(unsigned int id, GfWaveBattleAttackInfo*& out) {
    return m_infos->find(id, out);
}

GfWaveBattleAttackInfo* GfWaveBattleAttackTable::fn_710054F7F0() {
    InfoMap* infos = m_infos;
    if (++m_lastId == 0) {
        m_lastId = 1;
    }
    return infos->add(m_lastId);
}

void GfWaveBattleAttackTable::fn_710054F880(unsigned int id) { m_infos->fn_710054F8A0(id); }

void GfWaveBattleAttackTable::InfoMap::fn_710054F8A0(unsigned int id) {
    Map::iterator it = m_map.find(id);
    if (it == m_map.end()) {
        return;
    }
    if (it->second != nullptr) {
        delete it->second;
        it->second = nullptr;
    }
    m_map.erase(it);
}

void GfWaveBattleAttackTable::fn_710054FA30(GfWaveBattleAttack* attack) { m_attacks->insert(attack); }

void GfWaveBattleAttackTable::fn_710054FA60(GfWaveBattleAttack* attack) { m_attacks->erase(attack); }

}  // namespace gf
