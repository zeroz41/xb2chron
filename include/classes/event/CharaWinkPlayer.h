#ifndef CLASSES_EVENT_CHARAWINKPLAYER_H
#define CLASSES_EVENT_CHARAWINKPLAYER_H

namespace event { class CharaWeightPlayer; }

namespace event {
// table 0x7100B3CD10
class CharaWinkPlayer {
public:
    // out of line on Switch 2 (0x71000F29F0, before idle_start; 2.0.0's CharaWinkPlayer::CharaWinkPlayer)
    CharaWinkPlayer();
    virtual ~CharaWinkPlayer() {}  // slot 0
    // the blink states (1.0.0 names them; 3.0.1 keeps them out of line)
    void idle_start();
    void idle_waiting();
    void idle_wink();
    // the names below are not the original's
    unsigned int m_flags;  // 0x8; bit 0: idle_waiting does nothing
    // SW2 moves m_count into the hole after m_flags (idle_start stores it at 0xc; CharaObj's slot is 0x30 bytes)
    int m_count;  // 0xc; frames until the next step
    CharaWeightPlayer* m_weightPlayer;  // 0x10; plays the eye close/open eases
    void (CharaWinkPlayer::*m_state)();  // 0x18; the running idle_* state
    const char* m_stateName;  // 0x30; "close", ...
};
}  // namespace event

#endif
