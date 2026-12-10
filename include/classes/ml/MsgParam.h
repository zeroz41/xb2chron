#ifndef CLASSES_ML_MSGPARAM_H
#define CLASSES_ML_MSGPARAM_H

#include "mm/mtl/FixedQueue.h"

namespace ml {
// a template: 2 instances in the module. A queue of up to T0 messages (ml::WorkObj keeps a MsgParam<8> of its
// events at 0xA8, the queue at 0xB0 and its count at 0x170)
template <int T0>
class MsgParam {
public:
    virtual ~MsgParam() {}  // slot 0

    // one queued message: its kind first (WorkObj's EVT), then its argument (the names are not the original's)
    struct Msg {
        // a message of kind with no argument (WinView::attachWorkEvent and wkStandbyLogin push one, clearing the
        // argument's first byte and its type, then set the argument of the last one queued)
        // (Switch 2 clears all 16 argument bytes: WinView::wkStandbyLogin and WorkObj::wkSetEvent store two zero
        // doublewords at 0x4 and 0xC)
        Msg(int kind) : m_kind(kind), m_param(), m_paramType(0) {}
        int m_kind;
        // 0x04 the argument's bytes (WinView::attachWorkEvent stores its IWorkEvent pointer at the start; the name is
        // not the original's)
        unsigned char m_param[0x10];
        // 0x14 what the argument holds: 0 none, 4 a pointer (WinView::attachWorkEvent; the name is not the original's)
        unsigned char m_paramType;
    };
    MsgParam() : m_last(0) {}

    mm::mtl::FixedQueue<Msg, T0> m_queue;
    // the queue index pushed last (WorkObj::wkSetEvent; WinView::attachWorkEvent sets the argument of that
    // message): Switch 2's deleting destructors free 0xE0 for MsgParam<8> and 0x110 for MsgParam<10>, the queue and
    // this int (the name is not the original's)
    int m_last;
};
}  // namespace ml

#endif
