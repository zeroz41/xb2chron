#ifndef CLASSES_GF_UNIT_71005439D0_H
#define CLASSES_GF_UNIT_71005439D0_H

#include <unordered_set>

#include "classes/gf/unit_7100541770.h"
#include "mm/Mat44.h"
#include "mm/mtl/StlAllocator.h"
#include "mm/mtl/Vector.h"

namespace mm { namespace mtl { class IAllocator; } }

namespace gf {

// Switch 2 only (Mercenaries Plus): the wave battle's hit shapes and the sets that own them. No symbol, RTTI or
// donor names any of them (the class, member and field names are not the original's). The shapes' code is
// unit_7100540B20's (partly written).

// the shapes' base (table lbl_7100E3C880, inlined into each shape's constructor: zero 0x8, bounds zero..unit, 1 at
// 0x30). Virtual slots 2..8 are named after one implementation (none has a name).
class GfWaveBattleHitShape {
public:
    // inline in each shape's constructor: no user, bounds zero..unit, owner 1, the flag word cleared; the shape
    // then stores its own table, copies the identity into its transform and sets owned (the derived table store
    // comes before the identity copy, so the transform is each shape's member, not the base's)
    GfWaveBattleHitShape()
        : m_user(nullptr), m_bounds{mm::Vec3::zero, mm::Vec3::unit}, m_owner(1), m_flags(0) {}
    // slots 0/1 (fn_71005412E0 empty; the deleting fn_71005412F0 traps, as an abstract class's does)
    virtual ~GfWaveBattleHitShape();
    // slot 2: the kind, 0 box (fn_7100541230), 1 capsule (fn_7100541570), 2 sphere (fn_7100541710)
    virtual int fn_7100541230() const = 0;
    // slot 3: sets the position and rotation (box fn_7100541240, capsule fn_7100541580; the sphere's
    // fn_7100541720 takes the position only)
    virtual void fn_7100541240(const mm::Vec3& position, const mm::Quat& rotation) = 0;
    // slots 4..6: set a box's, capsule's or sphere's parameters, empty here; each shape sets its own (box
    // fn_7100541270, capsule fn_71005415B0, sphere fn_7100541740)
    virtual void fn_7100541300(const GfWaveBattleHitBoxParam& param);
    virtual void fn_71005412C0(const GfWaveBattleHitCapsuleParam& param);
    virtual void fn_71005412D0(const GfWaveBattleHitSphereParam& param);
    // slot 7: rebuilds the transform and primitive from the parameters (box fn_7100540EC0, capsule fn_7100541420,
    // sphere fn_71005416D0)
    virtual void fn_7100540EC0() = 0;
    // slot 8: the bounds (box fn_7100541220, capsule fn_7100541560, sphere fn_7100541700)
    virtual void fn_7100541220(mm::Aabb& bounds) = 0;

    // deletes the shape when a set owns it (inline: the sets call slot 1 with no null check, as `delete this` does;
    // the name is not the original's)
    void release() {
        if (m_owned) {
            delete this;
        }
    }
    // clears m_near and m_hit, then slot 7 and slot 8 into m_bounds (unit_7100540B20)
    void fn_7100540CF0();
    // passes shape and other on to slot 3 of the object at 0x8, when there is one (fn_7100544680 calls it for
    // both shapes of a hit; unit_7100540B20, not written: it calls slot 3 of m_user, whose class is unknown)
    void fn_7100540D40(GfWaveBattleHitShape* shape, GfWaveBattleHitShape* other);

    // 0x8: an object whose slot 3 hears of hits; the wave hit components of unit_71005B5DC0 set it (their slot 6,
    // fn_71005B5DB0 and its overrides; the wave battle's builders pass their object's 0x80). Its class is not known
    // (the name is not the original's)
    void* m_user;
    mm::Aabb m_bounds;         // 0x10: slot 8 writes it, fn_7100542230 tests it first
    int m_owner;  // 0x30: the shapes of one owner do not hit each other (fn_71005443A0 skips equal values)
    // 0x34: a flag word, cleared whole by the constructor (its zero store stays apart from the owned bit's, the
    // identity's loads in between) and otherwise used a bit at a time (the word's name is not the original's)
    union {
        unsigned int m_flags;
        struct {
            // bit 0: a set deletes the shape when it lets it go
            unsigned int m_owned : 1;
            // bit 1: its bounds met another's while fn_7100544680 tested them; bit 2: their primitives met too
            // (fn_7100540CF0 clears both)
            unsigned int m_near : 1;
            unsigned int m_hit : 1;
            // the rest of the word: the original writes the bits with word stores (ldr/orr/str w), as a 32-bit run
            // does
            unsigned int : 29;
        };
    };
};

// 0x100 bytes, table lbl_7100E3C828, constructor fn_7100540D60, destructor fn_7100540E70 (clears m_owned)
class GfWaveBattleHitBox : public GfWaveBattleHitShape {
public:
    GfWaveBattleHitBox();
    ~GfWaveBattleHitBox();
    int fn_7100541230() const override;
    void fn_7100541240(const mm::Vec3& position, const mm::Quat& rotation) override;
    // fn_7100541270 (inline: fn_71005442F0 copies the parameters in place, as fn_7100544560 does the capsule's)
    void fn_7100541300(const GfWaveBattleHitBoxParam& param) override {
        m_param.m_position = param.m_position;
        m_param.m_rotation = param.m_rotation;
        m_param.m_size = param.m_size;
    }
    void fn_7100540EC0() override;
    void fn_7100541220(mm::Aabb& bounds) override;

