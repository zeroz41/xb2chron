#ifndef CLASSES_EVENT_ROTAXIS_H
#define CLASSES_EVENT_ROTAXIS_H

#include "mm/Vec3.h"

namespace event {
// table 0x7100B3BF90
class RotAxis {
public:
    // out of line (the script commands' exec construct their member with it)
    RotAxis();
    RotAxis(unsigned int type, float x, float y, float z);
    RotAxis(unsigned int type, const mm::Vec3& value);  // out of line (0x71000BDA30; FormManager::replace)
    virtual ~RotAxis() {}  // slot 0
    // the rotation this axis gives around pos (2.0.0's _ZNK5event7RotAxis7calcRotERKN2mm4Vec3E; Switch 2 inlines
    // DataManager::axis2rot into it and the setRotAxis callers call it)
    mm::Vec3 calcRot(const mm::Vec3& pos) const;
    // how the rotation is given (1.0.0's getOrigName names the origin from it); the name is not the original's
    unsigned int m_type;  // 0x8
    mm::Vec3 m_value;     // 0x10; the name is not the original's
};
}  // namespace event

#endif
