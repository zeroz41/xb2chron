#ifndef CLASSES_ML_DRRESMDOINSTPARTSGLBID_H
#define CLASSES_ML_DRRESMDOINSTPARTSGLBID_H

#include "classes/ml/DrResMdoInstPartsObj.h"

namespace ml {
// table 0x7100B7D958
class DrResMdoInstPartsGlbID : public ::ml::DrResMdoInstPartsObj {
public:
    // SW2 has it out of line (0x710087C390)
    DrResMdoInstPartsGlbID(const char* names, const Info* info);
    virtual ~DrResMdoInstPartsGlbID();  // slot 0
};
}  // namespace ml

#endif
