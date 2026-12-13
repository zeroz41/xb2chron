#ifndef AK_SOUNDENGINE_UNIT_7100B66060_H
#define AK_SOUNDENGINE_UNIT_7100B66060_H

#include "AK/SoundEngine/Common/IAkPlugin.h"
#include "AK/SoundEngine/unit_7100195770.h"
#include "AK/Tools/Common/AkLock.h"

// Wwise 2024.1 default stream manager, its streams (split unit unit_7100B66060; no symbols, no RTTI). The classes read
// like the SDK's sample stream manager (AkDeviceBase.h: CAkStmTask, CAkStdStmBase, CAkAutoStmBase); the interface
// slots of their second bases line up with the SDK's public AK::IAkStdStream (IAkStreamMgr.h): two destructors, then
// Destroy, GetInfo, GetFileDescriptor, SetStreamName, GetBlockSize, Read, Write, GetPosition, SetPosition, Cancel,
// GetData, GetStatus, WaitForPendingOperation. These are inferences from the code; the names below are placeholders.

typedef signed char AkInt8;
typedef long AkInt64;

// A stream's state (inferred AkStmStatus: idle, completed, pending, cancelled, error).
enum TUnk_StmStatus {
    TUnk_StmStatusIdle = 0,
    TUnk_StmStatusCompleted = 1,
    TUnk_StmStatusPending = 2,
    TUnk_StmStatusCancelled = 3,
    TUnk_StmStatusError = 4,
};

// Where a stream position counts from (inferred AkMoveMethod: begin, current, end).
enum TUnk_MoveMethod {
    TUnk_MoveBegin = 0,
    TUnk_MoveCurrent = 1,
    TUnk_MoveEnd = 2,
};

// What GetInfo fills (inferred AkStreamInfo; the names are not the original's).
struct TUnk_StreamInfo {
    AkDeviceID m_deviceId;
    const char* m_name;
    AkUInt64 m_size;
    bool m_isOpen;
    bool m_isLanguageSpecific;
};

class TUnk_E61378;

// A streaming device (base vtable lbl_7100E61320, set by its constructor fn_7100B64F90; 0x650 bytes as
// AK::StreamMgr::CreateDevice (fn_7100B60F40) allocates it; inferred CAkDeviceBase). Only what the streams read is
// laid out; the names are not the original's.
class TUnk_E61320 {
public:
    virtual ~TUnk_E61320();

    // counts a stream that waits to be scheduled (+0x210, under the lock at +0x1E8), signals the I/O thread
    void fn_7100B6BB30();
    // uncounts it again
    void fn_7100B6BB90();
    // uncounts a stream at +0x214 (an automatic stream's version of fn_7100B6BB90)
    void fn_7100B6BC40();
    // uncounts a pending deferred open (+0x21C)
    void fn_7100B6BCB0();
    // pushes a task on the list the I/O thread waits for (+0x240, under the lock at +0x220)
    void fn_7100B6BD80(TUnk_E61378* task);
    // signals the task's waiters (+0x240, under the lock at +0x220)
    void fn_7100B6BDD0(TUnk_E61378* task);

    AkUInt8 pad_8[0x268];
    AkInt64 m_time;  // the I/O thread's current tick (+0x270)
    AkUInt8 pad_278[0x398];
    TUnk_E1FBC8* m_lowLevelHook;  // the low-level IO hook that opened the device's files (+0x610)
    AkUInt32 m_granularity;       // the device's transfer size (+0x618)
    AkUInt8 pad_61C[4];
    AkDeviceID m_deviceId;  // +0x620
    AkUInt8 pad_624[0x2C];
};

// The stream tasks' root (vtable lbl_7100E617D8: its two destructors only; constructor fn_7100B6B740, destructor
// fn_7100B6B760, both in unit_7100B6A800's range). The name is not the original's.
class TUnk_E617D8 {
public:
    TUnk_E617D8();
    virtual ~TUnk_E617D8();

    // stores the system tick (nn::os::GetSystemTick) when the task's I/O starts
    void fn_7100B6B7B0();

