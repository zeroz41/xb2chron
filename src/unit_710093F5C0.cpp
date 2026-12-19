// skdlib's DetectSphereJob file (Switch 1 3.0.1 built the sphere job's executer, register and add functions in one
// unit, with the constructor inline). Switch 2 builds the constructor out of line ahead of the executer, so each file
// is [constructor, executer, register, add]; the split starts this unit at addDetectPlaneJob (0x710093F5C0), the
// previous file's tail, which is not written yet; addDetectSphereJob (0x710093F840) follows.
#define MM_LIB_FROM_LIBS
#define SKD_LIB_PROJECT
#include "anm/JobQueue.h"
#include "skd/CollisionObj.h"
#include "skd/DetectInfo.h"
#include "skd/DetectJob.h"
#include "skd/NodeArray.h"
#include "skd/ResSolver.h"

namespace skd {

// The previous file's tail (DetectPlaneJob's file ends with it; the split starts this unit here).
void addDetectPlaneJob(const PlaneCollObj* obj, const ResNodeCollision* collision, const NodeArray* nodes,
                       const mm::Vec3& pos, DetectInfoBuffer* buffer, anm::JobQueue* queue) {
    if (collision->m_groupMask & (1 << obj->m_pRes->m_group)) {
        DetectInfo* info0;
        if ((*nodes->m_pResNodes)[collision->m_node0].isFixed()) {
            info0 = nullptr;
        } else {
            info0 = buffer->alloc();
            info0->m_node = collision->m_node0;
        }
        DetectInfo* info1;
        if ((*nodes->m_pResNodes)[collision->m_node1].isFixed()) {
            info1 = nullptr;
        } else {
            info1 = buffer->alloc();
            info1->m_node = collision->m_node1;
        }
        queue->push(DetectPlaneJob(obj, collision, pos, info0, info1));
    }
}

const char* DetectSphereJob::_TYPE_NAME = "DetectSphereJob";

DetectSphereJob::DetectSphereJob(const ShpereCollObj* obj, const ResNodeCollision* collision, const mm::Vec3& pos,
                                 DetectInfo* info0, DetectInfo* info1)
    : anm::Job(_TYPE_NAME, sizeof(DetectSphereJob), 0),
      m_pObj(obj),
      m_pCollision(collision),
      m_pos(pos),
      m_pInfo0(info0),
      m_pInfo1(info1) {}

void executeDetectSphereJob(anm::Job& job) {
    DetectSphereJob& sphereJob = static_cast<DetectSphereJob&>(job);
    const ShpereCollObj* obj = sphereJob.m_pObj;
    const ResNodeCollision* collision = sphereJob.m_pCollision;
    mm::Vec3 push;
    if (obj->detect(collision->m_radius, sphereJob.m_pos, &push)) {
        if (sphereJob.m_pInfo0 != nullptr) {
            sphereJob.m_pInfo0->m_push = push * (1.0f - collision->m_weight);
            sphereJob.m_pInfo0->m_hit = true;
        }
        if (sphereJob.m_pInfo1 != nullptr) {
            sphereJob.m_pInfo1->m_push = collision->m_weight * push;
            sphereJob.m_pInfo1->m_hit = true;
        }
    }
}

void registerDetectSphereJobExecuter(anm::JobQueue* queue) { queue->registerFunc(0, executeDetectSphereJob); }

void addDetectSphereJob(const ShpereCollObj* obj, const ResNodeCollision* collision, const NodeArray* nodes,
                        const mm::Vec3& pos, DetectInfoBuffer* buffer, anm::JobQueue* queue) {
    if (collision->m_groupMask & (1 << obj->m_pRes->m_group)) {
        DetectInfo* info0;
        if ((*nodes->m_pResNodes)[collision->m_node0].isFixed()) {
            info0 = nullptr;
        } else {
            info0 = buffer->alloc();
            info0->m_node = collision->m_node0;
        }
        DetectInfo* info1;
        if ((*nodes->m_pResNodes)[collision->m_node1].isFixed()) {
            info1 = nullptr;
        } else {
            info1 = buffer->alloc();
            info1->m_node = collision->m_node1;
        }
        queue->push(DetectSphereJob(obj, collision, pos, info0, info1));
    }
}

}  // namespace skd
