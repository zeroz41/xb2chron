#ifndef AK_SOUNDENGINE_UNIT_7100B62F00_H
#define AK_SOUNDENGINE_UNIT_7100B62F00_H

#include "AK/SoundEngine/unit_7100B66060.h"

// Wwise 2024.1 default stream manager: the streams of a device that queues its low-level transfers (split unit
// unit_7100B62F00; no symbols, no RTTI). One layer over each stream base adds the transfer lists, once over the
// standard stream (table lbl_7100E61000) and once over the automatic one (lbl_7100E61160), with the same code at other
// offsets: written as one template (inferred the SDK's sample CAkDeviceDeferredLinedUp streams). The names are not the
// original's.

// A stream's queued transfer: a view of the memory block a low-level transfer fills (0x28 bytes from pool 7, made by
// fn_7100B64640; m_status 0 while pending, 2 cancelled), the next view waiting on the same low-level transfer, the
// stream that asked for it (inferred the SDK's deferred memory view). The names are not the original's.
class TUnk_DeferredTransfer : public TUnk_StmMemView {
public:
    TUnk_DeferredTransfer* m_nextWaiting = nullptr;  // +0x18
    TUnk_E61378* m_owner = nullptr;                  // +0x20

    // the next view in its list: every view in a transfer list is a transfer
    TUnk_DeferredTransfer* next() const { return static_cast<TUnk_DeferredTransfer*>(m_next); }

    // a cancelled transfer's release: under the device's m_lockScheduling, the I/O memory takes its block back once
    // no other stream's transfer waits on the low-level one (fn_7100B6B540, unit_7100B6A800; role inferred)
    void fn_7100B6B540();
};

// The transfers a stream has asked for, in order: the last one first in memory, then the first (the SDK's list with a
// last-item policy keeps that member first). Emptied, not freed, on destruction.
struct TUnk_TransferList {
    TUnk_DeferredTransfer* m_last = nullptr;
    TUnk_DeferredTransfer* m_first = nullptr;

    void addLast(TUnk_DeferredTransfer* item) {
        item->m_next = nullptr;
        if (m_first == nullptr)
            m_first = item;
        else
            m_last->m_next = item;
        m_last = item;
    }
    // pushes an item in front (fn_7100B63F20's list of transfers to cancel)
    void addFirst(TUnk_DeferredTransfer* item) {
        if (m_first == nullptr) {
            m_last = item;
            m_first = item;
            item->m_next = nullptr;
        } else {
            item->m_next = m_first;
            m_first = item;
        }
    }
    void removeFirst() {
        if (TUnk_DeferredTransfer* first = m_first) {
            TUnk_DeferredTransfer* next = first->next();
            if (!next)
                m_last = nullptr;
            m_first = next;
            first->m_next = nullptr;
        }
    }
    // takes an item out, given the one before it (null for the first) (inferred the SDK list's Erase(IteratorEx))
    void erase(TUnk_DeferredTransfer* item, TUnk_DeferredTransfer* previous);

    ~TUnk_TransferList() {
        m_last = nullptr;
        m_first = nullptr;
    }
};

inline void TUnk_TransferList::erase(TUnk_DeferredTransfer* item, TUnk_DeferredTransfer* previous) {
    TUnk_DeferredTransfer* next = static_cast<TUnk_DeferredTransfer*>(item->m_next);
    if (item == m_first)
        m_first = next;
    else
        previous->m_next = next;
    if (item == m_last)
        m_last = previous;
}

// The cancelled transfers still owned by the I/O thread (a list without a last item).
struct TUnk_TransferStack {
    TUnk_DeferredTransfer* m_first = nullptr;

    void addFirst(TUnk_DeferredTransfer* item) {
        if (m_first == nullptr) {
            m_first = item;
            item->m_next = nullptr;
        } else {
            item->m_next = m_first;
            m_first = item;
        }
    }
    // takes an item out wherever it is (inferred the SDK list's Remove)
    void remove(TUnk_DeferredTransfer* item) {
        TUnk_DeferredTransfer* previous = nullptr;
        for (TUnk_DeferredTransfer* it = m_first; it; previous = it, it = it->next()) {
            if (it == item) {
                if (it == m_first)
                    m_first = it->next();
                else
                    previous->m_next = it->m_next;
                return;
            }
        }
    }

    ~TUnk_TransferStack() { m_first = nullptr; }
};

// A stream of the queuing device over the stream base TBase (TUnk_E613F8 or the automatic stream base): the base's
// fields, then its transfers. Abstract (slot 4 is each concrete stream's).
template <class TBase>
class TUnk_DeferredStm : public TBase {
public:
    TUnk_DeferredStm() {}
    virtual ~TUnk_DeferredStm() {}

    // the base's answer, and no cancelled transfer left (std fn_7100B64690, automatic fn_7100B64A10)
    bool fn_7100B66500() override {
        if (!TBase::fn_7100B66500()) {
            return false;
        }
        AkAutoLock<CAkLock> lock(this->m_lockStatus);
        return m_cancelled.m_first == nullptr;
    }
    // slot 6 (std fn_7100B64700, automatic fn_7100B64A80): not written yet
    bool fn_7100B64700(TUnk_DeferredTransfer* transfer, AKRESULT result, bool requiredLowLevelTransfer) override;

