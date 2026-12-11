#ifndef CLASSES_FW_UNIT_7100728860_H
#define CLASSES_FW_UNIT_7100728860_H

#include <unordered_map>
#include "ml/StlCustomAllocator.h"
#include "mm/threading/SpinLock.h"

namespace fw { class UpdateInfo; }
namespace mtl { class ALLOC_HANDLE; }
namespace mm { class Mat44; }

// Switch 2's sound system, part 1 (split unit ui/UICtrlRoll at 0x7100728860, which holds no UI code): free functions
// fw::SoundManager calls where Switch 1 called its ISoundDriver. Unnamed: the names are placeholders.
namespace fw {
enum SoundCategory : int;
// what fn_71007295D0 and fn_710072A530 play a sound with: 0x110 bytes that only Switch 2's SoundManager::playBgm,
// playVoice and playSe build, on the stack. The library (fn_71007299E0) reads 0x90, 0xC0, 0xE0 and 0xF0..0x108;
// the constructor leaves 0xC8 and 0xE8 unset. The type's and fields' names are not the original's.
struct SoundPlayParam {
    SoundPlayParam()
        : m_reserved0(), m_reservedC0(0), m_reservedD0(0), m_reservedD8(0), m_reservedE0(0), m_kind(0), m_volume(0.0f),
          m_reservedF8(0), m_reservedFC(0), m_reserved100(0), m_reserved104(0), m_category(), m_param(-1) {}
    unsigned long m_reserved0[0x18];
    unsigned long m_reservedC0;
    unsigned long pad_c8;
    unsigned long m_reservedD0;
    unsigned long m_reservedD8;
    unsigned long m_reservedE0;
    unsigned long pad_e8;
    int m_kind;  // 0xF0: 1 playBgm, 2 playVoice, 3 playSe
    float m_volume;  // 0xF4
    unsigned int m_reservedF8;
    unsigned int m_reservedFC;
    unsigned int m_reserved100;
    unsigned int m_reserved104;
    SoundCategory m_category;  // 0x108
    int m_param;  // 0x10C: playBgm's int parameter, -1 otherwise
};
// a sound the library plays, by its handle (the value of SoundLibrary::m_instances: 0x1B0 bytes, 16-byte aligned;
// the emplace copies it whole). Only the fields the handle queries read are named; the type's and fields' names are
// not the original's
struct alignas(16) SoundInstance {
    int m_state;  // nonzero while the sound exists (fn_710072AC40, SoundManager::isValid's)
    unsigned char pad_4[0x54];
    float m_volume;  // 0x58: fn_710072BA40 (SoundManager::getVolume's), 0 without the sound
    unsigned char pad_5c[0x4];
    float m_playTime;  // 0x60: fn_710072B380 (getPlayTime's), 0 without the sound
    unsigned char pad_64[0x8];
    SoundCategory m_category;  // 0x6C: fn_710072C500 (SoundManager::setCategory's) stores it
    unsigned char pad_70[0x8];
    bool m_categoryChanged;  // 0x78: fn_710072C500 sets it with the category
    unsigned char pad_79[0x3];
    float m_totalTime;  // 0x7C: fn_710072B4C0 (getTotalTime's), -1 without the sound
    unsigned char pad_80[0x120];
    // 0x1A0: state bits. 0x20 and 0x40 are pause states: fn_710072B100 (isPause) is true when either is set,
    // fn_710072AE60 (pause / pauseAll) tests and clears 0x20 when it resumes
    unsigned int m_flags;
    unsigned char pad_1a4[0xC];
};
// the sound system's object (0x139D0 bytes; fn_7100728870 makes it, its constructor is fn_710072E4F0). Only the
// sound table is named; the type's and fields' names are not the original's
class SoundLibrary {
public:
    typedef std::unordered_map<unsigned long, SoundInstance, std::hash<unsigned long>, std::equal_to<unsigned long>,
                               ml::StlCustomAllocator<std::pair<const unsigned long, SoundInstance>>>
        InstanceMap;
    unsigned char pad_0[0xF8];
    // 0xF8: the playing sounds by handle (the constructor gives its allocators the library's memory handle,
    // lbl_71011BEFC4, and a load factor of 1)
    InstanceMap m_instances;
    unsigned char pad_130[0xA350];
    // 0xA480: taken around the sound table's queries and changes (fn_710072B100, fn_710072AE60)
    mm::threading::SpinLock m_instanceLock;
    unsigned char pad_a484[0x954C];

    // whether the sound of that handle is paused (fn_710072B0E0's, SoundManager::isPause)
    bool fn_710072B100(unsigned long handle);
};
// the sound system's object, null until fn_7100728870 makes it (lbl_71011BEFC8; the name is not the original's)
extern SoundLibrary* s_soundLibrary;
// plays a stream ("stream/" names under "/bgm/", "/event/", "/blade/" or "/voice/"): SoundManager::playBgm's; the
// handle, ~0 for none. paused: SoundManager::playBgm's flag, or the manager paused; the last argument is 0 at every
// call and not read
unsigned long fn_71007295D0(const char* name, const SoundPlayParam& param, bool paused, int unused);
// plays a sound of a bank: SoundManager::playVoice's and playSe's (same arguments as fn_71007295D0)
unsigned long fn_710072A530(const char* name, const SoundPlayParam& param, bool paused, int unused);
// whether the sound device runs (every SoundManager forwarder tests it, after the singleton; Switch 1's
// ISoundDriver::isDeviceEnable)
bool fn_7100728980();
// SoundManager::update's last call, with its update info (Switch 1's ISoundDriver::update)
void fn_7100728950(const UpdateInfo& info);
// the voice language the library plays: 1 Japanese, 2 the others (SoundManager::fn_7100198980, from
// LangUtil::getVoiceType)
void fn_7100728A80(int voiceLanguage);
// SoundManager::setListeningPoint's (Switch 1's ISoundDriver::setListeningPoint)
void fn_7100728B60(const mm::Mat44& mtx);
// whether the sound system's object (lbl_71011BEFC8) exists: SoundManager::initialize sets nothing up when it does
bool fn_71007288D0();
// creates the sound system's object (0x139D0 bytes, operator new on the handle; lbl_71011BEFC8) in the memory of the
// handle, which it keeps (lbl_71011BEFC4); returns 0 (SoundManager::initialize, with FrameworkMemory::getMem(7))
int fn_7100728870(mtl::ALLOC_HANDLE handle);
// destroys the sound system's object (fn_710072F380, then operator delete of its 0x139D0 bytes) and forgets its memory
// handle (SoundManager::finalize and the destructor, last)
void fn_71007288F0();
}  // namespace fw

#endif
