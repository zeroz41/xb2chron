#ifndef CLASSES_EVENT_CSSNDMANAGER_H
#define CLASSES_EVENT_CSSNDMANAGER_H
#include "classes/event/IManager.h"
#include "classes/mm/mtl/Singleton.h"
#include "mm/mtl/FixStr.h"
#include "classes/fw/SoundManager.h"

namespace event { enum MSG_TYPE : int; }

namespace event {
// table 0x7100B3CD78; base at 0x0 event::IManager, base at 0x8 mm::mtl::Singleton<event::CsSndManager>
class CsSndManager : public IManager, public mm::mtl::Singleton<CsSndManager> {
public:
    // out of line on Switch 2 (0x71000F4A30: Singleton<CsSndManager>::getPtr's static in SkipManager::setSkipVolume,
    // FrameManager::pause and Manager::Manager call it)
    CsSndManager();
    virtual ~CsSndManager() {}  // slot 0
    virtual void OnEventProc(event::MSG_TYPE);  // slot 2
    void update();  // out of line
    void render();  // out of line
    // SeqManager's exec plays the named bgm as bgm 1: bgm 0's handle is started when bit 0 is set or bgm 0 has
    // that name, else the name is played paused (stopping a running bgm 1 first)
    void play(const char* name);
    // out of line (0x71000EEEA0; FrameManager::pause passes whether a sound pause type is set)
    void pause(bool);
    static void makePath(mm::mtl::FixStr<256>& out, const char* name);
    // OnEventProc's clear (inlined; the names are not the original's): stops each playing bgm
    void clear();
    void stop0();
    void stop1();
    // fields OnEventProc's clear resets (the names are not the original's)
    unsigned int m_flags;  // 0x10 bit 0: bgm 0 plays, bit 1: bgm 1 plays
    unsigned int m_reserved14;  // 0x14 write-only here: the constructor zeroes it (the name is not the original's)
    // Switch 2's 64-bit sound handles (kNoHandle when none: the constructor and the stops store -1)
    fw::SoundManager::Handle m_bgmHandle0;  // 0x18 fw::SoundManager::stopBgm's handle
    fw::SoundManager::Handle m_bgmHandle1;  // 0x20 fw::SoundManager::stopBgm's handle
    mm::mtl::FixStr<256> m_bgmName0;  // 0x28 emptied with m_bgmHandle0
    mm::mtl::FixStr<256> m_bgmName1;  // 0x12c emptied with m_bgmHandle1
    // update's watch of bgm 1 (the names are not the original's): the last play time read, how many updates it
    // stayed there, how many times the stall made it pause, the event frame play started it at
    float m_lastPlayTime;  // 0x230
    int m_stallCount;      // 0x234
    int m_stallPauses;     // 0x238
    float m_startFrame;    // 0x23c
    // write-only here: the constructor zeroes it (the name is not the original's)
    unsigned long m_reserved240;  // 0x240
    // SkipManager::setSkipVolume restarts bgm 1 at (FrameManager's frame + this) / 30 seconds (the name is not
    // the original's)
    float m_bgmFrame1;  // 0x248
    unsigned char pad_24c[0x4];
};
}  // namespace event

#endif
