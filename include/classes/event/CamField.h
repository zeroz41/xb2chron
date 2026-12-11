#ifndef CLASSES_EVENT_CAMFIELD_H
#define CLASSES_EVENT_CAMFIELD_H

#include "classes/event/CamBase.h"

namespace event { class FrameInfo; }

namespace event {
// table 0x7100B3C8C8
class CamField : public ::event::CamBase {
public:
    // out of line on Switch 2 (0x71000CF170, CamObj's constructor calls it; 2.0.0's CamField::CamField(bool))
    explicit CamField(bool focal);
    virtual ~CamField() {}  // slot 0 (inline: its D0 is in the unit's inline tail)
    virtual void update(event::FrameInfo const&);  // slot 2
};
}  // namespace event

#endif
