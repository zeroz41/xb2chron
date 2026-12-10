#include "mm/mtl/Map.h"
#include "anm/StringPtr.h"
#include "classes/fw/SoundManager.h"
#include "classes/fw/SoundResSourceManager.h"

#include <string.h>

#include "bin/BinaryResolver.h"
#include "fw/Allocator.h"

namespace fw {

const ResSoundTrigger* SoundResTriggerImporter::importBinary(void* binary) {
    const ResSoundRoot* root = static_cast<const ResSoundRoot*>(bin::BinaryResolver::resolve(binary));
    if (root == nullptr) {
        return nullptr;
    }
    if (memcmp(root->m_magic, "SDTB", 4) != 0) {
        return nullptr;
    }
    if (root->m_version != 1) {
        return nullptr;
    }
    return static_cast<const ResSoundTrigger*>(root->m_resource);
}

}  // namespace fw
