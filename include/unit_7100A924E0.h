#ifndef UNIT_7100A924E0_H
#define UNIT_7100A924E0_H

#include "AK/SoundEngine/Common/IAkPlugin.h"
#include "AK/Tools/Common/AkLock.h"
#include "unit_7100979E10.h"
#include "unit_7100A48490.h"
#include "unit_7100A61E00.h"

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

    static VoiceList s_voices;  // lbl_71011CBA30 (proposed name)
    static NodeArray s_nodes;   // lbl_71011CBA48 (proposed name): nodes told of every action (fn_7100A93BC0)
    static bool s_bNodesDirty;  // lbl_71011CBA58 (proposed name): s_nodes has cleared entries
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
    // static constructor sets its most to 256; not defined in source yet).
    static TUnk_1CBAC8 s_globalLimiter;
};

// Called by fn_7100A9DE40 each frame before the voice jobs (not written; role unproven).
void fn_7100A94BA0();

// lbl_71011CBAF8 (proposed name, not the original's): set by the nodes (fn_7100A4C710, fn_7100A4C5F0) when their
// voices must be counted again; fn_7100A94BA0 then recounts every voice in the limiters and clears it.
extern bool g_bVoiceRecountPending;

#endif
