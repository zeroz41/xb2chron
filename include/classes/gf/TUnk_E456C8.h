#ifndef CLASSES_GF_TUNK_E456C8_H
#define CLASSES_GF_TUNK_E456C8_H

#include "classes/gf/SCOM.h"
#include "mm/mtl/FixedVector.h"

namespace fw { class UpdateInfo; }
namespace gf { class GF_OBJ_HANDLE; }

namespace gf {
// Switch 2 only (table lbl_7100E456C8, 0x128 bytes; no RTTI, symbol or donor names it; the name is not the
// original's): the wave battle's party destruction, SCOM_DESTROY_PARTY_OBJ without the party setup (type 23). exec
// destroys the wave battle's movers once (GfWaveBattleMoverCtrl::fn_710056BB90, which fills m_handles), then waits
// until no handle in m_handles has an object left.
class TUnk_E456C8 : public ::gf::SCOM {
public:
    // slot 0: implicit (D1 fn_710065AB00, D0 fn_710065AB20 in gf_req_scom's tail; exec is the key function)
    explicit TUnk_E456C8(SCOM_TYPE type) : SCOM(type), m_isDestroyed(false) {}
    virtual bool exec(fw::UpdateInfo const&);  // slot 2 (fn_710065A620)
    // queues the type-23 request; returns its handle (GfReqCommand::execMapjump)
    static GF_SCOM_HANDLE* fn_710065A6D0();

    // the names below are not the original's (SCOM_DESTROY_PARTY_OBJ's)
    bool m_isDestroyed;
    unsigned char pad_1D[0x3];
    mm::mtl::FixedVector<GF_OBJ_HANDLE*, 32> m_handles;
};
}  // namespace gf

#endif
