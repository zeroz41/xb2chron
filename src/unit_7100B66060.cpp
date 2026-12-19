// Wwise default stream manager: the stream tasks (inferred AkDeviceBase.cpp's CAkStmTask, CAkStdStmBase).
#include "AK/SoundEngine/unit_7100B66060.h"

#include "AK/SoundEngine/unit_7100B60DF0.h"  // fn_7100B60E10, TUnk_E60C08

#include <math.h>
#include <stdio.h>
#include <string.h>

#include "AK/Tools/NX/AkPlatformFuncs.h"

#include "unit_710096A780.h"

TUnk_E61378::~TUnk_E61378() {
    if (TUnk_DeferredOpenData* openData = m_deferredOpenData) {
        openData->~TUnk_DeferredOpenData();
        fn_710096C3B0(7, openData);
    }
    if (m_fileDesc) {
        m_device->m_lowLevelHook->fn_7100196320(m_fileDesc);
    }
    if (m_name) {
        fn_710096C3B0(7, m_name);
        m_name = nullptr;
    }
}

AKRESULT TUnk_E61378::fn_7100B66100(const char* name) {
    AkAutoLock<CAkLock> lock(m_lockStatus);
    if (m_name) {
        fn_710096C3B0(7, m_name);
        m_name = nullptr;
    }
    if (name) {
        size_t length = strlen(name) + 1;
        size_t size = length < 64 ? length : 64;
        m_name = static_cast<char*>(fn_710096C370(7, size));
        if (!m_name)
            return AK_InsufficientMemory;
        if (length < 64) {
            AKPLATFORM::SafeStrCpy(m_name, name, size);
        } else {
            // a longer name keeps its end, behind "..."
            AKPLATFORM::SafeStrCpy(m_name, name + length - 64, size);
            m_name[0] = '.';
            m_name[1] = '.';
            m_name[2] = '.';
        }
    }
    return AK_Success;
}

AKRESULT TUnk_E61378::fn_7100B66230(const TUnk_FileOpenData& openData, bool sync, bool automaticStream) {
    m_deferredOpenData = AkNew(7, TUnk_DeferredOpenData());
    if (!m_deferredOpenData)
        return AK_InsufficientMemory;
    AKRESULT result = m_deferredOpenData->fn_7100B64E90(openData);
    if (result != AK_Success)
        return result;
    if (sync)
        fn_7100B6B7B0();
    m_deferredOpenData->m_flagsCopy.m_automaticStream = automaticStream;
    m_deferredOpenData->m_callback = fn_7100B66350;
    m_deferredOpenData->m_cookie = this;
    m_operation = 2;
    if (m_deferredOpenData->m_fileName) {
        fn_7100B66100(m_deferredOpenData->m_fileName);
    } else {
        char idName[11];
        snprintf(idName, sizeof(idName), "%u", m_deferredOpenData->m_fileId);
        fn_7100B66100(idName);
    }
    result = fn_7100B66360();
    if (result == AK_Success && sync) {
        m_device->fn_7100B6BD80(this);
        return m_fileDesc ? AK_Success : AK_Fail;
    }
    return result;
}

void TUnk_E61378::fn_7100B66350(TUnk_AsyncFileOpenData* openData, AKRESULT result) {
    static_cast<TUnk_E61378*>(openData->m_cookie)->fn_7100B66510(openData, result);
}

AKRESULT TUnk_E61378::fn_7100B66360() {
    if (m_operation != 2 || !m_deferredOpenData)
        return AK_InvalidParameter;
    TUnk_E1FBA0* resolver = fn_7100B60E10();
    AkDeviceID deviceId = m_device ? m_device->m_deviceId : AK_INVALID_DEVICE_ID;
    AKRESULT result = resolver->fn_71001967A0(*m_deferredOpenData, deviceId);
    if (result == AK_NotImplemented) {
        // the resolver does not choose: the default device, once
        if (deviceId == 0)
            return AK_NotImplemented;
        deviceId = 0;
    } else if (result != AK_Success) {
        return result;
    } else if (deviceId == AK_INVALID_DEVICE_ID) {
        return AK_NotImplemented;
    }
    if (TUnk_E61320* device = m_device) {
        AkAutoLock<CAkLock> lock(device->m_lockTaskLists);
        if (m_streamType == 2)
            device->m_autoTasks.remove(this);
        else
            device->m_stdTasks.remove(this);
        m_device = nullptr;
        m_nextTask = nullptr;
    }
    {
        AkAutoLock<CAkLock> lock(m_lockStatus);
        m_isWaitingForIO = true;
        m_isCounted = true;
        m_deferredOpenData->m_deviceId = deviceId;
    }
    return TUnk_E60C08::fn_7100B619F0(this, deviceId) ? AK_Success : AK_InvalidID;
}

