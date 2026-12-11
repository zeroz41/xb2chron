#ifndef CLASSES_GF_UNIT_710054E1A0_H
#define CLASSES_GF_UNIT_710054E1A0_H

#include "classes/mm/mtl/PtrSingleton.h"
#include "classes/fw/EffectManager.h"

namespace fw { class UpdateInfo; }
namespace gf { class GfSetupParam; }
namespace gf { class GF_OBJ_HANDLE; }
namespace gf { class MapjumpCallbackInfo; }
namespace gf { enum GEV : int; }

namespace gf {
// Switch 2 only: a field singleton of unit_710054E160 that GfFieldManager builds, updates, tells of map jumps and
// destroys like GfFieldTbox (table lbl_7100E3CCC0, base PtrSingleton table lbl_7100E3CCE0, 0x38 bytes, instance in
// PtrSingleton::sys()'s s_instance at lbl_7101070A18). Its steps take a bound gimmick's RSC_ID row of
// RSC_MPlusGmkList, wait its etherDropTime, then drop the items itm%dID/itm%dNum/itm%dPer of the gimmick
// (fn_710054E6E0, with baseHeight, box_distance, initWaitTime and disposeWaitTime).
// No symbol, RTTI or donor names it (the name is not the original's); the functions keep their placeholders, their
// shapes are GfFieldTbox's (build, destroy, update, gevMapjump, start; end/dispose/update inline as there).
class GfFieldGmkDropitem : public ::mm::mtl::PtrSingleton< ::gf::GfFieldGmkDropitem> {
public:
    // fn_710054E160: out of line (fn_710054E510 tail-calls it), as GfFieldTbox's
    GfFieldGmkDropitem(const GfSetupParam& param);
    virtual ~GfFieldGmkDropitem();  // slot 0: fn_710054E1A0
    void create(const GfSetupParam&) { m_isCreate = true; }  // GfFieldTbox::create's twin
    // back to no gimmick, fading the drop's effect out (GfFieldTbox::end's twin)
    void end() {
        m_time = 0.0f;
        m_step = nullptr;
        m_rscId = -1;
        m_handle = reinterpret_cast<GF_OBJ_HANDLE*>(-1);
        if (m_effect != 0) {
            mm::mtl::PtrSingleton<fw::EffectManager>::sys()->fadeOutDead(m_effect);
            m_effect = 0;
        }
    }
    // GfFieldTbox::dispose's twin
    void dispose() {
        end();
        if (m_isCreate) {
            m_isCreate = false;
        }
    }
    // runs the current step (GfFieldTbox::update(float)'s twin, without an emitter)
    void update(float dt) {
        if (m_step) {
            (this->*m_step)(dt);
        }
    }
    // builds the instance (operator new(0x38) from allocator 1, constructor fn_710054E160): GfFieldTbox::build's twin
    static void fn_710054E510(const GfSetupParam& param);
    // resets the drop (fades its effect out) and deletes the instance: GfFieldTbox::destroy's twin
    static void fn_710054E560();
    // runs the current step (a member function pointer) while the instance is active: GfFieldTbox::update's twin
    static void fn_710054E5E0(const fw::UpdateInfo& info);
    // on GEV 1 resets the drop and fades its effect out: GfFieldTbox::gevMapjump's twin
    void fn_710054E230(GEV gev, const MapjumpCallbackInfo& info);
    // resets the drop (fades its effect out) and binds it to the gimmick of handle, reading the gimmick's RSC_ID
    // and its etherDropTime from RSC_MPlusGmkList (GfPlayComMPlusFieldGimmick::start): GfFieldTbox::start's twin
    void fn_710054E2A0(GF_OBJ_HANDLE* handle);
    // whether the initial wait is over (m_waitDone) and no step runs any more (GfPlayComMPlusFieldGimmick::update)
    bool fn_710054E1F0();
    // the steps m_step runs (the first two set the next one)
    // the gimmick's disable effect, scale and sound (RSC_MPlusGmkList disableEffect, disableEffectScale, disableSE)
    void fn_710054E380(float dt);
    // waits etherDropTime while the gimmick is bound, then sets m_waitDone and starts fn_710054E6E0
    void fn_710054E630(float dt);
    // drops the gimmick's items (up to three) and ends the steps
    void fn_710054E6E0(float dt);

    // (the field names are not the original's; m_etherDropTime is named after its column)
    bool m_isCreate;  // create sets it, dispose clears it; the update runs m_step while it is set
    // set once the initial wait (bdat etherDropTime) has run out and the drop step fn_710054E6E0 starts
    // (fn_710054E630); fn_710054E2A0 clears it
    bool m_waitDone;
    int m_rscId;  // the gimmick's RSC_ID: its RSC_MPlusGmkList row
    float m_etherDropTime;  // RSC_MPlusGmkList etherDropTime: how long fn_710054E630 waits
    float m_time;  // the step's time so far
    // the current step, run with the frame's delta time (fn_710054E5E0); null once the drop is over
    void (GfFieldGmkDropitem::*m_step)(float deltaTime);
    GF_OBJ_HANDLE* m_handle;  // the bound gimmick's object
    unsigned int m_effect;  // the disable effect's handle (EffectManager), 0 for none
};
}  // namespace gf

#endif
