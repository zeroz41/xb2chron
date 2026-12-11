#ifndef CLASSES_GF_UNIT_71005AD8F0_H
#define CLASSES_GF_UNIT_71005AD8F0_H

#include "classes/gf/GfStateBase.h"

namespace gf {
// Switch 2 only (Mercenaries Plus): the base of the wave battle enemies' states (EnemyStateAttackUpdate, ...; their
// getName answers the class name), PlayerStateBase's twin without its slot 8. Table lbl_7100E3EFB8 (GfStateBase's
// slots, getName..onStep pure); its constructor and destructor are out of line (unit_71005AD8F0), each state's
// destructor tail-calls the base one. No symbol, RTTI or donor names it (the name is not the original's).
class EnemyStateBase : public ::gf::GfStateBase {
public:
    EnemyStateBase();           // fn_71005AD8F0
    virtual ~EnemyStateBase();  // slot 0: fn_71005AD910 (empty)
    // asks the state machine for state id after this step (stores m_reqState; out of line, the states call it
    // directly: fn_71005AD930)
    void fn_71005AD930(unsigned int id);
};
}  // namespace gf

#endif
