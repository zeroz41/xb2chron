#ifndef CLASSES_FW_SOUNDMANAGER_H
#define CLASSES_FW_SOUNDMANAGER_H

#include "classes/fw/ManagerObject.h"
#include "classes/fw/ISoundDriver.h"
#include "classes/mm/mtl/PtrSingleton.h"
#include "classes/mm/mtl/List.h"
#include "mm/mtl/IntrusivePtr.h"
#include "classes/fw/SoundResource.h"
#include "classes/fw/SoundResSourceManager.h"
#include "classes/fw/SoundReferenceObject.h"
#include "mm/mtl/FixedVector.h"
#include "mm/mtl/FixStr.h"
#include "classes/fw/unit_7100728860.h"

namespace fw { class UpdateInfo; }
namespace mm { class Vec3; }
namespace mm { class Mat44; }
namespace fw { class SoundPack; }
namespace fw { enum SoundCategory : int; }
namespace fw { enum SoundVolumeType : int; }
namespace mm { namespace mtl { class IAllocator; }}

namespace fw {
// table 0x7100B42DA0; the base at 0x10 is mm::mtl::PtrSingleton<fw::SoundManager> (the constructor installs its
// table 0x7100B42E40 and asserts singleton.h's `get()==0`)
class SoundManager : public ::fw::ManagerObject, public ::mm::mtl::PtrSingleton< ::fw::SoundManager> {
public:
    // a playing sound's handle (the names are not the original's)
    // Switch 2's are 64 bits, ~0 for none: stopSe (0x7100199490) takes x1 and ignores -1, and GmkSe::dispose
    // (0x7100685740) keeps its handle in a 64-bit field it sets to -1
    typedef unsigned long Handle;
    static const Handle kNoHandle = ~0ul;
    SoundManager(mm::mtl::IAllocator* allocator);
    virtual ~SoundManager();  // slot 0
    virtual bool initialize();  // slot 2
    virtual bool finalize();  // slot 3
    virtual const char* getName() const;  // slot 5
    virtual void update(fw::UpdateInfo const&);  // slot 8
    virtual void tail(fw::UpdateInfo const&);  // slot 9

    void attachPoolMemory(void* memory, unsigned int size);
    void loadBattleSe();
    // releases m_commonSe and requests it again (dlc_common.xsp when m_dlc); tl::TitleStateChangeGameType::update
    // calls it
    void loadCommonSe();
    void pauseAll(bool pause, float fade);
    // a member: fw::SoundSsdDriver calls it on the instance (its this unused)
    mm::mtl::IAllocator* getProcAllocator();
    // Switch 2: hands the sound library the voice language LangUtil::setVoiceType selected (1: Japanese, 2: the
    // others) through fn_7100728A80; called on the instance, its this unused
    void fn_7100198980();
    // Switch 2: releases the sound bank of that name (fn_710072CEC0; GfEvtSe::destroySe passes "<file>.bnk");
    // called on the instance, its this unused
    void fn_7100198970(const mm::mtl::FixStr<128>& bank);
    // Switch 2: cuts name in place to its file name without the extension ("<dir>/<file>.<ext>" -> "<file>"): the
    // sound bank's name before ".bnk" goes on (GfEvtSe::destroySe, fn_7100199120 and destroyCommonSe); called on the
    // instance, its this unused. Null for an empty name, else the name
    mm::mtl::FixStr<128>* fn_7100197380(mm::mtl::FixStr<128>& name);
    // Switch 2: loads the sound bank of name ("<file>.bnk" from a path or a bank name; fn_710072CC10 with param):
    // gf::GfEvtSe::createSe and GfFieldSound pass their "<file>.bnk" and 0; called on the instance, its this unused
    void fn_71001987C0(const char* name, int param);
    // Switch 2: whether the sound of that name loops (fn_710072C900; SoundPack::registSource), false without the
    // sound device
    bool fn_7100199AD0(const char* name);
    // Switch 2: stops the sounds of that name at once (fn_710072AA00; SoundPack's destructor, per source); none
    // for null
    void fn_7100199D30(const char* name);
    // Switch 2: hands the sound system 0 for kind 1, 16/60 for kinds 7 and 15, 8/60 otherwise (fn_710072E4D0),
    // unless m_dlc is set or there is no sound device (fn_71005FF7F0 for BattleCharacter::ActionBladeArts)
    void fn_710019A6A0(int kind);
    // a new handle: the next of m_uniqueID's serial numbers, category in the top byte
    static unsigned int getUniqueID(SoundCategory category);
    void setListeningPoint(const mm::Mat44& mtx);
    void setCategoryVolume(SoundCategory category, float volume, float fade);
    void setCategoryPitch(SoundCategory category, float pitch, float fade);
    Handle playBgm(const char* name, float volume, bool flag, int param, SoundCategory category);
    bool startBgm(Handle handle);
    void stopBgm(Handle handle, float fade);  // GfMenuObjUtil::stopBGM's, for a nonzero handle
    Handle playVoice(const char* name, float volume, bool flag, SoundCategory category);
    bool startVoice(Handle handle);
    void stopVoice(Handle handle, float fade);
    SoundPack* getCommonPack();
    // the registered pack of a name and allocator, or null
    SoundPack* findPack(const char* name, mm::mtl::IAllocator* allocator);
    // plays the sound of that name (GfMenuObjUtil::playSE passes category 3)
    Handle playSe(const char* name, SoundPack* pack, float volume, SoundCategory category);
    // plays sound id of pack in category, at volume: the sound's handle, 0 when nothing plays
    Handle playSe(unsigned int id, SoundPack* pack, float volume, SoundCategory category);
    // Switch 2: whether pack is registered here and its bank ("<file name>.bnk") is loaded (fn_710072D490); the play
    // members play nothing otherwise
    bool fn_7100199120(SoundPack* pack);
    // stops the sound of handle, fading over fade (the driver's stopSe)
    void stopSe(Handle handle, float fade);
    // whether handle's sound still plays (GfComSound::flush drops its cache entry otherwise)
    bool isValid(Handle handle) const;
    bool isPlaying(Handle handle) const;
    bool isPause(Handle handle) const;
    bool isPreparing(Handle handle) const;
    bool isPrepared(Handle handle) const;
    void setCategory(Handle handle, SoundCategory category);
    void setVolume(Handle handle, float volume, float fade);
    float getVolume(Handle handle, SoundVolumeType type);
    void setPitch(Handle handle, float pitch, float fade);
    void setPan(Handle handle, float pan, float fade);
    void setPos(Handle handle, const mm::Vec3& pos);
    bool setPlayTime(Handle handle, float time);
    bool getPlayTime(Handle handle, float& time);
    bool getTotalTime(Handle handle, float& time);
    bool isLoop(Handle handle);
    // Switch 2 takes the sound id as 32 bits (its symbol is isLoop(unsigned int, SoundPack*): GmkDoor::closeDoor passes w1)
    bool isLoop(unsigned int id, SoundPack* pack);
    void pause(Handle handle, bool pause, float fade);
    void stopBgmAll();
    void stopSeAll();
    // 2.0.0's symbols name it. What it does: stores its bool at 0x44C8
    void setupGameType(bool flag);
    // Switch 2 also loads the pack's bank ("<file>.bnk") as it registers it, and unloads it as it removes it
    void registPack(SoundPack* pack);
    void removePack(SoundPack* pack);
    // releases m_commonSe (tl::TitleStateChangeGameType::update, when the game type changes)
    void destroyCommonSe();
    bool isCommonLoaded() const;
    bool isBattleLoaded() const;
    void detachPoolMemory(void* memory, unsigned int size);

