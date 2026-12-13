#include "AK/SoundEngine/unit_7100B62F00.h"

#include "AK/SoundEngine/unit_7100B60DF0.h"  // TUnk_DeviceSettings

// Wwise 2024.1 default stream manager: the queuing device (inferred the SDK's AkDeviceDeferredLinedUp.cpp; its
// streams follow in unit_7100B62F00).

TUnk_E60C78::TUnk_E60C78(TUnk_E1FBC8* lowLevelHook) : TUnk_E61320(lowLevelHook) {}

TUnk_E60C78::~TUnk_E60C78() {
    if (m_transferPool) {
        m_freeTransfers.removeAll();
        fn_710096C3B0(7, m_transferPool);
    }
}

AKRESULT TUnk_E60C78::fn_7100B65070(const TUnk_DeviceSettings& settings, AkDeviceID deviceId, bool startIoThread) {
    if (settings.m_maxConcurrentIO == 0) {
        return AK_InvalidParameter;
    }
    AKRESULT result = TUnk_E61320::fn_7100B65070(settings, deviceId, startIoThread);
    if (result == AK_Success) {
        m_transferPool = static_cast<TUnk_LowLevelTransfer*>(
            fn_710096C370(7, settings.m_maxConcurrentIO * sizeof(TUnk_LowLevelTransfer)));
        if (!m_transferPool) {
            return AK_Fail;
        }
        TUnk_LowLevelTransfer* transfer = m_transferPool;
        TUnk_LowLevelTransfer* end = transfer + settings.m_maxConcurrentIO;
        do {
            AkPlacementNew(transfer) TUnk_LowLevelTransfer;
            m_freeTransfers.addFirst(transfer);
            ++transfer;
        } while (transfer < end);
    }
    return result;
}
