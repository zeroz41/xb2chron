#ifndef CLASSES_EVENT_SETUPSCENEENDWAIT_H
#define CLASSES_EVENT_SETUPSCENEENDWAIT_H

namespace event {
// Switch 2 only: an entry of the table evt.setupSceneEnd (ScriptCamMotion.cpp) scans: the scene whose end of setup
// waits, and for how many frames. Its layout is the table's ({const char*, int}, 0x10 bytes); no symbol, RTTI or
// donor names it (the name is not the original's).
struct SetupSceneEndWait {
    const char* m_eventName;
    int m_frames;
};
}  // namespace event

#endif
