// The wave battle's hit shape sets (Switch 2 only). The sets' add and remove (fn_71005455F0, fn_7100545720) follow
// this unit's code in unit_71005455F0's range: they are this file's last functions (the container code they
// instantiate sits in this unit's range), so they are written here.
#include "classes/gf/unit_71005439D0.h"

#include "classes/gf/GfAllocator.h"
#include "classes/mm/mtl/IAllocator.h"

namespace gf {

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
