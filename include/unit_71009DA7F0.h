#ifndef UNIT_71009DA7F0_H
#define UNIT_71009DA7F0_H

#include "unit_71009CB3F0.h"
#include "unit_71009CF7B0.h"
#include "unit_71009DB180.h"
#include "classes/TUnk_1CA628.h"

// A MIDI event posted from outside with its frame offset (0x14 bytes, 4-aligned; inferred the SDK's AkMIDIPost).
// Role names, not the original's.
#pragma pack(push, 4)
struct TUnk_DA860Post {
    TUnk_9CB180Event m_event;  // +0x0
    AkUInt64 m_uOffset;        // +0xC: a frame offset, absolute (from m_uFrameBase) or relative
};
#pragma pack(pop)

// table lbl_7100E581E0 (0x20 bytes): the MIDI manager of the events posted from outside (inferred the SDK's
// CAkMidiDeviceMgr: one instance, kept in lbl_71011CAAB0; it makes and lists the TUnk_E58200 contexts); 0x38 bytes
// from a TUnk_E57CC8 base. Constructor fn_71009DA7F0, destructor fn_71009DA840 (not virtual). Named after its
// table; the name is not the original's. Final: its destructor does not reset the table pointer.
class TUnk_E581E0 final : public TUnk_E57CC8 {
public:
    TUnk_E581E0();   // fn_71009DA7F0: registers itself as the instance
    ~TUnk_E581E0();  // fn_71009DA840: clears the instance

    // Slot 1 (fn_71009DB170): nothing to do.
    void fn_71009CCF80(TUnk_9CB180List* io_pList, TUnk_9CB180Item* in_pItem) override;

    // Makes the instance from pool 0 when there is none and registers fn_71009DA6C0 as global callback 0x10 (plug-in
    // type 8, id 0x322); the instance, null when it could not be made (fn_71009DA630, unit_71009D4A80; the sound
    // engine's init fn_71009D1520 calls it; inferred the SDK's CAkMidiDeviceMgr::Create).
    static TUnk_E581E0* fn_71009DA630();
    // The global callback: m_uFrameBase from the audio manager's buffer tick, then fn_71009DAD60 over the context's
    // slot 3 (GetMaxBufferLength) frames (fn_71009DA6C0, unit_71009D4A80; inferred the SDK's GlobalCallback).
    static void fn_71009DA6C0(AK::IAkGlobalPluginContext* in_pContext, AkGlobalCallbackLocation in_eLocation,
                              void* in_pCookie);
    // Unregisters the callback, drops every context (RemoveCtx) and deletes the instance to pool 0 (fn_71009DA740,
    // unit_71009D4A80; inferred the SDK's CAkMidiDeviceMgr::Destroy).
    void fn_71009DA740();

    // Advances the contexts by in_uFrames (their due events played), dropping the ones that can go (fn_71009DAD60;
    // inferred the SDK's NextFrame; does nothing without the instance).
    void fn_71009DAD60(AkUInt32 in_uFrames);
    // Queues in_uNumPosts events to the context of (in_targetID, the game object in_gameObjID, in_playingID), making
    // it when there is none and in_playingID is set (fn_71009DA860; inferred the SDK's PostEvents). Absolute offsets
    // more than an hour (g_uSampleRate * 3600 frames) past m_uFrameBase play at once.
    void fn_71009DA860(AkUInt32 in_targetID, AkUInt64 in_gameObjID, AkUInt32 in_playingID,
                       const TUnk_DA860Post* in_pPosts, AkUInt32 in_uNumPosts, bool in_bAbsoluteOffsets);

    // Drops a context: its notes and entry, the list, then it stops and its reference goes (inline in
    // fn_71009DAD60 and the unwritten fn_71009DAAE0 / fn_71009DAE40; the name is not the original's).
    void RemoveCtx(TUnk_E58200* in_pCtx) {
        fn_71009CBE00(in_pCtx);
        fn_71009CB560(in_pCtx);
        fn_71009CC7C0(in_pCtx);
        in_pCtx->fn_71009DB320();
        in_pCtx->fn_71009CB370();
    }

    // +0x30: the frame the posted offsets are counted from (role unproven; the name is not the original's).
    AkUInt64 m_uFrameBase;
};

// lbl_71011CAAB0: the one TUnk_E581E0 (a proposed name; inferred the SDK's CAkMidiDeviceMgr::m_pMidiMgr).
extern TUnk_E581E0* g_pMidiDeviceMgr;

#endif
