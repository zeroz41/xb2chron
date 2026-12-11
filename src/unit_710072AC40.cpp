#include "classes/fw/unit_7100728860.h"
#include "classes/fw/unit_710072AC40.h"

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
    it->second.m_categoryChanged = true;
}

}  // namespace fw
