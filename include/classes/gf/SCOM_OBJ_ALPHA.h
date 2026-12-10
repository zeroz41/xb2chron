#ifndef CLASSES_GF_SCOM_OBJ_ALPHA_H
#define CLASSES_GF_SCOM_OBJ_ALPHA_H

#include "classes/gf/SCOM.h"

namespace fw { class UpdateInfo; }
namespace gf { class GF_OBJ_HANDLE; }

namespace gf { class GF_SCOM_HANDLE; }

namespace gf {
// table 0x7100B6A950
class SCOM_OBJ_ALPHA : public ::gf::SCOM {
public:
    // out of line on Switch 2 (0x7100646F60), as in 2.0.0's symbols
    SCOM_OBJ_ALPHA(GF_SCOM_HANDLE* handle, GF_OBJ_HANDLE* obj, float time, float alpha);
    virtual bool exec(fw::UpdateInfo const&);  // slot 2
    // requests an alpha change of the object behind handle over time to alpha
    static GF_SCOM_HANDLE* create(gf::GF_OBJ_HANDLE* handle, float time, float alpha);
    // the same for each object mounted on handle (GfMountManager::getAppendHandles, attach 0)
    static void createWeapon(gf::GF_OBJ_HANDLE* handle, float time, float alpha);
    // 2.0.0's symbols name it. What it does: create's request with m_isPauseStop set (the request waits while
    // GfPause::isPause(0x80)).
    static GF_SCOM_HANDLE* createEventPause(gf::GF_OBJ_HANDLE* handle, float time, float alpha);

    // the names below are not the original's
    GF_OBJ_HANDLE* m_obj;
    float m_time;        // the fade's length
    float m_elapsed;
    float m_alpha;       // the alpha to reach
    float m_startAlpha;  // the object's alpha when the fade starts (read on the first exec while negative)
    bool m_isPauseStop;  // the request waits while GfPause::isPause(0x80)
};
}  // namespace gf

#endif
