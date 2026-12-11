#ifndef CLASSES_ML_SCNOBJENVCOLIDR_H
#define CLASSES_ML_SCNOBJENVCOLIDR_H

#include "classes/ml/ScnObjEnvColi.h"

namespace ml { class Scn; }
namespace ml { class DrEnvColiObj; }

namespace ml {
// table 0x7100B7E688
class ScnObjEnvColiDr : public ::ml::ScnObjEnvColi {
public:
    // out of line on Switch 2 (create calls it); defined in ScnObjLightDrSys_71007B2110.cpp
    ScnObjEnvColiDr(ml::Scn* scn, const void* res, int view);
    static ScnObjEnvColiDr* create(ml::Scn* scn, const void* res, int view);  // ScnRenderDrSys::create* forward to it
    virtual ~ScnObjEnvColiDr();  // slot 0
    DrEnvColiObj* m_pColiObj;  // 0x58, DrCreator::createEnvColi's (the name is not the original's)
};
}  // namespace ml

#endif
