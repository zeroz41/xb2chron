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
    // out of line on Switch 2 (0x71000D0ED0): the base takes focal, flag is bit 0 of m_flags (the parameter names
    // are not the original's)
    CamMotion(bool focal, bool flag);
    virtual ~CamMotion();  // slot 0
    virtual void update(event::FrameInfo const&);  // slot 2
    void play(const char* name, const mm::Vec3& pos);
    void stop();

    // the layout follows CamObj's constructor (it builds the motion in place) and the destructor; the names are not
    // the original's. Size 0xC0.
    // bit 1: m_player plays, bit 2: m_playerEff plays (update tests them) (the name is not the original's)
    unsigned int m_flags;
    void* pad_48;  // stop frees it to the MotstmManager when bit 0 of m_flags is set
    void* pad_50;  // the same
    // Switch 2 keeps the effect player first and is 0xA0 bytes (update, 0x71000D1180, passes 0x70 to
    // CamEvaPlayer::update and 0x58 to CamEvaPlayerEff::update; the D0 deletes 0xA0 bytes)
    CamEvaPlayerEff m_playerEff;  // @0x58
    CamEvaPlayer m_player;  // @0x70 (0x30 bytes)
};
}  // namespace event

#endif
