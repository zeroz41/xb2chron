#ifndef CLASSES_ML_LIBMAIN_H
#define CLASSES_ML_LIBMAIN_H

#include "classes/ml/WorkObj.h"
#include "classes/mm/mtl/PtrSingleton.h"

namespace ml {
// table 0x7100B79248; its base at 0x1A8 is its singleton (the destructor stores PtrSingleton<ml::LibMain>'s table
// there and clears its instance; the secondary table at 0x7100B792E0)
class LibMain : public ::ml::WorkObj, public ::mm::mtl::PtrSingleton< ::ml::LibMain> {
public:
    // out of line on Switch 2 (fn_7100BD4E60, called by create with an empty name; Switch 1 inlined it, named
    // "LibMain")
    LibMain(const char* name, WorkObj* parent);
    virtual ~LibMain();  // slot 0
    virtual bool wkStandbyLogin();  // slot 14
    virtual bool wkStandbyLogout();  // slot 15

    // the library's root work object, entered under WorkControl's
    static LibMain* create();
    // the object made and logged in
    static bool isInitialized();
};
}  // namespace ml

#endif
