#include "classes/fw/unit_7100728860.h"
#include "classes/fw/unit_710072A7C0.h"
#include "classes/fw/unit_710072AC40.h"
#include "AK/SoundEngine/unit_71009CF7B0.h"
#include "mm/Math.h"
#include "classes/fw/SoundManager.h"
#include "csvb/CsvbData.h"
#include "AK/SoundEngine/unit_7100B60DF0.h"
#include "unit_71009CCCF0.h"
#include "mtl/MemManager.h"
#include "mtl/MemManagerRegion.h"
#include "classes/mm/mtl/IAllocator.h"
#include "AK/SoundEngine/unit_7100B66060.h"
#include "unit_710096A780.h"
#include "unit_71009CF7B0.h"
#include <stdio.h>
#include <string.h>
#include <algorithm>

namespace fw {

// in the order of their addresses (lbl_71011BEFC4..lbl_71011BEFF0), the order the static initializer constructs them
mtl::ALLOC_HANDLE s_soundLibraryMem;
SoundLibrary* s_soundLibrary;
mm::mtl::FixedVector<const char*, 2> s_packSuffixes;
bool s_iraMusicPack;
ml::CriticalSection s_soundLibraryLock;

int fn_7100728870(mtl::ALLOC_HANDLE handle) {
    s_soundLibraryMem = handle;
    s_soundLibrary = new (handle, nullptr, 0) SoundLibrary();
    return 0;
}

bool fn_71007288D0() {
    return s_soundLibrary != nullptr;
}

void fn_71007288F0() {
    if (s_soundLibrary != nullptr) {
        delete s_soundLibrary;
        s_soundLibrary = nullptr;
    }
    s_soundLibraryMem = mtl::ALLOC_HANDLE();
}

void fn_7100728950(const UpdateInfo& info) {
    SoundLibrary* library = s_soundLibrary;
    if (library != nullptr && library->m_deviceEnabled) {
        library->fn_71007289A0(info);
    }
}

bool fn_7100728980() {
    SoundLibrary* library = s_soundLibrary;
    return library != nullptr && library->m_deviceEnabled;
}

void SoundLibrary::fn_71007289A0(const UpdateInfo& info) {
    if (!fn_71009CF670()) {
        return;
    }
    fn_710072FF80();
    fn_7100730600(info);
    fn_71009D2000(true);
    fn_71007309A0();
    fn_7100730B60();
    fn_7100730D60();
    fn_7100730EA0(info);
    for (InstanceMap::iterator it = m_instances.begin(); it != m_instances.end(); ++it) {
        int position = 0;
        if (fn_71009D3210(it->second.m_state, &position, true) == 1) {
            it->second.m_playTime = position * 0.001f;
        }
    }
}

bool fn_7100728A80(int voiceLanguage) {
    SoundLibrary* library = s_soundLibrary;
    if (library == nullptr) {
        return false;
    }
    if (library->m_voiceLanguage == voiceLanguage) {
        return false;
    }
    library->m_nextVoiceLanguage = voiceLanguage;
    if (voiceLanguage == 0) {
        return false;
    }
    // the voices playing stop before the engine's language changes
    for (SoundLibrary::InstanceMap::iterator it = library->m_instances.begin(); it != library->m_instances.end();
         ++it) {
        if (it->second.m_kind == 2) {
            library->fn_710072A860(it->first, 0);
        }
    }
    library->m_voiceLanguage = library->m_nextVoiceLanguage;
    library->m_nextVoiceLanguage = 0;
    const char* language;
    if (library->m_voiceLanguage == 1) {
        language = "jp";
    } else if (library->m_voiceLanguage == 2) {
        language = "en";
    } else {
        return true;
    }
    fn_7100B613C0(language);
    return true;
}

void fn_7100728B60(const mm::Mat44& mtx) {
    SoundLibrary* library = s_soundLibrary;
    if (library != nullptr) {
        library->fn_7100728B80(mtx);
    }
}

unsigned long fn_71007295D0(const char* name, const SoundPlayParam& param, bool paused, int unused) {
    if (s_soundLibrary == nullptr) {
        return ~0UL;
    }
    mm::mtl::FixStr<256> eventName(name);
    s_soundLibrary->fn_7100729780(eventName, nullptr, nullptr);
    if (strstr(name, "stream/") != nullptr) {
        if (strstr(name, "/bgm/") != nullptr || strstr(name, "/event/") != nullptr) {
            eventName.insert(0, "music_", 6);
        } else if (strstr(name, "/blade/") != nullptr) {
            eventName.insert(0, "blade_", 6);
        } else if (strstr(name, "/voice/") != nullptr) {
            eventName.fn_7100729930(0, "voice_");
        }
    }
    return s_soundLibrary->fn_71007299E0(eventName, param, true, paused);
}

mm::mtl::FixStr<256>& SoundLibrary::fn_7100729780(mm::mtl::FixStr<256>& name, const char* source,
                                                  const char* suffix) {
    if (source != nullptr && *source != '\0') {
        name.format("%s", source);
    }
    if (name.length() != 0) {
        int slash = name.findLast('/');
        if (slash != -1) {
            name.erase(0, slash + 1);
        }
        int dot = name.findLast('.');
        if (dot != -1) {
            name.erase(dot);
        }
        if (suffix != nullptr && *suffix != '\0') {
            name += suffix;
        } else {
            name += "_Play";
        }
    }
    return name;
}

unsigned long fn_710072A530(const char* name, const SoundPlayParam& param, bool paused, int unused) {
    if (s_soundLibrary == nullptr) {
        return ~0UL;
    }
    mm::mtl::FixStr<256> eventName(name);
    s_soundLibrary->fn_7100729780(eventName, nullptr, nullptr);
    if (strstr(name, "stream/") != nullptr) {
        if (strstr(name, "/bgm/") != nullptr || strstr(name, "/event/") != nullptr) {
            eventName.insert(0, "music_", 6);
        } else if (strstr(name, "/blade/") != nullptr) {
            eventName.insert(0, "blade_", 6);
        } else if (strstr(name, "/voice/") != nullptr) {
            // the Ira voices play their own events
            if (s_soundLibrary->m_iraGame == true && (strstr(name, "/78/") != nullptr || strstr(name, "/301/") != nullptr)) {
                eventName.fn_710072A730("_Play");
                eventName += "_ira_Play";
            }
            eventName.fn_7100729930(0, "voice_");
        }
    }
    return s_soundLibrary->fn_71007299E0(eventName, param, false, paused);
}

void fn_710072A810(unsigned long handle, const float& fade, bool flag) {
    SoundLibrary* library = s_soundLibrary;
    if (library == nullptr) {
        return;
    }
    library->fn_710072A860(handle, flag ? 0 : static_cast<int>(fade * 1000.0f));
}

void SoundLibrary::fn_710072A860(unsigned long handle, int fadeMs) {
    if (handle == ~0UL) {
        return;
    }
    m_instanceLock.lock(0.0f);
    InstanceMap::iterator it = m_instances.find(handle);
    if (it != m_instances.end()) {
        SoundInstance& sound = it->second;
        if (fadeMs >= 1) {
            // fades out, then stops (0x80)
            sound.m_fadeTargetVolume = 0.0f;
            sound.m_fadeMs = fadeMs;
            sound.m_fadeTime = 0;
            sound.m_paramChanged = true;
            sound.m_flags |= 0x80;
        } else {
            fn_71009D3ED0(0, sound.m_state, 0, 4);
        }
    }
    m_instanceLock.unlock();
}

void fn_710072AA00(const char* name, const float& fade, bool flag) {
    SoundLibrary* library = s_soundLibrary;
    if (library == nullptr) {
        return;
    }
    int fadeMs = 0;
    if (!flag) {
        fadeMs = static_cast<int>(fade * 1000.0f);
    }
    mm::mtl::FixStr<256> eventName(name);
    library->fn_7100729780(eventName, nullptr, nullptr);
    for (SoundLibrary::InstanceMap::iterator it = library->m_instances.begin(); it != library->m_instances.end();
         ++it) {
        if (strcmp(eventName.m_str, it->second.m_eventName) == 0) {
            library->fn_710072A860(it->first, fadeMs);
        }
    }
}

void fn_710072AAC0(int kind) {
    SoundLibrary* library = s_soundLibrary;
    if (library != nullptr) {
        library->fn_710072AAE0(kind);
    }
}

void SoundLibrary::fn_710072AAE0(int kind) {
    switch (kind) {
    case 1:
        for (InstanceMap::iterator it = m_instances.begin(); it != m_instances.end(); ++it) {
            switch (it->second.m_category) {
            case 1:
            case 10:
            case 17:
                fn_710072A860(it->first, 0);
                break;
            default:
                break;
            }
        }
        break;
    case 2:
        for (InstanceMap::iterator it = m_instances.begin(); it != m_instances.end(); ++it) {
            switch (it->second.m_category) {
            case 1:
            case 2:
            case 10:
            case 11:
            case 15:
            case 16:
            case 17:
                break;
            default:
                fn_710072A860(it->first, 0);
                break;
            }
        }
        break;
    case 3:
        for (InstanceMap::iterator it = m_instances.begin(); it != m_instances.end(); ++it) {
            switch (it->second.m_category) {
            case 2:
            case 11:
            case 15:
            case 16:
                fn_710072A860(it->first, 0);
                break;
            default:
                break;
            }
        }
        break;
    default:
        for (InstanceMap::iterator it = m_instances.begin(); it != m_instances.end(); ++it) {
            fn_710072A860(it->first, 0);
        }
        break;
    }
}

bool fn_710072AC40(unsigned long handle) {
    SoundLibrary* library = s_soundLibrary;
    if (library == nullptr) {
        return false;
    }
    SoundLibrary::InstanceMap::iterator it = library->m_instances.find(handle);
    if (it == library->m_instances.end()) {
        return false;
    }
    return it->second.m_state != 0;
}

bool fn_710072AD70(unsigned long handle) {
    return s_soundLibrary != nullptr;
}

void fn_710072AD90(unsigned long handle, bool pause, float fade) {
    SoundLibrary* library = s_soundLibrary;
    if (library == nullptr) {
        return;
    }
    int fadeMs = 0;
    if (mm::isFinite(fade) && fade > 0.000001f) {
        fadeMs = static_cast<int>(fade * 1000.0f);
    }
    if (pause) {
        library->m_instanceLock.lock(0.0f);
        library->fn_7100731A40(handle, fadeMs);
        library->m_instanceLock.unlock();
    } else {
        library->fn_710072AE60(handle, fadeMs);
    }
}

void SoundLibrary::fn_710072AE60(unsigned long handle, int fadeMs) {
    m_instanceLock.lock(0.0f);
    InstanceMap::iterator it = m_instances.find(handle);
    if (it != m_instances.end()) {
        SoundInstance& sound = it->second;
        if (m_pausedCategories.end() !=
            std::find_if(m_pausedCategories.begin(), m_pausedCategories.end(),
                         [&sound](const SoundPausedCategory& paused) { return sound.m_category == paused.m_category; })) {
            // the category is paused: the sound resumes with it
            if (m_pendingResumes.end() == std::find(m_pendingResumes.begin(), m_pendingResumes.end(), handle)) {
                m_pendingResumes.push_back(SoundPendingResume(handle, sound.m_category));
            }
        } else {
            unsigned int flags = sound.m_flags;
            if ((flags & 0x20) != 0 && (sound.m_pauseCount <= 0 || --sound.m_pauseCount == 0)) {
                if (fadeMs >= 1) {
                    sound.m_fadeTargetVolume = 1.0f;
                    sound.m_fadeMs = fadeMs;
                    sound.m_fadeTime = 0;
                    sound.m_paramChanged = true;
                }
                sound.m_flags = flags & ~0x20;
                if ((flags & 0x40) == 0) {
                    fn_71009D3ED0(2, sound.m_state, 0, 4);
                }
                sound.m_flags &= ~0x10;
            }
        }
    }
    m_instanceLock.unlock();
}

bool fn_710072B0E0(unsigned long handle) {
    SoundLibrary* library = s_soundLibrary;
    if (library == nullptr) {
        return false;
    }
    return library->fn_710072B100(handle);
}

bool SoundLibrary::fn_710072B100(unsigned long handle) {
    m_instanceLock.lock(0.0f);
    InstanceMap::iterator it = m_instances.find(handle);
    if (it == m_instances.end()) {
        m_instanceLock.unlock();
        return false;
    }
    bool paused = (it->second.m_flags & 0x60) != 0;
    m_instanceLock.unlock();
    return paused;
}

void fn_710072B280(bool pause, float fade) {
    SoundLibrary* library = s_soundLibrary;
    if (library == nullptr) {
        return;
    }
    int fadeMs = 0;
    if (mm::isFinite(fade) && fade > 0.000001f) {
        fadeMs = static_cast<int>(fade * 1000.0f);
    }
    if (pause) {
        for (SoundLibrary::InstanceMap::iterator it = library->m_instances.begin(); it != library->m_instances.end();
             ++it) {
            unsigned long handle = it->first;
            library->m_instanceLock.lock(0.0f);
            library->fn_7100731A40(handle, fadeMs);
            library->m_instanceLock.unlock();
        }
        fn_71009D2000(true);
    } else {
        for (SoundLibrary::InstanceMap::iterator it = library->m_instances.begin(); it != library->m_instances.end();
             ++it) {
            library->fn_710072AE60(it->first, fadeMs);
        }
    }
}

float fn_710072B380(unsigned long handle) {
    SoundLibrary* library = s_soundLibrary;
    if (library == nullptr) {
        return 0.0f;
    }
    SoundLibrary::InstanceMap::iterator it = library->m_instances.find(handle);
    if (it == library->m_instances.end()) {
        return 0.0f;
    }
    return it->second.m_playTime;
}

float fn_710072B4C0(unsigned long handle) {
    SoundLibrary* library = s_soundLibrary;
    if (library == nullptr) {
        return -1.0f;
    }
    SoundLibrary::InstanceMap::iterator it = library->m_instances.find(handle);
    if (it == library->m_instances.end()) {
        return -1.0f;
    }
    return it->second.m_totalTime;
}

void fn_710072B5F0(unsigned long handle, float volume, float fade) {
    SoundLibrary* library = s_soundLibrary;
    if (library == nullptr) {
        return;
    }
    int fadeMs = static_cast<int>(fade * 1000.0f);
    if (fadeMs > 0) {
        library->fn_710072B640(handle, volume, fadeMs);
    } else {
        library->fn_710072B7C0(handle, volume);
    }
}

float fn_710072BA40(unsigned long handle) {
    SoundLibrary* library = s_soundLibrary;
    if (library == nullptr) {
        return 0.0f;
    }
    SoundLibrary::InstanceMap::iterator it = library->m_instances.find(handle);
    if (it == library->m_instances.end()) {
        return 0.0f;
    }
    return it->second.m_volume;
}

void fn_710072BB70(unsigned long handle, float pitch) {
    SoundLibrary* library = s_soundLibrary;
    if (library == nullptr) {
        return;
    }
    library->fn_710072BBA0(handle, pitch);
}

void SoundLibrary::fn_710072BBA0(unsigned long handle, float pitch) {
    m_instanceLock.lock(0.0f);
    InstanceMap::iterator it = m_instances.find(handle);
    if (it != m_instances.end()) {
        SoundInstance& sound = it->second;
        mm::clampSelf(pitch, 0.0f, 2.0f);
        if (sound.m_pitch != pitch) {
            if (pitch > 0.0f) {
                if ((sound.m_flags & 0x60) == 0x40) {
                    fn_71009D3ED0(2, sound.m_state, 0, 4);
                }
                sound.m_flags &= ~0x40;
            } else {
                if ((sound.m_flags & 0x60) == 0) {
                    fn_71009D3ED0(1, sound.m_state, 0, 4);
                }
                sound.m_flags |= 0x40;
            }
            fn_71009CFA90(0x45AD3B17, pitch, handle, 0, 4, false);
            sound.m_pitch = pitch;
        }
    }
    m_instanceLock.unlock();
}

void fn_710072BDC0(unsigned long handle, const mm::Vec3& pos) {
    SoundLibrary* library = s_soundLibrary;
    if (library == nullptr) {
        return;
    }
    library->fn_710072BDE0(handle, pos);
}

void fn_710072C120(int category, float volume, const char* name) {
    SoundLibrary* library = s_soundLibrary;
    if (library == nullptr) {
        return;
    }
    library->fn_710072C140(category, volume, name);
}

// the fade is not used
void fn_710072C480(SoundCategory category, float pitch, float fade) {
    SoundLibrary* library = s_soundLibrary;
    if (library == nullptr) {
        return;
    }
    for (SoundLibrary::InstanceMap::iterator it = library->m_instances.begin(); it != library->m_instances.end();
         ++it) {
        if (it->second.m_category == category) {
            library->fn_710072BBA0(it->first, pitch);
        }
    }
}

void fn_710072C500(unsigned long handle, SoundCategory category) {
    SoundLibrary* library = s_soundLibrary;
    if (library == nullptr) {
        return;
    }
    SoundLibrary::InstanceMap::iterator it = library->m_instances.find(handle);
    if (it == library->m_instances.end()) {
        return;
    }
    it->second.m_category = category;
    it->second.m_paramChanged = true;
}

bool fn_710072C630(unsigned long handle) {
    SoundLibrary* library = s_soundLibrary;
    if (library == nullptr) {
        return false;
    }
    return library->fn_710072C660(handle);
}

bool SoundLibrary::fn_710072C660(unsigned long handle) {
    if (handle == ~0UL) {
        return false;
    }
    if (!hasInstance(handle)) {
        return false;
    }
    m_instanceLock.lock(0.0f);
    InstanceMap::iterator it = m_instances.find(handle);
    if (it == m_instances.end()) {
        m_instanceLock.unlock();
        return false;
    }
    bool loop = (it->second.m_flags & 2) != 0;
    m_instanceLock.unlock();
    return loop;
}

bool fn_710072CA10(unsigned long handle, float time) {
    SoundLibrary* library = s_soundLibrary;
    if (library == nullptr) {
        return false;
    }
    return library->fn_710072CA40(handle, time);
}

bool SoundLibrary::fn_710072CA40(unsigned long handle, float time) {
    int positionMs = static_cast<int>(time * 1000.0f);
    if (positionMs < 1) {
        return false;
    }
    InstanceMap::iterator it = m_instances.find(handle);
    if (it == m_instances.end()) {
        return false;
    }
    SoundInstance& sound = it->second;
    sound.m_playTime = time;
    fn_71009D3180(sound.m_eventName, handle, positionMs, false, sound.m_state);
    return true;
}

void fn_710072CC10(const mm::mtl::FixStr<128>& bank, int param) {
    SoundLibrary* library = s_soundLibrary;
    if (library == nullptr) {
        return;
    }
    library->fn_710072CC40(param, bank, false, 0);
}

// the resident banks (Init.bnk and the startup ones) are never released
void fn_710072CEC0(const char* bank) {
    SoundLibrary* library = s_soundLibrary;
    if (library == nullptr) {
        return;
    }
    if (strcmp("Init.bnk", bank) == 0 ||
        strcmp("MUSIC_bgm.bnk", bank) == 0 ||
        strcmp("MUSIC_event.bnk", bank) == 0 ||
        strcmp("bf_se_multi_defs.bnk", bank) == 0 ||
        strcmp("qst_se_multi_defs.bnk", bank) == 0 ||
        strcmp("se_btl_multi_defs.bnk", bank) == 0 ||
        strcmp("se_fld_multi_defs.bnk", bank) == 0 ||
        strcmp("se_move_pc_multi_defs.bnk", bank) == 0 ||
        strcmp("se_fld_move_hana_multi_defs.bnk", bank) == 0 ||
        strcmp("Voice_blade.bnk", bank) == 0 ||
        strcmp("Voice_cs.bnk", bank) == 0 ||
        strcmp("Voice_fev.bnk", bank) == 0 ||
        strcmp("Voice_sev.bnk", bank) == 0 ||
        strcmp("Voice_voice.bnk", bank) == 0 ||
        strcmp("Voice_mercenary.bnk", bank) == 0) {
        return;
    }
    library->fn_710072D040(bank);
}

void SoundLibrary::fn_710072D040(const char* bank) {
    m_bankLock.lock(0.0f);
    unsigned int id = fn_71009CFD80(bank);
    BankMap::iterator it = m_banks.find(id);
    if (it != m_banks.end()) {
        if (--it->second.m_requests == 0) {
            fn_71009D3920(it->second.m_bankId, nullptr, fn_710072E180, this, 0);
            m_banks.erase(it);
        }
    }
    m_bankLock.unlock();
}

bool fn_710072D490(const mm::mtl::FixStr<128>& bank) {
    SoundLibrary* library = s_soundLibrary;
    if (library == nullptr) {
        return false;
    }
    return library->fn_710072D4C0(bank);
}

bool SoundLibrary::fn_710072D4C0(const mm::mtl::FixStr<128>& bank) {
    m_bankLock.lock(0.0f);
    BankMap::iterator it = m_banks.find(fn_71009CFD80(bank.m_str));
    if (it == m_banks.end()) {
        m_bankLock.unlock();
        return false;
    }
    bool loaded = it->second.m_flags & 1;
    m_bankLock.unlock();
    return loaded;
}

void SoundLibrary::fn_710072E080(unsigned int bankId, const void* memory, int result, SoundLibrary* library) {
    if (library == nullptr) {
        return;
    }
    library->m_bankResultLock.lock(0.0f);
    for (BankMap::iterator it = library->m_banks.begin(); it != library->m_banks.end(); ++it) {
        if (it->second.m_bankId == bankId) {
            it->second.m_flags |= 1;
            break;
        }
    }
    library->m_bankResultLock.unlock();
}

void SoundLibrary::fn_710072E100(unsigned int bankId, const void* memory, int result, SoundLibrary* library) {
    if (library == nullptr) {
        return;
    }
    library->m_bankResultLock.lock(0.0f);
    library->m_bankResults.push_back(SoundBankResult(bankId, result));
    library->m_bankResultLock.unlock();
}

void SoundLibrary::fn_710072E180(unsigned int bankId, const void* memory, int result, void* cookie) {}

void fn_710072E190(bool flag) {
    SoundLibrary* library = s_soundLibrary;
    if (library == nullptr) {
        return;
    }
    library->fn_710072E1C0(flag);
}

// Switch 1's SoundSsdDriver::reloadBgmVolume, on the sound system's object
void fn_710072E450(int dlc) {
    SoundLibrary* library = s_soundLibrary;
    if (library == nullptr) {
        return;
    }
    SoundManager* manager = SoundManager::sys();
    if (dlc < 0) {
        dlc = manager->m_dlc;
    }
    if (dlc != 0) {
        library->m_bgmVolumes->Load(manager->getProcAllocator(), "sound/ira_vol.csvb");
    } else {
        library->m_bgmVolumes->Load(manager->getProcAllocator(), "sound/bgm_vol.csvb");
    }
}

void fn_710072E4D0(float value) {
    SoundLibrary* library = s_soundLibrary;
    if (library == nullptr) {
        return;
    }
    library->m_kindTime = value;
}

void* fn_710072FB00(int pool, unsigned long size) {
    mm::mtl::IAllocator* allocator = mtl::MemManager::getAllocator(s_soundLibraryMem);
    if (allocator == nullptr) {
        return nullptr;
    }
    return allocator->allocate(size, 16);
}

void* fn_710072FB50(int pool, unsigned long size, unsigned int alignment) {
    mm::mtl::IAllocator* allocator = mtl::MemManager::getAllocator(s_soundLibraryMem);
    if (allocator == nullptr) {
        return nullptr;
    }
    return allocator->allocate(size, alignment);
}

unsigned long fn_710072FE60(int pool, void* address) {
    mtl::MemManager::Region* region = mtl::MemManager::fn_7100BD9F10(s_soundLibraryMem);
    if (region == nullptr) {
        return 0;
    }
    return region->m_wrapper.fn_7100BD7BD0(address);
}

void* fn_710072FBB0(int pool, void* address, unsigned long size) {
    mm::mtl::IAllocator* allocator = mtl::MemManager::getAllocator(s_soundLibraryMem);
    if (allocator == nullptr) {
        return nullptr;
    }
    if (address == nullptr) {
        return allocator->allocate(size, 16);
    }
    unsigned long oldSize = fn_710072FE60(pool, address);
    if (oldSize >= size) {
        return address;
    }
    void* block = allocator->allocate(size, 16);
    if (block == nullptr) {
        return nullptr;
    }
    memcpy(block, address, oldSize);
    allocator->deallocate(address);
    return block;
}

void* fn_710072FCC0(int pool, void* address, unsigned long size, unsigned int alignment) {
    mm::mtl::IAllocator* allocator = mtl::MemManager::getAllocator(s_soundLibraryMem);
    if (allocator == nullptr) {
        return nullptr;
    }
    if (address == nullptr) {
        return allocator->allocate(size, alignment);
    }
    unsigned long oldSize = fn_710072FE60(pool, address);
    if (oldSize >= size) {
        return address;
    }
    void* block = allocator->allocate(size, alignment);
    if (block == nullptr) {
        return nullptr;
    }
    memcpy(block, address, oldSize);
    allocator->deallocate(address);
    return block;
}

void fn_710072FDD0(int pool, void* address) {
    mm::mtl::IAllocator* allocator = mtl::MemManager::getAllocator(s_soundLibraryMem);
    if (allocator != nullptr) {
        allocator->deallocate(address);
    }
}

unsigned long fn_710072FE20() {
    return mtl::MemManager::getTotalSize(s_soundLibraryMem);
}

void SoundLibrary::fn_71007309A0() {
    m_durationLock.lock(0.0f);
    m_instanceLock.lock(0.0f);
    for (TUnk_A56450::DurationInfo& duration : m_durationInfos) {
        InstanceMap::iterator it = m_instances.find(duration.gameObjID);
        if (it != m_instances.end()) {
            it->second.m_totalTimeKnown = true;
            it->second.m_totalTime = duration.fDuration;
        }
    }
    m_durationInfos.clear();
    m_instanceLock.unlock();
    m_durationLock.unlock();
}

void SoundLibrary::fn_7100730B60() {
    m_endedEventLock.lock(0.0f);
    m_instanceLock.lock(0.0f);
    for (TUnk_A56450::EventInfo& event : m_endedEvents) {
        fn_71009D3340(event.gameObjID);
        InstanceMap::iterator it = m_instances.find(event.gameObjID);
        if (it != m_instances.end()) {
            m_instances.erase(it);
        }
    }
    m_endedEvents.clear();
    m_instanceLock.unlock();
    m_endedEventLock.unlock();
}

void SoundLibrary::fn_7100731A40(unsigned long handle, int fadeMs) {
    InstanceMap::iterator it = m_instances.find(handle);
    if (it == m_instances.end()) {
        return;
    }
    SoundInstance& sound = it->second;
    if (fadeMs >= 1) {
        sound.m_fadeTargetVolume = 0.0f;
        sound.m_fadeMs = fadeMs;
        sound.m_fadeTime = 0;
        sound.m_paramChanged = true;
        sound.m_flags |= 0x10;
    } else {
        sound.m_pauseCount++;
        if ((sound.m_flags & 0x60) == 0) {
            fn_71009D3ED0(1, sound.m_state, 0, 4);
            sound.m_flags |= 0x20;
        }
        sound.m_flags &= ~0x10;
    }
}

}  // namespace fw

