#ifndef CLASSES_GF_SCOM_OBJ_VFADE_OFF_H
#define CLASSES_GF_SCOM_OBJ_VFADE_OFF_H

#include "classes/gf/SCOM.h"

namespace gf { class GF_OBJ_HANDLE; }
namespace fw { class UpdateInfo; }

namespace gf {
// table 0x7100B6A980
class SCOM_OBJ_VFADE_OFF : public ::gf::SCOM {
public:
    // out of line on Switch 2 (create calls it; its symbol is in the original's): type 68, the object to turn off
    SCOM_OBJ_VFADE_OFF(GF_SCOM_HANDLE* handle, GF_OBJ_HANDLE* obj);
    // 2.0.0's symbols name it: queues a request that turns obj's volume fade off (none for no object);
    // SCOM_OBJ_VFADE::exec calls it when its fade ends
    static GF_SCOM_HANDLE* create(GF_OBJ_HANDLE* obj);
    virtual bool exec(fw::UpdateInfo const&);  // slot 2

    // the names are not the original's: what the create functions store (their arguments, in order)
    unsigned char pad_1c[0x4];
    GF_OBJ_HANDLE* m_value;
};
}  // namespace gf

#endif
