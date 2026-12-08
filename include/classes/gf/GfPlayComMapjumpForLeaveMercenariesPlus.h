#ifndef CLASSES_GF_GFPLAYCOMMAPJUMPFORLEAVEMERCENARIESPLUS_H
#define CLASSES_GF_GFPLAYCOMMAPJUMPFORLEAVEMERCENARIESPLUS_H

#include "classes/gf/GfPlayCom.h"
#include "gf/GfReqParam.h"
#include "mm/mtl/RTTI.h"
namespace fw { class UpdateInfo; }

namespace gf {
// Switch 2 only: table lbl_7100E301D8, 0x1A0 bytes, m_rtti lbl_71011A9808; slot 1 is gf::GfPlayCom::~GfPlayCom().
// The class name follows its getFuncName string "MapjumpForLeaveMercenariesPlus" (the GfPlayComMapjumpForLeaveArena
// pattern, whose copy it is with GfGameWaveBattle in GfGameArena's place).
class GfPlayComMapjumpForLeaveMercenariesPlus : public GfPlayCom {
public:
    explicit GfPlayComMapjumpForLeaveMercenariesPlus(const GfMapjumpInfo& info)
        : GfPlayCom(55, false), m_req(-1), m_info(info), m_started(false) {}
    static GfPlayComMapjumpForLeaveMercenariesPlus* create(const GfMapjumpInfo& info);
    virtual const mm::mtl::RTTI* getRTTI() const { return &m_rtti; }  // slot 0
    virtual const char* getFuncName() const {  // slot 3
        static const char* func = "MapjumpForLeaveMercenariesPlus";
        return func;
    }
    virtual void start();  // slot 4
    virtual void end();  // slot 5
    virtual bool update(const fw::UpdateInfo& info, bool flag);  // slot 6
    static mm::mtl::RTTI m_rtti;

    unsigned int m_req;  // update's GfReqCommand::reqMapjump handle; the name is not the original's
    GfMapjumpInfo m_info;
    bool m_started;  // start sets it (nothing in the unit reads it); the name is not the original's
};
}  // namespace gf

#endif
