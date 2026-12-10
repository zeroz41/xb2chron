#ifndef ML_MDSPOSKEEPDATA_H
#define ML_MDSPOSKEEPDATA_H

#include "classes/ml/threadval.h"

namespace ml {
// SW2: what a DrResMdoPos keeps (its constructor takes one), 0xD90 bytes: DrResMdoInstAnmObj's setup (0x710087C6C0)
// builds m_keepNum of them in its work with 0x710087A230 and hands entry i to DrResMdoPos i; its release destroys
// them, and only the per-thread value at 0x90 has a destructor
struct MdsPosKeepData {  // 0xD90 (release strides by it)
    // the per-thread value: 0x200 bytes, 16-aligned (its copies are 0x210 apart and the threadval's m_entered sits
    // at 0xC90 of it); the struct and its name are not the original's
    struct KEEP_INFO {
        alignas(16) unsigned char pad_0[0x200];
    };

    unsigned char pad_0[0x90];
    threadval<KEEP_INFO> m_value;  // 0x90 (the name is not the original's)
    unsigned char pad_D40[0x50];
};
}  // namespace ml

#endif
