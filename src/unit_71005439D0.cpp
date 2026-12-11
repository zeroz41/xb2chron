// The wave battle's hit shape sets (Switch 2 only). The sets' add and remove (fn_71005455F0, fn_7100545720) follow
// this unit's code in unit_71005455F0's range: they are this file's last functions (the container code they
// instantiate sits in this unit's range), so they are written here.
#include "classes/gf/unit_71005439D0.h"

#include "classes/gf/GfAllocator.h"
#include "classes/mm/mtl/IAllocator.h"

namespace gf {

void fn_71005439D0(const GfWaveBattleHitSphereParam& sphere, mm::Aabb& bounds) {
    mm::Vec3 radius(vdupq_n_f32(sphere.m_radius));
    bounds.m_max = sphere.m_center + radius;
    bounds.m_min = sphere.m_center - radius;
}

GfWaveBattleHitWorld::GfWaveBattleHitWorld(mm::mtl::IAllocator* allocator)
    : m_allocator(allocator),
      m_firstSet(new (allocator, 16, MM_NEW_FILE, MM_NEW_LINE) GfWaveBattleHitShapeSet(allocator)),
      m_secondSet(new (allocator, 16, MM_NEW_FILE, MM_NEW_LINE) GfWaveBattleHitShapeSet(allocator)),
      m_flag(false) {}

GfWaveBattleHitShapeSet::GfWaveBattleHitShapeSet(mm::mtl::IAllocator* allocator)
    : m_allocator(allocator), m_shapes(mm::mtl::StlAllocator<GfWaveBattleHitShape*>(allocator)),
      m_pendingAdds(allocator), m_pendingRemoves(allocator), m_flags(0) {
    m_shapes.reserve(32);
    m_pendingAdds.reserve(32);
    m_pendingRemoves.reserve(32);
}

GfWaveBattleHitWorld::~GfWaveBattleHitWorld() {
    if (m_firstSet != nullptr) {
        delete m_firstSet;
        m_firstSet = nullptr;
    }
    if (m_secondSet != nullptr) {
        delete m_secondSet;
        m_secondSet = nullptr;
    }
}

GfWaveBattleHitShapeSet::~GfWaveBattleHitShapeSet() {
    m_flags |= 1;
    for (GfWaveBattleHitShape* shape : m_shapes) {
        shape->release();
    }
    m_flags &= ~1;
    m_shapes.clear();
    m_pendingAdds.clear();
    m_pendingRemoves.clear();
}

GfWaveBattleHitBox* GfWaveBattleHitWorld::fn_7100543E70() {
    GfWaveBattleHitShapeSet* set = m_firstSet;
    if (set->m_flags & 1) {
        return nullptr;
    }
    GfWaveBattleHitBox* shape = new (set->m_allocator, 16, MM_NEW_FILE, MM_NEW_LINE) GfWaveBattleHitBox();
    set->fn_71005455F0(shape);
    return shape;
}

GfWaveBattleHitCapsule* GfWaveBattleHitWorld::fn_7100543EE0() {
    GfWaveBattleHitShapeSet* set = m_firstSet;
    if (set->m_flags & 1) {
        return nullptr;
    }
    GfWaveBattleHitCapsule* shape = new (set->m_allocator, 16, MM_NEW_FILE, MM_NEW_LINE) GfWaveBattleHitCapsule();
    set->fn_71005455F0(shape);
    return shape;
}

GfWaveBattleHitSphere* GfWaveBattleHitWorld::fn_7100543F50() {
    GfWaveBattleHitShapeSet* set = m_firstSet;
    if (set->m_flags & 1) {
        return nullptr;
    }
    GfWaveBattleHitSphere* shape = new (set->m_allocator, 16, MM_NEW_FILE, MM_NEW_LINE) GfWaveBattleHitSphere();
    set->fn_71005455F0(shape);
    return shape;
}

GfWaveBattleHitBox* GfWaveBattleHitWorld::fn_7100543FC0() {
    GfWaveBattleHitShapeSet* set = m_secondSet;
    if (set->m_flags & 1) {
        return nullptr;
    }
    GfWaveBattleHitBox* shape = new (set->m_allocator, 16, MM_NEW_FILE, MM_NEW_LINE) GfWaveBattleHitBox();
    set->fn_71005455F0(shape);
    return shape;
}

GfWaveBattleHitCapsule* GfWaveBattleHitWorld::fn_7100544030() {
    GfWaveBattleHitShapeSet* set = m_secondSet;
    if (set->m_flags & 1) {
        return nullptr;
    }
    GfWaveBattleHitCapsule* shape = new (set->m_allocator, 16, MM_NEW_FILE, MM_NEW_LINE) GfWaveBattleHitCapsule();
    set->fn_71005455F0(shape);
    return shape;
}

GfWaveBattleHitSphere* GfWaveBattleHitWorld::fn_71005440A0() {
    GfWaveBattleHitShapeSet* set = m_secondSet;
    if (set->m_flags & 1) {
        return nullptr;
    }
    GfWaveBattleHitSphere* shape = new (set->m_allocator, 16, MM_NEW_FILE, MM_NEW_LINE) GfWaveBattleHitSphere();
    set->fn_71005455F0(shape);
    return shape;
}

bool GfWaveBattleHitWorld::fn_7100544110(GfWaveBattleHitBox*& shape) {
    if (!(m_firstSet->m_flags & 1) && shape != nullptr) {
        m_firstSet->fn_7100545720(shape);
        shape = nullptr;
        return true;
    }
    return false;
}

bool GfWaveBattleHitWorld::fn_7100544160(GfWaveBattleHitCapsule*& shape) {
    if (!(m_firstSet->m_flags & 1) && shape != nullptr) {
        m_firstSet->fn_7100545720(shape);
        shape = nullptr;
        return true;
    }
    return false;
}

bool GfWaveBattleHitWorld::fn_71005441B0(GfWaveBattleHitSphere*& shape) {
    if (!(m_firstSet->m_flags & 1) && shape != nullptr) {
        m_firstSet->fn_7100545720(shape);
        shape = nullptr;
        return true;
    }
    return false;
}

bool GfWaveBattleHitWorld::fn_7100544200(GfWaveBattleHitBox*& shape) {
    if (!(m_secondSet->m_flags & 1) && shape != nullptr) {
        m_secondSet->fn_7100545720(shape);
        shape = nullptr;
        return true;
    }
    return false;
}

bool GfWaveBattleHitWorld::fn_7100544250(GfWaveBattleHitCapsule*& shape) {
    if (!(m_secondSet->m_flags & 1) && shape != nullptr) {
        m_secondSet->fn_7100545720(shape);
        shape = nullptr;
        return true;
    }
    return false;
}

bool GfWaveBattleHitWorld::fn_71005442A0(GfWaveBattleHitSphere*& shape) {
    if (!(m_secondSet->m_flags & 1) && shape != nullptr) {
        m_secondSet->fn_7100545720(shape);
        shape = nullptr;
        return true;
    }
    return false;
}

bool GfWaveBattleHitWorld::fn_71005443A0(GfWaveBattleHitShape* shape, mm::mtl::Vector<const GfWaveBattleHitShape*>& hits) {
    shape->fn_7100540CF0();
    // over a copy of the second set
    for (GfWaveBattleHitShape* const& other : GfWaveBattleHitShapeSet::ShapeSet(m_secondSet->m_shapes)) {
        // hits never grows: what does not fit is left out
        if (shape->m_owner != other->m_owner && fn_7100544940(shape, other, false) &&
            hits.size() + 1 <= hits.capacity()) {
            hits.push_back(other);
        }
    }
    return hits.size() != 0;
}

bool GfWaveBattleHitWorld::fn_7100544560(const GfWaveBattleHitCapsuleParam& param, int owner,
                                         mm::mtl::Vector<const GfWaveBattleHitShape*>& hits) {
    GfWaveBattleHitCapsule capsule;
    capsule.m_owner = owner;
    capsule.fn_71005412C0(param);
    return fn_71005443A0(&capsule, hits);
}

bool GfWaveBattleHitWorld::fn_71005445F0(const GfWaveBattleHitSphereParam& param, int owner,
                                         mm::mtl::Vector<const GfWaveBattleHitShape*>& hits) {
    GfWaveBattleHitSphere sphere;
    sphere.m_owner = owner;
    sphere.fn_71005412D0(param);
    return fn_71005443A0(&sphere, hits);
}

void GfWaveBattleHitWorld::fn_7100544680() {
    m_firstSet->fn_7100544800();
    m_secondSet->fn_7100544800();
    if (m_flag) {
        GfWaveBattleHitShapeSet::ShapeSet firsts(m_firstSet->m_shapes);
        for (GfWaveBattleHitShape* const& first : firsts) {
            GfWaveBattleHitShapeSet::ShapeSet seconds(m_secondSet->m_shapes);
            for (GfWaveBattleHitShape* const& second : seconds) {
                if (first->m_owner != second->m_owner && fn_7100544940(first, second, true)) {
                    first->fn_7100540D40(first, second);
                    second->fn_7100540D40(second, first);
                }
            }
        }
    }
}

void GfWaveBattleHitShapeSet::fn_7100544800() {
    m_flags |= 2;
    for (GfWaveBattleHitShape* shape : m_shapes) {
        shape->fn_7100540CF0();
    }
    m_flags &= ~2;
    if (m_pendingRemoves.size() != 0) {
        for (GfWaveBattleHitShape*& shape : m_pendingRemoves) {
            ShapeSet::iterator it = m_shapes.find(shape);
            if (it != m_shapes.end()) {
                m_shapes.erase(it);
            }
            shape->release();
        }
        m_pendingRemoves.clear();
    }
    if (m_pendingAdds.size() != 0) {
        for (GfWaveBattleHitShape*& shape : m_pendingAdds) {
            m_shapes.insert(shape);
        }
        m_pendingAdds.clear();
    }
}

bool GfWaveBattleHitWorld::fn_7100544940(GfWaveBattleHitShape* a, GfWaveBattleHitShape* b, bool mark) {
    if (!fn_7100542230(a->m_bounds, b->m_bounds)) {
        return false;
    }
    if (mark) {
        a->m_near = true;
        b->m_near = true;
    }
    // the kind picks the derived shape; each view is read only under its kind
    GfWaveBattleHitBox* bBox = static_cast<GfWaveBattleHitBox*>(b);
    GfWaveBattleHitCapsule* bCapsule = static_cast<GfWaveBattleHitCapsule*>(b);
    GfWaveBattleHitSphere* bSphere = static_cast<GfWaveBattleHitSphere*>(b);
    bool hit;
    switch (a->fn_7100541230()) {
    case 0: {
        const GfWaveBattleHitObb& box = static_cast<GfWaveBattleHitBox*>(a)->m_obb;
        switch (b->fn_7100541230()) {
        case 0:
            hit = fn_71005422D0(box, bBox->m_obb);
            break;
        case 1:
            hit = fn_7100542790(box, bCapsule->m_segment);
            break;
        case 2:
            hit = fn_71005430D0(box, bSphere->m_param);
            break;
        default:
            return false;
        }
        break;
    }
    case 1: {
        const GfWaveBattleHitSegment& capsule = static_cast<GfWaveBattleHitCapsule*>(a)->m_segment;
        switch (b->fn_7100541230()) {
        case 0:
            hit = fn_71005431A0(capsule, bBox->m_obb);
            break;
        case 1:
            hit = fn_71005431B0(capsule, bCapsule->m_segment);
            break;
        case 2:
            hit = fn_7100543370(capsule, bSphere->m_param);
            break;
        default:
            return false;
        }
        break;
    }
    case 2: {
        const GfWaveBattleHitSphereParam& sphere = static_cast<GfWaveBattleHitSphere*>(a)->m_param;
        switch (b->fn_7100541230()) {
        case 0:
            hit = fn_7100543410(sphere, bBox->m_obb);
            break;
        case 1:
            hit = fn_71005434E0(sphere, bCapsule->m_segment);
            break;
        case 2:
            hit = fn_7100543580(sphere, bSphere->m_param);
            break;
        default:
            return false;
        }
        break;
    }
    default:
        return false;
    }
    if (hit && mark) {
        a->m_hit = true;
        b->m_hit = true;
    }
    return hit;
}

void GfWaveBattleHitShapeSet::fn_71005455F0(GfWaveBattleHitShape* shape) {
    if (!(m_flags & 2)) {
        m_shapes.insert(shape);
        return;
    }
    m_pendingAdds.push_back(shape);
}

void GfWaveBattleHitShapeSet::fn_7100545720(GfWaveBattleHitShape* shape) {
    if (!(m_flags & 2)) {
        ShapeSet::iterator it = m_shapes.find(shape);
        if (it != m_shapes.end()) {
            m_shapes.erase(it);
            shape->release();
        }
        return;
    }
    m_pendingRemoves.push_back(shape);
}

}  // namespace gf
