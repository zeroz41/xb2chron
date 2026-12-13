#include "mm/mtl/FixStr.h"
#include "mm/mtl/Vector.h"
#include "classes/fw/Framework.h"
#include "classes/fw/ResourceManager.h"
#include "classes/fw/ResourceObject.h"
#include "ml/PathUtil.h"
#include "classes/mm/mtl/PtrSingleton.h"
#include "mm/mtl/Hash.h"
#include "mtl/MemManager.h"
#include <string.h>

namespace fw {

mtl::ALLOC_HANDLE ResourceManager::m_hMemoryTemp;

mtl::ALLOC_HANDLE ResourceManager::getMemSYS() {
    return Framework::getMemHandle();
}

void ResourceManager::setMemTMP(mtl::ALLOC_HANDLE handle) {
    m_hMemoryTemp = handle;
}

unsigned int ResourceManager::getHash(const char* path) {
    return mm::mtl::hashStrCrc(path);
}

ResourceManager::ResourceManager(mm::mtl::IAllocator* allocator, unsigned int count)
    : m_resources(), m_allocator(allocator), m_loadCount(0), pad_524(), m_finalizeState(0), m_isFinalizeApplet(false),
      m_safeObjects(), m_releaseList(), m_delayReleaseExtentions() {
    for (int i = 0; i < 32; i++) {
        m_resources[i].reserve(count);
    }
}

ResourceManager::~ResourceManager() {
    for (SafeObject *it = m_safeObjects.begin(), *last = m_safeObjects.end(); it != last; ++it) {
        if (it->m_object != nullptr) {
            it->m_object->release();
            it->m_object = nullptr;
        }
    }
    for (SafeObject *it = m_releaseList.begin(), *last = m_releaseList.end(); it != last; ++it) {
        if (it->m_object != nullptr) {
            it->m_object->release();
            it->m_object = nullptr;
        }
    }
    m_safeObjects.clear();
    m_releaseList.clear();
    for (int i = 0; i < 32; i++) {
        // a resource's release takes it out of the list (its destructor's removeResource)
        while (!m_resources[i].empty()) {
            ResourceObject* resource = m_resources[i][m_resources[i].size() - 1];
            if (resource != nullptr) {
                resource->release();
            }
        }
        m_resources[i].clear();
    }
}

void ResourceManager::update(const UpdateInfo& info) {
    updateSafeReleaseList(false);
    m_loadCount = 0;
    for (int type = 0; type < 32; type++) {
        for (unsigned int i = 0; i < m_resources[type].size(); i++) {
            if (m_resources[type][i] != nullptr) {
                m_resources[type][i]->update();
            }
        }
    }
}

void ResourceManager::updateSafeReleaseList(bool force) {
    SafeObject* it = m_releaseList.begin();
    while (it != m_releaseList.end()) {
        --it->m_count;
        if (force || it->m_count <= 0) {
            if (it->m_object != nullptr) {
                it->m_object->release();
                it->m_object = nullptr;
            }
            it = m_releaseList.erase(it);
        } else {
            ++it;
        }
    }
}

void ResourceManager::addResource(ResourceObject* resource) {
    mm::mtl::Vector<ResourceObject*>& list = m_resources[resource->m_type];
    ResourceObject** it = list.begin();
    while (it != list.end() && resource->m_prio >= (*it)->m_prio) {
        ++it;
    }
    if (it == list.end()) {
        list.push_back(resource);
    } else {
        list.insert(it, resource);
    }
}

void ResourceManager::removeResource(ResourceObject* resource) {
    // std::vector's own iterators, as AssetManager::removeAsset
    std::vector<ResourceObject*, mm::mtl::StlAllocator<ResourceObject*> >& list = m_resources[resource->m_type];
    std::vector<ResourceObject*, mm::mtl::StlAllocator<ResourceObject*> >::iterator it =
        std::find(list.begin(), list.end(), resource);
    if (it != list.end()) {
        list.erase(it);
    }
}

ResourceObject* ResourceManager::searchResource(unsigned int type, mtl::ALLOC_HANDLE handle, const char* path) {
    unsigned int hash = mm::mtl::hashStrCrc(path);
    for (unsigned int i = 0; i < m_resources[type].size(); i++) {
        if (m_resources[type][i] != nullptr && m_resources[type][i]->m_handle.m_handle == handle.m_handle &&
            m_resources[type][i]->m_hash == hash && strcmp(m_resources[type][i]->m_path.m_str, path) == 0) {
            return m_resources[type][i];
        }
    }
    return nullptr;
}

ResourceObject* ResourceManager::searchResource(unsigned int type, mm::mtl::IAllocator* allocator, const char* path) {
    unsigned int hash = mm::mtl::hashStrCrc(path);
    for (unsigned int i = 0; i < m_resources[type].size(); i++) {
        if (m_resources[type][i] != nullptr && m_resources[type][i]->m_allocator == allocator &&
            m_resources[type][i]->m_hash == hash && strcmp(m_resources[type][i]->m_path.m_str, path) == 0) {
            return m_resources[type][i];
        }
    }
    return nullptr;
}

bool ResourceManager::isDelayReleaseExtention(const char* path) {
    ResourceManager* manager = mm::mtl::PtrSingleton<ResourceManager>::get();
    if (manager != nullptr) {
        const char* ext = ml::PathUtil::getFileExtPtr(path);
        if (ext != nullptr) {
            mm::mtl::FixStr<16> extention(ext);
            for (const char **it = manager->m_delayReleaseExtentions.begin(),
                            **last = manager->m_delayReleaseExtentions.end();
                 it != last; ++it) {
                if (extention.find(*it) != -1) {
                    return true;
                }
            }
        }
    }
    return false;
}

void ResourceManager::addSafeObject(mm::mtl::ReferenceObject* object, eResourceType type) {
    SafeObject* it = m_safeObjects.begin();
    for (; it != m_safeObjects.end(); ++it) {
        if (it->m_object == object) {
            it->m_count++;
            break;
        }
    }
    if (it == m_safeObjects.end()) {
        object->addRef();
        SafeObject entry;
        entry.m_object = object;
        entry.m_count = 1;
        entry.m_type = type;
        m_safeObjects.push_back(entry);
    }
}

// drops one hold on object; when none is left it moves to the release list, released after 6 updates (Switch 2
// stores 6, Switch 1 3). The search steps past each entry before testing it (3.0.1's loop is not rotated: its
// compare block is the latch, and its iterator is the entry after the one tested)
void ResourceManager::removeSafeObject(mm::mtl::ReferenceObject* object) {
    SafeObject* it = m_safeObjects.begin();
    while (it != m_safeObjects.end()) {
        if ((it++)->m_object == object) {
            --it;
            break;
        }
    }
    if (it == m_safeObjects.end()) {
        return;
    }
    if (--it->m_count == 0) {
        SafeObject entry;
        entry.m_object = it->m_object;
        entry.m_count = 6;
        entry.m_type = it->m_type;
        m_releaseList.push_back(entry);
        m_safeObjects.erase(it);
    }
}

bool ResourceManager::isLoaded() {
    for (int type = 0; type < 32; type++) {
        for (unsigned int i = 0; i < m_resources[type].size(); i++) {
            if (m_resources[type][i] != nullptr && !m_resources[type][i]->valid()) {
                return false;
            }
        }
    }
    return true;
}

void ResourceManager::enterFinalizeApplet() {
    m_isFinalizeApplet = true;
    m_finalizeState = 2;
}

}  // namespace fw