// The low-level IO's package layer (TUnk_E4DC40, inferred the SDK's CAkFilePackageLowLevelIO) and its packages.

AKRESULT TUnk_E4DC40::fn_710072DCE0(AkUInt32 id) {
    AkAutoLock<CAkLock> lock(m_lock);
    TUnk_E1FA08* previous = nullptr;
    for (TUnk_E1FA08* package = m_firstPackage; package != nullptr; package = package->m_next) {
        if (package->m_id == id) {
            removePackage(package, previous);
            package->release();
            return AK_Success;
        }
        previous = package;
    }
    fn_71009D4340("Invalid package id", 2, 0, ~0ull, 0, false);
    return AK_IDNotFound;
}

AKRESULT TUnk_E4DC40::fn_710072FEC0() {
    AkAutoLock<CAkLock> lock(m_lock);
    TUnk_E1FA08* package = m_firstPackage;
    while (package != nullptr) {
        TUnk_E1FA08* next = package->m_next;
        removePackage(package, nullptr);
        package->release();
        package = next;
    }
    return AK_Success;
}

TUnk_FileDesc* TUnk_E4DC40::fn_7100196110(const TUnk_FileDesc* copy) {
    void* block = fn_710096C370(7, sizeof(TUnk_PackageFileDesc));
    if (copy != nullptr) {
        return AkPlacementNew(block) TUnk_PackageFileDesc(TUnk_PackageFileDesc::from(*copy));
    }
    return AkPlacementNew(block) TUnk_PackageFileDesc;
}

