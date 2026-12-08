#ifndef CLASSES_TL_TITLESTATESELECTEXTIPS_H
#define CLASSES_TL_TITLESTATESELECTEXTIPS_H

#include "classes/ai/State.h"
#include <new>

namespace ai { class State; }
namespace fw { class UpdateInfo; }

namespace tl {
class TitleMain;

// table lbl_7100E1D010; the name is its getName string's, "TitleStateSelectExTips" (new on Switch 2, state 12 of
// TitleMain's Fsm; its symbols are unnamed)
class TitleStateSelectExTips : public ::ai::State {
public:
    // what TitleMain::initialize registers with its Fsm: the state made in a state buffer
    static ai::State* create(void* buffer) { return new (buffer) TitleStateSelectExTips; }
    // inline: the deleting destructor only frees it
    virtual ~TitleStateSelectExTips() {}  // slot 0
    virtual const char* getName() const;  // slot 2
    virtual void onEnter(void*, ai::State*);  // slot 3
    virtual void onLeave(void*, ai::State*);  // slot 4
    virtual void onStep(void*, void const*);  // slot 5
    // onEnter's callee, an empty body out of line in TitleStateMainScreen (the other states' onEnter calls enter)
    void fn_7100151FA0(TitleMain* title, ai::State* prev);
    // onStep's callee (the other states' onStep calls update): runs title menu +0x198's open/wait/close sequence,
    // then state 2 (state 9 when the title asks to be destroyed)
    void fn_7100151FC0(TitleMain* title, const fw::UpdateInfo& info);
};
}  // namespace tl

#endif
