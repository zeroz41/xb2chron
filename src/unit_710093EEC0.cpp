// skdlib's DetectCapsuleJob file (Switch 1 3.0.1 built the capsule job's executer, register and add functions in one
// unit, with the constructor inline). Switch 2 builds the constructor out of line ahead of the executer, so each file
// is [constructor, executer, register, add]; the split starts this unit at addApplyDetectJobs (0x710093EEC0,
// ApplyDetectJob.cpp's last function), the previous file's tail, which is not written yet; addDetectCapsuleJob
// (0x710093F340) starts the next unit.
#define MM_LIB_FROM_LIBS
#define SKD_LIB_PROJECT
#include "anm/JobQueue.h"
#include "skd/CollisionObj.h"
#include "skd/DetectInfo.h"
#include "skd/DetectJob.h"
#include "skd/ResSolver.h"

namespace skd {

const char* DetectCapsuleJob::_TYPE_NAME = "DetectCapsuleJob";

DetectCapsuleJob::DetectCapsuleJob(const CapsuleCollObj* obj, const ResNodeCollision* collision, const mm::Vec3& pos,
                                   DetectInfo* info0, DetectInfo* info1)
    : anm::Job(_TYPE_NAME, sizeof(DetectCapsuleJob), 1),
      m_pObj(obj),
      m_pCollision(collision),
      m_pos(pos),
      m_pInfo0(info0),
      m_pInfo1(info1) {}

void executeDetectCapsuleJob(anm::Job& job) {
    DetectCapsuleJob& capsuleJob = static_cast<DetectCapsuleJob&>(job);
    const CapsuleCollObj* obj = capsuleJob.m_pObj;
    const ResNodeCollision* collision = capsuleJob.m_pCollision;
    mm::Vec3 push;
    if (obj->detect(collision->m_radius, capsuleJob.m_pos, &push)) {
        if (capsuleJob.m_pInfo0 != nullptr) {
            capsuleJob.m_pInfo0->m_push = push * (1.0f - collision->m_weight);
            capsuleJob.m_pInfo0->m_hit = true;
        }
        if (capsuleJob.m_pInfo1 != nullptr) {
            capsuleJob.m_pInfo1->m_push = collision->m_weight * push;
            capsuleJob.m_pInfo1->m_hit = true;
        }
    }
}

void registerDetectCapsuleJobExecuter(anm::JobQueue* queue) { queue->registerFunc(1, executeDetectCapsuleJob); }

}  // namespace skd
