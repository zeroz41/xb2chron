#ifndef CLASSES_GF_SCOM_BC_PARTICLE_H
#define CLASSES_GF_SCOM_BC_PARTICLE_H

#include "classes/gf/SCOM.h"

namespace fw { class UpdateInfo; }

namespace gf { class GF_SCOM_HANDLE; }

namespace gf {
// table 0x7100B6ABF8
class SCOM_BC_PARTICLE : public ::gf::SCOM {
public:
    // obj's particle over time; out of line on Switch 2 (0x7100658080)
    SCOM_BC_PARTICLE(GF_SCOM_HANDLE* handle, GF_OBJ_HANDLE* obj, float time);
    virtual bool exec(fw::UpdateInfo const&);  // slot 2
    // 2.0.0's symbols name them. Each queues the request unless obj is -1 or time is below 1e-6 (then -1); createPortal
    // sets particle 10, createPortalEvt particle 10 with the stop flag (callers: BladeChangeManager's procs,
    // BattleCharacter; updatePortalFade; GfGameScene::gevOpenPortal)
    static GF_SCOM_HANDLE* create(GF_OBJ_HANDLE* obj, float time);
    static GF_SCOM_HANDLE* createPortal(GF_OBJ_HANDLE* obj, float time);
    static GF_SCOM_HANDLE* createPortalEvt(GF_OBJ_HANDLE* obj, float time);

    // fields: create / createPortal / createPortalEvt fill them (the names are not the original's)
    GF_OBJ_HANDLE* m_obj;
    int m_step;                // 0: start the particle, 1: fade it out over m_time
    unsigned int m_particle;   // the object's attribute (DataParamAcc::getAttribute), or 0x11
    float m_time;              // the time left
    float m_totalTime;
    bool m_isStop;             // the time does not run while set
};
}  // namespace gf

#endif
