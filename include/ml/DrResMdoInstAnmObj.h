#ifndef ML_DRRESMDOINSTANMOBJ_H
#define ML_DRRESMDOINSTANMOBJ_H

namespace mm { class Mat44; }

namespace ml {
class DrResMdoInstPartsAnm;
class DrResMdoInstPartsGlbID;
class DrResMdoInstPartsObj;
class DrResMdoPos;
class DrResMdoPosInstAnm;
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
    // the work bytes the header's objects take, rounded up to 0x10 (SW2: linkTopB DrResMdoInstPartsAnm, linkNumB +
    // num34 DrResMdoInstPartsGlbID (0xC8), linkTopA DrResMdoPos (0x28) and DrResMdoPosInstAnm (0xD90), so those are counts)
    static unsigned int getWorkSize(const unsigned char* data);
    // updates every animated part (DrMdoCtlPos::createMdlList, DrMdoCtlSeam::calcFastUpdate)
    void update();
    // SW2 (0x710087CE60, DrMdoCtlPos::createPosRenderList): the position's matrix (its animation's m_anmMatrix while
    // bit 12 of its 0x1E halfword is set, else its keep data's) times mtx, stored transposed into out (placeholder
    // name; not written: wip ce60.cpp is 2 words off, the first two rows' store scheduled one fmla earlier)
    void fn_710087CE60(float* out, const DrResMdoPos* pos, const mm::Mat44& mtx) const;

    const Header* m_header;           // 0x0
    DrResMdoInstPartsObj** m_parts;   // 0x8: partsMax objects
    // 0x10: linkTopB animated parts (setup builds them after the m_parts table; update updates each)
    DrResMdoInstPartsAnm* m_partsAnm;
    // SW2's object is 0x40 (DrMdoCtlPos and DrMdoCtlSeam place their next member 0x10 later). The setup
    // (0x710087C6C0) builds the arrays below in its work and stores their counts; release destroys them (the names
    // are not the original's)
    DrResMdoInstPartsGlbID* m_glbID;  // 0x18: m_glbIDNumA + m_glbIDNumB of them (0xC8 each)
    DrResMdoPos* m_pos;               // 0x20: m_posAnmNum positions, each on its m_posAnm entry's copy
    DrResMdoPosInstAnm* m_posAnm;     // 0x28: m_posAnmNum of them (0xD90 each; part i's m_posAnm points at one)
    int m_partsAnmNum;                // 0x30: m_partsAnm's count (the header's linkTopB)
    int m_posAnmNum;                  // 0x34: the header's linkTopA
    int m_glbIDNumA;                  // 0x38: the header's linkNumB
    int m_glbIDNumB;                  // 0x3C: the header's num34
};
}  // namespace ml

#endif