bool TUnk_E61378::fn_7100B66500() {
    return m_destroyState != 1;
}

void TUnk_E61378::fn_7100B66510(TUnk_AsyncFileOpenData* openData, AKRESULT result) {
    TUnk_DeferredOpenData* deferredOpenData;
    {
        AkAutoLock<CAkLock> lock(m_lockStatus);
        m_device->fn_7100B6BCF0();
        bool done = result == AK_Success;
        if (result != AK_Success && !m_isToBeScheduled) {
            TUnk_DeferredOpenData* data = m_deferredOpenData;
            if (data->m_flagsCopy.m_languageSpecific == true && data->m_flagsCopy.m_companyId == 0 &&
                isBankCodecId(data->m_flagsCopy.m_codecId)) {
                // a language-specific bank: opened again without the language
                data->m_flagsCopy.m_languageSpecific = false;
                m_isWaitingForIO = true;
                m_isCounted = true;
                if (m_deferredOpenData->m_flagsCopy.m_automaticStream == true)
                    m_device->fn_7100B6BBD0();
                else
                    m_device->fn_7100B6BB30();
                done = false;
            } else {
                data->m_flagsCopy.m_languageSpecific = data->m_languageSpecific;
                // the next device, if any
                m_lockStatus.Unlock();
                AKRESULT nextResult = fn_7100B66360();
                if (nextResult != AK_NotImplemented)
                    result = nextResult;
                m_lockStatus.Lock();
                // done when no other device takes the open
                done = result != AK_Success;
            }
        }
        if (m_isToBeScheduled) {
            // destroyed while opening
            if (m_deferredOpenData->m_fileDesc)
                m_device->m_lowLevelHook->fn_7100196320(m_deferredOpenData->m_fileDesc);
            m_destroyState = 2;
            if (TUnk_DeferredOpenData* data = m_deferredOpenData) {
                data->~TUnk_DeferredOpenData();
                fn_710096C3B0(7, data);
            }
            m_deferredOpenData = nullptr;
            m_device->fn_7100B6BDD0(this);
            return;
        }
        if (done) {
            m_destroyState = 2;
            m_isLanguageSpecific = m_deferredOpenData->m_flags->m_languageSpecific;
            m_fileDesc = m_deferredOpenData->m_fileDesc;
            if (m_deferredOpenData->m_streamFileName)
                fn_7100B66100(m_deferredOpenData->m_streamFileName);
            if (result == AK_Success)
                m_blockSize = m_device->m_lowLevelHook->fn_71001963C0(*m_fileDesc);
            deferredOpenData = m_deferredOpenData;
            m_deferredOpenData = nullptr;
            fn_7100B66D00(deferredOpenData, result);
        } else {
            // another open runs
            m_destroyState = 0;
            return;
        }
    }
    if (deferredOpenData) {
        deferredOpenData->~TUnk_DeferredOpenData();
        fn_710096C3B0(7, deferredOpenData);
    }
}

AKRESULT TUnk_E61378::fn_7100B66760(TUnk_AsyncFileOpenData*& openData) {
    AkAutoLock<CAkLock> lock(m_lockStatus);
    m_isWaitingForIO = false;
    m_destroyState = 1;
    if (m_isCounted == true) {
        m_isCounted = false;
        if (m_deferredOpenData->m_flags->m_automaticStream == true)
            m_device->fn_7100B6BC40();
        else
            m_device->fn_7100B6BB90();
    }
    m_device->fn_7100B6BCB0();
    if (m_deferredOpenData) {
        openData = m_deferredOpenData;
        return AK_Success;
    }
    m_destroyState = 2;
    return AK_Fail;
}

TUnk_E613F8::TUnk_E613F8() {
    m_streamType = 0;
}

TUnk_E613F8::~TUnk_E613F8() {
    if (m_isCounted == true)
        m_device->fn_7100B6BB90();
}

void TUnk_E613F8::fn_7100B669C0(TUnk_StreamInfo& info) {
    info.m_deviceId = m_device ? m_device->m_deviceId : AK_INVALID_DEVICE_ID;
    info.m_name = m_name;
    info.m_isLanguageSpecific = m_isLanguageSpecific;
    info.m_size = m_fileDesc ? m_fileDesc->m_fileSize : 0;
    info.m_isOpen = m_fileDesc != nullptr;
}

