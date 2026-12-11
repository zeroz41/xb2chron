// Switch 2 only (Mercenaries Plus): WaveEffectWork's sums (see its header). No symbol, RTTI or donor names the class
// or this unit.
#include "classes/gf/unit_71005519A0.h"

namespace gf {

int WaveEffectWork::fn_71005519A0() const {
    return m_base[0] + total(m_modifiers[0]);
}

int WaveEffectWork::fn_7100551A00() const {
    return m_base[1] + total(m_modifiers[1]);
}

int WaveEffectWork::fn_7100551A60() const {
    return m_base[2] + total(m_modifiers[2]);
}

int WaveEffectWork::fn_7100551AC0() const {
    return m_base[3] + total(m_modifiers[3]);
}

int WaveEffectWork::fn_7100551B20() const {
    return m_base[4] + total(m_modifiers[4]);
}

int WaveEffectWork::fn_7100551B80() const {
    return m_base[5] + total(m_modifiers[5]);
}

bool WaveEffectWork::fn_7100551BE0() const {
    for (const mm::mtl::Vector<Modifier*>& modifiers : m_modifiers) {
        for (const Modifier* modifier : modifiers) {
            if (modifier->m_on) {
                return true;
            }
        }
    }
    return false;
}

}  // namespace gf
