#ifndef UNIT_7100ACD620_H
#define UNIT_7100ACD620_H

#include "AK/SoundEngine/Common/IAkPlugin.h"
#include "nn/os.h"
#include "unit_7100979E10.h"
#include "unit_7100A66EA0.h"
#include "unit_7100ACC4D0.h"

// Wwise (Audiokinetic) code of unit_7100ACD620 with no symbols, no RTTI. The names are not the original's.

// Wwise (Audiokinetic) platform code with no symbols; a placeholder of unit_7100ACD620 used by AkHashTable's job pool
// while it waits for a pool slot: it tail-calls an SDK function with 100000 (a sleep, by its use in wait loops).
void fn_7100AD01F0();

// What the source plug-in node's +0x28 slot 12 clears (14 bytes; the names are not the original's).
struct TUnk_ACE5D0Out {
    AkUInt16 m_aValues[7];
};

// The source plug-in node's +0x30 base (sub-table lbl_7100E5FE50+0x2F8): what its +0x28 slot 1 hands out, answered
// from the voice's game object. Slots are named after the node's overriders (lead, not applied: the SDK's
// IAkGameObjectPluginInfo).
class TUnk_E60148 {
protected:
    virtual ~TUnk_E60148() {}

public:
    virtual AkUInt64 fn_7100ACEA20() = 0;  // the game object's id
    virtual AkUInt32 fn_7100ACEA30() = 0;
    virtual AKRESULT fn_7100ACEA40(AkUInt32 in_uIndex, TUnk_9FAEF0Out& out_rRecord) = 0;
    virtual AkUInt16 fn_7100ACEA50() = 0;
    virtual AKRESULT fn_7100ACEAB0(AkUInt32 in_uIndex, TUnk_9FAD10Out& out_rRecord) = 0;
    virtual AkUInt32 fn_7100ACEA70() = 0;
    virtual AkReal32 fn_7100ACEA90() = 0;
    virtual bool fn_7100ACEAC0(AkUInt64* out_aListenerIDs, AkUInt32& io_uSize) = 0;
    virtual AKRESULT fn_7100ACEB50(AkUInt64 in_listenerID, TUnk_9FAD60Out& out_rRecord) = 0;
    virtual AKRESULT fn_7100ACEB60(AkUInt64 in_listenerID, TUnk_9FAE20Out& out_rRecord) = 0;
};

// The source plug-in node's +0x38 base (sub-table lbl_7100E5FE50+0x368): what its +0x28 slot 14 hands out, answered
// from the voice. Slots are named after the node's overriders (lead, not applied: the SDK's IAkVoicePluginInfo).
class TUnk_E601B8 {
protected:
    virtual ~TUnk_E601B8() {}

public:
    virtual AkUInt32 fn_7100ACE9F0() = 0;                       // the voice's playing id
    virtual AkInt32 fn_7100ACEA00() = 0;                        // the voice's priority
    virtual AkInt32 fn_7100ACEA10(AkReal32 in_fDistance) = 0;  // the voice's priority at a distance
};

// After TUnk_E60148/TUnk_E601B8: unit_7100A9FDC0.h reaches unit_7100ABA820.h, which derives from both.
#include "unit_7100A9FDC0.h"

