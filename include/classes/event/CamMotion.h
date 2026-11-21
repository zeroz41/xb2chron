#ifndef CLASSES_EVENT_CAMMOTION_H
#define CLASSES_EVENT_CAMMOTION_H

#include "classes/event/CamBase.h"
#include "classes/event/CamEvaPlayer.h"
#include "classes/event/CamEvaPlayerEff.h"

namespace event { class FrameInfo; }
namespace mm { class Vec3; }

namespace event {
// table 0x7100B3C938
class CamMotion : public ::event::CamBase {
public:
    virtual ~CamMotion();  // slot 0
    virtual void update(event::FrameInfo const&);  // slot 2
    void play(const char* name, const mm::Vec3& pos);
    void stop();

    // the layout follows CamObj's constructor (it builds the motion in place) and the destructor; the names are not
    // the original's. Size 0xC0.
    unsigned int pad_40;  // bit 1: m_player plays, bit 2: m_playerEff plays (update tests them)
    void* pad_48;  // stop frees it to the MotstmManager when bit 0 of pad_40 is set
    void* pad_50;  // the same
#ifdef XC2_SW2
    // Switch 2 keeps the effect player first and is 0xA0 bytes (update, 0x71000D1180, passes 0x70 to
    // CamEvaPlayer::update and 0x58 to CamEvaPlayerEff::update; the D0 deletes 0xA0 bytes)
    CamEvaPlayerEff m_playerEff;  // @0x58
    CamEvaPlayer m_player;  // @0x70 (0x30 bytes)
#else
    unsigned long pad_58;
    CamEvaPlayer m_player;  // @0x60 (0x40 bytes)
    CamEvaPlayerEff m_playerEff;  // @0xA0
    unsigned long pad_b8;
#endif
};
}  // namespace event

#endif
