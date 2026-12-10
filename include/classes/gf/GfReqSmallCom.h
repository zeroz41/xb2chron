#ifndef CLASSES_GF_GFREQSMALLCOM_H
#define CLASSES_GF_GFREQSMALLCOM_H

#include "classes/mm/mtl/PtrSingleton.h"
#include "mm/mtl/FixedList.h"


namespace gf { class GfReqSmallCom; class SCOM; class GF_SCOM_HANDLE; class GF_OBJ_HANDLE; enum SCOM_TYPE : int; }
namespace fw { class UpdateInfo; }

namespace gf {

// table 0x7100B6AF20; GfReqManager makes one (0x1B078 bytes, 3.0.1's new) and updates it after its own commands
class GfReqSmallCom : public ::mm::mtl::PtrSingleton< ::gf::GfReqSmallCom> {
public:
    typedef mm::mtl::FixedList<SCOM*, 2048> RequestList;

    GfReqSmallCom();
    virtual ~GfReqSmallCom();  // slot 0
    void update(const fw::UpdateInfo& info);
    bool updateParallel(const fw::UpdateInfo& info);  // runs every parallel request; returns true
    static bool isExistCommand();
    static bool isExistCommandWithoutParallel();  // a request is queued in m_list (the parallel lists not counted)
    static bool isExistCommand(SCOM_TYPE type);  // a request of that type is queued or running
    bool isValid(GF_SCOM_HANDLE* handle);  // the request is still queued or running

    // inline: the create functions queue their request in place, then return its handle
    static GF_SCOM_HANDLE* addRequest(SCOM* request);
    static GF_SCOM_HANDLE* addRequestParallel(SCOM* request);
    // a new request's handle: the next count, never -1 (the name is not the original's)
    // a handle is the counter's value, not an address
    GF_SCOM_HANDLE* newHandle() {
        unsigned long handle = m_handleCount++;
        if (handle == static_cast<unsigned long>(-1)) {
            handle = m_handleCount++;
        }
        return reinterpret_cast<GF_SCOM_HANDLE*>(handle);
    }

    // the names below are not the original's: addRequest queues to m_list, addRequestParallel to m_parallelList
    // (m_subParallelList while m_isSubParallel is set)
    RequestList m_list;
    RequestList m_parallelList;
    RequestList m_subParallelList;
    unsigned long m_handleCount;
    bool m_isSubParallel;
    unsigned char pad_1B071[0x7];
};
}  // namespace gf


#endif
