#ifndef CLASSES_ML_WORKFLOWSETUP_H
#define CLASSES_ML_WORKFLOWSETUP_H

#include "classes/ml/WorkObj.h"
#include "classes/mm/mtl/PtrSingleton.h"

namespace ml {
// table 0x7100B78F58; its singleton base at 0x1A8 (the deleting destructor's thunk adjusts by 0x1A8 to
// PtrSingleton<WorkFlowSetup>'s table)
class WorkFlowSetup : public ::ml::WorkObj, public ::mm::mtl::PtrSingleton<WorkFlowSetup> {
public:
    virtual ~WorkFlowSetup();  // slot 0
    virtual bool wkStandbyLogin();  // slot 14
    virtual bool wkStandbyLogout();  // slot 15

    // out of line on Switch 2 (0x7100BD3C30, which WorkControl::setFlowSetup's WorkUtil::createWork<WorkFlowSetup>
    // calls; 2.0.0's WorkFlowSetup::WorkFlowSetup(char const*, ml::WorkObj*); no children; the parameter names are
    // not the original's)
    WorkFlowSetup(const char* name, WorkObj* parent);

    // 0x1A8 on Switch 2; the constructor clears it and no member of the class reads it (the name is not the original's)
    int m_reserved;
};
}  // namespace ml

#endif
