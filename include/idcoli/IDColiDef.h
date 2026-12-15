#ifndef IDCOLI_IDCOLIDEF_H
#define IDCOLI_IDCOLIDEF_H

#include "idcoli/IDColiResult.h"
#include "mm/Vec3.h"

namespace idcoli {
class IDColiObj;

// a collision query against the ground (IDColiManager.cpp): callers build one on the stack, set the result's kind
// and the two leading options, call one test* and read m_result. Size 0x120 (ptlib::ParticleManager's frames). The
// field names are not the original's.
class IDColiDef {
public:
    IDColiDef();
    bool testLine(const mm::Vec3& start, const mm::Vec3& end);
    bool testRay(const mm::Vec3& pos, const mm::Vec3& dir, float, float);
    bool testSphere(const mm::Vec3& pos, float radius);
    bool testCapsule(const mm::Vec3& start, const mm::Vec3& end, float radius);
    bool testCharColiObj(IDColiObj* pObj, float);

    // what testLine runs through (the names are not the original's; fw::ColiCheck's setupQuery sets them from
    // ColiCheckConfig::m_flags bits 1, 0 and 3):
    // 0x0: the characters' tree (IDColiManager::m_charTree); the constructor and ParticleManager's tests clear it
    bool m_testCharacters;
    // 0x1: the grand objects (m_objList[KIND_GRAND]); the constructor and ParticleManager's tests set it
    bool m_testGrand;
    // 0x2: the ground characters (m_objList[KIND_GRDCHAR], IDColiObjGrdChar::testLine); the constructor sets it
    bool m_testGrdChar;
    unsigned char pad_3;
    // 0x4: the constructor clears it; fw::ColiCheck's tests store the config's radius squared (the name is inferred)
    float m_radiusSq;
    // 0x8: the constructor clears it; fw::ColiCheck's tests point it at their ColiCheckCallback
    fw::ColiCheckCallback* m_callback;
    IDColiResult m_result;  // 0x10
};
}  // namespace idcoli

#endif
