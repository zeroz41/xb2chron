#ifndef CLASSES_GRLIB_CGLIBMANAGER_H
#define CLASSES_GRLIB_CGLIBMANAGER_H

#include "classes/mm/mtl/PtrSingleton.h"
#include "grlib/CGLibDeviceObj.h"

namespace grlib { class CGLibManager; }
namespace grlib { namespace context { class CGLibSystemContext; }}

namespace grlib {
// table 0x7100B79B50. The field names are not the original's.
// CGLibDeviceObj is a base (at 0x8): the constructor runs its constructor before storing the table, as for a base
class CGLibManager : public ::mm::mtl::PtrSingleton< ::grlib::CGLibManager>, public CGLibDeviceObj {
public:
    CGLibManager();
    virtual ~CGLibManager();  // slot 0

    // whether the system context is released (false while there is none)
    bool isRelease();
    // sets up the GPU memory, the device and the system context; true when the device came up
    bool deviceInit();
    // releases the system context, the device and the GPU memory
    bool deviceRelease();
    static bool isReleaseOk();
    void begin();
    void end();
    void swap();
    void tail();
    unsigned long getGpuTimeStamp() const;
    // SW2: return s_bCalcViewFlag / s_bHdr (DrCalcViewWork's fn_71007DE660 and fn_71007DECF0 call the first;
    // CGLibDisplay::resize and DrPixlPostObj3dLut::render_applyLUT the second)
    static bool fn_71008D9CA0();
    static bool fn_71008D9CB0();
    // SW2: return the system context's m_perfMode / m_perfState (DrMan::DrMan and DrMan::beginSetup call both)
    int fn_71008D9CD0();
    int fn_71008D9CE0();

    context::CGLibSystemContext* m_pSystemContext;  // 0x5028: deviceInit creates it

    // which of the double-buffered frame halves is current
    static int s_nDblNowIdx;
    // which of the two stacked halves is current (CGLibState::setPixelResidentArea keeps the old area there)
    static int s_nStkNowIdx;
    // which of the three triple-buffered thirds is current (begin advances it 0, 1, 2, 0, ...)
    static int s_nTriNowIdx;
    // set once the device is released (the destructor and deviceRelease set it, the constructor clears it)
    static bool s_nReleaseOk;
    // SW2: begin copies s_bPendingFlag (lbl_7100E8F2CE, true as built) to s_bFrameFlag (lbl_7100E8F2CD, true as
    // built) before it updates the display (the names are not the original's)
    static bool s_bFrameFlag;
    static bool s_bPendingFlag;
    // SW2 .bss bools (lbl_71011C4F48, lbl_71011C4F49) read only through fn_71008D9CA0 / fn_71008D9CB0. s_bHdr: CGLibDisplay::resize
    // picks its colour format by it, render_applyLUT the "HDR" shader declaration (the names are not the original's)
    static bool s_bCalcViewFlag;
    static bool s_bHdr;
};
}  // namespace grlib

#endif