    TUnk_TransferList m_pending;     // std +0xE8
    TUnk_TransferStack m_cancelled;  // std +0xF8
};

// The queuing device's standard stream (vtable lbl_7100E60CD0, second base at +0x88; 0x100 bytes).
class TUnk_E60CD0 : public TUnk_DeferredStm<TUnk_E613F8> {
public:
    TUnk_E60CD0();
    virtual ~TUnk_E60CD0();

    // slot 4 (fn_7100B636E0): not written yet
    TUnk_DeferredTransfer* fn_7100B636E0(TUnk_FileDesc*& fileDesc, TUnk_LowLevelTransfer*& lowLevelTransfer,
                                         bool& existing, bool cacheOnly) override;
    // the stream's pending status while a transfer is queued, else the base's (inferred GetStatus)
    TUnk_StmStatus fn_7100B67370() override;
    // The interface's slots 2 and 11 (fn_7100B63610 through the thunk fn_7100B636D0, and fn_7100B63440 through
    // fn_7100B634D0): not written yet. TUnk_E614D0 names slot 2 fn_7100B63440 and slot 11 fn_7100B63610, the reverse
    // of lbl_7100E60CD0's sub-table (+0xF8: fn_7100B636D0 -> fn_7100B63610; +0x150: fn_7100B634D0 = fn_7100B63440's
    // body at -0x88): the two names want swapping there before these are defined.
    // slot 11 of the interface: under m_lockStatus, a stream with a file gets status 3 (cancelled), then its queued
    // transfers are cancelled (fn_7100B63880) (inferred Cancel)
    void fn_7100B63440() override;
    // slot 2 of the interface: a stream on a device cancels its queued transfers, is marked to be destroyed and gets
    // status 3 (the I/O thread frees it later); one without a device frees itself (pool 7) (inferred Destroy)
    void fn_7100B63610() override;

    // cancels a list of queued transfers: a pending one moves to m_cancelled (its low-level transfer still runs),
    // the others end at once (fn_7100B67530), each one uncounted in the device; then frees the cancelled ones whose
    // transfer is done (fn_7100B6B540) (0x178 bytes; not written yet; inferred the SDK's CancelTransfers)
    void fn_7100B63880(TUnk_TransferList& transfers);

    // with transfers queued or cancelled: the calling thread waits for them (fn_7100B6B7B0), the queued ones are
    // cancelled, and the wait is dropped when none is left cancelled (Cancel's and Destroy's shared part)
    void cancelQueuedTransfers() {
        if (m_pending.m_first || m_cancelled.m_first) {
            fn_7100B6B7B0();
            fn_7100B63880(m_pending);
            if (!m_cancelled.m_first)
                m_pIOThread = nullptr;
        }
    }
};

// The queuing device's automatic stream (vtable lbl_7100E60E40, second base at +0x88; 0x110 bytes; constructor
// fn_7100B63A00; its template layer's table is lbl_7100E61160). The names are not the original's.
class TUnk_E60E40 : public TUnk_DeferredStm<TUnk_E61558> {
public:
    TUnk_E60E40();
    virtual ~TUnk_E60E40();

    // slot 4 (fn_7100B63B00): not written yet
    TUnk_DeferredTransfer* fn_7100B636E0(TUnk_FileDesc*& fileDesc, TUnk_LowLevelTransfer*& lowLevelTransfer,
                                         bool& existing, bool cacheOnly) override;
    // slot 13 (fn_7100B64340): not written yet
    AkUInt32 fn_7100B649E0(AkUInt32 size) override;
    // slot 29: where the next transfer reads from: the end of the last queued transfer, else of the last buffer not
    // yet granted, else m_nextReadPosition
    AkUInt64 fn_7100B63CF0() override;
    // slot 30: cancels the queued transfers (fn_7100B63D60 over m_pending)
    void fn_7100B63D40() override;
    // slots 31-33: not written yet
    void fn_7100B63F20(AkUInt64 position) override;
    void fn_7100B64000(AkUInt32 minBufferSize) override;
    void fn_7100B645A0(AkUInt64 loopEnd) override;

    // cancels the transfers of a list (0x1C0 bytes; not written yet)
    void fn_7100B63D60(TUnk_TransferList& transfers);
};

// One low-level transfer the queuing device hands its hook (0x50 bytes; the device makes settings.m_maxConcurrentIO
// of them in one block; fn_7100B62F00 fills the hook's transfer info at +0x8..+0x30 with the callback fn_7100B6B5D0;
// inferred the SDK's CAkLowLevelTransferDeferred). Only what the device's own code sets is laid out; the names are
// not the original's.
struct TUnk_LowLevelTransfer {
    // the hook's completion callback: hands the result to the transfer in the info's cookie (fn_7100B6B5E0)
    static void fn_7100B6B5D0(TUnk_IOTransferInfo* transferInfo, AKRESULT result);
    // ends the transfer with the hook's result under the device's m_lockScheduling: the transfer goes back to the
    // device's free list, then each waiting stream's transfer is told (slot 6 of its stream; 0x154 bytes, not
    // written; inferred Update)
    void fn_7100B6B5E0(AKRESULT result);

