#ifndef CLASSES_GF_STATESALVAGEDIVEFADEIN_H
#define CLASSES_GF_STATESALVAGEDIVEFADEIN_H

#include "classes/ai/State.h"
#include <new>

namespace ai { class State; }
namespace fw { class UpdateInfo; }
namespace gf { class GfGameSalvage; }
namespace gf { class GfMenuCallContext; }

namespace gf {
// table 0x7100B573D0
class StateSalvageDiveFadeIn : public ::ai::State {
public:
    // what GfGameSalvage::initialize registers with its Fsm: the state made in a state buffer
    static ai::State* create(void* buffer) { return new (buffer) StateSalvageDiveFadeIn; }
    virtual ~StateSalvageDiveFadeIn() {}  // slot 0: inline (no unit defines it; GfGameSalvage::initialize makes the state, so its destructors are emitted there)
    virtual const char* getName() const;  // slot 2
    virtual void onEnter(void*, ai::State*);  // slot 3
    virtual void onLeave(void*, ai::State*);  // slot 4
    virtual void onStep(void*, void const*);  // slot 5
    // the state's own functions (out of line, in StateSalvageDiveStart's unit); the slots above hand them the game
    void enter(GfGameSalvage* salvage, ai::State* prev);
    void leave(GfGameSalvage* salvage, ai::State* next);
    void update(GfGameSalvage* salvage, const fw::UpdateInfo& info);

    long m_clock;  // when it began (the name is not the original's)
#ifdef XC2_SW2
    // Switch 2 times the fade by adding up the update steps instead of reading the clock: enter zeroes m_clock and
    // this, update adds UpdateInfo::m_deltaTime (0x7100382310, 0x7100382390; sized delete 0x28). The name is not
    // the original's.
    float m_time;
#endif
};
}  // namespace gf

#endif
