#ifndef CLASSES_FW_UNIT_710072A7C0_H
#define CLASSES_FW_UNIT_710072A7C0_H

// Switch 2's sound system, part 2 (split unit unit_710072A7C0): see classes/fw/unit_7100728860.h. Placeholders.
namespace fw {
// stops the sound of a handle over fade (SoundManager::stopSe/stopVoice/stopBgm; the fade passed by reference,
// the last argument false at every SoundManager call)
void fn_710072A810(unsigned long handle, const float& fade, bool flag);
}  // namespace fw

#endif
