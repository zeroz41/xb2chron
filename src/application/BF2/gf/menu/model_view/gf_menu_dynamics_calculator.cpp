#include "classes/gf/MenuForceCalculator.h"
#include "classes/fw/ForceCalculator.h"
#include "classes/fw/FrameworkMemory.h"
#include "classes/mm/mtl/IAllocator.h"
#include "classes/skd/DynamicsSolver.h"
#include "skd/ResSolver.h"
#include "mm/Vec3.h"
#include "mm/mtl/Vector.h"
#include <math.h>

namespace gf {

mm::mtl::IntrusivePtr<MenuForceCalculator> MenuForceCalculator::create() {
#line 30
    return new (fw::FrameworkMemory::getAllocator(5), 16, MM_NEW_FILE, MM_NEW_LINE) MenuForceCalculator();
}

MenuForceCalculator::MenuForceCalculator() : m_time(0.0f) {}

MenuForceCalculator::~MenuForceCalculator() {}

// solver 0 sums the time; between 1 and 10 seconds the force swings along z through one sine period (up to 100),
// scaled per node like the wind
void MenuForceCalculator::calcForce(float deltaTime, skd::DynamicsSolver const& solver,
                                    mm::mtl::Vector<mm::Vec3>* pForces) {
    if (solver.m_index == 0) {
        m_time += deltaTime;
    }
    mm::Vec3 force = mm::Vec3::zero;
    if (m_time >= 1.0f && m_time < 10.0f) {
        force.z = sinf((m_time - 1.0f) / 9.0f * 6.2831855f) * 100.0f;
    }
    for (unsigned int i = 0; i < pForces->size(); i++) {
        const skd::ResNode& resNode = (*solver.m_nodes.m_pResNodes)[i];
        (*pForces)[i] = force * resNode.m_windRate;
    }
}

mm::mtl::RTTI MenuForceCalculator::m_rtti("MenuForceCalculator", &fw::ForceCalculator::m_rtti, nullptr);

}  // namespace gf
