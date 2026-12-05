#ifndef CLASSES_GF_GFPLAYCOMCHAINATTACK_H
#define CLASSES_GF_GFPLAYCOMCHAINATTACK_H

#include "classes/gf/GfPlayCom.h"

namespace gf {
// table 0x7100B58148
class GfPlayComChainAttack : public GfPlayCom {
public:
#ifdef XC2_SW2
    GfPlayComChainAttack();  // out of line on Switch 2 (0x7100387E20, called by create)
#else
    GfPlayComChainAttack() : GfPlayCom(40, true), m_step(0), m_state(0) {}
#endif
    static GfPlayComChainAttack* create();
    virtual const mm::mtl::RTTI* getRTTI() const { return &m_rtti; }  // slot 0
    virtual const char* getFuncName() const {  // slot 3
        static const char* func = "ChainAttack";
        return func;
    }
    virtual void start();  // slot 4
    virtual void end();  // slot 5
    virtual bool update(const fw::UpdateInfo& info, bool flag);  // slot 6
    static mm::mtl::RTTI m_rtti;

    int m_step;  // update's step: 0 counts m_state down and starts the setup, 1 updates the chain attack (the name is not the original's)
    int m_state;  // start sets 3; the name is not the original's
};
}  // namespace gf

#endif
