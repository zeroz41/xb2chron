#ifndef CLASSES_GF_UNIT_71005B5620_H
#define CLASSES_GF_UNIT_71005B5620_H

#include "classes/gf/GfComponent.h"

namespace fw { class Transform; }

namespace gf {
// Switch 2 only (Mercenaries Plus): the base of the wave battle's hit components (unit_71005B5DC0's box, capsule and
// sphere), the kind of component Switch 2 added at slot 5 (GfComSlot.h; the wave battle's builders fn_71005A4620,
// fn_71005A6B50 and fn_71005A7E20 register one there). Each keeps a shape of the party's GfWaveBattleHitWorld while
// it is active. 0x20 bytes, table lbl_7100E3FAC8 (slots 7-11 pure), m_rtti lbl_7100E3FAB0 (initialized data,
// GfComponent's as its base). No symbol, RTTI or donor names it (the class, member and field names are not the
// original's).
class GfComWaveHit : public GfComponent {
public:
    GfComWaveHit();  // fn_71005B5C10
    // fn_71005B5C30 (nothing to do); the deleting destructor fn_71005B5C40 traps, as an abstract class's does
    ~GfComWaveHit() override;
    const mm::mtl::RTTI* getRTTI() const override;           // fn_71005B5D80
    void changeLayer(unsigned int, unsigned int) override;  // fn_71005B5D90: nothing
    // slot 5: the owner number its shape gets (2 from the constructor; the builders pass 2)
    virtual void fn_71005B5DA0(int owner);
    // slot 6: what its shape gets at its 0x8 (the builders pass their object's 0x80)
    virtual void fn_71005B5DB0(void* user);
    // slot 7: takes the position and rotation of its shape (box fn_71005B5EF0, capsule fn_71005B6230, sphere
    // fn_71005B6530; slots 7-11 are named after the box's functions)
    virtual void fn_71005B5EF0(const fw::Transform& transform) = 0;
    // slots 8-11: makes its shape in the hit world's first set / lets it go, the same in the second set (box
    // fn_71005B5F80, fn_71005B5FF0, fn_71005B6030, fn_71005B60A0)
    virtual void fn_71005B5F80() = 0;
    virtual void fn_71005B5FF0() = 0;
    virtual void fn_71005B6030() = 0;
    virtual void fn_71005B60A0() = 0;
    // makes or lets go of its shape when active changes (in the set FLAG_FIRST_SET picks)
    void fn_71005B5C50(bool active);
    // which set its shape lives in: the second for true (the builders pass true); an active component moves its
    // shape over
    void fn_71005B5CC0(bool second);

    static mm::mtl::RTTI m_rtti;

    // 0x10: FLAG_ACTIVE, FLAG_FIRST_SET (a word: the original reads and writes it 32 bits wide)
    enum : unsigned int { FLAG_ACTIVE = 1u << 0, FLAG_FIRST_SET = 1u << 1 };
    unsigned int m_flags;
    int m_shapeOwner;  // 0x14: handed to its shape's m_owner
    void* m_user;      // 0x18: handed to its shape's m_user
};
}  // namespace gf

#endif
