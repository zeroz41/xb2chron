#ifndef CLASSES_GF_UNIT_71005B9C90_H
#define CLASSES_GF_UNIT_71005B9C90_H

#include "mm/mtl/RTTI.h"
#include "mm/mtl/FixedVector.h"
#include "mm/Vec3.h"
#include "mm/Mat44.h"
#include "fw/Transform.h"
#include "classes/gf/GfComProperty.h"
#include "classes/gf/unit_710054C580.h"

namespace gf { class GfComTransform; }
namespace gf { class TUnk_E3FF08; }

namespace gf {
// Switch 2 only: a property component (0xB0 bytes, table lbl_7100E3FD08, m_rtti lbl_71011B2A70 naming
// GfComProperty's as its base) that GfObjFactory's object builder (fn_710060E1A0) makes. It belongs to the wave
// battle: it keeps the movers its object's gimmick lists and a GfWaveBattleStateData countdown. Switch 2 keeps no
// class names (its m_rtti names ""), and no symbol or donor names it.
class TUnk_E3FD08 : public ::gf::GfComProperty {
public:
    TUnk_E3FD08();
    virtual const mm::mtl::RTTI* getRTTI() const { return &m_rtti; }  // slot 0
    virtual ~TUnk_E3FD08();  // slot 1
    // keeps the transform and its world transform, makes the gimmick-0x41 counter, reads MP_Common's "Value" rows
    // 63 and 64 (percent), and sets bit 0 of m_flags
    void fn_71005B9D60();
    // deletes the counter
    void fn_71005B9EB0();
    // keeps the battle's movers the object's gimmick lists (fn_71005608B0) and, with any, starts the countdown for
    // MP_Common's "Value" row 65
    void fn_71005B9F00();
    // the z axis of the object's world matrix
    void fn_71005BA010(mm::Vec3& out);
    // the object's world matrix
    const mm::Mat44& fn_71005BA060();
    // the current mover's id (0 past the end)
    unsigned int fn_71005BA090() const;
    // steps the countdown; once it finishes it restarts on the next mover (back to the first after the last)
    void fn_71005BA0C0(float dt);
    unsigned int fn_71005BA130() const;  // the counter's m_restNum
    unsigned int fn_71005BA140() const;  // the counter's m_totalNum
    bool fn_71005BA150() const;  // whether the counter's m_restNum is below 1
    // shows or hides the object (GfObjAcc::setDisp, OBJDISP 0x10)
    void fn_71005BA170(bool on);
    // whether the object's gimmick is of kind 0x41 with a handle
    bool fn_71005BA1C0();
    static mm::mtl::RTTI m_rtti;

    // (the names below are not the original's)
    unsigned int m_flags;  // 0x38: bit 0 set by fn_71005B9D60
    TUnk_E3FF08* m_counter;  // 0x40: made by fn_71005B9D60 for a gimmick of kind 0x41, deleted by fn_71005B9EB0
    GfComTransform* m_transform;  // 0x48
    fw::Transform m_initTransform;  // 0x50: the frame's world transform at fn_71005B9D60
    mm::mtl::FixedVector<unsigned int, 6> m_movers;  // 0x70
    unsigned int m_moverIndex;  // 0x90
    float m_rateA;  // 0x94: MP_Common "Value" row 63 / 100
    float m_rateB;  // 0x98: MP_Common "Value" row 64 / 100
    GfWaveBattleStateData m_countdown;  // 0x9C
};
}  // namespace gf

#endif
