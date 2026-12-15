// skdlib's ApplyDetectJob.cpp (Switch 1: libs/skdlib/src/skdlib/composite/ApplyDetectJob.cpp). Switch 2 builds the
// job's constructor out of line ahead of its executer; addApplyDetectJobs follows the register function
// (0x710093EEC0, split into the next unit).
#define MM_LIB_FROM_LIBS
#define SKD_LIB_PROJECT
#include "anm/JobQueue.h"
#include "mm/mtl/FixedVector.h"
#include "skd/DetectInfo.h"
#include "skd/NodeArray.h"
#include "skd/Solver.h"

namespace skd {

const char* ApplyDetectJob::_TYPE_NAME = "ApplyDetectJob";

ApplyDetectJob::ApplyDetectJob(unsigned short node, NodeArray* nodes)
    : anm::Job(_TYPE_NAME, sizeof(ApplyDetectJob), 3), m_node(node), m_pNodes(nodes) {}

// executeApplyDetectJob (0x710093ED60) is not identical yet: the unrolled sum's fadd order differs

void registerApplyDetectJobExecuter(anm::JobQueue* queue) {
    queue->registerFunc(3, executeApplyDetectJob);
}

}  // namespace skd