AKRESULT TUnk_E613F8::fn_7100B66A60(const char* name) {
    return fn_7100B66100(name);
}

AkUInt32 TUnk_E613F8::fn_7100B66A80() {
    return m_blockSize;
}

AkUInt64 TUnk_E613F8::fn_7100B66AA0(bool* endOfStream) {
    if (!m_fileDesc)
        return 0;
    if (endOfStream)
        *endOfStream = m_isEndOfStream;
    return m_position;
}

AKRESULT TUnk_E613F8::fn_7100B66B00(AkInt64 offset, TUnk_MoveMethod method) {
    AkInt64 position;
    if (method == TUnk_MoveBegin)
        position = offset;
    else if (method == TUnk_MoveCurrent)
        position = m_position + offset;
    else if (method == TUnk_MoveEnd)
        position = m_fileDesc->m_fileSize + offset;
    else
        return AK_InvalidParameter;
    if (position < 0)
        return AK_InvalidParameter;

    AkAutoLock<CAkLock> lock(m_lockStatus);
    if (!m_fileDesc) {
        m_requestedPosition = position;
        m_nextPosition = position;
        return AK_Success;
    }
    if (m_status == TUnk_StmStatusPending)
        return AK_Fail;
    m_requestedPosition = position;
    m_nextPosition = position;
    m_position = position / m_blockSize * m_blockSize;
    m_isEndOfStream = (AkInt64)m_position >= m_fileDesc->m_fileSize;
    return AK_Success;
}

AKRESULT TUnk_E613F8::fn_7100B66CB0(const TUnk_FileOpenData& openData, bool sync) {
    m_status = TUnk_StmStatusPending;
    AKRESULT result = fn_7100B66230(openData, sync, false);
    if (result != AK_Success) {
        if (m_status == TUnk_StmStatusError)
            result = m_result;
    }
    return result;
}

void TUnk_E613F8::fn_7100B66DD0(TUnk_StmStatus status, AKRESULT result) {
    m_status = status;
    m_result = result;
    if (m_isToBeScheduled == true && fn_7100B66500()) {
        if (!m_isCounted) {
            m_isCounted = true;
            m_device->fn_7100B6BB30();
        }
    } else if (status == TUnk_StmStatusPending) {
        m_isWaitingForIO = true;
        if (!m_isCounted) {
            m_isCounted = true;
            m_device->fn_7100B6BB30();
        }
    } else {
        m_isWaitingForIO = false;
        if (m_isCounted == true) {
            m_isCounted = false;
            m_device->fn_7100B6BB90();
        }
    }
}

void TUnk_E613F8::fn_7100B66D00(const TUnk_FileOpenData* openData, AKRESULT result) {
    if (result == AK_Success) {
        m_status = TUnk_StmStatusIdle;
        result = fn_7100B66B00(m_requestedPosition, TUnk_MoveBegin);
    }
    m_status = result != AK_Success ? TUnk_StmStatusError : TUnk_StmStatusIdle;
    m_result = result;
    if (m_isToBeScheduled == true && fn_7100B66500()) {
        if (!m_isCounted) {
            m_isCounted = true;
            m_device->fn_7100B6BB30();
        }
    } else {
        m_isWaitingForIO = false;
        if (m_isCounted == true) {
            m_isCounted = false;
            m_device->fn_7100B6BB90();
        }
    }
    m_device->fn_7100B6BDD0(this);
}

AKRESULT TUnk_E613F8::fn_7100B66EA0(void* buffer, AkUInt32 size, bool wait, AkInt8 priority, AkReal32 deadline,
                                    AkUInt32& outSize) {
    return fn_7100B66EC0(false, buffer, size, wait, priority, deadline, outSize);
}

AKRESULT TUnk_E613F8::fn_7100B67220(void* buffer, AkUInt32 size, bool wait, AkInt8 priority, AkReal32 deadline,
                                    AkUInt32& outSize) {
    return fn_7100B66EC0(true, buffer, size, wait, priority, deadline, outSize);
}

AkUInt32 TUnk_E61378::fn_7100B672D0(AkUInt64 position, AkUInt32 size, bool& endOfFile) {
    AkUInt64 fileSize = m_fileDesc ? m_fileDesc->m_fileSize : 0;
    AkUInt64 end = position + size;
    size = (AkUInt32)((end < fileSize ? end : fileSize) - position);
    endOfFile = fileSize <= end;
    if (m_streamType == 2) {
        AkUInt32 nominal = fn_7100B649A0();
        if (position + size > nominal)
            size = nominal - (AkUInt32)position;
    }
    return size;
}

