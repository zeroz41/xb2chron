#ifndef CLASSES_FW_DYNAMICSDRAWER_H
#define CLASSES_FW_DYNAMICSDRAWER_H

namespace mm { class Mat44; }
namespace skd { class Dynamics; }

namespace fw {
// draws a dynamics for debugging (DynamicsUpdater::drawDebug hands it its frame's world matrix and its dynamics)
class DynamicsDrawer {
public:
    // draws dynamics at mtx (0x209C bytes in dynamics_manager.cpp). 1.0.0 and 2.0.0 drawDebug call
    // fw::DynamicsDrawer::draw(mm::Mat44 const&, skd::Dynamics const&) with these arguments.
    void draw(const mm::Mat44& mtx, const skd::Dynamics& dynamics);
};
}  // namespace fw

#endif
