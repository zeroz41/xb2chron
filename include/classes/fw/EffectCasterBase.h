#ifndef CLASSES_FW_EFFECTCASTERBASE_H
#define CLASSES_FW_EFFECTCASTERBASE_H

#include "mm/mtl/FixedVector.h"
#include "mm/mtl/IntrusivePtr.h"
#include "classes/mm/mtl/ReferenceObject.h"
#include "classes/fw/ReferenceFrame.h"

namespace fw { class EffectPoint; }
namespace mm { class Mat44; }
namespace ml { class ScnObjModel; }
namespace mm { namespace mtl { class IAllocator; } }

namespace fw { class UpdateInfo; }

namespace fw {
// table 0x7100B41320
class EffectCasterBase {
public:
    virtual void update(fw::UpdateInfo const&) = 0;  // slot 0
    virtual void postUpdate(fw::UpdateInfo const&) = 0;  // slot 1
    virtual ~EffectCasterBase();  // slot 2

    // registers the caster with EffectManager (when there is one) and in s_casterList
    EffectCasterBase(const EffectPoint* point, unsigned int layer);
    // deletes every caster whose m_isDead is set (EffectManager::tail calls it)
    static void tail();
    // Switch 2 only (0x71001681C0): makes the map Switch 2's tail parks dead casters in (lbl_7100F27348, an
    // allocator-backed std::map keyed by caster with a frame count; FrameworkMemory allocator 5); the EffectManager
    // constructor calls it
    static void fn_71001681C0();
    // Switch 2 only (0x7100168520): deletes the casters still parked in that map (their deleting destructor, slot 3)
    // and the map; the EffectManager destructor calls it
    static void fn_7100168520();

    void setScl(float scl);
    void setMotionFrame(float frame);
    void setStateName(const char* name);
    void setEfpMat(mm::Mat44& mtx, const char* name, int index);
    // moves the caster to layer through EffectManager, with its point (the names of the parameters are not the
    // original's)
    void changeLayer(unsigned int index, unsigned int layer);

    // cleared by the constructor, released by the destructor (reference_object.h's `m_RefCount > 0`); the frame the
    // caster follows: GfComEffectCaster::setupCaster stores its transform's frame, gf::EffectCaster::update syncs
    // its world matrix and copies it
    mm::mtl::IntrusivePtr<ReferenceFrame> pad_8;
    EffectPoint* m_pPoint;  // the constructor's, counted (the name is not the original's)
    // the constructor clears 0x18..0x2C; GfComEffectCaster::setupCaster stores its model's getInterface() here and
    // EffectCasterSend::getMdl reads it as a ml::ScnObjModelDrSys (the name is not the original's)
    ml::ScnObjModel* m_pModel;
    void* pad_20;
    unsigned int pad_28;
    unsigned char pad_2c[0x4];
    // Framework::getAllocator()'s, EffectCasterSend::create's allocator (the name is not the original's)
    mm::mtl::IAllocator* m_pAllocator;
    // 1 + the point's getPointCount(), EffectCasterSend::create's count (the name is not the original's)
    unsigned int m_pointCount;
    unsigned int m_layer;  // the constructor's, changeLayer's (the name is not the original's)
    bool m_isDead;  // tail deletes the casters that have it set (the name is not the original's)
    // (no more fields: gf::EffectCaster's constructor zeroes its own fields from 0x44, in this class's tail padding)

    // every caster (the file's static initializer constructs it, tail walks it)
    static mm::mtl::FixedVector<EffectCasterBase*, 256> s_casterList;
};
}  // namespace fw

#endif
