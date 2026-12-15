#include "anm/JobQueue.h"
#include "classes/fw/SensorManager.h"

namespace fw {

const char* SensorUpdateJob::_TYPE_NAME = "SensorUpdateJob";

SensorUpdateJob::SensorUpdateJob(unsigned int count) : anm::Job(_TYPE_NAME, sizeof(SensorUpdateJob), 0), m_count(count) {
    m_updaters[0] = nullptr;
    m_updaters[1] = nullptr;
    m_updaters[2] = nullptr;
    m_updaters[3] = nullptr;
}

void SensorUpdateJob::exec(anm::Job& job) {
    SensorUpdateJob& updateJob = static_cast<SensorUpdateJob&>(job);
    // walked by pointer next to the count (an indexed loop compares the count in 64 bits)
    SensorUpdater** updaters = updateJob.m_updaters;
    for (unsigned int i = 0; i < updateJob.m_count; ++updaters, ++i) {
        (*updaters)->m_delegate();
    }
}

}  // namespace fw