// table 0x7100E5FE50: the source plug-in node (constructor fn_7100ACD620 over the voice, D2 fn_7100ACD6C0, D0
// fn_7100ACD7D0; 0x110 bytes). Bases: the source node TUnk_E5FD28, the plug-in's context AK::IAkSourcePluginContext at
// +0x28 (Init gets it), TUnk_E60148 at +0x30 and TUnk_E601B8 at +0x38. +0x100 holds the AK::IAkSourcePlugin it runs
// (its slots: Term, Reset, GetDuration, GetEnvelope, StopLooping, Seek, TimeSkip, Execute). Its own primary slots
// 35..68 are declared in order. Lead (inferred, not applied): the SDK's CAkSrcPhysModel.
class TUnk_E5FE50 : public TUnk_E5FD28,
                    public AK::IAkSourcePluginContext,
                    public TUnk_E60148,
                    public TUnk_E601B8 {
public:
    virtual ~TUnk_E5FE50();
    void fn_7100AAE5A0() override;  // slot 3: fn_7100ACDD70 (gives the output block back to pool 5)
    AKRESULT fn_7100ACD4B0(AkUInt32& io_uFrames) override;  // slot 4: fn_7100ACDDD0
    void fn_7100AAE5B0(AkUInt32 in_eBehavior) override;             // slot 5: fn_7100ACDDB0
    AkReal32 fn_7100AAE050() override;                      // slot 17: fn_7100ACDE40
    AKRESULT fn_7100AADEC0() override;                      // slot 18: fn_7100ACE020
    AKRESULT fn_7100AAF6A0() override;                      // slot 28: fn_7100ACE040
    void fn_7100AAE550(TUnk_BufferPosInfo& out_info) override;  // slot 34: fn_7100ACE960 (leaves it as is)

    void* fn_7100ACDF20() override;  // slot 35
    void* fn_7100ACDFE0() override;
    void* fn_7100ACE000(void* in_pArg) override;
    AkUInt16 fn_7100ACE970() override;
    void* fn_7100ACE610() override;
    TUnk_E5BE80Event fn_7100ACE980() override;
    AK::IAkGlobalPluginContext* GlobalContext() const override;  // slot 41: fn_7100ACE9A0
    virtual AkUInt32 fn_7100ACE9B0();                             // slot 42: g_uNumSamplesPerFrame
    AkUInt32 fn_7100ACE9C0() override;
    void fn_7100ACE300(AkUInt32 in_uIndex, AkUInt8*& out_rpData, AkUInt32& out_rDataSize) override;
    void fn_7100ACE470(void*& out_rpData, AkUInt32& out_rDataSize) override;
    AKRESULT fn_7100ACE530(void* in_pData, AkUInt32 in_uDataSize) override;
    bool fn_7100ACE550() override;
    AKRESULT fn_7100ACE570(const char* in_pszMessage, AkUInt32 in_eLevel) override;
    AkReal32 fn_7100ACE590() override;
    AKRESULT fn_7100ACE5B0(AkUInt32& out_uValue) override;
    AKRESULT fn_7100ACE5D0(AkUInt32& out_uValue, TUnk_ACE5D0Out& out_rRecord) override;
    TUnk_E601B8* fn_7100ACE9D0() override;
    TUnk_E60148* fn_7100ACE9E0() override;
    TUnk_A6C1C0* fn_7100ACE670() override;
    AkUInt32 fn_7100ACE9F0() override;
    AkInt32 fn_7100ACEA00() override;
    AkInt32 fn_7100ACEA10(AkReal32 in_fDistance) override;
    AkUInt32 fn_7100ACE110() override;
    AkUInt64 fn_7100ACEA20() override;
    AkUInt32 fn_7100ACEA30() override;
    AKRESULT fn_7100ACEA40(AkUInt32 in_uIndex, TUnk_9FAEF0Out& out_rRecord) override;
    AkUInt16 fn_7100ACEA50() override;
    AkUInt32 fn_7100ACEA70() override;
    AkReal32 fn_7100ACEA90() override;
    AKRESULT fn_7100ACEAB0(AkUInt32 in_uIndex, TUnk_9FAD10Out& out_rRecord) override;
    bool fn_7100ACEAC0(AkUInt64* out_aListenerIDs, AkUInt32& io_uSize) override;
    AKRESULT fn_7100ACEB50(AkUInt64 in_listenerID, TUnk_9FAD60Out& out_rRecord) override;
    AKRESULT fn_7100ACEB60(AkUInt64 in_listenerID, TUnk_9FAE20Out& out_rRecord) override;  // slot 68

private:
    AkUInt8 pad_40[0x10];
    TUnk_AA0020 m_media;             // +0x50: the plug-in media (D2 fn_7100ACD6C0 destroys it; the name is not the original's)
    AkUInt8 pad_60[0xA0];
    AK::IAkSourcePlugin* m_pEffect;  // +0x100: the plug-in the node runs (the name is not the original's)
    void* m_pOutput;                 // +0x108: a pool-5 block (the name is not the original's)
};

// The sound engine's audio thread (0x30 bytes, held at +0x90 of the audio manager; inferred the SDK's CAkAudioThread):
// the event that wakes it and a stop request; the nn::os thread itself is the static at lbl_71011CBDC0 (its +0x40 is
// the started flag the constructor clears). The names are not the original's.
class TUnk_ACFFA0 {
public:
    TUnk_ACFFA0();         // fn_7100ACFFA0
    void fn_7100ACFFC0();  // signals m_event when it is initialized (inferred WakeupEventsConsumer)
    void fn_7100AD0150();  // requests the stop, joins and frees the thread, finalizes m_event (inferred Stop)

private:
    nn::os::EventType m_event;  // +0x0 (fn_7100ACFFC0 tests its _state)
    bool m_bStopRequested;      // +0x28: set by fn_7100AD0150, tested by the thread's loop fn_7100ACFFE0
};

// The ProcessAllCommands job's result (reads g_pJobWorkerMgr; role unproven).
class AkJobResult;
AkJobResult fn_7100AD04E0();

// The lower engine's ProcessHwVoices job (fn_7100A9EB70, unit_7100A987D0) passes it the voice list
// (lbl_71011CBB38), the voice count (in/out) and its argument; when it answers true the job runs again after the
// voice-graph jobs (role unproven).
class TUnk_1CBB20Item;  // unit_7100A987D0.h
bool fn_7100AD0610(TUnk_1CBB20Item** in_ppVoices, AkUInt32* io_puCount, AkUInt32 in_uArg);

// Runs fn_7100AD2810 when in_bPost differs from g_platformInitSettings' +0xEB flag: the lower engine calls it with
// false in its "CAkLEngine::SendHWSourcesCommands::PreProcess" job and with true in the PostProcess job (role unproven).
void fn_7100AD05E0(bool in_bPost);

// Fills the platform init settings with their defaults: zeroes all 0xF8 bytes, then sets the fields (fn_71009D1FF0
// and fn_7100A22860 call it; inferred the lower engine's GetDefaultPlatformInitSettings).
void fn_7100AD0220(TUnk_1CB120& out_settings);

#endif
