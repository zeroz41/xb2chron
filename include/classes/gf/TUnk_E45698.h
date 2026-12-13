#ifndef CLASSES_GF_TUNK_E45698_H
#define CLASSES_GF_TUNK_E45698_H

#include "classes/gf/SCOM.h"
#include "gf/GfReqParam.h"

namespace fw { class UpdateInfo; }

namespace gf {
// Switch 2 only (table lbl_7100E45698, 0x190 bytes; no RTTI, symbol or donor names it; the name is not the
// original's): the wave battle's party creation for a map jump, SCOM_CREATE_PARTY_OBJ's sibling of the same shape.
// Its create is SCOM_CREATE_PARTY_OBJ::create(info)'s copy (type 22, the info copied into m_info) and its exec ends
// with the same helper on m_info (fn_71006450D0). Not derived from SCOM_CREATE_PARTY_OBJ: its create stores only its
// own table (a derived class's inline constructor keeps the base table's store before m_info's construction).
class TUnk_E45698 : public ::gf::SCOM {
public:
    // slot 0: implicit (the table's slot 0 is SCOM's destructor, slot 1 the D0 fn_710065AAF0)
    explicit TUnk_E45698(SCOM_TYPE type) : SCOM(type) {}
    // slot 2 (fn_710065A1E0, not written yet): sets up the wave battle's movers and bonds, then fn_71006450D0 on
    // m_info and GfEvent::callPartyChange; done at once
    virtual bool exec(fw::UpdateInfo const&);
    // queues the type-22 request for a map jump (a copy of info); returns its handle (GfReqCommand::execMapjump)
    static GF_SCOM_HANDLE* fn_710065A2A0(const GfMapjumpInfo& info);

    GfMapjumpInfo m_info;  // the name is not the original's (SCOM_CREATE_PARTY_OBJ's)
};
}  // namespace gf

#endif
