#ifndef CLASSES_ML_DRRESMDOSEAMCOLI_H
#define CLASSES_ML_DRRESMDOSEAMCOLI_H

#include "ml/DrResMdoSeamMemMan.h"

namespace ml {
struct MdsSeamColiData;

// table 0x7100B7DA08
// A streamed seam collision block. 0x48 bytes: DrMdoCtlSeam's collision pool destroys its works at that stride.
// 0x8/0x10 are DrResChankList node links (a base, as in DrResMdoSeamWrkEnv: the constructor zeroes them before it
// stores the table). The field names are not the original's: they follow 2.0.0's setCache(DrResMdoSeamMemObj*),
// createColi(const void*, const MdsSeamColiData*), release() and DrMdoCtlSeam::releaseFreeSeamCollision, and
// DrResMdoSeamVertex's.
class DrResMdoSeamColi : public DrResChankList<DrResMdoSeamColi>::Node {
public:
    // out of line (0x710087D7C0, called by DrMdoCtlSeam::setupSeamMapHead for each pool work)
    explicit DrResMdoSeamColi(int no);
    virtual ~DrResMdoSeamColi();  // slot 0

    DrResMdoSeamMemObj* m_memObj;      // 0x18: setCache's block; release clears it
    const MdsSeamColiData* m_coliData; // 0x20: createColi's header
    const void* m_data;                // 0x28: createColi's data; release clears it
    unsigned char pad_30[0x8];
    unsigned int m_coliInfo;           // 0x38: createColi copies it from m_coliData (its 0x38)
    short m_no;                        // 0x3C: the constructor's argument
    unsigned short m_cnt;              // 0x3E: cleared by createColi and release
    // 0x40: its bit in the seam map's collision bit table (releaseFreeSeamCollision clears it)
    unsigned short m_dataIdx;
    // 0x42: createColi sets 0x3 with 0x400 or 0x800 from the data; releaseFreeSeamCollision counts the works by them
    unsigned short m_flags;
};
}  // namespace ml

#endif
