#ifndef UNIT_7100A3BD60_H
#define UNIT_7100A3BD60_H

#include "AK/SoundEngine/Common/IAkPlugin.h"
#include "unit_7100A02D00.h"  // TUnk_A04380
#include "nn/os.h"

// Wwise (Audiokinetic) audio output of unit_7100A3BD60 with no symbols (inferred the platform sink): only what other
// units use so far. The names are proposed, not the original's.

// lbl_71011CB450: the output's state (fn_7100A3E170 sets 0; the audio manager's starvation check skips state 2 unless
// g_bOutputSignaled is set; role unproven).
extern AkUInt32 g_uOutputState;
// lbl_7100E900A4: set from !g_bOfflineRendering by fn_7100A3E170 and from the first argument of fn_7100A40360
// (role unproven).
extern bool g_bOutputSignaled;
// lbl_7100E900F8 (.data; its owner unit is not split yet): the audio thread's wait in milliseconds (fn_7100A3ED80
// makes it 10 when not positive; the audio manager divides uMaxHardwareTimeoutMs by it; inferred AK_PC_WAIT_TIME).
extern AkInt32 g_iAudioWaitTimeMs;
// The lower engine's init (fn_7100A98850) calls it: sets the output up (clears lbl_71011CB420 and g_uOutputState,
// g_bOutputSignaled from !g_bOfflineRendering, ...); AK_Success or the init stops (not written; role unproven).
AKRESULT fn_7100A3E170();

// Resets the output (the audio manager's starvation check calls it with (true, true) once the hardware timed out):
// walks the devices at lbl_71011CB458+0x10, stores in_bSignaled into g_bOutputSignaled (role unproven).
AKRESULT fn_7100A40360(bool in_bSignaled, bool in_bArg1);

// lbl_71011CB23C: the output requests (fn_7100A404A0 adds 1 atomically; proposed name, role unproven).
extern AkUInt32 g_uOutputRequests;
// lbl_71011CB240: the output requests handled (fn_7100A3ED80 copies g_uOutputRequests into it; the ProcessMsgQueue job
// recounts the buffers due while they differ; proposed name, role unproven).
extern AkUInt32 g_uOutputRequestsSeen;

struct TUnk_A3FA40;  // unit_7100ABA820.h: the output device these contexts answer from
class TUnk_AA0A00;   // unit_7100ABA820.h

// Two plug-in contexts over an output device (0x18 bytes, made with the global operator new: their deleting destructors
// give 0x18 bytes to sized operator delete). Their tables are in other units' .data (lbl_7100E5BCB0 in
// unit_7100A39CA0, lbl_7100E5BD60 in unit_7100A3AE50) next to their remaining slots, while the slots below sit at
// this unit's end (placement lead, not cut). Their destructors are implicit: slot 0 of both tables is the base
// interface's empty D2 (fn_7100A407B0), their D0s (fn_7100A40530, fn_7100A40660) come out with the tables. Slots 3.. follow the effect contexts' (TUnk_E5EBB8, unit_7100A9FDC0.h: the SDK's
// IAkPluginContextBase slots, lead); the names are not the original's.

// What both contexts below keep, set up by an inline constructor: their out-of-line constructors (fn_7100A3AD90,
// fn_7100A3AE50) store m_pDevice before the table, the order an inlined base constructor leaves once the base's own
// table store is dropped, and both are the same code over two interfaces (their slots 3..14 are separate copies of
// the same bodies too). Inferred a template base over the interface; the name is not the original's.
template <class TInterface>
class TUnk_A3FA40PluginContext : public TInterface {
public:
    TUnk_A3FA40PluginContext(TUnk_A3FA40* in_pDevice) : m_uOutputID(0), m_uDeviceID(~0u), m_pDevice(in_pDevice) {}

    AkUInt32 m_uOutputID;     // +0x8 (role unproven; the name is not the original's)
    AkUInt32 m_uDeviceID;     // +0xC: ~0 at first (role unproven; the name is not the original's)
    TUnk_A3FA40* m_pDevice;  // +0x10
};

// table lbl_7100E5BCB0 (constructor fn_7100A3AD90 in unit_7100A39CA0: output id 0, device id ~0; made by
// fn_7100A3AE90): a plug-in context of the device (20 slots; 0..14 are those of TUnk_E5EBB8).
class TUnk_E5BCB0 : public TUnk_A3FA40PluginContext<AK::IAkEffectPluginContext> {
public:
    TUnk_E5BCB0(TUnk_A3FA40* in_pDevice);  // fn_7100A3AD90 (unit_7100A39CA0)