void* TUnk_E613F8::fn_7100B67350(AkUInt32& size) {
    size = m_bufferSize;
    return m_buffer;
}

TUnk_StmStatus TUnk_E613F8::fn_7100B67370() {
    return m_status;
}

TUnk_StmStatus TUnk_E613F8::fn_7100B67390() {
    m_lockStatus.Lock();
    if (fn_7100B67370() == TUnk_StmStatusPending) {
        fn_7100B6B7B0();
        m_lockStatus.Unlock();
        m_device->fn_7100B6BD80(this);
        m_lockStatus.Lock();
    }
    TUnk_StmStatus status = fn_7100B67370();
    m_lockStatus.Unlock();
    return status;
}

AkReal32 TUnk_E613F8::fn_7100B674C0() {
    AkUInt32 granularity = m_device->m_granularity;
    AkUInt32 transfers = (m_bufferSize - m_transferred + granularity - 1) / granularity;
    if (transfers == 0)
        return 0.0f;
    AkReal32 deadline = m_deadline / transfers - (AkReal32)(m_device->m_time - m_transferStartTick) / g_fFreqRatio;
    return deadline > 0.0f ? deadline : 0.0f;
}

TUnk_E61558::TUnk_E61558() {
    m_streamType = 1;
}

TUnk_E61558::~TUnk_E61558() {
    if (m_isCounted == true)
        m_device->fn_7100B6BC40();
}

void TUnk_E61558::fn_7100B679F0(const TUnk_AutoStmHeuristics* heuristics,
                                const TUnk_AutoStmBufSettings* bufSettings) {
    m_throughput = fmaxf(heuristics->m_throughput, 1.0f);
    m_loopStart = heuristics->m_loopStart;
    m_loopEnd = heuristics->m_loopEnd;
    m_minBufferCount = heuristics->m_minBufferCount > 1 ? heuristics->m_minBufferCount : 1;
    if (heuristics->m_priority >= 0 && heuristics->m_priority <= 100)
        m_priority = heuristics->m_priority;
    m_position = 0;
    m_nextReadPosition = 0;
    if (bufSettings) {
        m_bufSettings = *bufSettings;
    } else {
        m_bufSettings.m_blockSize = 0;
        m_bufSettings.m_bufferSize = 0;
        m_bufSettings.m_minBufferSize = 0;
    }
}

AKRESULT TUnk_E61558::fn_7100B67A60(const TUnk_FileOpenData& openData, bool sync) {
    if (openData.m_flags)
        m_cacheId = openData.m_flags->m_cacheId;
    return fn_7100B66230(openData, sync, true);
}

void TUnk_E61558::fn_7100B67BE0() {
    m_lockStatus.Lock();
    m_isWaitingForIO = false;
    m_isToBeScheduled = true;
    if (m_device) {
        TUnk_StmMemView* view = m_buffers.m_first;
        while (m_grantedCount > 0) {
            m_virtualBufferingSize += bufferingSizeOf(view);
            m_grantedCount--;
            view = view->m_next;
        }
        fn_7100B67D80();
        m_buffers.term();
        m_lockStatus.Unlock();
    } else {
        m_lockStatus.Unlock();
        this->~TUnk_E61558();
        fn_710096C3B0(7, this);
    }
}

void TUnk_E61558::fn_7100B67F40(TUnk_StreamInfo& info) {
    info.m_deviceId = m_device ? m_device->m_deviceId : AK_INVALID_DEVICE_ID;
    info.m_name = m_name;
    info.m_isLanguageSpecific = m_isLanguageSpecific;
    info.m_size = m_fileDesc ? m_fileDesc->m_fileSize : 0;
    info.m_isOpen = m_fileDesc != nullptr;
}

void TUnk_E61558::fn_7100B67FE0(TUnk_AutoStmHeuristics& heuristics) {
    heuristics.m_throughput = m_throughput;
    heuristics.m_loopStart = m_loopStart;
    heuristics.m_loopEnd = m_loopEnd;
    heuristics.m_minBufferCount = m_minBufferCount;
    heuristics.m_priority = m_priority;
}

void TUnk_E61558::fn_7100B68530(AKRESULT result) {
    if (result != AK_Success && result != AK_Cancelled) {
        m_isIOError = true;
        fn_7100B686F0();
    } else {
        fn_7100B68340();
    }
    m_device->fn_7100B6BDD0(this);
}