// inline like the SDK template's members: the thunk fn_7100732920 carries a copy of the body
inline AKRESULT TUnk_E4DC40::fn_71001967F0(AKRESULT result, const TUnk_FileOpenData& openData, char* searchedPaths,
                                    AkInt32 size) {
    if (searchedPaths == nullptr) {
        return AK_InvalidParameter;
    }
    char text[256];
    for (TUnk_E1FA08* package = m_firstPackage; package != nullptr; package = package->m_next) {
        snprintf(text, sizeof(text), "Package #%u; ", package->m_id);
        AKPLATFORM::SafeStrCat(searchedPaths, text, size);
    }
    if (!m_searchBasePaths && openData.m_openMode == 0) {
        return AK_Success;
    }
    return TUnk_E1FAA0::fn_71001967F0(result, openData, searchedPaths, size);
}

void TUnk_E4DC40::fn_7100196420(int count, TUnk_AsyncFileOpenData** items) {
    TUnk_AsyncFileOpenData** notFound =
        static_cast<TUnk_AsyncFileOpenData**>(__builtin_alloca((AkUInt32)count * sizeof(TUnk_AsyncFileOpenData*)));
    AkUInt32 notFoundCount = 0;
    m_lock.Lock();
    for (int i = 0; i < count; i++) {
        TUnk_AsyncFileOpenData* item = items[i];
        TUnk_FileDesc* fileDesc = nullptr;
        AKRESULT result = fn_71007324C0(*item, fileDesc);
        if (result == AK_FileNotFound && (m_searchBasePaths || item->m_openMode != 0)) {
            notFound[notFoundCount++] = item;
        } else {
            item->m_fileDesc = fileDesc;
            item->m_callback(item, result);
        }
    }
    m_lock.Unlock();
    if (notFoundCount != 0) {
        TUnk_E1FAA0::fn_7100196420(notFoundCount, notFound);
    }
}

