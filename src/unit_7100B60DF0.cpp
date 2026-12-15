#include "AK/SoundEngine/unit_7100B60DF0.h"

#include "AK/SoundEngine/unit_7100B62F00.h"  // TUnk_E60C78
#include "AK/SoundEngine/unit_7100B66060.h"  // TUnk_E61718
#include "unit_71009CF7B0.h"  // g_bOfflineRendering

#include <stdio.h>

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

void fn_7100B60EE0(TUnk_DeviceSettings& settings) {
    settings.m_ioMemory = nullptr;
    settings.m_ioMemorySize = 0x200000;
    settings.m_ioMemoryAlignment = 16;
    settings.m_poolAttributes = 0;
    settings.m_granularity = 0x4000;
    settings.m_threadProperties.m_stackSize = 0x20000;
    settings.m_threadProperties.m_idealCore = -1;
    settings.m_threadProperties.m_affinityMask = 0x3F;
    settings.m_threadProperties.m_priority = 15;
    settings.m_targetAutoStmBufferLength = 380.0f;
    settings.m_maxConcurrentIO = 8;
    settings.m_useStreamCache = false;
    settings.m_maxCachePinnedBytes = 0xFFFFFFFF;
}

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

AKRESULT fn_7100B613C0(const char* language) {
    if (!language) {
        return AK_Fail;
    }
    size_t length = strlen(language);
    if (length >= 32) {
        return AK_Fail;
    }
    if (length > 0 && (language[length - 1] == '/' || language[length - 1] == '\\')) {
        return AK_Fail;
    }
    AKPLATFORM::SafeStrCpy(s_currentLanguage, language, 32);
    for (AkUInt32 i = TUnk_E60C08::s_languageObservers.m_uLength; i > 0; --i) {
        TUnk_LanguageObserver* observer = &TUnk_E60C08::s_languageObservers.m_pItems[i - 1];
        observer->m_handler(s_currentLanguage, observer->m_cookie);
    }
    return AK_Success;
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

AKRESULT TUnk_E60C08::fn_7100B61A40(const TUnk_FileOpenData& openData, TUnk_E614D0*& stream, bool sync) {
    stream = nullptr;
    if (!openData.isValid()) {
        return AK_InvalidParameter;
    }
    TUnk_E60CD0* newStream = AkNew(7, TUnk_E60CD0());
    if (!newStream) {
        return AK_InsufficientMemory;
    }
    AKRESULT result = newStream->fn_7100B66CB0(openData, sync);
    if (result == AK_Success) {
        stream = newStream;
        return result;
    }
    newStream->fn_7100B63610();
    return result;
}

AKRESULT TUnk_E60C08::fn_7100B61B10(const TUnk_FileOpenData& openData, const TUnk_AutoStmHeuristics& heuristics,
                                    const TUnk_AutoStmBufSettings* bufSettings, TUnk_E61678*& stream, bool sync,
                                    bool caching) {
    stream = nullptr;
    TUnk_E60E40* newStream = AkNew(7, TUnk_E60E40());
    if (!newStream) {
        return AK_InsufficientMemory;
    }
    newStream->fn_7100B679F0(&heuristics, bufSettings);
    if (caching) {
        newStream->m_streamType = 2;
        newStream->fn_7100B64990(openData.m_flags->m_prefetchSize);
    }
    AKRESULT result = newStream->fn_7100B67A60(openData, sync);
    if (result == AK_Success) {
        stream = newStream;
        return result;
    }
    newStream->fn_7100B67BE0();
    return result;
}

AKRESULT TUnk_E60C08::fn_7100B61BF0(void* buffer, AkUInt64 size, const TUnk_AutoStmHeuristics& heuristics,
                                    TUnk_E61678*& stream) {
    // !(x >= 0): the original branches on unordered-or-less (b.lt)
    if (!(heuristics.m_throughput >= 0.0f) || heuristics.m_priority < 0 || heuristics.m_priority > 100) {
        return AK_InvalidParameter;
    }
    AKRESULT result;
    TUnk_E61718* newStream = AkNew(7, TUnk_E61718(buffer, size));
    if (newStream) {
        newStream->fn_7100B68040(heuristics);
        result = AK_Success;
    } else {
        result = AK_InsufficientMemory;
    }
    stream = newStream;
    return result;
}

void TUnk_CachedFileEntry::release() {
    m_data->m_stream->fn_7100B67BE0();
    m_data->m_stream = nullptr;
    TUnk_CachedFileData::free(m_data);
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

// The priorities' growth (fn_7100B626A0; the template is declared in unit_7100A48490.h, defined where it is emitted).
template <typename T, AkUInt32 N>
bool AkNodeHybridArray<T, N>::GrowArray(AkUInt32 in_uGrowBy) {
    AkUInt32 uNewReserve = m_reserved + in_uGrowBy;
    T* pNewItems;
    size_t cItems = m_length;
    if (m_items) {
        pNewItems = static_cast<T*>(ReAlloc(m_items, sizeof(T) * cItems, sizeof(T) * uNewReserve));
        if (!pNewItems) {
            return false;
        }
    } else {
        pNewItems = static_cast<T*>(Alloc(sizeof(T) * uNewReserve));
        if (!pNewItems) {
            return false;
        }
        if (m_items && m_items != pNewItems) {
            for (size_t i = 0; i < cItems; ++i) {
                AkPlacementNew(pNewItems + i) T;
                pNewItems[i] = m_items[i];
            }
            Free(m_items);
        }
    }
    m_items = pNewItems;
    m_reserved = uNewReserve;
    return true;
}

// Not identical (0x3E8 of 0x448 bytes, ~160 words): the original keeps the second search's entry as the base of the
// data stores (ours: the item address), tests Start's result with two branches (ours: one ccmp) and places the failure
// blocks last. Kept as the only emitter of the array growths fn_7100B62880 (identical) and fn_7100B626A0.
AKRESULT TUnk_E60C08::fn_7100B61CA0(AkUInt32 in_fileID, const TUnk_FileFlags* in_pFlags, AkInt8 in_priority) {
    TUnk_CachedFileData** ppData = m_cachedFiles.Exists(in_fileID);
    if (ppData && (*ppData)->m_stream) {
        TUnk_CachedFileData* data = *ppData;
        TUnk_E61558* stream = data->m_stream;
        data->m_pinCount++;
        AkInt8* priority = data->m_priorities.AddLast();
        if (!priority) {
            return AK_Fail;
        }
        *priority = in_priority;
        stream->m_device->fn_7100B657E0(stream, in_priority);
        return AK_Success;
    }
    ppData = m_cachedFiles.Set(in_fileID);
    if (ppData) {
        *ppData = AkNew(0, TUnk_CachedFileData());
        if (*ppData) {
            TUnk_CachedFileData* data = *ppData;
            TUnk_AutoStmHeuristics heuristics = {};
            heuristics.m_priority = in_priority;
            TUnk_E61678* stream = nullptr;
            AKRESULT result = fn_7100B61B10(TUnk_FileOpenData(in_fileID, in_pFlags), heuristics, nullptr, stream,
                                            g_bOfflineRendering, true);
            if (stream) {
                data->m_stream = static_cast<TUnk_E61558*>(stream);
                char name[11];
                snprintf(name, sizeof(name), "%u", in_fileID);
                data->m_stream->fn_7100B685C0(name);
                result = data->m_stream->fn_7100B68600();
                if (result == AK_Success || result == AK_FormatNotReady) {
                    data->m_pinCount++;
                    AkInt8* priority = data->m_priorities.AddLast();
                    if (priority) {
                        *priority = in_priority;
                    }
                    result = AK_Success;
                } else {
                    data->m_stream->fn_7100B67BE0();
                    data->m_stream = nullptr;
                    result = AK_Fail;
                }
            }
            if (result == AK_Success) {
                return result;
            }
            TUnk_CachedFileData::free(*ppData);
        }
    }
    m_cachedFiles.Unset(in_fileID);
    return AK_Fail;
}

AKRESULT TUnk_E60C08::fn_7100B62100(AkUInt32 in_fileID, AkInt8 in_priority) {
    TUnk_CachedFileArray::Iterator it = m_cachedFiles.FindEx(in_fileID);
    if (it == m_cachedFiles.End()) {
        return AK_Fail;
    }
    TUnk_CachedFileData* data = it.pItem->m_data;
    for (AkInt8* priority = data->m_priorities.m_items;
         priority != data->m_priorities.m_items + data->m_priorities.m_length; ++priority) {
        if (*priority == in_priority) {
            AkInt8* last = data->m_priorities.m_items + data->m_priorities.m_length - 1;
            if (priority < last) {
                *priority = *last;
            }
            data->m_priorities.m_length--;
            break;
        }
    }
    if (--data->m_pinCount == 0) {
        if (data->m_stream) {
            data->m_stream->fn_7100B67BE0();
            data->m_stream = nullptr;
        }
        TUnk_CachedFileData::free(it.pItem->m_data);
        m_cachedFiles.Unset(in_fileID);
        return AK_Success;
    }
    data->m_stream->m_device->fn_7100B657E0(data->m_stream, in_priority);
    return AK_Fail;
}

AKRESULT TUnk_E60C08::fn_7100B62320(AkUInt32 in_fileID, AkInt8 in_priority, AkInt8 in_oldPriority) {
    TUnk_CachedFileData** ppData = m_cachedFiles.Exists(in_fileID);
    if (ppData) {
        TUnk_CachedFileData* data = *ppData;
        TUnk_E61558* stream = data->m_stream;
        for (AkUInt32 i = 0; i < data->m_priorities.m_length; ++i) {
            if (data->m_priorities[i] == in_oldPriority) {
                data->m_priorities[i] = in_priority;
                stream->m_device->fn_7100B657E0(stream, data->maxPriority());
                return AK_Success;
            }
        }
    }
    return AK_Fail;
}

TUnk_E60C08::~TUnk_E60C08() {
    for (TUnk_CachedFileEntry* it = m_cachedFiles.m_pItems; it != m_cachedFiles.m_pItems + m_cachedFiles.m_uLength;
         ++it) {
        it->release();
    }
    m_cachedFiles.Term();
    g_pStreamMgr = nullptr;
}