AKRESULT TUnk_E61558::fn_7100B68470(AkUInt32 minBufferSize) {
    AkUInt32 previousMinBufferSize = m_bufSettings.m_minBufferSize;
    AkAutoLock<CAkLock> lock(m_lockStatus);
    m_bufSettings.m_bufferSize = 0;
    m_bufSettings.m_minBufferSize = minBufferSize;
    m_bufSettings.m_blockSize = 0;
    AKRESULT result = fn_7100B67A80();
    if (result == AK_Success) {
        if (m_bufSettings.m_minBufferSize > previousMinBufferSize && m_fileDesc) {
            fn_7100B64000(minBufferSize);
            fn_7100B68340();
        }
    } else {
        fn_7100B68530(AK_Fail);
    }
    return result;
}

AKRESULT TUnk_E61558::fn_7100B685C0(const char* name) {
    return fn_7100B66100(name);
}

AkUInt32 TUnk_E61558::fn_7100B685E0() {
    return m_blockSize;
}

AKRESULT TUnk_E61558::fn_7100B68600() {
    if (!m_isIOError) {
        if (m_isRunning)
            return AK_Success;
        m_lockStatus.Lock();
        m_isRunning = true;
        if (m_fileDesc) {
            m_isWaitingForIO = !(m_isEndOfStream || m_isToBeScheduled);
            fn_7100B68340();
            m_wasStarted = true;
            m_transferStartTick = m_device->m_time;
            m_lockStatus.Unlock();
            {
                TUnk_E61320* device = m_device;
                AkAutoLock<CAkLock> lock(device->m_lockScheduling);
                m_device->fn_7100B6BC80();
            }
            if (!m_isIOError)
                return AK_Success;
        } else {
            m_lockStatus.Unlock();
            return AK_FormatNotReady;
        }
    }
    return AK_Fail;
}

AKRESULT TUnk_E61558::fn_7100B686F0() {
    AkAutoLock<CAkLock> lock(m_lockStatus);
    m_isRunning = false;
    if (m_fileDesc) {
        m_isWaitingForIO = false;
        fn_7100B67D80();
    }
    return AK_Success;
}

AkUInt64 TUnk_E61558::fn_7100B68790(bool* endOfStream) {
    AkAutoLock<CAkLock> lock(m_lockStatus);
    if (endOfStream)
        *endOfStream = m_position >= (AkUInt64)m_fileDesc->m_fileSize;
    return m_position;
}

void TUnk_E61558::fn_7100B67D80() {
    if (!m_fileDesc)
        return;
    fn_7100B63D40();
    if (m_buffers.m_count > m_grantedCount) {
        TUnk_StmMemView* previous = nullptr;
        TUnk_StmMemView* view = m_buffers.m_first;
        for (AkUInt32 i = 0; i < m_grantedCount; i++) {
            previous = view;
            view = view->m_next;
        }
        AkAutoLock<CAkLock> lock(m_device->m_lockScheduling);
        while (view) {
            TUnk_StmMemView* next = view->m_next;
            m_buffers.removeItem(view, previous);
            m_virtualBufferingSize -= bufferingSizeOf(view);
            m_device->destroyView(view);
            view = next;
        }
    }
    fn_7100B68340();
}

AKRESULT TUnk_E61558::fn_7100B68860(AkInt64 offset, TUnk_MoveMethod method) {
    AkInt64 position;
    if (method == TUnk_MoveBegin)
        position = offset;
    else if (method == TUnk_MoveCurrent)
        position = fn_7100B68790(nullptr) + offset;
    else if (method == TUnk_MoveEnd)
        position = m_fileDesc->m_fileSize + offset;
    else
        return AK_InvalidParameter;
    if (position < 0)
        return AK_InvalidParameter;

    AkAutoLock<CAkLock> lock(m_lockStatus);
    m_position = position;
    m_nextReadPosition = position;
    if (!m_fileDesc)
        return m_isIOError ? AK_Fail : AK_Success;
    AkUInt32 blockOffset = position % m_blockSize;
    if (blockOffset != 0) {
        position -= blockOffset;
        m_nextReadPosition = position;
    }
    if (m_grantedCount < m_buffers.m_count) {
        TUnk_StmMemView* view = m_buffers.m_first;
        for (AkUInt32 i = 0; i < m_grantedCount; i++)
            view = view->m_next;
        if (view->startPosition() != (AkUInt64)position) {
            fn_7100B67D80();
            return AK_Success;
        }
    } else {
        fn_7100B63F20(position);
    }
    fn_7100B68340();
    return AK_Success;
}

