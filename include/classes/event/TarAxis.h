#ifndef CLASSES_EVENT_TARAXIS_H
#define CLASSES_EVENT_TARAXIS_H

#include "mm/Vec3.h"

namespace event {
// table 0x7100B3BFB0
class TarAxis {
public:
    // out of line (the script commands' exec construct their member with it): type 1, value mm::Vec3::zero
    TarAxis();
    // out of line on Switch 2 (0x71000BE060; CharaSetTar::update and Scheduler::lookTo call it; 2.0.0's
    // TarAxis::TarAxis(unsigned int, float, float, float))
    TarAxis(unsigned int type, float x, float y, float z);
    // out of line (0x71000BE080, the symbols name it CharaObj::setTar; ObjectCamera's constructor calls it)
    TarAxis(unsigned int type, const mm::Vec3& value);
    virtual ~TarAxis() {}  // slot 0
    // how the target is given, as PosAxis's; the name is not the original's
    unsigned int m_type;  // 0x8
    mm::Vec3 m_value;     // 0x10; the name is not the original's
};
}  // namespace event

#endif
