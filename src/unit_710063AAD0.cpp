// Switch 2 only (Mercenaries Plus): the wave battle's projectile attack functions (see the header), the
// WaveAttackHitInfo constructor (fn_710063BE30) and GfWaveBattleProjectileRef::fn_710063AAD0; fn_710063AAF0,
// fn_710063B470 (and the std::function wrappers of their two lambdas, fn_710063BEC0..fn_710063BFD0) and the
// constructor are not written. The file's static initializer (the FileStaticVec3 constants) is
// unit_710063AAD0_710063AAF0's.
#include "mm/Vec3.h"
#include "classes/gf/unit_710063AAD0.h"
#include "classes/gf/unit_7100639270.h"

namespace gf {

void GfWaveBattleProjectileRef::fn_710063AAD0(bool stopped) {
    if (m_projectile) {
        m_projectile->m_stopped = stopped;
    }
}

}  // namespace gf