AKRESULT TUnk_E4DC40::fn_7100196320(TUnk_FileDesc* fileDesc) {
    if (fileDesc == nullptr) {
        return AK_Success;
    }
    m_lock.Lock();
    TUnk_E1FA08* package = TUnk_PackageFileDesc::from(*fileDesc).m_package;
    if (package == nullptr) {
        m_lock.Unlock();
        return TUnk_E1FAA0::fn_7100196320(fileDesc);
    }
    package->release();
    fn_710096C3B0(7, fileDesc);
    m_lock.Unlock();
    return AK_Success;
}

AkUInt32 TUnk_E4DC40::fn_71001963C0(TUnk_FileDesc& fileDesc) {
    m_lock.Lock();
    TUnk_PackageFileDesc& packageDesc = TUnk_PackageFileDesc::from(fileDesc);
    if (packageDesc.m_package != nullptr) {
        AkUInt32 blockSize = packageDesc.m_blockSize;
        m_lock.Unlock();
        return blockSize;
    }
    m_lock.Unlock();
    return TUnk_E1FAA0::fn_71001963C0(fileDesc);
}

AKRESULT TUnk_E4DC40::fn_7100196230(const TUnk_FileOpenData& openData, TUnk_FileDesc*& fileDesc) {
    m_lock.Lock();
    TUnk_FileDesc* found = nullptr;
    AKRESULT result = fn_71007324C0(openData, found);
    if (result == AK_Success) {
        fileDesc = found;
        m_lock.Unlock();
        return AK_Success;
    }
    if (m_searchBasePaths) {
        m_lock.Unlock();
    } else {
        AkUInt32 openMode = openData.m_openMode;
        m_lock.Unlock();
        if (openMode == 0) {
            return result;
        }
    }
    return TUnk_E1FAA0::fn_7100196230(openData, fileDesc);
}

