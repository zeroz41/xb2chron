#ifndef CLASSES_GF_UNIT_710054ECC0_H
#define CLASSES_GF_UNIT_710054ECC0_H

namespace gf {

class GfWaveBattleAttack;

// Switch 2 only (Mercenaries Plus): one attack's hit record (0x70 bytes, constructor fn_710054EC60 takes the id,
// destructor fn_710054ECA0), kept by id in GfWaveBattleAttackTable. GfComBehaviorWavePlayer::fn_71005A8D00 looks it
// up by the id the other side of a hit answers (IWaveHitListener slot 2) and reads its "HitSeSlot" row (0x8), its
// "SeSlot" row (0xC), the camera shake (0x40, 0x44, 0x60..0x68) and the attacker's handle (0x58). Fields not
// written yet. No symbol, RTTI or donor names it (the name is not the original's).
struct GfWaveBattleAttackInfo;

// Switch 2 only (Mercenaries Plus): GfWaveBattleParty's 0x48 object (0x18 bytes, unit_710054ECC0): the hit records
// by id (an allocator and an unordered_map<unsigned int, GfWaveBattleAttackInfo*>), the live attacks (an
// unordered_set) and the last id given. No symbol, RTTI or donor names it (the name is not the original's).
class GfWaveBattleAttackTable {
public:
    // the record of id into out; false when there is none
    bool fn_710054F6E0(unsigned int id, GfWaveBattleAttackInfo*& out);
    // a new record under the next id (ids start at 1)
    GfWaveBattleAttackInfo* fn_710054F7F0();
    // deletes the record of id and forgets it
    void fn_710054F880(unsigned int id);
    // adds the attack to the live set / removes it
    void fn_710054FA30(GfWaveBattleAttack* attack);
    void fn_710054FA60(GfWaveBattleAttack* attack);

    unsigned char pad_0[0x18];  // fields not written yet
};

}  // namespace gf

#endif
