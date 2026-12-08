#ifndef CLASSES_ML_SCNOBJMODELDRSYSSTANDARD_H
#define CLASSES_ML_SCNOBJMODELDRSYSSTANDARD_H

#include "classes/ml/ScnObjModelDrSys.h"
#include "ml/DrCreator.h"

namespace ml { class Scn; }

namespace ml {
// table 0x7100B7E828
class ScnObjModelDrSysStandard : public ::ml::ScnObjModelDrSys {
public:
    // out of line (Switch 2's 0x71007B04B0, called by create)
    ScnObjModelDrSysStandard(ml::Scn* scn, const void* res, const char* name, int view);
    static ScnObjModelDrSysStandard* create(ml::Scn* scn, const void* res, const char* name, int view);  // ScnRenderDrSys::create* forward to it
    virtual ~ScnObjModelDrSysStandard();  // slot 0
    virtual void update();  // slot 2
    virtual void apply();  // slot 4
    virtual void tail();  // slot 5

    unsigned long pad_438;  // the constructor zeroes it
};
}  // namespace ml

#endif