void* TUnk_E61558::fn_7100B689E0(AkUInt32& size) {
    if (m_grantedCount >= m_buffers.m_count) {
        size = 0;
        return nullptr;
    }
    TUnk_StmMemView* view = m_buffers.m_first;
    for (AkUInt32 i = 0; i < m_grantedCount; i++)
        view = view->m_next;
    if (view->startPosition() != m_nextReadPosition) {
        fn_7100B645A0(0);
        fn_7100B67D80();
        size = 0;
        return nullptr;
    }
    m_grantedCount++;
    size = view->m_block->m_availableSize - view->m_offset;
    m_virtualBufferingSize -= bufferingSizeOf(view);
    fn_7100B68340();
    AkUInt64 skipped = m_position - m_nextReadPosition;
    void* buffer = view->m_block->m_data + view->m_offset + skipped;
    size -= skipped;
    m_position = m_nextReadPosition = view->endPosition();
    return buffer;
}

AKRESULT TUnk_E61558::fn_7100B690C0(AkUInt32& available) {
    if (m_isIOError)
        return AK_Fail;
    AkAutoLock<CAkLock> lock(m_lockStatus);
    if (!m_fileDesc)
        return m_isIOError ? AK_Fail : AK_NoDataReady;
    AKRESULT result;
    bool needsBuffering;
    do {
        available = 0;
        TUnk_StmMemView* view = m_buffers.m_first;
        for (AkUInt32 i = 0; i < m_grantedCount; i++)
            view = view->m_next;
        if (!view) {
            result = AK_NoDataReady;
        } else {
            do {
                available += view->m_block->m_availableSize - view->m_offset;
                view = view->m_next;
            } while (view);
            result = AK_DataReady;
        }
        needsBuffering = m_isCounted || m_virtualBufferingSize > available;
    } while (needsBuffering && m_device->fn_7100B65FE0(this));
    if (!needsBuffering || m_device->m_bWaitForMemory)
        result = AK_NoMoreData;
    return result;
}

AkUInt32 TUnk_E61558::fn_7100B649B0() {
    return m_virtualBufferingSize;
}

void TUnk_E61558::fn_7100B649C0() {
    if (m_wasStarted == true)
        fn_7100B68600();
}

AkUInt32 TUnk_E61558::fn_7100B649D0(AkUInt32 size) {
    AkAutoLock<CAkLock> lock(m_lockStatus);
    AkUInt32 released = fn_7100B649E0(size);
    m_isRunning = false;
    m_isWaitingForIO = false;
    fn_7100B68340();
    return released;
}

void TUnk_E61558::fn_7100B64990(AkUInt32 size) {
    AkUInt32 bufferSize = ((size - 1) / m_bufferAlignment + 1) * m_bufferAlignment;
    m_cachingBufferSize = bufferSize > 0x800 ? bufferSize : 0x800;
}

// B67680 (TUnk_E613F8::fn_7100B67680, inferred UpdateTaskStatus): the final status test is `orr w8, w8, #2; cmp w8, #2`
// in the original; it matches only with compiler rule no_setcc_or_and_not_fold (LLVM 21+ folds (X|C)!=C to (X&~C)!=0).
void TUnk_E613F8::fn_7100B67680(AKRESULT result) {
    if (result == AK_Success) {
        if (m_isFirstTransfer == true) {
            m_position = m_position + m_bufferSize;
            fn_7100B66DD0(TUnk_StmStatusCompleted, AK_Success);
        }
    } else {
        fn_7100B66DD0(result == AK_Cancelled ? TUnk_StmStatusCancelled : TUnk_StmStatusError, result);
    }
    if (m_status != TUnk_StmStatusIdle && m_status != TUnk_StmStatusPending)
        m_device->fn_7100B6BDD0(this);
}

// B67770 (slot 3, inferred Kill): the stream fails (status error, AK_Fail); a finished stream signals the device.
// The status test is `orr #2; cmp #2` (compiler rule no_setcc_or_and_not_fold), as in fn_7100B67680.
void TUnk_E613F8::fn_7100B67770() {
    AkAutoLock<CAkLock> lock(m_lockStatus);
    fn_7100B66DD0(TUnk_StmStatusError, AK_Fail);
    if (m_status != TUnk_StmStatusIdle && m_status != TUnk_StmStatusPending)
        m_device->fn_7100B6BDD0(this);
}