    AK::IAkGlobalPluginContext* GlobalContext() const override;  // fn_7100A40540
    virtual TUnk_E60148* fn_7100A40550();                         // 3: null (lead: GetGameObjectInfo)
    virtual AKRESULT fn_7100A40560(AkUInt32& out_uOutputID, AkUInt32& out_uDevicePlugin);  // 4 (lead: GetOutputID)
    virtual void fn_7100A40580(AkUInt32 in_uIndex, AkUInt8*& out_rpData, AkUInt32& out_rDataSize);  // 5: no media
    virtual void fn_7100A40590(void*& out_rpData, AkUInt32& out_rDataSize);  // 6: no custom game data
    virtual AKRESULT fn_7100A3ADB0(void* in_pData, AkUInt32 in_uDataSize);  // 7 (unit_7100A39CA0): AK_Fail
    virtual bool fn_7100A405A0();                                            // 8: false
    virtual AKRESULT fn_7100A3ADC0(const char* in_pszError, AkUInt32 in_eErrorLevel);  // 9 (unit_7100A39CA0): AK_Fail
    virtual AkReal32 fn_7100A405B0();                                        // 10: 1.0 (lead: GetDownstreamGain)
    virtual AKRESULT fn_7100A405C0(AkUInt32& out_uValue);                    // 11: the device's +0x50 value
    virtual TUnk_A6C1C0* fn_7100A405E0();                                    // 12: fn_7100A6C150
    virtual AkUInt32 fn_7100A405F0();                                        // 13: 0
    virtual AKRESULT fn_7100A40600(AkUInt32& out_uValue, TUnk_ACE5D0Out& out_rRecord);  // 14: the device's two
    // Slots 15..19 differ from the effect contexts' (their bodies): the SDK's sink plug-in context slots (lead,
    // inferred: IsPrimary, SignalAudioThread, GetNumRefillsInVoice, ...).
    virtual bool fn_7100A3ADD0();      // 15 (unit_7100A39CA0): the device's m_bPrimary
    virtual AKRESULT fn_7100A3ADE0();  // 16 (unit_7100A39CA0): wakes the audio thread for a primary device
    virtual AkUInt16 fn_7100A3AE30();  // 17 (unit_7100A39CA0): g_platformInitSettings' +0xE8
    // 18: fn_7100A76BC0 over its arguments with panner key 0 and the device's m_panner (role unproven).
    virtual AKRESULT fn_7100A40630(const void* in_pSource, AkChannelConfig in_inputConfig,
                                   AkChannelConfig in_outputConfig, AkReal32* out_pVolumes);
    virtual AkUInt8 fn_7100A3AE40();   // 19 (unit_7100A39CA0): the device's m_ePanningRule

};

// table lbl_7100E5BD60 (built by unit_7100A3AE50's code): a plug-in context of the device with the same slots 0..14
// (16 slots).
class TUnk_E5BD60 : public TUnk_A3FA40PluginContext<AK::IAkPluginContextBase> {
public:
    TUnk_E5BD60(TUnk_A3FA40* in_pDevice);  // fn_7100A3AE50 (unit_7100A3AE50)

    AK::IAkGlobalPluginContext* GlobalContext() const override;  // fn_7100A40670
    virtual TUnk_E60148* fn_7100A40680();
    virtual AKRESULT fn_7100A40690(AkUInt32& out_uOutputID, AkUInt32& out_uDevicePlugin);
    virtual void fn_7100A406B0(AkUInt32 in_uIndex, AkUInt8*& out_rpData, AkUInt32& out_rDataSize);
    virtual void fn_7100A406C0(void*& out_rpData, AkUInt32& out_rDataSize);
    virtual AKRESULT fn_7100A3AE70(void* in_pData, AkUInt32 in_uDataSize);  // 7 (unit_7100A3AE50): AK_Fail
    virtual bool fn_7100A406D0();
    virtual AKRESULT fn_7100A3AE80(const char* in_pszError, AkUInt32 in_eErrorLevel);  // 9 (unit_7100A3AE50): AK_Fail
    virtual AkReal32 fn_7100A406E0();
    virtual AKRESULT fn_7100A406F0(AkUInt32& out_uValue);
    virtual TUnk_A6C1C0* fn_7100A40710();
    virtual AkUInt32 fn_7100A40720();
    virtual AKRESULT fn_7100A40730(AkUInt32& out_uValue, TUnk_ACE5D0Out& out_rRecord);
    // 15: as slot 18 above.
    virtual AKRESULT fn_7100A40760(const void* in_pSource, AkChannelConfig in_inputConfig,
                                   AkChannelConfig in_outputConfig, AkReal32* out_pVolumes);

};

