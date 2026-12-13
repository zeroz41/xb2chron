#include "AK/SoundEngine/unit_7100B62F00.h"
#include "AK/SoundEngine/unit_7100B60DF0.h"

TUnk_DeferredTransfer* TUnk_E60C78::fn_7100B62F00(TUnk_E60CD0* stream, TUnk_MemBlock* block, AkUInt32 offset,
                                                 AkUInt64 position, AkUInt32 bufferSize, AkUInt32 requestedSize,
                                                 TUnk_LowLevelTransfer*& lowLevelTransfer) {
    lowLevelTransfer = nullptr;
    AkAutoLock<CAkLock> lock(m_lockScheduling);
    TUnk_DeferredTransfer* transfer = fn_7100B64640();
    if (transfer) {
        TUnk_MemBlock* memBlock;
        if (block->m_transfer) {
            m_ioMemory.fn_7100B6ADC0(block, memBlock);
            if (!memBlock) {
                destroyView(transfer);
                return nullptr;
            }
        } else {
            memBlock = block;
        }
        void* buffer = static_cast<AkUInt8*>(memBlock->m_data) + offset;
        TUnk_LowLevelTransfer* free = m_freeTransfers.m_first;
        m_freeTransfers.removeFirst();
        AkUInt64 fileOffset = 0;
        if (stream->m_fileDesc)
            fileOffset = stream->m_fileDesc->m_startBlock * stream->m_blockSize;
        free->m_info.m_filePosition = fileOffset + position;
        free->m_info.m_bufferSize = bufferSize;
        free->m_info.m_requestedSize = requestedSize;
        free->m_info.m_buffer = buffer;
        free->m_info.m_callback = TUnk_LowLevelTransfer::fn_7100B6B5D0;
        free->m_info.m_cookie = free;
        free->m_info.m_userData = nullptr;
        free->m_owner = stream;
        free->m_wasSent = false;
        lowLevelTransfer = free;
        memBlock->m_transfer = free;
        transfer->m_block = memBlock;
        transfer->m_offset = offset;
        transfer->m_status = 0;
        lowLevelTransfer->addWaiting(transfer);
        stream->m_pending.addLast(transfer);
        transfer->m_owner = stream;
    }
    return transfer;
}

void TUnk_E60CD0::fn_7100B63440() {
    AkAutoLock<CAkLock> lock(m_lockStatus);
    if (m_fileDesc) {
        fn_7100B66DD0(TUnk_StmStatusCancelled, AK_Success);
        cancelQueuedTransfers();
    }
}

void TUnk_E60CD0::fn_7100B63610() {
    m_lockStatus.Lock();
    if (m_device) {
        cancelQueuedTransfers();
        m_isWaitingForIO = false;
        m_isToBeScheduled = true;
        fn_7100B66DD0(TUnk_StmStatusCancelled, AK_Success);
        m_lockStatus.Unlock();
    } else {
        m_isWaitingForIO = false;
        m_isToBeScheduled = true;
        m_lockStatus.Unlock();
        AkDelete(7, this);
    }
}

void TUnk_E60CD0::fn_7100B63880(TUnk_TransferList& transfers) {
    TUnk_DeferredTransfer* transfer = transfers.m_first;
    while (transfer) {
        TUnk_DeferredTransfer* next = transfer->next();
        transfers.erase(transfer, nullptr);
        if (transfer->m_status != 0) {
            fn_7100B67530(transfer, false);
            m_device->fn_7100B6BCF0();
        } else {
            transfer->m_status = 2;
            m_cancelled.addFirst(transfer);
        }
        transfer = next;
    }
    transfer = m_pending.m_first;
    if (transfer && transfer->m_status != 0) {
        do {
            if (transfer->m_status == 2)
                m_cancelled.remove(transfer);
            else
                m_pending.removeFirst();
            fn_7100B67530(transfer, true);
            m_device->fn_7100B6BCF0();
            transfer = m_pending.m_first;
        } while (transfer && transfer->m_status != 0);
    }
    TUnk_DeferredTransfer* cancelled = m_cancelled.m_first;
    while (cancelled) {
        TUnk_DeferredTransfer* next = cancelled->next();
        cancelled->fn_7100B6B540();
        cancelled = next;
    }
}

TUnk_E60CD0::TUnk_E60CD0() {}

TUnk_E60CD0::~TUnk_E60CD0() {}

TUnk_E60E40::TUnk_E60E40() {}

TUnk_E60E40::~TUnk_E60E40() {}

TUnk_StmStatus TUnk_E60CD0::fn_7100B67370() {
    AkAutoLock<CAkLock> lock(m_lockStatus);
    return m_pending.m_first != nullptr ? TUnk_StmStatusPending : m_status;
}

