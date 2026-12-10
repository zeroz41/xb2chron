#ifndef CLASSES_GF_SCOM_SOLO_REX_H
#define CLASSES_GF_SCOM_SOLO_REX_H

#include "classes/gf/SCOM.h"

namespace fw { class UpdateInfo; }

namespace gf { class GF_SCOM_HANDLE; }

namespace gf {
// table 0x7100B6ACF8
class SCOM_SOLO_REX : public ::gf::SCOM {
public:
    // out of line on Switch 2 (0x7100658B90)
    SCOM_SOLO_REX(GF_SCOM_HANDLE* handle, bool value);
    virtual bool exec(fw::UpdateInfo const&);  // slot 2
    static GF_SCOM_HANDLE* create(bool);

    // the names are not the original's: what the create functions store (their arguments, in order)
    bool m_value;
};
}  // namespace gf

#endif