void TUnk_E61558::fn_7100B67770() {
    AkAutoLock<CAkLock> lock(m_lockStatus);
    fn_7100B68530(AK_Fail);
}

AkReal32 TUnk_E61558::fn_7100B674C0() {
    AkReal32 throughput = m_throughput;
    return (AkReal32)m_virtualBufferingSize / throughput;
}

TUnk_E61718::TUnk_E61718(void* buffer, AkUInt64 size) : m_buffer(buffer), m_size(size) {}

TUnk_E61718::~TUnk_E61718() {
    if (m_name) {
        fn_710096C3B0(7, m_name);
        m_name = nullptr;
    }
}

void TUnk_E61718::fn_7100B67BE0() {
    this->~TUnk_E61718();
    fn_710096C3B0(7, this);
}

void TUnk_E61718::fn_7100B67F40(TUnk_StreamInfo& info) {
    info.m_isOpen = true;
    info.m_deviceId = AK_INVALID_DEVICE_ID;
    info.m_name = m_name;
    info.m_size = m_size;
    info.m_isLanguageSpecific = false;
}

TUnk_FileDesc* TUnk_E61718::fn_7100B64CF0() {
    return nullptr;
}

void TUnk_E61718::fn_7100B67FE0(TUnk_AutoStmHeuristics& heuristics) {
    heuristics = m_heuristics;
}

AKRESULT TUnk_E61718::fn_7100B68040(const TUnk_AutoStmHeuristics& heuristics) {
    m_heuristics = heuristics;
    return AK_Success;
}

AKRESULT TUnk_E61718::fn_7100B68470(AkUInt32 minBufferSize) {
    m_minBufferSize = minBufferSize;
    return AK_Success;
}

AKRESULT TUnk_E61718::fn_7100B685C0(const char* name) {
    if (m_name)
        fn_710096C3B0(7, m_name);
    if (name) {
        size_t size = strlen(name) + 1;
        m_name = static_cast<char*>(fn_710096C370(7, size));
        if (!m_name)
            return AK_InsufficientMemory;
        AKPLATFORM::SafeStrCpy(m_name, name, size);
    }
    return AK_Success;
}

AkUInt32 TUnk_E61718::fn_7100B685E0() {
    return 1;
}

AKRESULT TUnk_E61718::fn_7100B690C0(AkUInt32& available) {
    available = m_size - m_position;
    return AK_NoMoreData;
}

AkUInt32 TUnk_E61718::fn_7100B649A0() {
    return m_size - m_position;
}

AKRESULT TUnk_E61718::fn_7100B68600() {
    return AK_Success;
}

AKRESULT TUnk_E61718::fn_7100B686F0() {
    return AK_Success;
}

AkUInt64 TUnk_E61718::fn_7100B68790(bool* endOfStream) {
    return m_position;
}

AKRESULT TUnk_E61718::fn_7100B68860(AkInt64 offset, TUnk_MoveMethod method) {
    AkInt64 position;
    switch (method) {
    case TUnk_MoveBegin:
        position = offset;
        break;
    case TUnk_MoveCurrent:
        position = m_position + offset;
        break;
    case TUnk_MoveEnd:
        position = m_size + offset;
        break;
    default:
        return AK_InvalidParameter;
    }
    if (position < 0)
        return AK_InvalidParameter;
    m_position = position;
    return AK_Success;
}

AKRESULT TUnk_E61718::fn_7100B68B70(void*& buffer, AkUInt32& size, bool wait) {
    buffer = static_cast<char*>(m_buffer) + m_position;
    size = m_size - m_position;
    m_grantedCount++;
    return AK_NoMoreData;
}

AKRESULT TUnk_E61718::fn_7100B68DB0() {
    if (m_grantedCount == 0)
        return AK_Fail;
    m_grantedCount--;
    return AK_Success;
}

AKRESULT TUnk_E61718::fn_7100B69AE0(void* buffer) {
    m_buffer = buffer;
    return AK_Success;
}

void TUnk_E61558::fn_7100B66D00(const TUnk_FileOpenData* openData, AKRESULT result) {
    if (result != AK_Success) {
        fn_7100B68530(AK_Fail);
        return;
    }
    if (openData->m_flags)
        m_cacheId = openData->m_flags->m_cacheId;
    m_bufferAlignment = m_blockSize;
    m_operation = 0;
    m_loopStart = m_loopStart / m_blockSize * m_blockSize;
    if ((AkInt64)m_loopEnd > m_fileDesc->m_fileSize)
        m_loopEnd = m_fileDesc->m_fileSize;
    if (m_fileDesc->m_fileSize == 0) {
        m_isWaitingForIO = false;
        m_isEndOfStream = true;
    }
    if (fn_7100B67A80() == AK_Success)
        result = fn_7100B68860(m_position, TUnk_MoveBegin);
    else
        result = AK_Fail;
    fn_7100B68530(result);
    if (m_isRunning == true) {
        m_isRunning = false;
        fn_7100B68600();
    }
}

