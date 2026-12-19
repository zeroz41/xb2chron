#ifndef CLASSES_ML_SCNOBJMODEL_H
#define CLASSES_ML_SCNOBJMODEL_H

#include "classes/ml/ScnObj.h"
#include "classes/ml/threadval.h"
#include "ml/AttrTransform.h"
#include "mm/mtl/FixStr.h"

namespace ml { class DebDraw; }
namespace ml { class WinProc; }
namespace mm { class Mat44; }
namespace mm { class Quat; }
namespace mm { class Vec3; }

namespace ml {
// table 0x7100B77F00
class ScnObjModel : public ::ml::ScnObj {
public:
    // what a model keeps per thread (0x140 bytes: threadval's tvSwap copies that much): its transform (getTrans
    // returns a bank's)
    // SW2's flags, moved into RENDER_INFO (setDisp's bit 16 and setClip's bit 1 at 0x150 of m_info.m_cpu)
    struct FLAGS {
        unsigned int m_disp : 1;      // isDisp, set by the constructor (the name is not the original's)
        unsigned int m_clip : 1;      // isClip; setClip sets it, so does the constructor (the name is not the original's)
        unsigned int pad_bits2 : 2;
        unsigned int m_warp : 1;      // setPosWarp sets it (the name is not the original's)
        // ScnObjModelDrSysStandard's constructor sets it when its draw model's m_mdlType is 3 (the name is not the original's)
        unsigned int m_mdlType3 : 1;
        unsigned int m_unkFlag6 : 1;  // the constructor's last step sets it (meaning unknown; the name is not the original's)
        unsigned int pad_bits7 : 1;
        unsigned int pad_bit8 : 1;    // SW2's constructor sets it before it clears them
        // cleared with m_warp by the per-swap reset once m_reserved144 is set (slot 2 of its copies, 0x7100BBFD00's
        // table; meaning unknown; the name is not the original's)
        unsigned int m_unkFlag9 : 1;
        unsigned int pad_bits10 : 6;
        unsigned int m_dispReq : 1;   // setDisp sets it, so does the constructor (the name is not the original's)
        unsigned int pad_bits17 : 15;  // unknown flags: isDisp loads the whole 32-bit unit; the constructor clears them
    };
    struct RENDER_INFO {
        AttrTransform m_trans;  // (the name is not the original's)
        // SW2 keeps the flags per thread: setDisp, setClip and tail reach them at 0x140 of the calculation copy;
        // threadval's constructor (0x7100BBD7A0) clears them in each copy
        FLAGS m_flags = FLAGS();
        // 0x144 (SW2) threadval's constructor clears it in each copy; nothing found reads it yet (the name is not
        // the original's)
        bool m_reserved144 = false;
    };
    // the offset its render applies, kept per thread (0x10 bytes)
    struct alignas(16) RENDER_OFFSET_INFO {
        mm::Vec3 m_ofs;  // getOffsetInfo returns it (the name is not the original's)
    };
    // the offset its render applies (fw::ModelObject::update copies its added offset there; the return type is
    // not in the symbol)
    mm::Vec3& getOffsetInfo(bool);
    ScnObjModel(Scn* scn, const char* name);
    void setFrameSpd(float spd);
    // the calculation thread's transform (true) or the render thread's (false)
    AttrTransform* getTrans(bool cpu);
    const AttrTransform* getTrans(bool cpu) const;
    void setClip(bool on);
    void setDisp(bool on);  // GfObjAcc::applyDisp passes whether the object and its parent show
    bool isDisp() const;
    bool isClip() const;
    FLAGS* fn_7100BBD8E0(bool cpu);  // the calculation copy's flags (true) or the render copy's (false)
    // the same for a const model (0x7100BBD9C0, after getTrans(bool) const: same bytes as fn_7100BBD8E0;
    // ScnObjModelDrSys::apply reads the render copy's flags through it)
    const FLAGS* fn_7100BBD9C0(bool cpu) const;
    // Switch 2: sets (true) or clears bit 1 of the 16-bit flags at 0x8a0; fw::ModelObject::update passes whether it
    // shows its model's nodes (0x7100BBDA00)
    void fn_7100BBDA00(bool on);
    // inline: subclass destructors inline its body (ScnObjModelDrSysStandard's, ScnObjModelDrSys's deleting one)
    virtual ~ScnObjModel() {}  // slot 0
    virtual void renderDebug(ml::DebDraw*);  // slot 3
    virtual void tail();  // slot 5
    // inline on Switch 2: the first unit with a subclass's table keeps them (ScnObjModelDrSysStandard's, 0x71007B07E0..),
    // not the unit of ScnObjModel's own table. The setters reach the calculation thread's transform through getTrans
    // and mark it changed (bit 4)
    virtual const char* getName() const { return m_name.m_str; }  // slot 6
    virtual void setDelete();  // slot 7
    virtual void setPos(mm::Vec3 const& pos) {  // slot 8
        AttrTransform* trans = getTrans(true);
        trans->m_pos = pos;
        trans->m_flags |= 0x10;
    }
    virtual void setPosWarp(mm::Vec3 const& pos) {  // slot 9
        AttrTransform* trans = getTrans(true);
        trans->m_pos = pos;
        trans->m_flags |= 0x10;
        fn_7100BBD8E0(true)->m_warp = true;
    }
    virtual void addPos(mm::Vec3 const& pos) {  // slot 10
        AttrTransform* trans = getTrans(true);
        trans->m_pos += pos;
        trans->m_flags |= 0x10;
    }
    virtual void setRot(mm::Vec3 const& rot) {  // slot 11
        AttrTransform* trans = getTrans(true);
        trans->m_rot = rot;
        trans->m_flags |= 0x10;
    }
    virtual void addRot(mm::Vec3 const& rot) {  // slot 12
        AttrTransform* trans = getTrans(true);
        trans->m_rot += rot;
        trans->m_flags |= 0x10;
    }
    virtual void addRot(mm::Quat const& rot) {  // slot 13
        AttrTransform* trans = getTrans(true);
        trans->m_quat = rot;
        trans->m_flags |= 0x12;
    }
    virtual void setScl(mm::Vec3 const& scl) {  // slot 14
        AttrTransform* trans = getTrans(true);
        trans->m_scl = scl;
        trans->m_flags |= 0x10;
    }
    // no component below 0.001: one that is lifts all three by its shortfall
    virtual void addScl(mm::Vec3 const& scl) {  // slot 15
        AttrTransform* trans = getTrans(true);
        mm::Vec3& s = trans->m_scl;
        s += scl;
        const float min = 0.001f;
        if (s.x < min) {
            s += mm::Vec3(vdupq_n_f32(min - s.x));
        }
        if (s.y < min) {
            s += mm::Vec3(vdupq_n_f32(min - s.y));
        }
        if (s.z < min) {
            s += mm::Vec3(vdupq_n_f32(min - s.z));
        }
        trans->m_flags |= 0x10;
    }
    // Switch 2's (table 0x7100E63E00 slot 16): copies the quaternion to the transform's 0x110 as addRot(mm::Quat
    // const&) does, but sets flag bits 0x14 where that sets 0x12
    virtual void fn_71007B0B10(mm::Quat const& rot) {  // slot 16
        AttrTransform* trans = getTrans(true);
        trans->m_quat = rot;
        trans->m_flags |= 0x14;
    }
    // the slots below are one higher on Switch 2 (GfObjAcc::applyAlpha calls setAlpha at 0x90)
    virtual void setMat(mm::Mat44 const& mat) {  // slot 17
        AttrTransform* trans = getTrans(true);
        trans->m_mat = mat;
        trans->m_flags |= 0x11;
    }
    virtual void setAlpha(float) = 0;  // slot 17
    virtual float getAlpha() const = 0;  // slot 18
    virtual void setWriteStencil(bool) = 0;  // slot 19
    virtual void setAlwaysTexStm(bool) = 0;  // slot 20
    virtual bool isMdlTexStm() const = 0;  // slot 21
    virtual bool isMemTexStm() const = 0;  // slot 22
    virtual const mm::Vec3& getAABBMax() const = 0;  // slot 23
    virtual const mm::Vec3& getAABBMin() const = 0;  // slot 24
    virtual const mm::Vec3& getCenter() const = 0;  // slot 25
    virtual float getLength() const = 0;  // slot 26
    virtual void setGroups(int) = 0;  // slot 27
    virtual int getGroups() = 0;  // slot 28
    virtual void dispDebugWindow(bool, char const*, ml::WinProc*) {}  // slot 29
    // Switch 2's slots 31-33 (0x71007B0BC0, 0x71007B0BD0 return 0, 0x71007B0BE0 does nothing; the parameters and
    // whether the results are bool are not known)
    virtual bool fn_71007B0BC0() { return false; }  // slot 31
    virtual bool fn_71007B0BD0() { return false; }  // slot 32
    virtual void fn_71007B0BE0() {}  // slot 33

