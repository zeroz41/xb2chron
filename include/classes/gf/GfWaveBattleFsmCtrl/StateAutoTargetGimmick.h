#ifndef CLASSES_GF_GFWAVEBATTLEFSMCTRL_STATEAUTOTARGETGIMMICK_H
#define CLASSES_GF_GFWAVEBATTLEFSMCTRL_STATEAUTOTARGETGIMMICK_H

#include "classes/ai/State.h"
#include "classes/gf/unit_710054C580.h"
#include <new>

namespace ai { class State; }
namespace fw { class UpdateInfo; }

namespace gf {
// table lbl_7100E3CDC0: GfWaveBattleFsmCtrl's state 1 (getName's string names it), GfGameTarget::StateAutoTarget's twin: each player's target from its search
class GfWaveBattleFsmCtrl::StateAutoTargetGimmick : public ::ai::State {
public:
    static ai::State* create(void* buffer);
    virtual ~StateAutoTargetGimmick() {}  // slot 0
    virtual const char* getName() const { return "StateAutoTargetGimmick"; }  // slot 2
    virtual void onEnter(void* owner, ai::State* prev);  // slot 3
    virtual void onLeave(void* owner, ai::State* next);  // slot 4
    virtual void onStep(void* owner, void const* arg) {  // slot 5
        update(static_cast<GfWaveBattleFsmCtrl*>(owner), *static_cast<const fw::UpdateInfo*>(arg));
    }
    // named after GfGameTarget's states' update (the name is not the original's)
    void update(GfWaveBattleFsmCtrl* owner, const fw::UpdateInfo& info);
};
}  // namespace gf

#endif
