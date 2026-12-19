// skdlib's DetectPlaneJob file (Switch 1 3.0.1 built the plane job's executer, register and add functions in one unit,
// with the constructor inline). Switch 2 builds the constructor out of line ahead of the executer, so each file is
// [constructor, executer, register, add]; the split starts this unit at addDetectCapsuleJob (0x710093F340),
// the previous file's tail; addDetectPlaneJob (0x710093F5C0) starts the next unit.
#define MM_LIB_FROM_LIBS
#define SKD_LIB_PROJECT
#include "anm/JobQueue.h"
#include "skd/CollisionObj.h"
#include "skd/DetectInfo.h"
#include "skd/DetectJob.h"
#include "skd/NodeArray.h"
#include "skd/ResSolver.h"

namespace skd {

// The previous file's tail (DetectCapsuleJob's file ends with it; the split starts this unit here).
void addDetectCapsuleJob(const CapsuleCollObj* obj, const ResNodeCollision* collision, const NodeArray* nodes,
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
        queue->push(DetectCapsuleJob(obj, collision, pos, info0, info1));
    }
}

const char* DetectPlaneJob::_TYPE_NAME = "DetectPlaneJob";

DetectPlaneJob::DetectPlaneJob(const PlaneCollObj* obj, const ResNodeCollision* collision, const mm::Vec3& pos,
                               DetectInfo* info0, DetectInfo* info1)
    : anm::Job(_TYPE_NAME, sizeof(DetectPlaneJob), 2),
      m_pObj(obj),
      m_pCollision(collision),
      m_pos(pos),
      m_pInfo0(info0),
      m_pInfo1(info1) {}

void executeDetectPlaneJob(anm::Job& job) {
    DetectPlaneJob& planeJob = static_cast<DetectPlaneJob&>(job);
    const PlaneCollObj* obj = planeJob.m_pObj;
    const ResNodeCollision* collision = planeJob.m_pCollision;
    mm::Vec3 push;
    if (obj->detect(collision->m_radius, planeJob.m_pos, &push)) {
        if (planeJob.m_pInfo0 != nullptr) {
            planeJob.m_pInfo0->m_push = push * (1.0f - collision->m_weight);
            planeJob.m_pInfo0->m_hit = true;
        }
        if (planeJob.m_pInfo1 != nullptr) {
            planeJob.m_pInfo1->m_push = collision->m_weight * push;
            planeJob.m_pInfo1->m_hit = true;
        }
    }
}

void registerDetectPlaneJobExecuter(anm::JobQueue* queue) { queue->registerFunc(2, executeDetectPlaneJob); }

}  // namespace skd
