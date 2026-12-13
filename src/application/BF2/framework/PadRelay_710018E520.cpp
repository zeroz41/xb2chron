// PadRelayUtil::getFwPadKey and PadResEventManager: a file of its own after PadRelay.cpp's (PadRelay.cpp's code ends
// with a std::map<FixStr<32>, Delegate> __tree::destroy instance that only deferred code creates, so a file starts
// here). The file name is not the original's.
#include "fw/PadData.h"
#include "fw/PadRelay.h"
#include "classes/fw/PadResEvent.h"
#include "classes/fw/PadResEventManager.h"
#include "classes/fw/PadManager.h"
#include "bin/BinaryResolver.h"
#include <string.h>

namespace fw {

bool PadRelayUtil::getFwPadKey(unsigned int pad, const char* name, unsigned int action, unsigned int key,
                               unsigned int* pKey) {
    if (const PadResEventManager* manager = PadResEventManager::get()) {
        if (const PadResEvent* event = manager->getResource(pad)) {
            const ResActionInfo* info = nullptr;
            for (unsigned long i = 0; i < event->m_actionCount; i++) {
                if (strcmp(event->m_actions[i].m_name, name) == 0) {
                    info = &event->m_actions[i];
                    break;
                }
            }
            if (info != nullptr && action < info->m_actionCount && key < info->m_actions[action].m_keyCount) {
                *pKey = getPadKey(static_cast<PadActKey>(info->m_actions[action].m_keys[key].m_key));
                return true;
            }
        }
    }
    return false;
}

void PadResEventManager::setup(unsigned int count, mm::mtl::IAllocator* allocator) {
    m_resources = new (allocator, 16, MM_NEW_FILE, MM_NEW_LINE)
        mm::mtl::Vector<mm::mtl::IntrusivePtr<const PadResEvent> >(allocator);
    m_resources->resize(count, mm::mtl::IntrusivePtr<const PadResEvent>());
}

void PadResEventManager::cleanup() {
    m_resources->clear();
    delete m_resources;
    m_resources = nullptr;
}

void PadResEventManager::setResource(unsigned int index, const PadResEvent* resource) {
    if (PadResEventManager* manager = get()) {
        (*manager->m_resources)[index] = resource;
    }
}

PadResEventManager::PadResEventManager() : m_resources(nullptr) {}

PadResEventManager::~PadResEventManager() {}

}
