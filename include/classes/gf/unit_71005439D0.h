#ifndef CLASSES_GF_UNIT_71005439D0_H
#define CLASSES_GF_UNIT_71005439D0_H

#include <unordered_set>

#include "mm/mtl/StlAllocator.h"
#include "mm/mtl/Vector.h"

namespace mm { namespace mtl { class IAllocator; } }

namespace gf {

// Switch 2 only (Mercenaries Plus): the wave battle's hit shapes and the sets that own them. No symbol, RTTI or
// donor names any of them (the class, member and field names are not the original's). The shapes' code is
// unit_7100540B20's (not written).

// the shapes' base (table lbl_7100E3C880, inlined into each shape's constructor: zero 0x8, Vec3 zero 0x10, Vec3 unit
// 0x20, 1 at 0x30)
class GfWaveBattleHitShape {
public:
    virtual ~GfWaveBattleHitShape();
    // deletes the shape when a set owns it (inline: the sets call slot 1 with no null check, as `delete this` does;
    // the name is not the original's)
    void release() {
        if (m_owned) {
            delete this;
        }
    }

    unsigned char pad_8[0x28];
    int m_owner;  // 0x30: the shapes of one owner do not hit each other (fn_71005443A0 skips equal values)
    // 0x34, bit 0 of a 4-byte bit-field word (the shapes' constructors store the word as 1, the sets test the bit):
    // a set deletes the shapes that have it when it lets them go
    unsigned int m_owned : 1;
};

// 0x100 bytes, table lbl_7100E3C828, constructor fn_7100540D60: a box (axes unitX/Y/Z at 0xC0/0xD0/0xE0, half
// extents 0.5 at 0xF0)
class GfWaveBattleHitBox : public GfWaveBattleHitShape {
public:
    GfWaveBattleHitBox();

    unsigned char pad_38[0xC8];
};

// 0xE0 bytes, table lbl_7100E3C8D8, constructor fn_7100541310: a capsule (position 0x80, rotation 0x90, 2.0 and 0.5
// at 0xA0/0xA4)
class GfWaveBattleHitCapsule : public GfWaveBattleHitShape {
public:
    GfWaveBattleHitCapsule();

    unsigned char pad_38[0xA8];
};

// 0xA0 bytes, table lbl_7100E3C930, constructor fn_71005415F0: a sphere (center 0x80, radius 0.5 at 0x90)
class GfWaveBattleHitSphere : public GfWaveBattleHitShape {
public:
    GfWaveBattleHitSphere();

    unsigned char pad_38[0x68];
};

// 0x88 bytes: a set of hit shapes that defers adds and removes while it is flagged (constructor fn_7100543AA0,
// destructor fn_7100543C60)
class GfWaveBattleHitShapeSet {
public:
    typedef std::unordered_set<GfWaveBattleHitShape*, std::hash<GfWaveBattleHitShape*>,
                               std::equal_to<GfWaveBattleHitShape*>, mm::mtl::StlAllocator<GfWaveBattleHitShape*> >
        ShapeSet;

    explicit GfWaveBattleHitShapeSet(mm::mtl::IAllocator* allocator);
    // deletes the shapes it owns
    ~GfWaveBattleHitShapeSet();
    // adds the shape, or queues it while adds are deferred (its code follows this unit's, in unit_71005455F0's range)
    void fn_71005455F0(GfWaveBattleHitShape* shape);
    // removes the shape and deletes it when it owns it, or queues it while removes are deferred (as fn_71005455F0)
    void fn_7100545720(GfWaveBattleHitShape* shape);

    mm::mtl::IAllocator* m_allocator;
    ShapeSet m_shapes;
    mm::mtl::Vector<GfWaveBattleHitShape*> m_pendingAdds;
    mm::mtl::Vector<GfWaveBattleHitShape*> m_pendingRemoves;
    // bit 0: going through m_shapes (no shape is made or let go); bit 1: adds and removes are queued
    unsigned int m_flags;
};

// 0x20 bytes: GfWaveBattleParty's hit shapes (constructor fn_7100543A10 takes the allocator, destructor
// fn_7100543BF0): two sets; the shapes of the second are the ones fn_71005443A0 tests against
class GfWaveBattleHitWorld {
public:
    explicit GfWaveBattleHitWorld(mm::mtl::IAllocator* allocator);
    ~GfWaveBattleHitWorld();
    // a new shape in the first set, nullptr while the set is busy
    GfWaveBattleHitBox* fn_7100543E70();
    GfWaveBattleHitCapsule* fn_7100543EE0();
    GfWaveBattleHitSphere* fn_7100543F50();
    // a new shape in the second set, nullptr while the set is busy
    GfWaveBattleHitBox* fn_7100543FC0();
    GfWaveBattleHitCapsule* fn_7100544030();
    GfWaveBattleHitSphere* fn_71005440A0();
    // lets the shape go from the first set and clears the pointer; false while the set is busy or without a shape
    bool fn_7100544110(GfWaveBattleHitBox*& shape);
    bool fn_7100544160(GfWaveBattleHitCapsule*& shape);
    bool fn_71005441B0(GfWaveBattleHitSphere*& shape);
    // the same for the second set
    bool fn_7100544200(GfWaveBattleHitBox*& shape);
    bool fn_7100544250(GfWaveBattleHitCapsule*& shape);
    bool fn_71005442A0(GfWaveBattleHitSphere*& shape);

    mm::mtl::IAllocator* m_allocator;
    GfWaveBattleHitShapeSet* m_firstSet;
    GfWaveBattleHitShapeSet* m_secondSet;
    bool m_flag;  // cleared by the constructor; nothing here reads it
};

}  // namespace gf

#endif