    // queues a stream's transfer on this one, first
    void addWaiting(TUnk_DeferredTransfer* transfer) {
        if (m_waiting == nullptr) {
            m_waiting = transfer;
            transfer->m_nextWaiting = nullptr;
        } else {
            transfer->m_nextWaiting = m_waiting;
            m_waiting = transfer;
        }
    }

    TUnk_LowLevelTransfer* m_next = nullptr;
    TUnk_IOTransferInfo m_info;  // +0x8: what the hook's batch read or write gets
    // the streams' transfers that wait on this one, linked through their m_nextWaiting (fn_7100B62F00)
    TUnk_DeferredTransfer* m_waiting = nullptr;
    TUnk_E61378* m_owner;  // +0x40: the stream it was made for
    // +0x48: handed to the hook already (fn_7100B62F00 clears it, fn_7100B62BE0 sets it when it batches the
    // transfer; inferred bWasSentToLL)
    AkUInt8 m_wasSent : 1;
};

// The device's free low-level transfers: count, last, first (inferred AkListBare with count and last policies; the
// policies' members come first). The names are not the original's.
struct TUnk_LowLevelTransferList {
    AkUInt32 m_count = 0;
    TUnk_LowLevelTransfer* m_last = nullptr;
    TUnk_LowLevelTransfer* m_first = nullptr;

    ~TUnk_LowLevelTransferList() { removeAll(); }

    void addFirst(TUnk_LowLevelTransfer* item) {
        if (m_first == nullptr) {
            m_first = item;
            m_last = item;
            item->m_next = nullptr;
        } else {
            item->m_next = m_first;
            m_first = item;
        }
        m_count++;
    }
    void removeFirst() {
        if (TUnk_LowLevelTransfer* first = m_first) {
            TUnk_LowLevelTransfer* next = first->m_next;
            if (!next)
                m_last = nullptr;
            m_first = next;
            first->m_next = nullptr;
            m_count--;
        }
    }
    void removeAll() {
        m_count = 0;
        m_last = nullptr;
        m_first = nullptr;
    }
};

// The device AK::StreamMgr::CreateDevice makes (vtable lbl_7100E60C78; 0x650 bytes, pool 7; constructor
// fn_7100B62A20 over TUnk_E61320's fn_7100B64F90): it queues its low-level transfers, a pool of them made by Init
// (inferred CAkDeviceDeferredLinedUp). The names are not the original's.
class TUnk_E60C78 : public TUnk_E61320 {
public:
    TUnk_E60C78(TUnk_E1FBC8* lowLevelHook);
    // frees the transfer pool
    virtual ~TUnk_E60C78();

    // fn_7100B62BE0 (slot 2): takes tasks while the device has I/O to spare and hands their opens, reads and
    // writes to the hook in three batches (inferred PerformIO)
    void fn_7100B62BE0() override;
    // fn_7100B62B00: the base's Init, then the pool of settings.m_maxConcurrentIO transfers (AK_InvalidParameter for
    // none, AK_Fail when the pool cannot be allocated)
    AKRESULT fn_7100B65070(const TUnk_DeviceSettings& settings, AkDeviceID deviceId, bool startIoThread) override;
    // a new transfer record (pool 7, 0x28 bytes; inferred CreateMemViewStd/Auto's allocation)
    TUnk_DeferredTransfer* fn_7100B64640() override;

    // a standard stream's next transfer into its block at offset: a transfer record over the block (or over a clone
    // while the block's own transfer still runs), the device's next free low-level transfer filled for it (out),
    // queued on the stream; null when out of memory (inferred PrepareTransfer for standard streams)
    TUnk_DeferredTransfer* fn_7100B62F00(TUnk_E60CD0* stream, TUnk_MemBlock* block, AkUInt32 offset,
                                         AkUInt64 position, AkUInt32 bufferSize, AkUInt32 requestedSize,
                                         TUnk_LowLevelTransfer*& lowLevelTransfer);

    // an automatic stream's next transfer from a file position: a transfer record over a cached block or a new one
    // (with the device's next free low-level transfer, out), its size (in/out); existing when a block already holds
    // the data; null when there is no memory (0x284 bytes; not written yet; inferred PrepareTransfer for automatic
    // streams)
    TUnk_DeferredTransfer* fn_7100B630B0(TUnk_E60E40* stream, AkInt64 cacheId, AkUInt64 position, AkUInt32 bufferSize,
                                         AkUInt32 alignment, bool endOfFile, bool cacheOnly, AkUInt32& size,
                                         TUnk_LowLevelTransfer*& lowLevelTransfer, bool& existing);

    TUnk_LowLevelTransferList m_freeTransfers;     // +0x630
    TUnk_LowLevelTransfer* m_transferPool = nullptr;  // +0x648
};

#endif
