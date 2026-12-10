#ifndef CLASSES_EVENT_SHAKERUPDATER_H
#define CLASSES_EVENT_SHAKERUPDATER_H

#include "classes/event/CmdQueue.h"
#include "classes/event/ICmd.h"

namespace event {
// a Shaker's command queue and the command it runs (Switch 2 builds it out of line: 0x7100105FB0, the symbols'
// ShakerUpdater::ShakerUpdater(), stores Update's table then CmdQueue's and zeroes the queue; Shaker's
// constructor calls it at 0x330)
class ShakerUpdater {
public:
    ShakerUpdater();
    // table 0x7100B3F100 (slot 0 is ICmd's destructor: Update's own folds to it); Shaker holds one
    class Update : public ::event::ICmd {
    public:
        virtual ~Update() {}  // slot 1 (D0 0x710014B40C)
        virtual int update(event::ICmd::Param const&);  // slot 3 (0x71000FFAE0)
    };

    Update m_update;  // 0x0 (the name is not the original's)
    CmdQueue<8, 0> m_queue;  // 0x8 (1.0.0's Shaker::tail updates it); the name is not the original's
};
}  // namespace event

#endif
