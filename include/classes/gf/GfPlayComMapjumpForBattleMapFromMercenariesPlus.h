#ifndef CLASSES_GF_GFPLAYCOMMAPJUMPFORBATTLEMAPFROMMERCENARIESPLUS_H
#define CLASSES_GF_GFPLAYCOMMAPJUMPFORBATTLEMAPFROMMERCENARIESPLUS_H

#include "classes/gf/GfPlayCom.h"
#include "gf/GfReqParam.h"
#include "mm/mtl/RTTI.h"
namespace fw { class UpdateInfo; }

namespace gf {
// Switch 2 only: table lbl_7100E30220, 0x1A0 bytes, m_rtti lbl_71011A9820; slot 1 is gf::GfPlayCom::~GfPlayCom().
// The class name follows its getFuncName string "MapjumpForBattleMapFromMercenariesPlus" (the
// GfPlayComMapjumpForBattleMapFromArena pattern, whose copy it is with GfGameWaveBattle in GfGameArena's place).
class GfPlayComMapjumpForBattleMapFromMercenariesPlus : public GfPlayCom {
public:
    explicit GfPlayComMapjumpForBattleMapFromMercenariesPlus(const GfMapjumpInfo& info)
        : GfPlayCom(54, false), m_req(-1), m_info(info), m_started(false) {}
    static GfPlayComMapjumpForBattleMapFromMercenariesPlus* create(const GfMapjumpInfo& info);
    virtual const mm::mtl::RTTI* getRTTI() const { return &m_rtti; }  // slot 0
    virtual const char* getFuncName() const {  // slot 3
        static const char* func = "MapjumpForBattleMapFromMercenariesPlus";
        return func;
    }
    virtual void start();  // slot 4
    virtual void end();  // slot 5
    virtual bool update(const fw::UpdateInfo& info, bool flag);  // slot 6
    static mm::mtl::RTTI m_rtti;

    unsigned int m_req;  // start's GfReqCommand::reqMapjump handle; the name is not the original's
    GfMapjumpInfo m_info;
    bool m_started;  // start sets it (nothing in the unit reads it); the name is not the original's
};
}  // namespace gf

#endif