AkUInt64 TUnk_E60E40::fn_7100B63CF0() {
    if (m_pending.m_last)
        return m_pending.m_last->endPosition();
    if (m_buffers.m_count > m_grantedCount)
        return m_buffers.m_last->endPosition();
    return m_nextReadPosition;
}

void TUnk_E60E40::fn_7100B63D40() {
    fn_7100B63D60(m_pending);
}

void TUnk_E60E40::fn_7100B63D60(TUnk_TransferList& transfers) {
    TUnk_DeferredTransfer* transfer = transfers.m_first;
    while (transfer) {
        TUnk_DeferredTransfer* next = transfer->next();
        transfers.erase(transfer, nullptr);
        if (transfer->m_status != 0) {
            fn_7100B69620(transfer, false);
            m_device->fn_7100B6BCF0();
        } else {
            transfer->m_status = 2;
            m_virtualBufferingSize -= bufferingSizeOf(transfer);
            // the cancelled view holds no data any more
            transfer->m_offset = transfer->m_block->m_availableSize;
            m_cancelled.addFirst(transfer);
        }
        transfer = next;
    }
    transfer = m_pending.m_first;
    if (transfer && transfer->m_status != 0) {
        do {
            if (transfer->m_status == 2)
                m_cancelled.remove(transfer);
            else
                m_pending.removeFirst();
            fn_7100B69620(transfer, true);
            m_device->fn_7100B6BCF0();
            transfer = m_pending.m_first;
        } while (transfer && transfer->m_status != 0);
    }
    TUnk_DeferredTransfer* cancelled = m_cancelled.m_first;
    while (cancelled) {
        TUnk_DeferredTransfer* next = cancelled->next();
        cancelled->fn_7100B6B540();
        cancelled = next;
    }
}

void TUnk_E60E40::fn_7100B63F20(AkUInt64 position) {
    TUnk_TransferList toCancel;
    TUnk_DeferredTransfer* previous = nullptr;
    TUnk_DeferredTransfer* transfer = m_pending.m_first;
    for (TUnk_DeferredTransfer* next; transfer; transfer = next) {
        if (transfer->startPosition() == position) {
            position = transfer->endPosition();
            if (m_loopEnd && position >= m_loopEnd)
                position = m_loopStart;
            previous = transfer;
            next = transfer->next();
        } else {
            next = transfer->next();
            m_pending.erase(transfer, previous);
            toCancel.addFirst(transfer);
        }
    }
    fn_7100B63D60(toCancel);
}

void TUnk_E60E40::fn_7100B645A0(AkUInt64 loopEnd) {
    m_loopEnd = loopEnd;
    AkUInt32 size = 0;
    TUnk_StmMemView* view = m_buffers.m_first;
    AkUInt32 granted = m_grantedCount;
    while (view && granted > 0) {
        view = view->m_next;
        granted--;
    }
    for (; view; view = view->m_next)
        size += bufferingSizeOf(view);
    for (TUnk_StmMemView* pending = m_pending.m_first; pending; pending = pending->m_next)
        size += bufferingSizeOf(pending);
    m_virtualBufferingSize = size;
}

TUnk_DeferredTransfer* TUnk_E60C78::fn_7100B64640() {
    return AkNew(7, TUnk_DeferredTransfer);
}

TUnk_DeferredOpenData::TUnk_DeferredOpenData() {}

TUnk_DeferredOpenData::~TUnk_DeferredOpenData() {
    if (m_fileName)
        fn_710096C3B0(7, const_cast<char*>(m_fileName));
}

AKRESULT TUnk_DeferredOpenData::fn_7100B64E90(const TUnk_FileOpenData& openData) {
    m_openMode = openData.m_openMode;
    m_deviceId = AK_INVALID_DEVICE_ID;
    m_flags = &m_flagsCopy;
    if (openData.m_flags)
        m_flagsCopy = *openData.m_flags;
    m_fileId = openData.m_fileId;
    m_fileName = nullptr;
    m_languageSpecific = m_flagsCopy.m_languageSpecific;
    if (openData.m_fileName) {
        m_byName = true;
        size_t size = strlen(openData.m_fileName) + 1;
        char* fileName = static_cast<char*>(fn_710096C370(7, size));
        m_fileName = fileName;
        if (!fileName)
            return AK_InsufficientMemory;
        AKPLATFORM::SafeStrCpy(fileName, openData.m_fileName, size);
    }
    return AK_Success;
}

TUnk_E61320::TUnk_E61320(TUnk_E1FBC8* lowLevelHook) : m_lowLevelHook(lowLevelHook) {}

TUnk_E61320::~TUnk_E61320() {}