    mm::Mat44 m_transform;  // 0x40
    GfWaveBattleHitBoxParam m_param;  // 0x80
    GfWaveBattleHitObb m_obb;         // 0xB0
};

// 0xE0 bytes, table lbl_7100E3C8D8, constructor fn_7100541310, destructor fn_71005413D0
class GfWaveBattleHitCapsule : public GfWaveBattleHitShape {
public:
    GfWaveBattleHitCapsule();
    ~GfWaveBattleHitCapsule();
    int fn_7100541230() const override;                                                   // fn_7100541570
    void fn_7100541240(const mm::Vec3& position, const mm::Quat& rotation) override;      // fn_7100541580
    // fn_71005415B0 (inline, as the box's)
    void fn_71005412C0(const GfWaveBattleHitCapsuleParam& param) override {
        m_param.m_position = param.m_position;
        m_param.m_rotation = param.m_rotation;
        m_param.m_length = param.m_length;
        m_param.m_radius = param.m_radius;
    }
    void fn_7100540EC0() override;                                                        // fn_7100541420
    void fn_7100541220(mm::Aabb& bounds) override;                                       // fn_7100541560

    mm::Mat44 m_transform;  // 0x40
    GfWaveBattleHitCapsuleParam m_param;  // 0x80
    GfWaveBattleHitSegment m_segment;     // 0xB0
};

// 0xA0 bytes, table lbl_7100E3C930, constructor fn_71005415F0, destructor fn_7100541680
class GfWaveBattleHitSphere : public GfWaveBattleHitShape {
public:
    GfWaveBattleHitSphere();
    ~GfWaveBattleHitSphere();
    int fn_7100541230() const override;                                                   // fn_7100541710
    void fn_7100541240(const mm::Vec3& position, const mm::Quat& rotation) override;      // fn_7100541720
    // fn_7100541740 (inline, as the box's)
    void fn_71005412D0(const GfWaveBattleHitSphereParam& param) override {
        m_param.m_center = param.m_center;
        m_param.m_radius = param.m_radius;
    }
    void fn_7100540EC0() override;                                                        // fn_71005416D0
    void fn_7100541220(mm::Aabb& bounds) override;                                       // fn_7100541700

    mm::Mat44 m_transform;  // 0x40
    GfWaveBattleHitSphereParam m_param;  // 0x80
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
    // brings each shape up to date with adds and removes queued, then applies the queued removes and adds
    void fn_7100544800();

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
    // tests a box, capsule or sphere made from the parameters for owner against the second set (as fn_71005443A0)
    bool fn_71005442F0(const GfWaveBattleHitBoxParam& param, int owner,
                       mm::mtl::Vector<const GfWaveBattleHitShape*>& hits);
    // brings shape up to date and adds the second set's shapes of other owners it hits to hits; true when hits
    // holds any
    bool fn_71005443A0(GfWaveBattleHitShape* shape, mm::mtl::Vector<const GfWaveBattleHitShape*>& hits);
    bool fn_7100544560(const GfWaveBattleHitCapsuleParam& param, int owner,
                       mm::mtl::Vector<const GfWaveBattleHitShape*>& hits);
    bool fn_71005445F0(const GfWaveBattleHitSphereParam& param, int owner,
                       mm::mtl::Vector<const GfWaveBattleHitShape*>& hits);
    // updates both sets; with m_flag, tells each pair of shapes (first set, second set) of other owners that hit
    // (the wave states' updates call it)
    void fn_7100544680();
    // whether a and b hit: their bounds, then their primitives by kind; with mark, sets their m_near and m_hit
    // (uses nothing of the world)
    bool fn_7100544940(GfWaveBattleHitShape* a, GfWaveBattleHitShape* b, bool mark);

    mm::mtl::IAllocator* m_allocator;
    GfWaveBattleHitShapeSet* m_firstSet;
    GfWaveBattleHitShapeSet* m_secondSet;
    bool m_flag;  // cleared by the constructor; fn_7100544680 tests the pairs only with it
};

}  // namespace gf

#endif
