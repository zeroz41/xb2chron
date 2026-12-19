#ifndef CLASSES_ML_DRRESMDOINSTPARTSOBJ_H
#define CLASSES_ML_DRRESMDOINSTPARTSOBJ_H

#include "classes/ml/threadval.h"
#include "mm/Mat44.h"
#include "ml/DrResMdoPosInstAnm.h"

namespace ml {
// table 0x7100B7D7F8
class DrResMdoInstPartsObj {
public:
    virtual ~DrResMdoInstPartsObj() {}  // slot 0
    // SW2 takes a flag (ScnObjAccPartsPos::setPosFrame passes w1 on; GfFieldLodColiAnim::play passes false):
    // DrResMdoInstPartsAnm stores it in its position animation (the name is not the original's)
    virtual void setPosFrame(float, bool) {}  // slot 2
    virtual float getPosFrame() const { return 0.0f; }  // slot 3
    virtual float getPosMaxFrame() const { return 0.0f; }  // slot 4
    virtual float getPosStartFrame() const { return 0.0f; }  // slot 5
    // Placeholder name: SW2 inserts a bool setter here (both tables' slot 6, 0x7100897240, a bare return;
    // DrResMdoInstPartsAnm's 0x71008973E0 stores it at 0x1AA, which update reads to apply the position frame;
    // GfFieldLodColiAnim::play passes true through ScnObjAccPartsPos 0x71007AFF50)
    virtual void fn_7100897240(bool) {}  // slot 6
    // SW2 takes a flag that DrResMdoInstPartsAnm keeps next to the frame (the name is not the original's)
    virtual void setNodeFrame(float, bool) {}  // slot 7
    virtual float getNodeFrame() const { return 0.0f; }  // slot 7
    virtual float getCalcNodeFrame() const { return 0.0f; }  // slot 8
    virtual float getCalcOldNodeFrame() const { return 0.0f; }  // slot 9
    virtual float getNodeMaxFrame() const { return 0.0f; }  // slot 10
    virtual float getNodeStartFrame() const { return 0.0f; }  // slot 11
    virtual unsigned int getSwitchID() const { return 0; }  // slot 12
    virtual void setSwitchID(unsigned char) {}  // slot 13
    virtual unsigned char getSwitchMax() const { return 0; }  // slot 14
    virtual unsigned char getSwitchIndex(unsigned int) const { return 1; }  // slot 15
    virtual void update() {}  // slot 16
    virtual void getMatrix(mm::Mat44&) const;  // slot 17
    // SW2 fills a whole position (0x7100897300 passes the AnmPos' matrix to getMatrix; GfFieldLodColiAnim's
    // updateAnim reads the matrix at 0x30 of the result); SW1 took the matrix
    virtual void getAnmMatrix(DrResMdoPosInstAnm::AnmPos& pos) const { getMatrix(pos.matrix); }  // slot 18
    // slot 19 (0x7100897310): SW1's last slot; DrResMdoInstPartsAnm's override (0x710087C280) keeps SW1's body
    virtual void setMatrix(mm::Mat44 const&) {}
    // slot 20 (SW2, 0x7100897320): sets a whole position (translation, scale, rotation and matrix);
    // DrResMdoInstPartsAnm's override (0x710087C2E0) stores it like setMatrix (placeholder name)
    virtual void fn_7100897320(const DrResMdoPosInstAnm::AnmPos&) {}

    // The record a part's object reads (0x18); type and field names are not the original's.
    struct Info {
        unsigned int nameOfs;      // 0x0: name string offset in the object's name block (ScnObjAccPartsPos::getName)
        unsigned int posNo;        // 0x4: the part's DrResMdoPos (DrResMdoInstAnmObj::setupLink)
        unsigned short id;         // 0x8 (ScnObjAccPartsPos::getID)
        unsigned short flags;      // 0xA: 0x20 = has a matrix (getMatrix), 0x80 = has switches (setSwitchID)
        unsigned char startFrame;  // 0xC: start frame in 1/255 of the max frame (get*StartFrame)
        // 0xD: DrResMdoInstPartsAnm's constructor sets its frame scale to 2/255 of it (when not 0)
        unsigned char frameScale;
    };
    // the per-thread copy of the alpha (SW2; the struct and its name are not the original's)
    struct ALPHA_INFO {
        float m_alpha;
    };

    // SW2 has it out of line (0x710087B530; DrResMdoInstPartsAnm's and DrResMdoInstPartsGlbID's constructors call it)
    DrResMdoInstPartsObj(const char* names, const Info* info);

    // m_flags' bits ScnObjAccPartsPos reads (SW2's isLoop, isColiOff and isColiSkipData test bits 3, 4 and 5: one more
    // comes first; the names are not the original's)
    enum { FLAG_LOOP = 3, FLAG_COLI_OFF = 4, FLAG_COLI_SKIP_DATA = 5 };
    unsigned int m_flags;      // 0x8: bit 2 loop, bit 3 collision off, bit 4 collision skip data (ScnObjAccPartsPos)
    unsigned char pad_C[0x4];
    const char* m_names;       // 0x10: the name block Info::nameOfs indexes (ScnObjAccPartsPos::getName)
    const Info* m_info;        // 0x18; the name is not the original's
    const mm::Mat44* m_matrix; // 0x20: getMatrix copies it; the name is not the original's
    // 0x28 (SW2): the alpha, kept per thread in place of SW1's float (the constructor sets 1 and copies it;
    // ScnObjAccPartsPos::setAlpha writes the calculation copy); size 0xC8 (0x71008971B0's sized delete)
    threadval<ALPHA_INFO> m_alpha;
};
// the alpha's copies blend toward the next one by the ratio (slot 1, 0x7100898330; not written: 2 words of load
// order)
}  // namespace ml

#endif