    AkInt64 m_ioStartTick;  // the name is not the original's
};

// A deferred file open's state (0x78 bytes, pool 7; constructor fn_7100B64E10, destructor fn_7100B64E50: it frees
// the copied file name; inferred the SDK's deferred open data). The names are not the original's.
class TUnk_DeferredOpenData {
public:
    TUnk_DeferredOpenData();
    ~TUnk_DeferredOpenData();
};

// A stream task (vtable lbl_7100E61378; abstract; inferred CAkStmTask). The names are not the original's.
class TUnk_E61378 : public TUnk_E617D8 {
public:
    TUnk_E61378() {}
    virtual ~TUnk_E61378();

    // slot 2: whether the task may be destroyed: not while its deferred open runs (inferred CanBeDestroyed)
    virtual bool fn_7100B66500();
    // slot 3: fails the task (status error, result AK_Fail) (inferred Kill)
    virtual void fn_7100B67770() = 0;
    // slot 4 (overriders in the device units, e.g. fn_7100B636E0)
    virtual void fn_7100B636E0() = 0;
    // slot 5: a transfer's end (its result third) (inferred Update)
    virtual void fn_7100B66D00(void* transfer, AKRESULT result) = 0;
    // slot 6 (overriders in the device units, e.g. fn_7100B64700)
    virtual void fn_7100B64700() = 0;
    // slot 7: the deadline of the next transfer, in ms (inferred EffectiveDeadline)
    virtual AkReal32 fn_7100B674C0() = 0;
    // slots 8-13: defaults that do nothing (kept copies in unit_7100B62F00)
    virtual void fn_7100B64990() {}
    virtual AkUInt32 fn_7100B649A0() { return 0; }
    virtual AkUInt32 fn_7100B649B0() { return 0; }
    virtual void fn_7100B649C0() {}
    virtual AkUInt32 fn_7100B649D0() { return 0; }
    virtual AkUInt32 fn_7100B649E0() { return 0; }

    // copies the stream's name (at most 64 bytes: a longer one keeps its end behind "...") (inferred SetStreamName)
    AKRESULT fn_7100B66100(const char* name);

    TUnk_E61378* m_nextTask = nullptr;  // the device's task list link
    TUnk_DeferredOpenData* m_deferredOpenData = nullptr;
    TUnk_FileDesc* m_fileDesc = nullptr;
    CAkLock m_lockStatus;
    AkInt64 m_transferStartTick;  // +0x48: when the pending transfer was asked for
    TUnk_E61320* m_device = nullptr;
    char* m_name = nullptr;
    AkUInt32 m_blockSize = 1;
    AkUInt64 m_requestedSize = 0;  // +0x68 (role unproven: only cleared in this unit)
    AkInt8 m_priority = 50;
    AkUInt32 m_streamType;        // +0x74: 0 standard, 1 automatic, 2 cached
    AkUInt32 m_openState = 2;     // +0x78
    AkUInt32 m_destroyState = 0;  // +0x7C: 1 while a deferred open is being torn down
    bool m_isEndOfStream = false;   // +0x80
    bool m_isToBeScheduled = false; // +0x81
    bool m_isCounted = false;       // +0x82: counted in the device (fn_7100B6BB30)
    bool m_isLanguageSpecific = false;  // +0x83
    bool m_isWaitingForIO = false;      // +0x84
};

