// Switch 2 only: EnemyStateBase's state request (see its header; the splits give it a unit of its own after the
// base's constructor and destructor)
#include "classes/gf/unit_71005AD8F0.h"

namespace gf {

void EnemyStateBase::fn_71005AD930(unsigned int id) {
    m_reqState = id;
}

}  // namespace gf
