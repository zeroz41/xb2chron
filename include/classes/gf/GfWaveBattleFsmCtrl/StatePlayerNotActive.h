#ifndef CLASSES_GF_GFWAVEBATTLEFSMCTRL_STATEPLAYERNOTACTIVE_H
#define CLASSES_GF_GFWAVEBATTLEFSMCTRL_STATEPLAYERNOTACTIVE_H

#include "classes/ai/State.h"
#include "classes/gf/unit_710054C580.h"
#include <new>

namespace ai { class State; }
namespace fw { class UpdateInfo; }

namespace gf {
// table lbl_7100E3CD78: GfWaveBattleFsmCtrl's state 0 (getName's string names it), GfGameTarget::StateDriverNotActive's twin: no searches or targets until every pad slot's player has a transform
class GfWaveBattleFsmCtrl::StatePlayerNotActive : public ::ai::State {
public:
    static ai::State* create(void* buffer);
    virtual ~StatePlayerNotActive() {}  // slot 0
    virtual const char* getName() const { return "StatePlayerNotActive"; }  // slot 2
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
