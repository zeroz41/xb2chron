#ifndef ML_DRRESMDOINSTANMOBJ_H
#define ML_DRRESMDOINSTANMOBJ_H

namespace ml {
class DrResMdoInstPartsAnm;
class DrResMdoInstPartsObj;
class DrResMdoPos;
// A model's instanced parts (0x30: release clears six words). Field names are not the original's.
class DrResMdoInstAnmObj {
public:
    struct Header {
        unsigned char pad_0[0x4];
        unsigned int partsMax;  // 0x4 (ScnObjAccSeamPos::getMax)
        // Two runs of m_parts (first index, count) that setupLink links to their positions; the names are not
        // the original's.
        int linkTopB;           // 0x8
        unsigned char pad_C[0xC];
        int linkTopA;           // 0x18
        int linkNumA;           // 0x1C
        unsigned char pad_20[0x8];
        int linkNumB;           // 0x28
        unsigned char pad_2C[0x8];
        int num34;              // 0x34: getWorkSize counts 0x30 bytes per (num34 + linkNumB) (the name is not the original's)
    };
    DrResMdoInstAnmObj();
    // DrMdoCtlPos's and DrMdoCtlSeam's destructors call it after their own bodies, in member order (SW2: out of
    // line, 0x710087C5D0 after release, a branch to it)
    ~DrResMdoInstAnmObj();
    void release();
    void setupLink(DrResMdoPos* pos) const;
    // the work bytes the header's objects take, rounded up to 0x10 (getWorkSize multiplies linkTopB by 0x78 and
    // linkTopA by 0x28 + 0x160, so those two are counts too)
    static unsigned int getWorkSize(const unsigned char* data);
    // updates every animated part (DrMdoCtlPos::createMdlList, DrMdoCtlSeam::calcFastUpdate)
    void update();

    const Header* m_header;           // 0x0
    DrResMdoInstPartsObj** m_parts;   // 0x8: partsMax objects
    // 0x10: linkTopB animated parts (setup builds them after the m_parts table; update updates each)
    DrResMdoInstPartsAnm* m_partsAnm;
    unsigned char pad_18[0x18];
    // SW2's object is 0x40 (its constructor at 0x710087C450 zeroes 0x30-0x3F; DrMdoCtlPos and DrMdoCtlSeam place
    // their next member 0x10 later). Its release (0x710087C460) destroys pad_30 of m_partsAnm (0x1B0 each),
    // pad_38 + pad_3C 0xC8-byte objects at 0x18 and pad_34 0xD90-byte ones at 0x28: counts, names unknown.
    int pad_30;
    int pad_34;
    int pad_38;
    int pad_3C;
};
}  // namespace ml

#endif
