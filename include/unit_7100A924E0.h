#ifndef UNIT_7100A924E0_H
#define UNIT_7100A924E0_H

#include "AK/SoundEngine/Common/IAkPlugin.h"
#include "AK/Tools/Common/AkLock.h"
#include "AkAudiolib/Common/AkStatePoolList.h"
#include "unit_7100979E10.h"
#include "unit_7100A48490.h"
#include "unit_7100A61E00.h"

class TUnk_9EB7D0;  // a loaded bank's media slot (unit_71009CF7B0.h)

// Wwise (Audiokinetic) 2024.1 sound engine, unit_7100A924E0: the voice renderer. No symbols or RTTI: the names are not
// the original's. Its statics are initialised by this unit's static constructor (fn_7100A950C0: the voice list, the
// node array, a pooled list, a lock, two counters, a second array) and its functions start, stop and count the voices.
// Lead (inferred, not applied): the SDK's CAkURenderer (Init fn_7100A92540 sets up the Switch hardware Opus decoder
// managers; Term fn_7100A92B80).

// Empty functions at the start of the unit, nothing references them (role unknown).
void fn_7100A924E0();
void fn_7100A924F0();
void fn_7100A92500();
void fn_7100A92510();
void fn_7100A92520();

// A voice limiter (0x30 bytes: its voices sorted by priority at +0, the most at +0x10, a key at +0x20; members
// fn_7100A4B680 add a voice, fn_7100A4B700 remove one, in unit_7100A48490). One global instance sits at lbl_71011CBAC8
// (initialised by this unit's static constructor with the most 256); the others are listed in TUnk_1CBA30::s_limiters.
// Inferred the SDK's CAkLimiter; named after the global instance, the name is not the original's.
class TUnk_1CBAC8;

// The renderer: static functions over the statics at lbl_71011CBA30.. (named after its first static).
class TUnk_1CBA30 {
public:
    // The playing voices (0x18 bytes): count, last, first, linked through TUnk_E5BE80::m_pNextVoice (inferred the SDK's
    // AkListBare with count and last policies; the policies' members come first).
    struct VoiceList {
        // The static constructor (fn_7100A950C0) zeroes it first.
        VoiceList() : m_uCount(0), m_pLast(0), m_pFirst(0) {}

        // Takes in_pVoice out when it is in the list (inferred the SDK's AkListBare::Remove; fn_7100A947E0 inlines it).
        void Remove(TUnk_E5BE80* in_pVoice);

        AkUInt32 m_uCount;
        TUnk_E5BE80* m_pLast;
        TUnk_E5BE80* m_pFirst;
    };

    // The nodes array (inferred SDK AkArray::Resize on top of the growing array: shrinks, or grows the reserve to
    // in_uSize first; false when that fails).
    struct NodeArray : AkNodeGrowArray<TUnk_A4BE10*> {
        bool Resize(AkUInt32 in_uSize) {
            AkUInt32 cItems = m_length;
            if (in_uSize < cItems) {
                m_length = in_uSize;
                return true;
            }
            if (in_uSize > m_reserved && !grow(in_uSize - m_reserved)) {
                return false;
            }
            m_length = in_uSize;
            return true;
        }
    };

    // A queued voice command (0x18 bytes, the items of s_cmds): fn_7100A94700 fills it, fn_7100A947E0 hands it to the
    // voice's fn_7100A44330 (role names, not the original's).
    struct VoiceCmd {
        TUnk_E5BE80* m_pVoice;
        AkUInt32 m_eCommand;
        AkUInt32 m_uArg;
        AkReal32 m_fArg;
    };

