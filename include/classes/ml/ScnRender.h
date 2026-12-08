#ifndef CLASSES_ML_SCNRENDER_H
#define CLASSES_ML_SCNRENDER_H

#include "classes/ml/IWorkEvent.h"

namespace ml { class Scn; }
namespace ml { class ScnObjCam; }
namespace ml { class ScnObjModel; }
namespace ml { class ScnObj; }
namespace ml { class ScnObjIBL; }
namespace ml { class ScnSetup; }
namespace ml { class WinProc; }

namespace ml {
// table 0x7100B78110
class ScnRender : public ::ml::IWorkEvent {
public:
    ScnRender(Scn* scn);
    virtual ~ScnRender();  // slot 0
    virtual void setDefaultEvn() {}  // slot 8
    virtual void applyCamera(ml::ScnObjCam*) {}  // slot 9
    virtual void update() {}  // slot 10
    virtual void applyBegin() {}  // slot 11
    virtual void applyEnd() {}  // slot 12
    virtual bool applyLoopCnt();  // slot 13
    virtual void applyUpdate(int) {}  // slot 14
    virtual void applyRender(int) {}  // slot 15
    // slot 16, new on Switch 2: ScnRenderDrSys's (0x71007B02E0) hands its DrMan's fn_71007D2220 the frame's first
    // half of 1.0.0's tail (the texture-stream wait); the base's is empty. Its name is not known
    virtual void fn_71007B02E0() {}
    virtual void tail() {}  // slot 17
    virtual void setMdlDblPause(bool) {}  // slot 18 (Switch 2's tables; FrameworkLauncher::setDebugPause calls 0x90)
    virtual void setGlbSpd(float) {}  // slot 19
    virtual bool attachModel(ml::ScnObjModel*);  // the base takes none  // slot 20
    virtual void setup(ml::ScnSetup const*) {}  // slot 21
    virtual void openPixelDebugWindow(ml::WinProc*) {}  // slot 22
    virtual void openHisgtramDebugWindow(ml::WinProc*) {}  // slot 23
    virtual ml::ScnObjModel* createMdl(ml::Scn*, void const*, char const*, int);  // slot 24
    virtual ml::ScnObj* createLgt(ml::Scn*, void const*, int);  // slot 25
    virtual void createClip(ml::Scn*, void const*, int) = 0;  // slot 26
    virtual ml::ScnObjIBL* createIBL(ml::Scn*, void const*, int) = 0;  // slot 27
    virtual void createEnvColi(ml::Scn*, void const*, int) = 0;  // slot 28
    // slots 29 and 30, new on Switch 2: empty in the base, which both tables share (0x71007B0490, 0x71007B04A0); their
    // names and arguments are not known
    virtual void fn_71007B0490() {}
    virtual void fn_71007B04A0() {}

    Scn* m_scn;  // ScnRender::ScnRender(Scn*) stores it
};
}  // namespace ml

#endif
