#ifndef CLASSES_GF_UNIT_7100638130_H
#define CLASSES_GF_UNIT_7100638130_H

#include "classes/gf/unit_7100637770.h"

namespace gf {

class TUnk_E3FD40;
class GfComPropertyWaveEnemy;

// Switch 2 only (Mercenaries Plus): the wave battle's attack functions (unit_7100638130). They take no object: the
// attack events of the wave player's and wave enemies' attack states call them. No symbol, RTTI or donor names
// them; they keep their placeholder names.

// makes the attack param describes: a GfWaveBattleAttackRepeat for kind 1, a GfWaveBattleAttackOnce for kind 0,
// nothing for another kind (the hit event without a fourth id, fn_71005AC370, keeps what it returns)
GfWaveBattleAttack* fn_7100638130(const GfWaveBattleAttackParam& param);

// deletes the attack and clears the pointer, when there is one (fn_71005AC320 and fn_71005AC370 hand it the
// event's attack)
void fn_71006381F0(GfWaveBattleAttack*& attack);

// fills param for a player's attack from the attack's MP bdat row id: its repetition (kind, duration, interval,
// with time as its start), the shape placed with the property's world matrix, its owner and flags (a is stored
// at 0x64, b picks a byte of a table in this unit's .rodata, c is stored at 0x66). PlayerStateAttack's and
// PlayerStateSpecialArtsAttack's hit listeners pass c = false; fn_710063B470 passes true for its attack part.
void fn_71006389A0(float time, unsigned int id, unsigned int a, unsigned int b, bool c, TUnk_E3FD40* property,
                   GfWaveBattleAttackParam* param);

// the same for a wave enemy's attack (MP_En_Skill rows): EnemyStateAttackUpdate's hit listener (slot 2) calls it with
// c = false and the enemy's property (not written)
void fn_7100638230(float time, unsigned int id, unsigned int a, unsigned int b, bool c, GfComPropertyWaveEnemy* property,
                   GfWaveBattleAttackParam* param);

}  // namespace gf

#endif
