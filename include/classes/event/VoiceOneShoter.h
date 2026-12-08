#ifndef CLASSES_EVENT_VOICEONESHOTER_H
#define CLASSES_EVENT_VOICEONESHOTER_H

#include "mm/mtl/FixedVector.h"
#include "classes/fw/SoundManager.h"

namespace event {
// table 0x7100B3D848
class VoiceOneShoter {
public:
    // out of line on Switch 2 (0x7100113AC0: VoiceManager's constructor calls it)
    VoiceOneShoter();
    // inline: VoiceManager's destructor inlines it
    virtual ~VoiceOneShoter() {}  // slot 0
    bool play(const char* name, float volume);
    void update();

    unsigned int m_flags;  // 0x8 bit 0: FrameManager::pause paused the one-shots (the name is not the original's)
    // the handles play starts; update drops the front one once it has stopped (the name is not the original's)
    // Switch 2's 64-bit sound handles (count at 0x30)
    mm::mtl::FixedVector<fw::SoundManager::Handle, 4> m_handles;  // 0x10
};
}  // namespace event

#endif