AKRESULT TUnk_E61320::fn_7100B65070(const TUnk_DeviceSettings& settings, AkDeviceID deviceId, bool startIoThread) {
    if (settings.m_granularity == 0)
        return AK_InvalidParameter;
    if (settings.m_ioMemorySize != 0 && !(settings.m_targetAutoStmBufferLength >= 0))
        return AK_InvalidParameter;
    if (settings.m_maxConcurrentIO < 1 || settings.m_maxConcurrentIO > 1024)
        return AK_InvalidParameter;
    m_granularity = settings.m_granularity;
    m_targetBufferLength = settings.m_targetAutoStmBufferLength;
    m_uMaxConcurrentIO = settings.m_maxConcurrentIO;
    m_deviceId = deviceId;
    m_maxCachePinnedBytes = settings.m_maxCachePinnedBytes;
    AKRESULT result = m_ioMemory.fn_7100B69CC0(settings, this);
    if (result != AK_Success)
        return result;
    return fn_7100B6B8E0(settings.m_threadProperties, startIoThread);
}

inline bool TUnk_E61320::clearTaskList(TUnk_StmTaskList& tasks) {
    TUnk_E61378* prev = nullptr;
    TUnk_E61378* task = tasks.m_first;
    while (task) {
        if (task->m_isToBeScheduled == true) {
            if (task->fn_7100B66500()) {
                TUnk_E61378* next = task->m_nextTask;
                if (tasks.m_first == task)
                    tasks.m_first = next;
                else
                    prev->m_nextTask = next;
                AkDelete(7, task);
                task = next;
            } else {
                prev = task;
                task = task->m_nextTask;
            }
        } else {
            task->fn_7100B67770();
            prev = task;
            task = task->m_nextTask;
        }
    }
    if (tasks.m_first)
        return false;
    tasks.term();
    return true;
}

void TUnk_E61320::fn_7100B65140() {
    m_lockTaskLists.Lock();
    m_uMaxConcurrentIO = 0;
    bool tasksCleared = clearTaskList(m_stdTasks);
    tasksCleared &= clearTaskList(m_autoTasks);
    m_lockTaskLists.Unlock();
    bool cleared = fn_7100B653E0();
    fn_7100B6BAD0();
    if (!tasksCleared || !cleared) {
        TUnk_E61378* task = m_stdTasks.m_first;
        while (task) {
            TUnk_E61378* next = task->m_nextTask;
            m_stdTasks.erase(task, nullptr);
            AkDelete(7, task);
            task = next;
        }
        task = m_autoTasks.m_first;
        while (task) {
            TUnk_E61378* next = task->m_nextTask;
            m_autoTasks.erase(task, nullptr);
            AkDelete(7, task);
            task = next;
        }
    }
    m_ioMemory.fn_7100B6A0A0();
    AkDelete(7, this);
}

bool TUnk_E61320::fn_7100B653E0() {
    AkInt64 start = nn::os::GetSystemTick().GetInt64Value();
    for (;;) {
        m_lockTaskLists.Lock();
        bool empty = clearTaskList(m_stdTasks);
        empty &= clearTaskList(m_autoTasks);
        m_lockTaskLists.Unlock();
        AkInt64 now = nn::os::GetSystemTick().GetInt64Value();
        if (empty)
            return empty;
        nn::os::SleepThread(nn::TimeSpan::FromMilliSeconds(1));
        if ((AkReal32)(now - start) / g_fFreqRatio >= 2000.f)
            return empty;
    }
}

void TUnk_E61320::fn_7100B65620(TUnk_StmTaskList& tasks) {
    TUnk_E61378* prev = nullptr;
    TUnk_E61378* task = tasks.m_first;
    while (task) {
        if (task->m_isToBeScheduled == true && task->fn_7100B66500()) {
            TUnk_E61378* next = task->m_nextTask;
            if (tasks.m_first == task)
                tasks.m_first = next;
            else
                prev->m_nextTask = next;
            AkDelete(7, task);
            task = next;
        } else {
            prev = task;
            task = task->m_nextTask;
        }
    }
}

void TUnk_E61320::fn_7100B656D0() {
    m_time = nn::os::GetSystemTick().GetInt64Value();
}

void TUnk_E61320::fn_7100B65700(TUnk_E61378* task) {
    AkAutoLock<CAkLock> lock(m_lockTaskLists);
    if (task->m_streamType == 2)
        m_autoTasks.addFirst(task);
    else
        m_stdTasks.addFirst(task);
    task->m_device = this;
    if (task->m_streamType == 0)
        fn_7100B6BB30();
    else
        fn_7100B6BBD0();
}

void TUnk_E61320::fn_7100B657E0(TUnk_E61558* stream, AkInt8 priority) {
    if (stream->m_priority == priority)
        return;
    if (priority >= 0 && priority <= 100)
        stream->m_priority = priority;
    AkAutoLock<CAkLock> lock(m_lockTaskLists);
    for (TUnk_E61378* task = m_autoTasks.m_first; task; task = task->m_nextTask)
        task->fn_7100B649C0();
}

