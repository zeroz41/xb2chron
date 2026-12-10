#ifndef CLASSES_GF_SCOM_H
#define CLASSES_GF_SCOM_H

#include "classes/gf/GfReqSmallCom.h"

namespace fw { class UpdateInfo; }

namespace gf {
// what a request is: GfReqSmallCom::isExistCommand(SCOM_TYPE) compares it with m_type; the values are the ones
// the create functions pass. Switch 2 has one more type at 47 than Switch 1: SCOM_ACCESS_TARGET stays 46,
// SCOM_TARGET_UI is 48 (Switch 1: 47) and every later value is one higher
enum SCOM_TYPE : int {};

// table 0x7100B6A8E8
class SCOM {
public:
    // inline: every create function builds its request in place (the handle comes from GfReqSmallCom's counter)
    // state: SCOM_RELOAD_TEXT's request starts at 2 (stored in the constructor's order, before m_count)
    explicit SCOM(SCOM_TYPE type, GF_SCOM_HANDLE* handle = GfReqSmallCom::sys()->newHandle(), unsigned short state = 1)
        : m_handle(handle), m_state(state), m_count(0), m_type(type) {}
    virtual ~SCOM() { m_handle = reinterpret_cast<GF_SCOM_HANDLE*>(-1); }  // slot 0
    // true once the request is done
    virtual bool exec(fw::UpdateInfo const&) = 0;  // slot 2
    virtual unsigned long getObjHandle() const { return -1; }  // slot 3

    GF_SCOM_HANDLE* m_handle;  // the request's ID: the create functions return it (2.0.0 types it GF_SCOM_HANDLE*)
    // the names below are not the original's: the constructor sets them, isValid/isExistCommand read 0x12
    unsigned short m_state;
    unsigned char pad_12[0x2];
    int m_count;
    SCOM_TYPE m_type;
};

// inline: the create functions queue their request in place, then return its handle
inline GF_SCOM_HANDLE* GfReqSmallCom::addRequest(SCOM* request) {
    sys()->m_list.push_back(request);
    return request->m_handle;
}
// inline on Switch 2 too: no out-of-line copy is left (0x71006565D0, once labelled so, is SCOM_POPUP's constructor)
inline GF_SCOM_HANDLE* GfReqSmallCom::addRequestParallel(SCOM* request) {
    GfReqSmallCom* self = sys();
    if (!self->m_isSubParallel) {
        self->m_parallelList.push_back(request);
    } else {
        self->m_subParallelList.push_back(request);
    }
    return request->m_handle;
}
}  // namespace gf

#endif
