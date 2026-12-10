#ifndef CLASSES_GF_SCOM_EXEC_CURRENT_BLADE_H
#define CLASSES_GF_SCOM_EXEC_CURRENT_BLADE_H

#include "classes/gf/SCOM.h"

namespace fw { class UpdateInfo; }

namespace gf { class GF_SCOM_HANDLE; }

namespace gf {
// table 0x7100B6AEF0
class SCOM_EXEC_CURRENT_BLADE : public ::gf::SCOM {
public:
    // out of line on Switch 2 (0x7100659790)
    SCOM_EXEC_CURRENT_BLADE(GF_SCOM_HANDLE* handle, unsigned int value);
    virtual bool exec(fw::UpdateInfo const&);  // slot 2
    static GF_SCOM_HANDLE* create(unsigned int);

    // the names are not the original's: what the create functions store (their arguments, in order)
    unsigned int m_value;
};
}  // namespace gf

#endif