    // Takes everything down (the audio manager's term; inferred the SDK's CAkURenderer::Term): the lower engine first
    // (fn_7100AD0460), then every voice of s_voices is taken out, told (fn_7100A21DE0, slot 4 with false) and deleted,
    // and the arrays and the command list (its Term, fn_7100A92CA0, out of line) give their blocks back.
    static void fn_7100A92B80();
    // The below-threshold behavior a sound node starts a voice with (the node's fn_7100A4A820, its queue answer not
    // kept): an answer of 3 becomes 2 without an instigator or for a node whose fn_7100A083C0 answers 3, else 2 or 1 by
    // the node's slot 86 (as the voice's fn_7100A44150 does); written to out_eBehavior; true unless it is 1. The play
    // path fn_710096FA70 calls it (role inferred).
    static bool fn_7100A93350(TUnk_E5C258* in_pNode, TUnk_E54428* in_pInstigator, AkUInt32* out_eBehavior);
    // The play path's clean-up (fn_710096FA70, after a failed start): a voice made for it (*io_ppVoice) is marked as
    // counted out already unless in_bCounted, told (slot 4 with true), deleted and cleared; without one, a counted
    // start is counted out of in_pNode again (slot 38 with in_pGameObj). Role inferred.
    static void fn_7100A934D0(TUnk_E5C258* in_pNode, TUnk_E5BE80** io_ppVoice, bool in_bCounted,
                              TUnk_A70410* in_pGameObj);
    // Counts a new voice in (inferred the SDK's CAkURenderer::IncrementPlayCount role): in_pNode's slot 37 (new
    // instance) with the voice, its limiters, in_fPriority and the kick flag (in_bAllowKick unless the voice's m_bNoKick);
    // 2 -> out_eReason 28 and 3; a refusal by limit (80, here or in in_eCheck) marks the voice m_bForceVirtual and, unless
    // in_bVirtualOk, fails the same way; else the voice's Init (slot 3) answers. Caller fn_710096FA70 (role inferred).
    static AKRESULT fn_7100A933F0(TUnk_A4BE10* in_pNode, TUnk_A70410* in_pGameObj, AKRESULT in_eCheck, bool in_bVirtualOk,
                                  AkUInt32* out_eReason, TUnk_E5BE80* in_pVoice, bool in_bAllowKick, AkReal32 in_fPriority);
    // Adds a node to s_nodes: AK_Success, or AK_InsufficientMemory (52) when the array cannot grow. The node root's
    // fn_7100A4D340 calls it for its own node, then sets bit 1 of its child data's +0xC8 byte.
    static AKRESULT fn_7100A92740(TUnk_A4BE10* in_pNode);
    // Clears a node's entry in s_nodes and marks the array for compaction (the node root's fn_7100A4C1C0 and
    // fn_7100A4D3B0).
    static void fn_7100A92920(TUnk_A4BE10* in_pNode);
    // Compacts s_nodes when marked: each cleared entry takes the last one.
    static void fn_7100A929A0();
    // Takes a limiter out of s_limiters (the limiter's fn_7100A4B700 once its last voice leaves).
    static void fn_7100A94AE0(TUnk_1CBAC8* in_pLimiter);
    // Asks for room for one more voice at in_fPriority (fn_7100A94560's check) with reason 29 written first.
    static AKRESULT fn_7100A93B60(AkUInt32* out_eReason, AkReal32 in_fPriority);
    // Appends a voice to s_voices.
    static void fn_7100A93B70(TUnk_E5BE80* in_pVoice);
    static void fn_7100A93FE0();  // --s_uVirtualCount
    static void fn_7100A94000();  // ++s_uCountB
    static void fn_7100A94020();  // --s_uCountB
    // 1 when a voice may start at in_fPriority (the playing count minus s_uVirtualCount is under the limit), else
    // after looking for a lower-priority voice to stop: 1 or 80.
    static AKRESULT fn_7100A94560(AkReal32 in_fPriority);
    // Works on s_voices and the statics from lbl_71011CBA60 under the lock lbl_71011CBA88 (the audio manager's EndRender
    // job calls it after fn_7100A929A0; role unproven).
    static void fn_7100A947E0();
    // Queues a command for a voice under the lock lbl_71011CBA88: a pooled 0x20-byte entry (next, the voice, the
    // command, its argument, a float) appended to the list at lbl_71011CBA60 that fn_7100A947E0 works through
    // (TUnk_E5BE80's slot 18 queues command 4, fn_7100A44290 command 3; role unproven).
    static void fn_7100A94700(TUnk_E5BE80* in_pVoice, AkUInt32 in_eCommand, AkUInt32 in_uArg, AkReal32 in_fArg);
    // A loaded bank's media slot goes: every voice that cannot keep playing (fn_7100A45840) stops at once (no fade) and
    // the audio manager drops its node's play (fn_71009E1280); then the mixing nodes' effects let go of it
    // (fn_7100A9A3E0). The audio manager's fn_71009DD060 calls it (role inferred).
    static void fn_7100A949A0(TUnk_9EB7D0* in_pSlot);
    // Media data at in_pData moves or goes: every voice is told (fn_7100A459F0, relocating), then the mixing nodes'
    // effects (fn_7100A9A4E0). The audio manager's fn_71009DD060 calls it (role inferred).
    static void fn_7100A94A40(const AkUInt8* in_pData);

