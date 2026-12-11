#ifndef CLASSES_ML_SCNOBJIBL_H
#define CLASSES_ML_SCNOBJIBL_H

#include "classes/ml/ScnObj.h"
#include "classes/ml/threadval.h"
#include "ml/AttrTransform.h"

namespace ml { class WinProc; }
namespace mm { class Vec3; }

namespace ml {
// table 0x7100B78000
class ScnObjIBL : public ::ml::ScnObj {
public:
    explicit ScnObjIBL(Scn* scn);
    bool isDisp() const;
    // the calculation thread's transform (true) or the render thread's (false), as ScnObjModel::getTrans
    // (0x7100BBDD60, after isDisp)
    AttrTransform* fn_7100BBDD60(bool cpu);
    virtual ~ScnObjIBL();  // slot 0
    virtual void setReferencePos(mm::Vec3 const&) = 0;  // slot 8
    virtual const mm::Vec3& getReferencePos() const = 0;  // slot 9
    virtual void setFromCaptureTool() = 0;  // slot 10
    virtual void dispDebugWindow(bool, char const*, ml::WinProc*) {}  // slot 11
    virtual void setName(char const*) = 0;  // slot 12
    // Switch 2's slots 13-16 (table lbl_7100E63F20): inline, kept from the first unit with a subclass's table
    // (ScnObjIBLDr's, 0x71007B2370..). Each writes the calculation thread's transform and marks it changed, in the
    // form of ScnObjModel's setPos, setRot, setScl and setMat (bits 0x10 / 0x11); no symbols name them
    virtual void fn_71007B2370(mm::Vec3 const& pos) {  // slot 13: the transform's m_pos
        AttrTransform* trans = fn_7100BBDD60(true);
        trans->m_pos = pos;
        trans->m_flags |= 0x10;
    }
    virtual void fn_71007B23C0(mm::Vec3 const& rot) {  // slot 14: the transform's m_rot
        AttrTransform* trans = fn_7100BBDD60(true);
        trans->m_rot = rot;
        trans->m_flags |= 0x10;
    }
    virtual void fn_71007B2410(mm::Vec3 const& scl) {  // slot 15: the transform's m_scl
        AttrTransform* trans = fn_7100BBDD60(true);
        trans->m_scl = scl;
        trans->m_flags |= 0x10;
    }
    virtual void fn_71007B2460(mm::Mat44 const& mat) {  // slot 16: the transform's m_mat
        AttrTransform* trans = fn_7100BBDD60(true);
        trans->m_mat = mat;
        trans->m_flags |= 0x11;
    }

    // Switch 2 keeps the transform per thread (the constructor, 0x7100BBDA80, builds the threadval at 0x20 with its
    // out-of-line constructor 0x7100BBDBA0 and table lbl_7100E64348, clears the calculation copy with
    // AttrTransform::clear and copies it; each copy is 0x140 bytes). The struct and its names are not the original's
    struct RENDER_INFO {
        AttrTransform m_trans;
    };
    threadval<RENDER_INFO> m_info;  // 0x20 (the name is not the original's)
    unsigned int m_disp : 1;  // 0x850 isDisp (the name is not the original's)
    // the rest of the word: the constructor clears it with m_disp (one store), isDisp loads the whole 32-bit unit;
    // no reader found (the name is not the original's)
    unsigned int m_reservedBits : 31;
};
}  // namespace ml

#endif
