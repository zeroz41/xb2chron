#ifndef CLASSES_TL_TITLESTATESELECTINFORMATION_H
#define CLASSES_TL_TITLESTATESELECTINFORMATION_H

#include "classes/ai/State.h"
#include <new>

namespace ai { class State; }
namespace fw { class UpdateInfo; }

namespace tl {
class TitleMain;

// table 0x7100E1D058; the name is its getName string's, "TitleStateSelectInformation" (new on Switch 2, state 13
// of TitleMain's Fsm). The target's symbols carried 1.0.0's TitleStateDebugSaveContinue over to this table; that
// class's getName and body differ.
class TitleStateSelectInformation : public ::ai::State {
public:
    // what TitleMain::initialize registers with its Fsm: the state made in a state buffer
    static ai::State* create(void* buffer) { return new (buffer) TitleStateSelectInformation; }
    // inline: the deleting destructor only frees it
    virtual ~TitleStateSelectInformation() {}  // slot 0
    virtual const char* getName() const;  // slot 2
    virtual void onEnter(void*, ai::State*);  // slot 3
    virtual void onLeave(void*, ai::State*);  // slot 4
    virtual void onStep(void*, void const*);  // slot 5
    // onEnter's callee, an empty body out of line in TitleStateMainScreen
    void fn_7100152090(TitleMain* title, ai::State* prev);
    void update(TitleMain* title, const fw::UpdateInfo& info);
};
}  // namespace tl

#endif
