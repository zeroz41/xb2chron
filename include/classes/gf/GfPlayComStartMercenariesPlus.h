#ifndef CLASSES_GF_GFPLAYCOMSTARTMERCENARIESPLUS_H
#define CLASSES_GF_GFPLAYCOMSTARTMERCENARIESPLUS_H

#include "classes/gf/GfPlayCom.h"
#include "classes/gf/IGfEvent.h"
#include "classes/mm/mtl/PtrSingleton.h"
namespace fw { class UpdateInfo; }

namespace gf {
// Switch 2 only: table lbl_7100E2F4A0 (0x28 bytes, id 51 like GfPlayComStartChallengeBattle), the Mercenaries Plus
// counterpart of GfPlayComStartChallengeBattle. Slot 0 stays GfPlayCom::getRTTI (no RTTI of its own); slot 7 is
// gevMapjump (IGfEvent's slot 43 on Switch 2); the PtrSingleton table at +0x60, the IGfEvent one at +0x80. The
// name is getFuncName's string.
class GfPlayComStartMercenariesPlus : public GfPlayCom,
                                      public ::mm::mtl::PtrSingleton<GfPlayComStartMercenariesPlus>,
                                      public ::gf::IGfEvent {
public:
    // the 32-bit value start sends GfGameWaveBattle (MsgGameWaveBattle type 4); its type is not known
    explicit GfPlayComStartMercenariesPlus(const unsigned int& param);  // out of line
    virtual ~GfPlayComStartMercenariesPlus();  // slot 1
    static GfPlayComStartMercenariesPlus* create(const unsigned int& param);
    virtual const char* getFuncName() const {  // slot 3
        static const char* func = "GfPlayComStartMercenariesPlus";
        return func;
    }
    virtual void start();  // slot 4
    virtual void end();  // slot 5
    virtual bool update(const fw::UpdateInfo& info, bool flag);  // slot 6
    virtual void gevMapjump(gf::GEV gev, const gf::MapjumpCallbackInfo& info);  // slot 7 (IGfEvent slot 43)

    unsigned int m_param;  // the name is not the original's
    bool m_mapjumped;  // gevMapjump sets it on GEV 2; update returns it (the name is not the original's)
};
}  // namespace gf

#endif
