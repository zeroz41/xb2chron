#ifndef CLASSES_GF_SCOM_ENBOOK_DEFEAT_ENEMY_H
#define CLASSES_GF_SCOM_ENBOOK_DEFEAT_ENEMY_H

#include "classes/gf/SCOM.h"
#include "classes/gf/DataParamAcc.h"
namespace gf { class GF_OBJ_HANDLE; }

namespace fw { class UpdateInfo; }

namespace gf {
// table 0x7100B6B750
class SCOM_ENBOOK_DEFEAT_ENEMY : public ::gf::SCOM {
public:
    SCOM_ENBOOK_DEFEAT_ENEMY(SCOM_TYPE type, GF_SCOM_HANDLE* handle, unsigned int value) : SCOM(type, handle), m_value(value) {}
    virtual bool exec(fw::UpdateInfo const&);  // slot 2
    static GF_SCOM_HANDLE* create(GF_OBJ_HANDLE* handle);

    // the names are not the original's: what the create functions store (their arguments, in order)
    unsigned int m_value;
};
}  // namespace gf

#endif
