#ifndef CLASSES_GF_UNIT_710063AAD0_H
#define CLASSES_GF_UNIT_710063AAD0_H

namespace gf {

class TUnk_E3FD40;
class WaveAttackHitInfo;

// Switch 2 only (Mercenaries Plus): the wave battle's projectile attack functions (unit_710063AAD0). No symbol, RTTI
// or donor names them; they keep their placeholder names.

// fills info for a player's projectile attack from the MP bdat row id: the owner's sound component (0x10), the
// owner's handle (0x0), the projectile's rows and motion, and its attack part at 0x140 through
// fn_71006389A0(time, a, b, c, true, property, ...). PlayerStateAttack's and PlayerStateSpecialArtsAttack's hit
// listeners (slot 3) call it.
void fn_710063B470(float time, unsigned int id, unsigned int a, unsigned int b, unsigned int c,
                   TUnk_E3FD40* property, WaveAttackHitInfo* info);

}  // namespace gf

#endif