// The output devices (lbl_71011CB458, 0x18 bytes): count, last, first, linked through TUnk_A3FA40::m_pNextItem
// (inferred the SDK's AkListBare with count and last policies, the policies' members first; fn_7100A3F3A0 unlinks a
// device and updates all three). The names are not the original's.
struct TUnk_1CB458 {
    AkUInt32 m_ulNumListItems;
    TUnk_A3FA40* m_pLast;
    TUnk_A3FA40* m_pFirst;
};
extern TUnk_1CB458 g_outputDevices;  // lbl_71011CB458 (proposed name)

// lbl_71011CB230: the capture file name fn_7100A3FD40 keeps (pool 0; a digit is put before its extension per device);
// fn_7100A3FFA0 gives it back (proposed name, role inferred).
extern char* g_pszCaptureFile;
// Stops the output capture: every device's capture leaves its capture list and is deleted (pool 5), then the capture
// file name is given back (lead: the SDK's StopOutputCapture; role inferred).
void fn_7100A3FFA0();

// The device status callback's type (inferred the SDK's AkDeviceStatusCallbackFunc: the global plug-in context, the
// device's share set and device id, the event (0 when a device started) and the result).
typedef void (*AkDeviceStatusCallbackFunc)(AK::IAkGlobalPluginContext* in_pContext, AkUInt32 in_idShareSet,
                                           AkUInt32 in_idDevice, AkUInt32 in_eEvent, AKRESULT in_eResult);
// lbl_71011CB490: the device status callback (fn_7100A3CB80, fn_7100A3EA80 call it when set; proposed name).
extern AkDeviceStatusCallbackFunc g_pfnDeviceStatusCallback;

// Writes a copy of the label in_pszLabel (in_uSize characters, made zero-terminated) into the capture file of every
// device that captures (TUnk_A03900::fn_7100A03E10; TUnk_1CA618::fn_71009DD060 calls it; role unproven).
void fn_7100A400A0(const char* in_pszLabel, AkUInt32 in_uSize);

// Called by the "CAkLEngine::SoftwarePerformEpilogue" job after its starvation check (not written; role unproven).
void fn_7100A404E0();

// Ends the engine's performing on the output (not written; fn_7100A22850 tail-calls it when the audio thread stops or
// the engine has none, fn_71009D1AC0 calls it; role unproven).
void fn_7100A3E540();

// The output device of in_deviceID in g_outputDevices (for id 0 the first device whose +0x2F5 flag is set; 0xE8
// bytes, not written; fn_7100A22920 calls it; role unproven).
TUnk_A3FA40* fn_7100A3FC40(AkUInt64 in_deviceID);
// fn_7100A3E000 (0x170 bytes, not written): fills in the parts of an output id left 0 (fn_7100A3FC40 looks the device
// up again with them; the return value is not used there; role unproven).
void fn_7100A3E000(AkUInt32& io_uShareSet, AkUInt32& io_uDeviceID);
// fn_7100A3ED80 (0x4D8 bytes; reads g_iAudioWaitTimeMs and g_uOutputState) with a first argument of 0 (8 bytes, not
// written; fn_7100A22970 tail-calls it; role unproven).
void fn_7100A3ED70();
// fn_7100A3ED80 (0x4D8 bytes, not written): fn_7100A3ED70 and fn_7100A40400 call it with 0 (argument type and role
// unproven).
void fn_7100A3ED80(bool in_bArg);
// lbl_71011CB244: whether every device answered fn_7100A3B7E0 with AK_Success at the last fn_7100A40360 (proposed
// name, role unproven).
extern bool g_bOutputDevicesOk;
// lbl_71011CB428 (0x28 bytes): an event fn_7100A40360 signals (proposed name, role unproven).
extern nn::os::EventType g_outputEvent;
// Puts every device not in state 2 in state 2 (waking the audio manager's thread while the engine is initialized),
// runs fn_7100A3ED80, and answers !g_bOutputDevicesOk (TUnk_1CA618 calls it; role unproven).
bool fn_7100A40400();

// The first device of g_outputDevices whose m_bPrimary is set, or null (fn_71009F1580 and fn_7100A9AE20 call it;
// role unproven).
TUnk_A3FA40* fn_7100A3F360();

struct TUnk_A22960;  // unit_7100A227E0.h: an output's settings (inferred AkOutputSettings)
template <typename T, AkUInt32 N>
struct AkNodePool4HybridArray;  // unit_7100A64F90.h