TUnk_E61378* TUnk_E61320::fn_7100B65860() {
    AkUInt32 pinnedBytes = 0;
    bool tasksDestroyed = false;
    TUnk_E61378* prev = nullptr;
    TUnk_E61378* task = m_autoTasks.m_first;
    while (task) {
        if (task->m_isToBeScheduled == true && task->fn_7100B66500()) {
            TUnk_E61378* next = task->m_nextTask;
            if (m_autoTasks.m_first == task)
                m_autoTasks.m_first = next;
            else
                prev->m_nextTask = next;
            AkDelete(7, task);
            tasksDestroyed = true;
            task = next;
        } else {
            pinnedBytes += task->fn_7100B649B0();
            prev = task;
            task = task->m_nextTask;
        }
    }

    TUnk_E61378* best = nullptr;
    for (task = m_autoTasks.m_first; task; task = task->m_nextTask) {
        if (tasksDestroyed)
            task->fn_7100B649C0();
        if (task->m_isCounted == true && (!best || task->m_priority > best->m_priority))
            best = task;
    }

    if (best) {
        AkUInt32 neededBytes = best->fn_7100B649A0() - best->fn_7100B649B0();
        if (neededBytes + pinnedBytes > m_maxCachePinnedBytes) {
            do {
                TUnk_E61378* victim = nullptr;
                for (task = m_autoTasks.m_first; task; task = task->m_nextTask) {
                    if (task->fn_7100B649B0() != 0 && task->m_priority < best->m_priority &&
                        (!victim || task->m_priority < victim->m_priority))
                        victim = task;
                }
                if (!victim)
                    break;
                pinnedBytes -= victim->fn_7100B649D0(neededBytes);
            } while (pinnedBytes + neededBytes > m_maxCachePinnedBytes);
            if (pinnedBytes + neededBytes > m_maxCachePinnedBytes) {
                best->fn_7100B649D0(0);
                best = nullptr;
            }
        }
    }
    m_currentCachePinnedBytes = pinnedBytes;
    return best;
}

TUnk_E61378* TUnk_E61320::fn_7100B65DA0(AkReal32& deadline) {
    TUnk_E61378* task = m_stdTasks.m_first;
    TUnk_E61378* prev = nullptr;
    while (task) {
        if (task->m_isToBeScheduled == true) {
            if (task->fn_7100B66500()) {
                TUnk_E61378* next = task->m_nextTask;
                if (m_stdTasks.m_first == task)
                    m_stdTasks.m_first = next;
                else
                    prev->m_nextTask = next;
                AkDelete(7, task);
                task = next;
            } else {
                prev = task;
                task = task->m_nextTask;
            }
        } else if (task->m_streamType == 0 && task->requiresScheduling()) {
            break;
        } else {
            prev = task;
            task = task->m_nextTask;
        }
    }
    if (!task)
        return nullptr;

    TUnk_E61378* best = task;
    AkReal32 bestDeadline = best->fn_7100B674C0();
    prev = best;
    task = best->m_nextTask;
    while (task) {
        if (task->m_isToBeScheduled == true) {
            if (task->fn_7100B66500()) {
                TUnk_E61378* next = task->m_nextTask;
                if (m_stdTasks.m_first == task)
                    m_stdTasks.m_first = next;
                else
                    prev->m_nextTask = next;
                AkDelete(7, task);
                task = next;
            } else {
                prev = task;
                task = task->m_nextTask;
            }
        } else {
            if (task->m_streamType == 0 && task->requiresScheduling()) {
                AkReal32 taskDeadline = task->fn_7100B674C0();
                if (taskDeadline == 0
                        ? task->m_priority > best->m_priority || bestDeadline > 0 ||
                              (task->m_priority == best->m_priority &&
                               (AkReal32)(m_time - task->m_transferStartTick) / g_fFreqRatio >
                                   (AkReal32)(m_time - best->m_transferStartTick) / g_fFreqRatio)
                        : !(taskDeadline >= bestDeadline)) {
                    best = task;
                    bestDeadline = taskDeadline;
                }
            }
            prev = task;
            task = task->m_nextTask;
        }
    }
    deadline = bestDeadline;
    return best;
}

bool TUnk_E61320::fn_7100B65FE0(TUnk_E61378* task) {
    AkAutoLock<CAkLock> lock(m_lockScheduling);
    TUnk_FileDesc* fileDesc;
    TUnk_LowLevelTransfer* lowLevelTransfer;
    bool existing;
    TUnk_DeferredTransfer* transfer = task->fn_7100B636E0(fileDesc, lowLevelTransfer, existing, true);
    return task->fn_7100B64700(transfer, AK_Success, false);
}
