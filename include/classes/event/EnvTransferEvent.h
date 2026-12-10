#ifndef CLASSES_EVENT_ENVTRANSFEREVENT_H
#define CLASSES_EVENT_ENVTRANSFEREVENT_H

#include "classes/event/EnvTransfer.h"

namespace event {
// table 0x7100B3C6F0 (weak: EnvManager's constructor emits it)
class EnvTransferEvent : public EnvTransfer {
public:
    // out of line on Switch 2 (0x71000CB940: EnvManager's constructor calls it)
    EnvTransferEvent();
    virtual ~EnvTransferEvent() {}  // slot 0
    unsigned int pad_18;
    unsigned int pad_1c;
};
}  // namespace event

#endif
