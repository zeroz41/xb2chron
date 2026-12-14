#ifndef CLASSES_ML_WORKCONTROL_H
#define CLASSES_ML_WORKCONTROL_H

#include "classes/ml/WorkObj.h"
#include "classes/mm/mtl/PtrSingleton.h"
#include "mm/mtl/FixStr.h"

namespace ml {
namespace _wkcnt {
// a pause request WorkControl::pause(bool, const char*) queues: FixedQueue<PAUSEQ, 16>::pop_front copies the
// flag at 0 and the 16-character name at 4
struct PAUSEQ {
    bool m_pause;
    mm::mtl::FixStr<16> m_name;
};
}  // namespace _wkcnt

// table 0x7100B78D50; its singleton base at 0x1A8 (the deleting destructor's thunk adjusts by 0x1A8 to
// PtrSingleton<WorkControl>'s table)
class WorkControl : public ::ml::WorkObj, public ::mm::mtl::PtrSingleton<WorkControl> {
public:
    virtual ~WorkControl();  // slot 0
    virtual void wkTail();  // slot 12
    virtual bool wkStandbyLogin();  // slot 14
    virtual bool wkStandbyLogout();  // slot 15

    // WorkUtil::createWork<WorkControl> builds it in place (32 children, the pause counts reset; the parameter names
    // are not the original's). Switch 2 calls it out of line (fn_7100BCC870, before the destructor); Switch 1 inlined it
    WorkControl(const char* name, WorkObj* parent);
    // makes the control work under parent
    static WorkControl* create(WorkObj* parent);
    // makes the flow setup work under the control work once (always true)
    static bool setFlowSetup();
    // queues a pause request (pause on or off) under a name (ErrViewer's destructor lifts its "SYS:ERR" one) (the
    // parameter names are not the original's)
    static void pause(bool pause, const char* name);
    // the frame's end for the pause requests (WorkCpu::endFrame calls it)
    static void endFrame();

    static int s_nPauseNum;
    static int s_nSysPauseNum;

    int m_pauseState;  // 0x1B0 the constructor clears it (the name is not the original's)
};
}  // namespace ml

#endif
