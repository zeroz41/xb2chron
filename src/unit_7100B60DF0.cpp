#include "AK/SoundEngine/unit_7100B60DF0.h"

#include "AK/SoundEngine/unit_7100B62F00.h"  // TUnk_E60C78
#include "AK/SoundEngine/unit_7100B66060.h"  // TUnk_E61718

// Wwise 2024.1 default stream manager (inferred AkStreamMgr.cpp); see the unit header.

// The current language's name (lbl_71011CE990; the name is not the original's). File-local: the original reaches it
// with a direct adrp/offset store, where the class's statics go through GOT slots.
static char s_currentLanguage[32];

void fn_7100B60DF0() {}

void fn_7100B60E00() {}

TUnk_E1FBA0* fn_7100B60E10() {
    return TUnk_E60C08::s_fileLocationResolver;
}

TUnk_AsyncFileOpenData::~TUnk_AsyncFileOpenData() {
    if (m_streamFileName) {
        fn_710096C3B0(7, m_streamFileName);
        m_streamFileName = nullptr;
    }
}

AK::IAkStreamMgr* fn_7100B60E60(const TUnk_StreamMgrSettings& settings) {
    if (!fn_710096C310()) {
        return nullptr;
    }
    if (g_pStreamMgr == nullptr) {
        s_currentLanguage[0] = '\0';
        AkNew(7, TUnk_E60C08());
    }
    return g_pStreamMgr;
}

void fn_7100B60ED0(TUnk_StreamMgrSettings& settings) {}

void fn_7100B60F30(TUnk_E1FBA0* resolver) {
    TUnk_E60C08::s_fileLocationResolver = resolver;
}

AKRESULT fn_7100B60F40(const TUnk_DeviceSettings& settings, TUnk_E1FBC8* hook, AkDeviceID& deviceId) {
    return static_cast<TUnk_E60C08*>(g_pStreamMgr)->fn_7100B60F60(settings, hook, deviceId);
}

bool g_startDeviceIoThread = true;

AKRESULT TUnk_E60C08::fn_7100B60F60(const TUnk_DeviceSettings& settings, TUnk_E1FBC8* hook, AkDeviceID& deviceId) {
    deviceId = AK_INVALID_DEVICE_ID;
    for (AkUInt32 i = 0; i < s_devices.m_uLength; ++i) {
        if (s_devices[i] == nullptr) {
            deviceId = i;
            break;
        }
    }
    if (deviceId == AK_INVALID_DEVICE_ID) {
        TUnk_E61320** slot = s_devices.AddLast();
        if (!slot) {
            return AK_InsufficientMemory;
        }
        *slot = nullptr;
        deviceId = s_devices.m_uLength - 1;
        s_devices.Last() = nullptr;
    }
    TUnk_E61320* device = AkNew(7, TUnk_E60C78(hook));
    AKRESULT result = AK_Fail;
    if (device) {
        result = device->fn_7100B65070(settings, deviceId, g_startDeviceIoThread);
        if (result == AK_Success) {
            s_devices[deviceId] = device;
            return result;
        }
        device->fn_7100B65140();
    }
    deviceId = AK_INVALID_DEVICE_ID;
    return result;
}

AKRESULT fn_7100B61200(AkDeviceID deviceId) {
    return static_cast<TUnk_E60C08*>(g_pStreamMgr)->fn_7100B61220(deviceId);
}

const char* fn_7100B614B0() {
    return s_currentLanguage;
}

TUnk_E60C08::TUnk_E60C08() {
    m_cachedFiles.m_pItems = nullptr;
    m_cachedFiles.m_uLength = 0;
    m_cachedFiles.m_uReserved = 0;
    g_pStreamMgr = this;
}

TUnk_StreamMgrProfile* TUnk_E60C08::fn_7100B62680() {
    return nullptr;
}

AKRESULT TUnk_E60C08::fn_7100B62670(TUnk_E61678* stream, AkUInt8* newStart) {
    return static_cast<TUnk_E61718*>(stream)->fn_7100B69AE0(newStart);
}

TUnk_E1FBA0* TUnk_E60C08::s_fileLocationResolver;
TUnk_StmArray<TUnk_E61320*> TUnk_E60C08::s_devices;
TUnk_StmArray<TUnk_LanguageObserver> TUnk_E60C08::s_languageObservers;

AKRESULT fn_7100B614C0(TUnk_LanguageChangeHandler handler, void* cookie) {
    if (g_pStreamMgr) {
        return static_cast<TUnk_E60C08*>(g_pStreamMgr)->fn_7100B61500(handler, cookie);
    }
    return AK_Success;
}

AKRESULT TUnk_E60C08::fn_7100B61500(TUnk_LanguageChangeHandler handler, void* cookie) {
    TUnk_LanguageObserver* observer = s_languageObservers.AddLast();
    if (observer) {
        observer->m_handler = handler;
        observer->m_cookie = cookie;
        return AK_Success;
    }
    return AK_Fail;
}

void fn_7100B616E0(void* cookie) {
    if (g_pStreamMgr) {
        TUnk_StmArray<TUnk_LanguageObserver>& observers = TUnk_E60C08::s_languageObservers;
        TUnk_StmArray<TUnk_LanguageObserver>::Iterator it = observers.Begin();
        while (it != observers.End()) {
            if (it.pItem->m_cookie == cookie) {
                it = observers.Erase(it);
            } else {
                ++it;
            }
        }
    }
}

void TUnk_E60C08::fn_7100B617A0() {
    for (TUnk_E61320** it = s_devices.m_pItems; it != s_devices.m_pItems + s_devices.m_uLength; ++it) {
        if (*it) {
            (*it)->fn_7100B65140();
        }
    }
    s_fileLocationResolver = nullptr;
    s_devices.Term();
    s_languageObservers.Term();
    AkDelete(7, this);
}

bool TUnk_E60C08::fn_7100B619F0(TUnk_E61378* task, AkDeviceID deviceId) {
    if (deviceId < s_devices.m_uLength) {
        s_devices[deviceId]->fn_7100B65700(task);
        return true;
    }
    return false;
}

void TUnk_CachedFileEntry::release() {
    m_data->m_stream->fn_7100B67BE0();
    m_data->m_stream = nullptr;
    if (m_data) {
        m_data->m_priorities.term();
        fn_710096C3B0(0, m_data);
        m_data = nullptr;
    }
}

AKRESULT TUnk_E60C08::fn_7100B61220(AkDeviceID deviceId) {
    if (deviceId >= s_devices.m_uLength || s_devices[deviceId] == nullptr) {
        return AK_InvalidParameter;
    }
    TUnk_StmArray<TUnk_CachedFileEntry>::Iterator it = m_cachedFiles.Begin();
    while (it != m_cachedFiles.End()) {
        TUnk_StreamInfo info;
        it.pItem->m_data->m_stream->fn_7100B67F40(info);
        if (info.m_deviceId == deviceId) {
            it.pItem->release();
            it = m_cachedFiles.Erase(it);
        } else {
            ++it;
        }
    }
    s_devices[deviceId]->fn_7100B65140();
    s_devices[deviceId] = nullptr;
    return AK_Success;
}

TUnk_E60C08::~TUnk_E60C08() {
    for (TUnk_CachedFileEntry* it = m_cachedFiles.m_pItems; it != m_cachedFiles.m_pItems + m_cachedFiles.m_uLength;
         ++it) {
        it->release();
    }
    m_cachedFiles.Term();
    g_pStreamMgr = nullptr;
}
