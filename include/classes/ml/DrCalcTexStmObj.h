#ifndef CLASSES_ML_DRCALCTEXSTMOBJ_H
#define CLASSES_ML_DRCALCTEXSTMOBJ_H

#include "ml/DrResMdoSeamMemMan.h"

namespace ml {
// table 0x7100B7EDC8
class DrCalcTexStmObj : public DrResChankList<DrCalcTexStmObj>::Node {
public:
    // Switch 2 has it out of line (0x71007DB940, setupMem's only call)
    DrCalcTexStmObj();
    // slot 0; inline: the D0 (0x71007DBBD0) is emitted in place with the D2 folded in. C1/D1 are aliases the
    // pipeline never inlines, so an out-of-line body leaves the D0 calling the D1, unlike the original
    virtual ~DrCalcTexStmObj() {}

    // (field names are not the original's; DrCalcTexStreamMan::setupMem builds 0x30-byte objects and links them
    // into its DrResChankLists through the Node links at 0x08/0x10)
    void* m_pMem;  // 0x18: the memory the object hands out (DrCalcStmListObj::getAdder)
    int m_size;    // 0x20: setupMem gives the first object all of the manager's memory
    unsigned int m_flags;  // 0x24: DrCalcTexStreamMan::cntMemUpdate tests bit 1
    int m_reserved28;  // 0x28: zeroed by the constructor (the name is not the original's)
    unsigned char pad_2C[0x4];
};
}  // namespace ml

#endif