    unsigned char pad_14[0xC];
    threadval<RENDER_INFO> m_info;  // its destructor's (the name is not the original's)
    threadval<RENDER_OFFSET_INFO> m_offsetInfo;  // getOffsetInfo returns one of its banks (the name is not the original's)
    mm::mtl::FixStr<32> m_name;  // 0x320 getName's, empty from the constructor (the name is not the original's)
    float m_frameSpd;             // setFrameSpd, 1 from the constructor (the name is not the original's)
    float m_unkValue;             // 0x348 1 from the constructor (meaning unknown; the name is not the original's)
    // 0x350 the constructor's name with its extension replaced by ".wismt"; ScnObjModelDrSysStandard's constructor
    // passes it to DrCreator::createMdl as the model's name (the name is not the original's)
    mm::mtl::FixStr<128> m_mdlName;
};

// a model's copies carry their flags past the transform (slot 0, 0x7100BBFD00) and drop the warp flags at each
// swap (slot 2, 0x7100BC00A0); the other information types keep threadval's own
template <>
void threadval<ScnObjModel::RENDER_INFO>::VALUE::fn_7100BBFCE0(VALUE* dst) const;
template <>
void threadval<ScnObjModel::RENDER_INFO>::VALUE::fn_7100147910();
}  // namespace ml

#endif
