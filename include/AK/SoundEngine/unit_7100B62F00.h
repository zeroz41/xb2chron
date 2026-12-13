#ifndef AK_SOUNDENGINE_UNIT_7100B62F00_H
#define AK_SOUNDENGINE_UNIT_7100B62F00_H

#include "AK/SoundEngine/unit_7100B66060.h"

// Wwise 2024.1 default stream manager: the streams of a device that queues its low-level transfers (split unit
// unit_7100B62F00; no symbols, no RTTI). One layer over each stream base adds the transfer lists, once over the
// standard stream (table lbl_7100E61000) and once over the automatic one (lbl_7100E61160), with the same code at other
// offsets: written as one template (inferred the SDK's sample CAkDeviceDeferredLinedUp streams). The names are not the
// original's.

// A queued low-level transfer: 0x28 bytes from pool 7 (made by fn_7100B64640); +0 links it, bits 0-2 of +0x14 hold its
// state (0 pending, 2 cancelled). Only declared here.
class TUnk_DeferredTransfer;

// The transfers a stream has asked for, in order: the last one first in memory, then the first (the SDK's list with a
// last-item policy keeps that member first). Emptied, not freed, on destruction.
struct TUnk_TransferList {
    TUnk_DeferredTransfer* m_last = nullptr;
    TUnk_DeferredTransfer* m_first = nullptr;

    ~TUnk_TransferList() {
        m_last = nullptr;
        m_first = nullptr;
    }
};

// The cancelled transfers still owned by the I/O thread (a list without a last item).
struct TUnk_TransferStack {
    TUnk_DeferredTransfer* m_first = nullptr;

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
    void fn_7100B64700() override;

    TUnk_TransferList m_pending;     // std +0xE8
    TUnk_TransferStack m_cancelled;  // std +0xF8
};

// The queuing device's standard stream (vtable lbl_7100E60CD0, second base at +0x88; 0x100 bytes).
class TUnk_E60CD0 : public TUnk_DeferredStm<TUnk_E613F8> {
public:
    TUnk_E60CD0();
    virtual ~TUnk_E60CD0();

    // slot 4 (fn_7100B636E0): not written yet
    void fn_7100B636E0() override;
    // the stream's pending status while a transfer is queued, else the base's (inferred GetStatus)
    TUnk_StmStatus fn_7100B67370() override;
    // The interface's slots 2 and 11 (fn_7100B63610 through the thunk fn_7100B636D0, and fn_7100B63440 through
    // fn_7100B634D0): not written yet. TUnk_E614D0 names slot 2 fn_7100B63440 and slot 11 fn_7100B63610, the reverse
    // of lbl_7100E60CD0's sub-table (+0xF8: fn_7100B636D0 -> fn_7100B63610; +0x150: fn_7100B634D0 = fn_7100B63440's
    // body at -0x88): the two names want swapping there before these are defined.
    void fn_7100B63440() override;
    void fn_7100B63610() override;
};

// One low-level transfer the queuing device hands its hook (0x50 bytes; the device makes settings.m_maxConcurrentIO
// of them in one block; fn_7100B62F00 fills the hook's transfer info at +0x8..+0x30 with the callback fn_7100B6B5D0;
// inferred the SDK's CAkLowLevelTransferDeferred). Only what the device's own code sets is laid out; the names are
// not the original's.
struct TUnk_LowLevelTransfer {
    TUnk_LowLevelTransfer* m_next = nullptr;
    AkUInt8 pad_8[0x30];
    // the streams' transfer records that wait on this one, linked through their +0x18 (fn_7100B62F00)
    TUnk_DeferredTransfer* m_waiting = nullptr;
    AkUInt8 pad_40[0x10];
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

    // fn_7100B62BE0 (slot 2): not written yet
    void fn_7100B62BE0() override;
    // fn_7100B62B00: the base's Init, then the pool of settings.m_maxConcurrentIO transfers (AK_InvalidParameter for
    // none, AK_Fail when the pool cannot be allocated)
    AKRESULT fn_7100B65070(const TUnk_DeviceSettings& settings, AkDeviceID deviceId, bool startIoThread) override;
    // a new transfer record (pool 7, 0x28 bytes): not written yet
    TUnk_DeferredTransfer* fn_7100B64640() override;

    TUnk_LowLevelTransferList m_freeTransfers;     // +0x630
    TUnk_LowLevelTransfer* m_transferPool = nullptr;  // +0x648
};

#endif