// fn_7100A3EA80 (0x2E4 bytes, not written): makes a device (0x300 bytes, pool 0, constructor fn_7100A3AE90 with
// io_settings, in_deviceID and both flags), adds it to g_outputDevices and takes io_listeners' items into its +0x30
// array; AK_PartialSuccess when a device of that id is there already, AK_InsufficientMemory without memory (lead: the
// SDK's AddOutputDevice; role unproven).
AKRESULT fn_7100A3EA80(AkUInt64 in_deviceID, TUnk_A22960& io_settings, AkNodePool4HybridArray<AkUInt64, 0x10>& io_listeners,
                       bool in_bPrimary, bool in_bDefault);
// fn_7100A3F3A0 (0x254 bytes, not written): removes the output device in_deviceID (0: the primary one; TUnk_1CA618's
// message handler passes true; role unproven).
AKRESULT fn_7100A3F3A0(AkUInt64 in_deviceID, bool in_bArg);
// fn_7100A3F880: makes io_set the sorted union of io_set and in_other (counts the ids both hold, sizes a new array,
// merges into it and transfers it; fn_7100A3EA80 adds a new device's listeners to lbl_71011CB470 with it; role
// inferred).
void fn_7100A3F880(AkNodePool4HybridArray<AkUInt64, 0x10>& io_set, const AkNodePool4HybridArray<AkUInt64, 0x10>& in_other);
// Adds an output device for in_settings with io_listeners (the message handler TUnk_1CA618::fn_71009DD060; a device
// that is there already counts as success; lead: the SDK's AddOutput; role unproven).
AKRESULT fn_7100A3F600(const TUnk_A22960& in_settings, AkNodePool4HybridArray<AkUInt64, 0x10>& io_listeners);
// Replaces the primary output device by one for in_settings unless it is that device already and running on a sink
// other than the dummy one (plug-in 0xB50007); lead: the SDK's ReplaceOutput of the main device (role unproven).
AKRESULT fn_7100A3F260(const TUnk_A22960& in_settings);
// Counts an output request (g_uOutputRequests) and wakes the audio manager's thread, unless rendering offline
// (role unproven).
void fn_7100A404A0();

// lbl_7100E9009C (.data, 8 bytes): two floats; fn_7100A404E0 copies the second into the first, fn_7100A40140 stores
// both (proposed name g_outputGains, roles unproven; the names are not the original's).
struct TUnk_E9009C {
    AkReal32 m_fCurrent;
    AkReal32 m_fNext;
};
extern TUnk_E9009C g_outputGains;

// A sink-side buffer holder (table lbl_7100E5BE10: destructor fn_7100A40790, deleting destructor fn_7100A3C420 (a trap:
// the class is abstract), three pure slots). Its buffer at +0x20 is given back in the destructor. The name is not the
// original's.
class TUnk_E5BE10 {
public:
    virtual ~TUnk_E5BE10() { m_buffer.fn_7100A04380(); }
    virtual void fn_7100A3C5B0(AkAudioBuffer* in_pBuffer) = 0;  // slots named after TUnk_E5BE48's bodies
    virtual bool fn_7100A3C5D0() = 0;
    virtual void fn_7100A3C5E0() = 0;

    // +0x8: the next capture of the device's list (TUnk_A3FA40::m_pCapturesFirst; the name is not the original's)
    TUnk_E5BE10* m_pNextItem;
    AkUInt64 pad_10[2];
    TUnk_A04380 m_buffer;  // +0x20 (the name is not the original's)
};

// The output capture (table lbl_7100E5BE48, 0x58 bytes, constructor fn_7100A3C430): mixes the output into m_buffer
// and hands it to the capture file m_pCaptureFile (made by the capture manager from a file name, the sample rate,
// 16 bits, format 1 and the device's channel setup). The names are not the original's.
class TUnk_E5BE48 : public TUnk_E5BE10 {
public:
    // fn_7100A3C430 (not written): the buffer for the device's channels, the capture file of in_pszFile through the
    // capture manager (fn_7100A3BD60 and fn_7100A3FD40 build it in pool 5).
    TUnk_E5BE48(const char* in_pszFile, TUnk_A3FA40* in_pDevice);
    ~TUnk_E5BE48() override;                              // fn_7100A3C520 (D0 fn_7100A3C580)
    void fn_7100A3C5B0(AkAudioBuffer* in_pBuffer) override;  // mixes in_pBuffer into m_buffer
    bool fn_7100A3C5D0() override;  // whether a capture file is open
    void fn_7100A3C5E0() override;  // (not written) passes m_buffer's samples on

    TUnk_A03900* m_pCaptureFile;  // +0x50: closed by its fn_7100A039A0 (the name is not the original's)
};
#endif
