#ifndef UNIT_7100971C80_H
#define UNIT_7100971C80_H

#include "unit_71009743E0.h"
#include "unit_7100979E10.h"
#include "unit_7100986600.h"  // TUnk_989F50 (the playing window)
#include "unit_7100A89490.h"  // TUnk_TriggerAware, g_pStateMgr's class
#include "unit_7100A70AE0.h"  // AkListBareLight
#include "unit_71009CCCF0.h"  // TUnk_E57CE8
#include "unit_71009CF7B0.h"  // g_pStateMgr, g_pPlayingIdRegistry

// Wwise (Audiokinetic) 2024.1 interactive music: the object a context tree shares (TUnk_971F40; lead, inferred: the
// SDK's CAkMatrixSequencer) and the tail of the chain item's code. No symbols, RTTI or donor: names are placeholders.

// A context the shared object keeps running beside the tree (0x38 bytes from pool 0, reference counted; lead,
// inferred: a stinger record of the SDK's sequencer). Role names, not the original's.
struct TUnk_SeqItem {
    // fn_7100972DB0 makes one with no context and one count (the other fields are set by it).
    TUnk_SeqItem() : m_pCtx(0), m_uRefCount(1) {}
    // Drops the context first, then the destructor's check (the original tests the field again after the release).
    ~TUnk_SeqItem() {
        if (m_pCtx) {
            m_pCtx->fn_7100973740();
            m_pCtx = 0;
        }
    }
    void dropCtx() {
        TUnk_E54930* pCtx = m_pCtx;
        m_pCtx = 0;
        if (pCtx) {
            pCtx->fn_7100973740();
        }
    }
    void release() {
        if (--m_uRefCount == 0) {
            dropCtx();
            AkDelete(0, this);
        }
    }

    TUnk_SeqItem* m_pNext;   // +0x0
    TUnk_E54930* m_pCtx;     // +0x8: the context it plays
    AkUInt32 m_triggerID;    // +0x10: the trigger it answers (cleared once played; role unproven)
    AkUInt32 m_uNodeId;      // +0x14: the stinger entry's node id (fn_7100972DB0; role unproven)
    AkInt64 m_iTime;         // +0x18: its sync time in the shared time line (role unproven)
    AkUInt32 m_uDuration;    // +0x20 (role unproven)
    AkInt32 m_iStartOffset;  // +0x24: subtracted from m_iTime for the start (role unproven)
    AkInt32 m_iStopOffset;   // +0x28: added to m_iTime for the stop (role unproven)
    bool m_bLookAhead;       // +0x2C: the entry's look-ahead count was not 0 (fn_7100972DB0; role unproven)
    AkUInt32 m_uRefCount;    // +0x30
};

// table 0x7100E53F80: a kind-0 chain command holding a counted TUnk_SeqItem (0x28 bytes; destructors fn_7100973430 /
// fn_71009734A0); TUnk_971F40::fn_7100972DB0 queues one. final: its destructor stores no table. The name is not the
// original's.
class TUnk_E53F80 final : public TUnk_ChainCmd {
public:
    TUnk_E53F80() : TUnk_ChainCmd(0), m_pItem(0) {}
    ~TUnk_E53F80() override {
        if (m_pItem) {
            m_pItem->release();
            m_pItem = 0;
        }
    }

    TUnk_SeqItem* m_pItem;  // +0x20: counted (m_uRefCount)
};

// table 0x7100E53F68 (constructor fn_7100971F40, destructor fn_7100972020; 0x80 bytes): the root context creates it
// (fn_7100970960), the children copy their parent's (TUnk_E54930::fn_7100978530). Role names, not the original's.
// final: its destructor stores no table (clang skips the store for a final class).
class TUnk_971F40 final : public TUnk_TriggerAware {
public:
    TUnk_971F40(TUnk_E54930* in_pOwner, TUnk_E57C70Source& in_rParams, TUnk_A70410* in_pGameObj);
    ~TUnk_971F40();
    void fn_7100972B80(AkUInt32 in_triggerID) override;  // slot 0: fn_71009728E0 without the flag

    void fn_71009723C0();  // releases every kept item (a root context's slot 15)
    // The frame work for in_iTime over in_uFrames (TUnk_E54930::fn_71009787F0 at the root): the kept items, then
    // the music callbacks of the tree's chain.
    void fn_7100972460(AkInt64 in_iTime, AkUInt32 in_uFrames);
    void fn_71009724C0(AkInt64 in_iTime, AkUInt32 in_uFrames);  // starts, stops and runs the kept items
    void fn_71009726C0(AkInt64 in_iTime, AkUInt32 in_uFrames);  // the chain's music callbacks over the range
    void fn_71009728E0(AkUInt32 in_triggerID, bool in_bFlag);    // a trigger (not written)
    // The owner's registered music callbacks, masked with the SDK's AK_MusicSyncAll (fn_7100981180 asks).
    AkUInt32 fn_7100972B70();
    // Keeps a record for in_pCtx started from the stinger entry in_pEntry at in_iTime and queues a kind-0 command for it
    // on the playing window's current chain item; AK_Fail without memory (unit_7100972DB0; caller fn_71009728E0).
    AKRESULT fn_7100972DB0(TUnk_989F50* in_pWindow, TUnk_E54930* in_pCtx, const AkNodeListEntry* in_pEntry,
                           AkInt64 in_iTime, AkInt32 in_iStartOffset, bool in_bLookAhead);
    // Queues a kind-1 command with in_pKey (a pending state change) on the chain item in_uSkip items after the playing
    // window's current one, at in_iTime (a shared time line time); AK_Fail without an item or memory (unit_7100972DB0;
    // callers fn_710096F6A0 / fn_7100970E00).
    AKRESULT fn_7100973320(TUnk_970C80Key* in_pKey, AkUInt32 in_uSkip, AkInt64 in_iTime);

    AkInt64 m_iTime;                  // +0x8: the shared time line (counted up by each frame's length)
    TUnk_E54930* m_pOwner;            // +0x10: the root context
    // +0x18: the play parameters (the same 0x18-byte counted record a MIDI context is made from; its m_uC, +0x2C, is
    // what the children read as the playing id: inferred, the SDK's UserParams).
    TUnk_E57C70Source m_params;
    TUnk_A70410* m_pGameObj;          // +0x30: counted up by the constructor (+0x60 of the game object)
    AkListBareLight<TUnk_SeqItem> m_items;  // +0x38
    AkUInt32 m_uSharedValue;          // +0x40: 0 from the constructor (role unproven)
    AkReal32 m_fSpeed;                // +0x44: 1.0f from the constructor, clamped to 0.25..4 (role unproven)
    AkUInt8 m_uFlags;                 // +0x48 (role unproven)
    AkUInt8 m_uFlags2;                // +0x49 (role unproven)
    TUnk_E57CE8 m_midi;               // +0x50
};

#endif