void TUnk_E61558::fn_7100B69620(TUnk_StmMemView* view, bool keep) {
    if (keep && !m_isToBeScheduled && !m_isIOError) {
        view->m_status = 3;
        m_buffers.addLast(view);
    } else {
        AkAutoLock<CAkLock> lock(m_device->m_lockScheduling);
        m_virtualBufferingSize -= bufferingSizeOf(view);
        m_device->destroyView(view);
    }
}

AKRESULT TUnk_E61558::fn_7100B68DB0() {
    AkAutoLock<CAkLock> lock(m_lockStatus);
    if (m_grantedCount == 0)
        return AK_Fail;
    {
        TUnk_E61320* device = m_device;
        TUnk_StmMemView* view = m_buffers.m_first;
        AkAutoLock<CAkLock> deviceLock(device->m_lockScheduling);
        m_buffers.removeFirst();
        m_device->destroyView(view);
    }
    m_grantedCount--;
    fn_7100B68340();
    return AK_Success;
}

// the body is an empty statement (inferred: the SDK's release-build assertion), so the vtable store stays
TUnk_E617B8::~TUnk_E617B8() {
    ;
}

TUnk_E617B8::TUnk_E617B8() {}

AKRESULT TUnk_E617B8::fn_7100B69CC0(const TUnk_DeviceSettings& settings, TUnk_E617F8* ioThread) {
    m_ioThread = ioThread;
    AkUInt32 blockCount = settings.m_ioMemorySize / settings.m_granularity;
    AkUInt32 size = blockCount * settings.m_granularity;
    m_cachedSize = 0;
    m_allocatedSize = 0;
    if (size) {
        AkUInt32 alignment = 512;
        while (alignment < settings.m_ioMemoryAlignment)
            alignment <<= 1;
        AkUInt32 blockSize = alignment;
        while (blockSize < settings.m_granularity)
            blockSize <<= 1;
        AKRESULT result =
            m_heap.fn_7100B69EE0(size, blockSize, alignment, settings.m_poolAttributes, settings.m_ioMemory);
        if (result != AK_Success)
            return result;
    }
    if (m_taggedBlocks.reserve(blockCount) != AK_Success)
        return AK_InsufficientMemory;
    m_cachingEnabled = settings.m_useStreamCache;
    return AK_Success;
}

inline void TUnk_E617B8::destroyBlock(TUnk_MemBlock* block) {
    m_allocatedSize -= block->m_allocSize;
    m_heap.fn_7100B6AFA0(m_heap.offsetOf(block->m_data), block->m_allocSize);
    fn_710096C3B0(7, block);
}

void TUnk_E617B8::fn_7100B6A0A0() {
    if (m_cachingEnabled) {
        m_freeBlocks.term();
        m_cachedSize = 0;
        for (TUnk_MemBlock** it = m_taggedBlocks.m_items; it != m_taggedBlocks.m_items + m_taggedBlocks.m_length; ++it) {
            (*it)->m_cacheId = -1;
            TUnk_MemBlock* block = *it;
            if (block->m_refCount == 0) {
                destroyBlock(block);
                m_ioThread->fn_7100B6BC80();
            }
        }
        m_taggedBlocks.m_length = 0;
    }
    m_freeBlocks.term();
    m_taggedBlocks.term();
    m_heap.term();
    m_ioThread = nullptr;
}

// noinline: the original calls it from the streams above (destroyView); the I/O memory is likely its own TU from
// fn_7100B69AF0 on (its members continue in unit_7100B6A800), where the streams cannot inline it
__attribute__((noinline)) AkUInt32 TUnk_E617B8::fn_7100B6A1B0(TUnk_MemBlock* block) {
    AkUInt16 refCount = --block->m_refCount;
    if (refCount == 0) {
        if (block->m_cacheId != -1) {
            m_cachedSize += block->m_availableSize;
            block->m_transfer = nullptr;
            m_freeBlocks.addLast(block);
        } else {
            destroyBlock(block);
        }
        m_ioThread->fn_7100B6BC80();
    }
    return refCount;
}

