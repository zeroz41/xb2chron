#ifndef CLASSES_TL_TITLESTATESELECTOPTION_H
#define CLASSES_TL_TITLESTATESELECTOPTION_H

#include "classes/ai/State.h"
#include <new>

namespace ai { class State; }
namespace fw { class UpdateInfo; }
namespace gf { enum GEV : int; }

namespace tl {
class TitleMain;

// table 0x7100B40298
class TitleStateSelectOption : public ::ai::State {
public:
    // what TitleMain::initialize registers with its Fsm: the state made in a state buffer
    static ai::State* create(void* buffer) { return new (buffer) TitleStateSelectOption; }
    TitleStateSelectOption() : m_optionByte39(0) {}
    // inline: the deleting destructor only frees it
    virtual ~TitleStateSelectOption() {}  // slot 0
    virtual const char* getName() const;  // slot 2
    virtual void onEnter(void*, ai::State*);  // slot 3
    virtual void onLeave(void*, ai::State*);  // slot 4
    virtual void onStep(void*, void const*);  // slot 5
    void enter(TitleMain* title, ai::State* prev);
    void update(TitleMain* title, const fw::UpdateInfo& info);
    // Switch 2: update's tail after the option menu closes: waits for the title to close, then either marks the
    // title to skip its event (m_byte39 unchanged) or fades out and stops the title event; changes to state 2
    bool fn_71001504C0(TitleMain* title);

    // Switch 2 (size 0x20): the title option buffer's m_soundUi.m_byte39 when the state is entered (the name is not
    // the original's)
    unsigned char m_optionByte39;
};
}  // namespace tl

#endif
