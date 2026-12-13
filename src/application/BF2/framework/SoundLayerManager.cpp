#include "classes/fw/SoundLayerManager.h"

#include "AK/SoundEngine/unit_7100195770.h"
#include "AK/SoundEngine/unit_7100B60DF0.h"
#include "unit_710096A780.h"

// The game's low-level IO (TUnk_E1FAA0, inferred CAkDefaultIOHookDeferred) sits in this file's split range,
// 0x7100196010..0x71001967F8; its code reads like the Wwise SDK sample, not like fw::SoundLayerManager.

TUnk_E1FAA0::TUnk_E1FAA0() : m_deviceId(AK_INVALID_DEVICE_ID) {}

TUnk_E1FAA0::~TUnk_E1FAA0() {}

TUnk_FileDesc* TUnk_E1FAA0::fn_7100196110(const TUnk_FileDesc* copy) {
    void* block = fn_710096C370(7, sizeof(TUnk_FileDesc));
    if (copy != nullptr) {
        return AkPlacementNew(block) TUnk_FileDesc(*copy);
    }
    return AkPlacementNew(block) TUnk_FileDesc();
}

AKRESULT TUnk_E1FAA0::fn_7100196180(const TUnk_DeviceSettings& settings) {
    if (fn_7100B60E10() == nullptr) {
        fn_7100B60F30(this);
    }
    return fn_7100B60F40(settings, this, m_deviceId);
}

void TUnk_E1FAA0::fn_71001961D0() {
    fn_71001957A0();
    if (fn_7100B60E10() == this) {
        fn_7100B60F30(nullptr);
    }
    fn_7100B61200(m_deviceId);
}

AKRESULT TUnk_E1FAA0::fn_7100196230(const TUnk_FileOpenData& openData, TUnk_FileDesc*& fileDesc) {
    fileDesc = fn_7100196110(nullptr);
    if (fileDesc == nullptr) {
        return AK_InsufficientMemory;
    }
    AKRESULT result = fn_7100195800(openData, true, *fileDesc);
    if (result == AK_Success) {
        fileDesc->m_deviceId = m_deviceId;
    } else {
        if (fileDesc != nullptr) {
            fn_710096C3B0(7, fileDesc);
        }
        fileDesc = nullptr;
    }
    return result;
}

AKRESULT TUnk_E1FAA0::fn_71001967F0(AKRESULT result, const TUnk_FileOpenData& openData, char* searchedPaths,
                                    AkInt32 size) {
    return fn_7100195B80(openData, searchedPaths, size);
}

AKRESULT TUnk_E1FAA0::fn_7100196320(TUnk_FileDesc* fileDesc) {
    if (fileDesc != nullptr) {
        nn::fs::FileHandle handle = fileDesc->m_handle;
        nn::fs::FlushFile(handle);
        nn::fs::CloseFile(handle);
        fn_710096C3B0(7, fileDesc);
    }
    return AK_Success;
}

AkUInt32 TUnk_E1FAA0::fn_71001963C0(TUnk_FileDesc& fileDesc) {
    return 1;
}

void TUnk_E1FAA0::fn_71001963E0(TUnk_DeviceDesc& deviceDesc) {}

AkUInt32 TUnk_E1FAA0::fn_7100196400() {
    return 1;
}

void TUnk_E1FAA0::fn_7100196420(int count, TUnk_AsyncFileOpenData** items) {
    for (int i = 0; i < count; i++) {
        TUnk_AsyncFileOpenData* item = items[i];
        AKRESULT result = fn_7100196230(*item, item->m_fileDesc);
        item->m_callback(item, result);
    }
}

namespace fw {

SoundLayerManager::SoundLayerManager() {}

SoundLayerManager::~SoundLayerManager() {}

void SoundLayerManager::update(unsigned int layerMask) {
    for (unsigned int i = 0; i < 32; ++i) {
        if (layerMask & (1 << i)) {
            mm::mtl::IntrusiveList<SoundUpdater>& list = m_layers[i];
            for (mm::mtl::IntrusiveList<SoundUpdater>::iterator it = list.begin(); it != list.end(); ++it) {
                SoundUpdater& updater = *it;
                updater.m_keep = updater.m_delegate.isValid() ? updater.m_delegate() != 0 : false;
            }
            for (mm::mtl::IntrusiveList<SoundUpdater>::iterator it = list.begin(); it != list.end();) {
                if (!it->m_keep) {
                    it->m_linked = false;
                    it = list.erase(it);
                } else {
                    ++it;
                }
            }
        }
    }
}

}  // namespace fw
