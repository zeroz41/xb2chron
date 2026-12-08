#ifndef CLASSES_ML_SCNOBJLIGHT_H
#define CLASSES_ML_SCNOBJLIGHT_H

#include "classes/ml/ScnObj.h"
#include "classes/ml/threadval.h"
#include "ml/AttrTransform.h"
#include "mm/mtl/FixStr.h"

namespace mm { class Mat44; }
namespace mm { class Vec3; }

namespace ml {
// table 0x7100B77D88
class ScnObjLight : public ::ml::ScnObj {
public:
    // what a light keeps per thread (0x140 bytes: threadval's tvSwap copies that much): its transform (getTrans
    // returns a bank's)
    struct RENDER_INFO {
        AttrTransform m_trans;  // (the name is not the original's)
    };
    // the calculation thread's transform (true) or the render thread's (false)
    AttrTransform* getTrans(bool cpu);
    bool isDisp() const;
    bool isOfsMatrix() const;
    explicit ScnObjLight(Scn* scn);
    // Switch 2's virtuals are all inline: its table, destructors and inline functions sit with ScnObjLightDrSys's
    // (0x71007B1990..0x71007B1C00, the table at 0x7100E502D0), not in the unit of its constructor
    virtual ~ScnObjLight() {}  // slot 0
    virtual const char* getName() const { return m_name.m_str; }  // slot 6
    virtual bool isEnv() const { return false; }  // slot 8
    virtual float getFrame() const = 0;  // slot 9
    virtual void setFrame(float) = 0;  // slot 10
    virtual float getMaxFrame() const = 0;  // slot 11
    virtual void setFrameSpd(float) = 0;  // slot 12
    virtual float getFrameSpd() const = 0;  // slot 13
    virtual void setGroup(int) = 0;  // slot 14
    virtual int getGroup() const = 0;  // slot 15
    // Switch 2's setters reach the calculation thread's transform through getTrans and mark it changed (bit 4);
    // setOffsetPos and getOffsetPos moved to ScnObjLightDrSys (its slots 25 and 26)
    virtual void setPos(mm::Vec3 const& pos) {  // slot 16
        AttrTransform* trans = getTrans(true);
        trans->m_pos = pos;
        trans->m_flags |= 0x10;
    }
    virtual void setRot(mm::Vec3 const& rot) {  // slot 17
        AttrTransform* trans = getTrans(true);
        trans->m_rot = rot;
        trans->m_flags |= 0x10;
    }
    virtual void setScl(mm::Vec3 const& scl) {  // slot 18
        AttrTransform* trans = getTrans(true);
        trans->m_scl = scl;
        trans->m_flags |= 0x10;
    }
    virtual void setMat(mm::Mat44 const& mat) {  // slot 19
        AttrTransform* trans = getTrans(true);
        trans->m_mat = mat;
        trans->m_flags |= 0x11;
    }
    // Switch 2's slots 20-22 (0x71007B1B10 and 0x71007B1B30 do nothing, 0x71007B1B20 returns 0; no override is
    // known, so the parameters and the result type are not known). setDeugDisp2D is ScnObjLightDrSys's own on
    // Switch 2 (its slot 27)
    virtual void fn_71007B1B10() {}  // slot 20
    virtual bool fn_71007B1B20() { return false; }  // slot 21
    virtual void fn_71007B1B30() {}  // slot 22
    virtual void setFromCaptureTool() = 0;  // slot 23
    virtual void setLocalIBLName(char const*) = 0;  // slot 24

    mm::mtl::FixStr<64> m_name;  // 0x14 empty from the constructor (the name is not the original's)
    unsigned char pad_58[0x8];
    threadval<RENDER_INFO> m_info;  // its destructor's (the name is not the original's)
    unsigned int m_disp : 1;       // isDisp (the name is not the original's)
    unsigned int m_ofsMatrix : 1;  // isOfsMatrix (the name is not the original's)
    unsigned int pad_bits : 30;  // unknown flags: isDisp loads the whole 32-bit unit; the constructor clears them
};
}  // namespace ml

#endif
