#ifndef CLASSES_GF_GFGAMEPAD_H
#define CLASSES_GF_GFGAMEPAD_H

#include "classes/gf/GfEvent.h"
#include "classes/gf/IGfEvent.h"
#include "classes/mm/mtl/PtrSingleton.h"
#include "fw/PadData.h"
#include "fw/PadRelay.h"
#include "mm/mtl/FixedVector.h"

namespace gf { class GfGamePad; }
namespace gf { class GfSetupParam; }
namespace fw { class UpdateInfo; }
namespace gf { enum EXEC_STATE : int; }
namespace gf { enum GF_STATE : int; }

namespace gf {
// a debug pad input (1.0.0's GfGamePad::setInterruptPadOnForDebug takes one; its update maps each through a table to
// a fw::PadActKey)
enum DWPAD : unsigned int;

// table 0x7100B55158
class GfGamePad : public ::mm::mtl::PtrSingleton< ::gf::GfGamePad>, public ::gf::IGfEvent {
public:
    // out of line on Switch 2 (0x71003146B0): the relay takes allocator 0, then it registers the listener and
    // binds the pad's actions
    GfGamePad(const GfSetupParam& param);
    virtual ~GfGamePad();  // slot 0
    // the player's pad data: the manager's at 0x50, else fw::PadManager::getControlPadData(0)
    static const fw::PadData& getPadPlayer();
    virtual void gevExecState(gf::EXEC_STATE);  // slot 2
    virtual void gevGameState(gf::GF_STATE, gf::GF_STATE);  // slot 3

    static void build(const GfSetupParam& param);
    static void destroy();
    static void update(const fw::UpdateInfo& info);
    static bool isEventPause();
    // rebinds the pad's actions for the current mode (debug or scenario game: event pause during an event or a
    // talk, else the menus; theater: event pause only)
    void changePadInputMode();
    // 1.0.0's (inline in 3.0.1)
    void initialize(const GfSetupParam&) {
        GfEvent::addEventCallback(this);
        m_initialized = true;
        changePadInputMode();
    }
    // 1.0.0's (inline in 3.0.1)
    void finalize() {
        m_padRelay.unbind();
        m_boundMode = -1;
        GfEvent::removeEventCallback(this);
        m_initialized = false;
    }
    // 1.0.0's (inline in 3.0.1)
    void clearUniqParams() {
        m_eventPause = false;
    }
    // 1.0.0's name (same code): the player held the escape buttons for 151 frames, so the party leader dies (and,
    // in 3.0.1, a landmark is set first in one place)
    void checkEmergencyEscape();
    void eventInGameEventPause();
    void eventInGameOpenMainMenu();
    void eventInGameOpenSystemMenu();
    void eventInGameOpenSkipTravelMenu();
    // 2.0.0's symbols name it. What it does: when the main menu may open and
    // GfMenuManager::canPlayerControl/isEnableMinimap hold, the controlled mover's alpha life is at least 1 and at
    // least two of party 0-2's first drivers are set, calls GfPlayFactory::createPartySwitchForIra.
    void eventInGameParty();

    bool m_initialized;  // isInitialized's (1.0.0): set while the listener is registered (the name is not the original's)
    bool m_eventPause;   // isEventPause's: the "pause_event" action came this frame (the name is not the original's)
    unsigned char pad_12[0x6];
    fw::PadRelay m_padRelay;  // the name is not the original's
    fw::PadData m_padData;    // the control pad's data copied each update; getPadPlayer's (the name is not the original's)
    // setInterruptPadOnForDebug's (1.0.0; nothing adds to it in 3.0.1): the name is not the original's
    mm::mtl::FixedVector<DWPAD, 64> m_interruptPads;
    unsigned int pad_1a0;  // new in 3.0.1: the constructor zeroes it
    // Switch 2: the action set changePadInputMode bound last (-1 none: the constructor and finalize store it;
    // changePadInputMode rebinds only when its mode differs) (the name is not the original's)
    int m_boundMode;
    unsigned char m_escapeCount;  // checkEmergencyEscape's frame count (the name is not the original's)
};
}  // namespace gf

#endif
