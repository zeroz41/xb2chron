#ifndef CLASSES_GF_UNIT_710054ECC0_H
#define CLASSES_GF_UNIT_710054ECC0_H

#include <unordered_map>
#include <unordered_set>
#include "classes/mm/mtl/IAllocator.h"
#include "mm/mtl/StlAllocator.h"

namespace gf {

class GfAllocator;
class GfWaveBattleAttack;

// Switch 2 only (Mercenaries Plus): one attack's hit record (0x70 bytes, constructor fn_710054EC60 takes the id,
// destructor fn_710054ECA0; both in unit_710054EC60), kept by id in GfWaveBattleAttackTable.
// GfComBehaviorWavePlayer::fn_71005A8D00 looks it up by the id the other side of a hit answers (IWaveHitListener
// slot 2) and reads its "HitSeSlot" row (0x8), its "SeSlot" row (0xC), the camera shake (0x40, 0x44, 0x60..0x68) and
// the attacker's handle (0x58, -1 from the constructor). Fields not written yet. No symbol, RTTI or donor names it
// (the name is not the original's).
// The defense object's behavior (fn_71005A7080) reads the attack's power (0x10) and side (0x4C): the attack
// parameters' 0x24 and 0x60, which fn_7100637890 copies 0x14 lower (the field names are not the original's).
struct GfWaveBattleAttackInfo {
    explicit GfWaveBattleAttackInfo(unsigned int id);
    ~GfWaveBattleAttackInfo();

    unsigned int m_id;  // 0x0: the constructor's
    unsigned char pad_4[0xC];
    int m_attackPower;  // 0x10
    unsigned char pad_14[0x38];
    unsigned char m_side;  // 0x4C
    unsigned char pad_4d[0x23];
};

// Switch 2 only (Mercenaries Plus): GfWaveBattleParty's 0x48 object (0x18 bytes, unit_710054ECC0): the hit records
// by id, the live attacks and the last id given. No symbol, RTTI or donor names it (the name is not the original's).
class GfWaveBattleAttackTable {
public:
    // 0x40 bytes: the hit records by id on the table's allocator (the constructor makes room for 32); its destructor
    // (fn_710054F520) and fn_710054F8A0 are the only out-of-line code (the name is not the original's)
    class InfoMap {
    public:
        typedef std::unordered_map<unsigned int, GfWaveBattleAttackInfo*, std::hash<unsigned int>,
                                   std::equal_to<unsigned int>,
                                   ::mm::mtl::StlAllocator<std::pair<const unsigned int, GfWaveBattleAttackInfo*> > >
            Map;

        explicit InfoMap(::mm::mtl::IAllocator* allocator) : m_allocator(allocator), m_map(Map::allocator_type(allocator)) {
            m_map.reserve(32);
        }
        ~InfoMap();
        // deletes every record and forgets them
        void clear() {
            for (Map::value_type& entry : m_map) {
                if (entry.second != nullptr) {
                    delete entry.second;
                    entry.second = nullptr;
                }
            }
            m_map.clear();
        }
        // the record of id into out; false when there is none
        bool find(unsigned int id, GfWaveBattleAttackInfo*& out) {
            Map::iterator it = m_map.find(id);
            if (it == m_map.end()) {
                return false;
            }
            out = it->second;
            return true;
        }
        // a new record of id, kept under it
        GfWaveBattleAttackInfo* add(unsigned int id) {
            GfWaveBattleAttackInfo* info = new (m_allocator, 16, MM_NEW_FILE, MM_NEW_LINE) GfWaveBattleAttackInfo(id);
            m_map.emplace(id, info);
            return info;
        }
        // deletes the record of id and forgets it
        void fn_710054F8A0(unsigned int id);

        ::mm::mtl::IAllocator* m_allocator;  // 0x0: the table's
        Map m_map;                           // 0x8
    };
    typedef std::unordered_set<GfWaveBattleAttack*, std::hash<GfWaveBattleAttack*>, std::equal_to<GfWaveBattleAttack*>,
                               ::mm::mtl::StlAllocator<GfWaveBattleAttack*> >
        AttackSet;

    explicit GfWaveBattleAttackTable(GfAllocator* allocator);
    ~GfWaveBattleAttackTable();
    // deletes every record and forgets every attack (GfWaveBattleParty::fn_7100556CD0 asks it)
    void fn_710054F2A0();
    // the record of id into out; false when there is none
    bool fn_710054F6E0(unsigned int id, GfWaveBattleAttackInfo*& out);
    // a new record under the next id (ids start at 1)
    GfWaveBattleAttackInfo* fn_710054F7F0();
    // deletes the record of id and forgets it
    void fn_710054F880(unsigned int id);
    // adds the attack to the live set / removes it
    void fn_710054FA30(GfWaveBattleAttack* attack);
    void fn_710054FA60(GfWaveBattleAttack* attack);

    InfoMap* m_infos;         // 0x0
    AttackSet* m_attacks;     // 0x8: made on the allocator with room for 32
    unsigned int m_lastId;    // 0x10: the last id fn_710054F7F0 gave
};

}  // namespace gf

#endif
