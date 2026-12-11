#include "classes/fw/unit_7100728860.h"
#include "classes/fw/unit_710072AC40.h"
#include "AK/SoundEngine/unit_71009CF7B0.h"
#include "mm/Math.h"
#include "classes/fw/SoundManager.h"
#include "csvb/CsvbData.h"

namespace fw {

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

bool fn_710072CA10(unsigned long handle, float time) {
    SoundLibrary* library = s_soundLibrary;
    if (library == nullptr) {
        return false;
    }
    return library->fn_710072CA40(handle, time);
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

}  // namespace fw