void TUnk_E4DD60::fn_7100194AC0() {
    if (m_stream != nullptr) {
        m_stream->fn_7100B63610();
    }
    m_stream = nullptr;
    TUnk_E1FA08::fn_7100194AC0();
}

AKRESULT TUnk_E4DC40::fn_7100731BD0(const char* name, AkUInt32& id) {
    TUnk_PackageReader reader;
    AKRESULT result = reader.open(name, true);
    if (result == AK_Success) {
        TUnk_E4DD60* package;
        result = fn_7100733880(name, reader, 50, package);  // 50: the default priority (inferred AK_DEFAULT_PRIORITY)
        if (result == AK_Success || result == AK_InvalidLanguage) {
            AkAutoLock<CAkLock> lock(m_lock);
            addPackage(package);
            id = package->m_id;
        }
    }
    return result;
}

AKRESULT TUnk_E4DC40::fn_7100733880(const char* name, TUnk_PackageReader& reader, AkInt8 priority,
                                    TUnk_E4DD60*& package) {
    // the header chunk, read as one block (or 8 bytes when they make whole blocks) into a stack buffer aligned to
    // the block size
    AkUInt32 bufferSize = AkMax(2 * reader.blockSize(), (AkUInt32)sizeof(HeaderChunk));
    AkUInt8* buffer = static_cast<AkUInt8*>(__builtin_alloca(bufferSize));
    AkUInt32 sizeToRead = sizeof(HeaderChunk);
    if (sizeof(HeaderChunk) % reader.blockSize() != 0) {
        buffer += reader.blockSize() - (uintptr_t)buffer % reader.blockSize();
        sizeToRead = reader.blockSize();
    }
    void* readBuffer = fn_710096C370(7, bufferSize);
    AkUInt32 sizeRead;
    AKRESULT result = reader.read(readBuffer, sizeToRead, sizeRead, priority);
    if (result != AK_Success || sizeRead < sizeof(HeaderChunk)) {
        reader.close();
        fn_710096C3B0(7, readBuffer);
        fn_71009D4340("Could not read package, or package is invalid", 2, 0, ~0ull, 0, false);
        return AK_Fail;
    }
    memcpy(buffer, readBuffer, sizeRead);
    fn_710096C3B0(7, readBuffer);
    const HeaderChunk* chunk = reinterpret_cast<const HeaderChunk*>(buffer);
    if (chunk->m_tag != 0x4B504B41 || chunk->m_headerSize == 0) {  // "AKPK"
        reader.close();
        return AK_Fail;
    }

    // the package after its whole header, in one block aligned to the block size (inferred CAkDiskPackage::Create)
    AkUInt32 headerSize = chunk->m_headerSize + sizeof(HeaderChunk);
    AkUInt32 blockAlign = reader.blockSize();
    AkUInt32 reservedSize = (headerSize + blockAlign - 1) / blockAlign * blockAlign;
    AkUInt32 memorySize = reservedSize + sizeof(TUnk_E4DD60);
    AkUInt8* block = static_cast<AkUInt8*>(fn_710096C380(15, memorySize, blockAlign));
    if (block == nullptr) {
        package = nullptr;
        reader.close();
        fn_71009D4340("Could not create file package", 2, 0, ~0ull, 0, false);
        return AK_Fail;
    }
    AkUInt32 packageId = fn_71009CFD80(name);
    TUnk_E4DD60* made = AkPlacementNew(block + reservedSize) TUnk_E4DD60(packageId, headerSize, block);
    made->m_stream = reader.m_stream;
    made->m_fileHandle = reader.handle();
    package = made;

    // the rest of the header, after what the first read got, in whole blocks
    AkUInt32 readOffset = sizeof(HeaderChunk);
    AkUInt32 sizeLeft = chunk->m_headerSize;
    if (sizeRead > sizeof(HeaderChunk)) {
        AkUInt32 copied = sizeRead - sizeof(HeaderChunk);
        memcpy(block + sizeof(HeaderChunk), buffer + sizeof(HeaderChunk), copied);
        AkUInt32 used = AkMin(copied, sizeLeft);
        readOffset += used;
        sizeLeft = (sizeLeft - used + reader.blockSize() - 1) / reader.blockSize() * reader.blockSize();
    }
    if (sizeLeft != 0) {
        result = reader.read(block + readOffset, sizeLeft, sizeRead, priority);
        if (result != AK_Success || sizeRead < sizeLeft) {
            package->release();
            return AK_Fail;
        }
    }
    result = package->m_lut.fn_7100194BD0(block, chunk->m_headerSize + sizeof(HeaderChunk));
    if (result != AK_Success) {
        package->release();
        return result;
    }
    if (!m_languageObserved) {
        // the observer's cookie is this object: the handler takes it typed
        if (fn_7100B614C0(reinterpret_cast<TUnk_LanguageChangeHandler>(&fn_7100733CE0), this) != AK_Success) {
            package->release();
            return AK_Fail;
        }
        m_languageObserved = true;
    }
    return package->m_lut.fn_7100194E10(fn_7100B614B0());
}

void TUnk_E4DC40::fn_7100733CE0(const char* language, TUnk_E4DC40* io) {
    AkAutoLock<CAkLock> lock(io->m_lock);
    for (TUnk_E1FA08* package = io->m_firstPackage; package != nullptr; package = package->m_next) {
        package->m_lut.fn_7100194E10(language);
    }
}
