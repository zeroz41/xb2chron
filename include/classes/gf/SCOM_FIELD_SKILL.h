#ifndef CLASSES_GF_SCOM_FIELD_SKILL_H
#define CLASSES_GF_SCOM_FIELD_SKILL_H

#include "classes/gf/SCOM.h"

namespace fw { class UpdateInfo; }

namespace gf { class GF_SCOM_HANDLE; }

namespace gf {
// table 0x7100B6AA90
class SCOM_FIELD_SKILL : public ::gf::SCOM {
public:
    // out of line on Switch 2 (0x7100652320)
    SCOM_FIELD_SKILL(GF_SCOM_HANDLE* handle, unsigned int value, unsigned int value2);
    virtual bool exec(fw::UpdateInfo const&);  // slot 2
    static GF_SCOM_HANDLE* create(unsigned int);
    static GF_SCOM_HANDLE* createWithBlade(unsigned int, unsigned int);

    // the names are not the original's: what the create functions store (their arguments, in order)
    unsigned int m_value;
    int m_value2;
};
}  // namespace gf

#endif