    static VoiceList s_voices;  // lbl_71011CBA30 (proposed name)
    static NodeArray s_nodes;   // lbl_71011CBA48 (proposed name): nodes told of every action (fn_7100A93BC0)
    static bool s_bNodesDirty;  // lbl_71011CBA58 (proposed name): s_nodes has cleared entries
    // lbl_71011CBA60 (proposed name): the queued voice commands (fn_7100A94700 adds, fn_7100A947E0 runs them; 64 pool
    // items from the init fn_7100A92540).
    static AkStatePoolList<VoiceCmd> s_cmds;
    static CAkLock s_lock;  // lbl_71011CBA88 (proposed name): guards s_cmds
    // lbl_71011CBAA8 (proposed name): voices not counted against the limit (fn_7100A94560 subtracts it; the voice unit's
    // fn_7100A45C20 increments it; role unproven).
    static AkUInt32 s_uVirtualCount;
    static AkUInt32 s_uCountB;  // lbl_71011CBAAC (proposed name; role unproven)
    // lbl_71011CBAB0 (proposed name): the most dangerous virtual voices (fn_71009D2B70 sets it, this unit's init
    // fn_7100A92540 clears it; inferred the SDK's max dangerous virtual voices limit).
    static AkUInt32 s_uMaxDangerousVoices;
    // lbl_71011CBAB8 (proposed name): the limiters with voices, sorted by their key (fn_7100A94AA0 adds one through
    // fn_7100A94C80, the sorted insert).
    static AkNodeGrowArray<TUnk_1CBAC8*> s_limiters;
    // lbl_71011CBAC8 (proposed name): the global limiter every voice is added to first (fn_7100A42980; this unit's
    // static constructor sets its most to 256). Split lead: the unit's .bss split ends at lbl_71011CBAC8, but this
    // unit's static constructor builds it, so it is defined here (the 0x31 unsplit bytes CBAC8..CBAF9 belong here).
    static TUnk_1CBAC8 s_globalLimiter;
};

// The voice's m_pNextVoice is only known after unit_7100979E10.h's TUnk_E5BE80, included above.
inline void TUnk_1CBA30::VoiceList::Remove(TUnk_E5BE80* in_pVoice) {
    TUnk_E5BE80* pPrev = 0;
    TUnk_E5BE80* pItem = m_pFirst;
    while (pItem && pItem != in_pVoice) {
        pPrev = pItem;
        pItem = pItem->m_pNextVoice;
    }
    if (pItem) {
        TUnk_E5BE80* pNext = pItem->m_pNextVoice;
        if (m_pFirst == pItem) {
            m_pFirst = pNext;
        } else {
            pPrev->m_pNextVoice = pNext;
        }
        if (m_pLast == pItem) {
            m_pLast = pPrev;
        }
        --m_uCount;
    }
}

// Called by fn_7100A9DE40 each frame before the voice jobs (not written; role unproven).
void fn_7100A94BA0();

// lbl_71011CBAF8 (proposed name, not the original's): set by the nodes (fn_7100A4C710, fn_7100A4C5F0) when their
// voices must be counted again; fn_7100A94BA0 then recounts every voice in the limiters and clears it.
extern bool g_bVoiceRecountPending;

#endif
