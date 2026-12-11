#ifndef CLASSES_GF_UNIT_71005AB250_H
#define CLASSES_GF_UNIT_71005AB250_H

#include "classes/fw/LookIkSolver.h"
#include "classes/gf/GfAllocator.h"
#include "classes/gf/unit_71005A7230.h"
#include "classes/gf/Plugin.h"
#include "fw/ParamAdapter.h"
#include "mm/mtl/IntrusivePtr.h"

namespace fw { class UpdateInfo; }
namespace gf { class GF_OBJ_HANDLE; }

namespace gf {
// Switch 2 only (Mercenaries Plus): the wave player behavior's plugin 4 (0x38 bytes, table lbl_7100E3EDC8, m_rtti
// lbl_71011B27B0 naming Plugin's as its base). It is pc::TargetIKPlugin's twin for the wave battle: the same look
// solver (the IK component's 3rd), the same param (the param manager's list 5, entry 4: LookParam), the same up and
// down ratios the animation's attribute bits 0x10/0x20 move, and the same look-angle test. It follows the wave
// property's target itself instead of MsgGameChangeTarget, and CHR_Bl_MP "InvalidLookAt" turns it off. Switch 2
// keeps no class names (its m_rtti names ""), and no symbol or donor names it (the name is not the original's: it
// rests on that twin).
class WavePlayerTargetIKPlugin : public ::gf::Plugin {
public:
    WavePlayerTargetIKPlugin();
    // its index in the wave player behavior's plugins (fn_71005A7730 sets its creator there)
    enum { PLUGIN_ID = 4 };
    // what the wave player behavior's plugin manager makes it with (fn_71005A9660)
    static Plugin* create() {
        return new (getAllocator(ALLOCATOR(0)), GF_NEW_FILE, GF_NEW_LINE, 8) WavePlayerTargetIKPlugin;
    }
    virtual const mm::mtl::RTTI* getRTTI() const { return &m_rtti; }  // slot 0
    virtual ~WavePlayerTargetIKPlugin();  // slot 1
    virtual void onActivate();  // slot 3
    virtual void onDeactivate();  // slot 4: forgets the target, the ratios back to 1 and the solver faded out
    virtual bool onSetup(GfComBehavior& behavior) {  // slot 5
        setup(static_cast<GfComBehaviorWavePlayer&>(behavior));
        return true;
    }
    virtual void onCleanup(GfComBehavior& behavior) {  // slot 6
        cleanup(static_cast<GfComBehaviorWavePlayer&>(behavior));
    }
    virtual void onUpdate(GfComBehavior& behavior, const fw::UpdateInfo& info) {  // slot 7
        update(static_cast<GfComBehaviorWavePlayer&>(behavior), info);
    }
    // (Switch 2 has no virtual setup, cleanup and update: the table ends at onUpdate)
    // takes the look solver and the look param; "InvalidLookAt" of the member's CHR_Bl_MP row turns it off
    bool setup(GfComBehaviorWavePlayer& behavior);
    void cleanup(GfComBehaviorWavePlayer&) { m_solver = nullptr; }
    // follows the wave property's target (while bits 0x1001 of its m_state are set), moves the ratios, and looks at
    // a live wave enemy within the look angle of the member's front
    void update(GfComBehaviorWavePlayer& behavior, const fw::UpdateInfo& info);

    // the ratios back to 1 and the solver faded out at once (onDeactivate's, and update's when the target goes;
    // inline: the name is not the original's)
    void resetLook() {
        m_upRatio = 1.0f;
        m_downRatio = 1.0f;
        m_solver->fadeOut(0.0f);
        m_solver->setTargetUpRatio(m_upRatio);
        m_solver->setTargetDownRatio(m_downRatio);
    }

    static mm::mtl::RTTI m_rtti;

    // (the field names are not the original's, after TargetIKPlugin's)
    GF_OBJ_HANDLE* m_target;                           // 0x10: the property's target; -1: none
    mm::mtl::IntrusivePtr<fw::LookIkSolver> m_solver;  // 0x18: setup's: the member's look solver
    fw::ParamAdapter m_param;                          // 0x20: setup's: the param manager's list 5, entry 4
    float m_upRatio;    // 0x28: the look solver's target up ratio: update moves it toward 0 or 1 by the animation
    float m_downRatio;  // 0x2C: and its down ratio
    bool m_invalid;     // 0x30: setup's: CHR_Bl_MP "InvalidLookAt" of the member (update does nothing)
};
}  // namespace gf

#endif