    // whether the manager's sound plays anything: the singleton exists and the sound device runs (every forwarder
    // tests these two; the name is not the original's). Switch 2 has no driver object: the sound system's free
    // functions (classes/fw/unit_710072AC40.h) take Switch 1's ISoundDriver calls
    bool isDriverEnable() const {
        return mm::mtl::PtrSingleton<SoundManager>::get() != nullptr && fn_7100728980();
    }

    // serial number, first and last of the handles getUniqueID hands out (1.0.0 names the object; its fields'
    // names are not the original's)
    struct UniqueID {
        unsigned int current;
        unsigned int min;
        unsigned int max;
    };
    static UniqueID m_uniqueID;

    // a volume that moves from start to target over time seconds (update steps it; the names are not the
    // original's)
    struct Fade {
        Fade() : current(1.0f), target(1.0f), start(1.0f), time(0.0f), timer(0.0f) {}
        void update(float delta) {
            timer += delta;
            if (timer >= time) {
                timer = time;
                current = target;
            } else {
                current = (target - start) * (timer / time) + start;
            }
        }
        float current;
        float target;
        float start;
        float time;
        float timer;
    };

    // the names are not the original's
    // what finalize releases (SoundReferenceObject::release per element)
    mm::mtl::FixedVector<SoundReferenceObject*, 8> m_references;  // 0x18
    unsigned int m_reserved60;  // 0x60: zeroed by the constructor (the name is not the original's)
    Fade m_volume;  // 0x64: update hands m_volume * m_volume2 to the master volume
    Fade m_volume2;  // 0x78
    int m_pauseCount;  // 0x8C: pauseAll's nesting count: the sound pauses at the first, resumes at the last
    bool m_deviceEnable;  // 0x90
    mm::mtl::List<SoundPack*> m_packs;  // 0x98: over FrameworkMemory::getAllocator(5)
    // the sound resources initialize and loadBattleSe request (the names are not the original's: from their files)
    SoundResource* m_commonSe;  // 0xB8: "/sound/se/common.xsp"
    SoundResource* m_battleSystemSe;  // "/sound/se/se_btl_system.xsp"
    SoundResource* m_battleElemSe;  // "/sound/se/se_btl_elem.xsp"
    SoundResource* m_battleWeaponSe;  // 0xD0: "/sound/se/se_btl_weapon.xsp"
    // the driver's debug info (the names are not the original's; Switch 1's driver's updateDebugInfo took vectors of
    // these types and sizes): the constructor zeroes both, the destructor zeroes their counts (0x58E0, 0x6430)
    unsigned char pad_d8[0x8];
    mm::mtl::FixedVector<SoundHandleDebugInfo, 128> m_handleDebugInfo;  // 0xE0
    unsigned char pad_58e8[0x8];
    mm::mtl::FixedVector<SoundCategoryDebugInfo, 18> m_categoryDebugInfo;  // 0x58F0
    SoundResSourceManager m_resSourceManager;  // 0x6438
    bool m_dlc;  // 0x6458: setupGameType's flag
};
}  // namespace fw

#endif
