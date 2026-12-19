#ifndef SKD_DETECTJOB_H
#define SKD_DETECTJOB_H

#include "anm/JobQueue.h"
#include "mm/Vec3.h"

namespace skd { class DetectInfoBuffer; }
namespace skd { class NodeArray; }
namespace skd { class CapsuleCollObj; }
namespace skd { class PlaneCollObj; }
namespace skd { class ShpereCollObj; }
namespace skd { struct DetectInfo; }
namespace skd { struct ResNodeCollision; }

namespace skd {
// a sphere's detection against one collision pair, run on a JobQueue (function 0): it writes the push into each
// node's DetectInfo, where there is one. 1.0.0 and Switch 2 keep the constructors out of line (Switch 1 3.0.1 inlines them).
struct DetectSphereJob : public anm::Job {
    // out of line on Switch 2, ahead of the executer
    DetectSphereJob(const ShpereCollObj* obj, const ResNodeCollision* collision, const mm::Vec3& pos,
                    DetectInfo* info0, DetectInfo* info1);

    static const char* _TYPE_NAME;  // "DetectSphereJob"

    const ShpereCollObj* m_pObj;
    const ResNodeCollision* m_pCollision;
    mm::Vec3 m_pos;
    DetectInfo* m_pInfo0;
    DetectInfo* m_pInfo1;
};

void executeDetectSphereJob(anm::Job& job);
void addDetectSphereJob(const ShpereCollObj* obj, const ResNodeCollision* collision, const NodeArray* nodes,
                        const mm::Vec3& pos, DetectInfoBuffer* buffer, anm::JobQueue* queue);

// a capsule's detection against one collision pair, run on a JobQueue (function 1), as DetectSphereJob
struct DetectCapsuleJob : public anm::Job {
    // out of line on Switch 2, ahead of the executer
    DetectCapsuleJob(const CapsuleCollObj* obj, const ResNodeCollision* collision, const mm::Vec3& pos,
                     DetectInfo* info0, DetectInfo* info1);

    static const char* _TYPE_NAME;  // "DetectCapsuleJob"

    const CapsuleCollObj* m_pObj;
    const ResNodeCollision* m_pCollision;
    mm::Vec3 m_pos;
    DetectInfo* m_pInfo0;
    DetectInfo* m_pInfo1;
};

void executeDetectCapsuleJob(anm::Job& job);
void addDetectCapsuleJob(const CapsuleCollObj* obj, const ResNodeCollision* collision, const NodeArray* nodes,
                         const mm::Vec3& pos, DetectInfoBuffer* buffer, anm::JobQueue* queue);

// a plane's detection against one collision pair, run on a JobQueue (function 2), as DetectSphereJob
struct DetectPlaneJob : public anm::Job {
    // out of line on Switch 2, ahead of the executer
    DetectPlaneJob(const PlaneCollObj* obj, const ResNodeCollision* collision, const mm::Vec3& pos,
                   DetectInfo* info0, DetectInfo* info1);

    static const char* _TYPE_NAME;  // "DetectPlaneJob"

    const PlaneCollObj* m_pObj;
    const ResNodeCollision* m_pCollision;
    mm::Vec3 m_pos;
    DetectInfo* m_pInfo0;
    DetectInfo* m_pInfo1;
};

void executeDetectPlaneJob(anm::Job& job);
void addDetectPlaneJob(const PlaneCollObj* obj, const ResNodeCollision* collision, const NodeArray* nodes,
                       const mm::Vec3& pos, DetectInfoBuffer* buffer, anm::JobQueue* queue);
}  // namespace skd

#endif
