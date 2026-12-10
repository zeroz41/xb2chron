#ifndef CLASSES_GF_SCOM_DEAD_PARTICLE_H
#define CLASSES_GF_SCOM_DEAD_PARTICLE_H

#include "classes/gf/SCOM.h"

namespace fw { class UpdateInfo; }

namespace gf { class GF_SCOM_HANDLE; }

namespace gf {
// table 0x7100B6ABC8
class SCOM_DEAD_PARTICLE : public ::gf::SCOM {
public:
    // out of line on Switch 2 (0x7100657CC0)
    SCOM_DEAD_PARTICLE(GF_SCOM_HANDLE* handle, GF_OBJ_HANDLE* obj, unsigned int particle, float time);
    virtual bool exec(fw::UpdateInfo const&);  // slot 2
    static GF_SCOM_HANDLE* create(GF_OBJ_HANDLE* obj, unsigned int particle, float time);

    // (the field names are not the original's)
    GF_OBJ_HANDLE* m_obj;
    int m_step;                // 0: start the particle once the animation ends, 1: fade it out over m_time
    unsigned int m_particle;
    float m_time;              // the time left
    float m_totalTime;
};
}  // namespace gf

#endif
