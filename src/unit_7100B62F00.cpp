#include "AK/SoundEngine/unit_7100B62F00.h"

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

TUnk_DeferredTransfer* TUnk_E60C78::fn_7100B64640() {
    return AkNew(7, TUnk_DeferredTransfer);
}