// A standard stream's interface (inferred AK::IAkStdStream; no table of its own: its sub-table in lbl_7100E613F8
// starts at +0xD8). The slots are named after TUnk_E613F8's overriders.
class TUnk_E614D0 {
protected:
    virtual ~TUnk_E614D0() {}

public:
    virtual void fn_7100B63440() = 0;  // Destroy (TUnk_E60CD0's)
    virtual void fn_7100B669C0(TUnk_StreamInfo& info) = 0;
    virtual void* fn_7100B649F0() = 0;
    virtual AKRESULT fn_7100B66A60(const char* name) = 0;
    virtual AkUInt32 fn_7100B66A80() = 0;
    virtual AKRESULT fn_7100B66EA0(void* buffer, AkUInt32 size, bool wait, AkInt8 priority, AkReal32 deadline,
                                   AkUInt32& outSize) = 0;
    virtual AKRESULT fn_7100B67220(void* buffer, AkUInt32 size, bool wait, AkInt8 priority, AkReal32 deadline,
                                   AkUInt32& outSize) = 0;
    virtual AkUInt64 fn_7100B66AA0(bool* endOfStream) = 0;
    virtual AKRESULT fn_7100B66B00(AkInt64 offset, TUnk_MoveMethod method) = 0;
    virtual void fn_7100B63610() = 0;  // Cancel (TUnk_E60CD0's)
    virtual void* fn_7100B67350(AkUInt32& size) = 0;
    virtual TUnk_StmStatus fn_7100B67370() = 0;
    virtual TUnk_StmStatus fn_7100B67390() = 0;
};

// A standard stream (vtable lbl_7100E613F8, second base TUnk_E614D0 at +0x88; abstract; inferred CAkStdStmBase).
// The names are not the original's.
class TUnk_E613F8 : public TUnk_E61378, public TUnk_E614D0 {
public:
    TUnk_E613F8();
    virtual ~TUnk_E613F8();

    void fn_7100B67770() override;
    void fn_7100B66D00(void* transfer, AKRESULT result) override;
    AkReal32 fn_7100B674C0() override;

    void fn_7100B669C0(TUnk_StreamInfo& info) override;
    void* fn_7100B649F0() override { return m_fileDesc; }
    AKRESULT fn_7100B66A60(const char* name) override;
    AkUInt32 fn_7100B66A80() override;
    AKRESULT fn_7100B66EA0(void* buffer, AkUInt32 size, bool wait, AkInt8 priority, AkReal32 deadline,
                           AkUInt32& outSize) override;
    AKRESULT fn_7100B67220(void* buffer, AkUInt32 size, bool wait, AkInt8 priority, AkReal32 deadline,
                           AkUInt32& outSize) override;
    AkUInt64 fn_7100B66AA0(bool* endOfStream) override;
    AKRESULT fn_7100B66B00(AkInt64 offset, TUnk_MoveMethod method) override;
    void* fn_7100B67350(AkUInt32& size) override;
    TUnk_StmStatus fn_7100B67370() override;
    TUnk_StmStatus fn_7100B67390() override;

    // reads or writes (write true) a buffer; "ExecuteOp" is the name its messages print (inferred ExecuteOp)
    AKRESULT fn_7100B66EC0(bool write, void* buffer, AkUInt32 size, bool wait, AkInt8 priority, AkReal32 deadline,
                           AkUInt32& outSize);
    // sets the status and result, then schedules or unschedules the stream (inferred SetStatus)
    void fn_7100B66DD0(TUnk_StmStatus status, AKRESULT result);

    AkUInt64 m_position = 0;     // +0x90: the block-aligned position of the next transfer
    void* m_buffer = nullptr;    // +0x98
    void* m_bufferEnd = nullptr; // +0xA0
    AkUInt32 m_bufferSize = 0;   // +0xA8
    AkUInt32 m_bufferCount = 0;  // +0xAC (role unproven: no reader in this unit)
    AkInt64 m_filePositionLimit = -1;  // +0xB0 (role unproven)
    AkUInt16 m_transferFlags = 0;      // +0xB8 (role unproven)
    AkUInt32 m_transferSize;     // +0xBC (role unproven; not set by the constructor)
    AkUInt32 m_transferred = 0;  // +0xC0
    AkReal32 m_deadline;         // +0xC4
    TUnk_StmStatus m_status = TUnk_StmStatusIdle;  // +0xC8
    AKRESULT m_result;           // +0xCC
    AkInt64 m_requestedPosition = 0;  // +0xD0
    AkInt64 m_nextPosition = 0;  // +0xD8
    bool m_isFirstTransfer = true;  // +0xE0
};

// lbl_71011CAAC8: the system ticks per millisecond (a proposed name; inferred AK::g_fFreqRatio).
extern AkReal32 g_fFreqRatio;

#endif
