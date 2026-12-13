// Wwise default stream manager: the stream tasks (inferred AkDeviceBase.cpp's CAkStmTask, CAkStdStmBase).
#include "AK/SoundEngine/unit_7100B66060.h"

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

bool TUnk_E61378::fn_7100B66500() {
    return m_destroyState != 1;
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

void TUnk_E613F8::fn_7100B66D00(void* transfer, AKRESULT result) {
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
