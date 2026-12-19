#ifndef UNIT_7100A987D0_H
#define UNIT_7100A987D0_H

#include "AK/SoundEngine/Common/IAkPlugin.h"
#include "AK/Tools/NX/AkPlatformFuncs.h"
#include "unit_710096A780.h"  // fn_710096C3B0
#include "AK/SoundEngine/unit_7100195770.h"  // AkPlacementNew (LEngineArray::AddLast / Insert)

// Wwise (Audiokinetic) code of unit_7100A987D0 with no symbols or RTTI; the names are not the original's.

// Three calls TUnk_E5A830 (unit_7100A02D00) makes with its plug-in id (+0x30) and its index id (+0x10): each walks the
// list at lbl_71011CB458+0x10. Arguments as the callers pass them; roles unproven.
void fn_7100A9A720(AkUInt32 in_pluginID, AkUInt32 in_id, AkUInt8 in_index);
void fn_7100A9A7A0(AkUInt32 in_pluginID, AkUInt32 in_id, bool in_bFlag);
void fn_7100A9A820(AkUInt32 in_pluginID, AkUInt32 in_id, AkUInt8 in_index, bool in_bValue);
// The bus node's slot 2 (TUnk_E59980, unit_71009F7060) hands it its id and both slot arguments: it walks the lower
// engine's nodes (g_lengineNodes) whose bus id is in_busID, all of them or those of in_pGameObj (role unproven).
class TUnk_A70410;
void fn_7100A9A5E0(AkUInt32 in_busID, AkUInt8 in_index, const TUnk_A70410* in_pGameObj);
// The bus node's slots 32..34 (TUnk_E59980) hand them its id and their arguments: each walks the lower engine's nodes
// of bus in_busID, all of them or those of in_pGameObj (its m_id against the node's; roles unproven).
class TUnk_A70410;
void fn_7100A9A040(AkUInt32 in_busID, bool in_bFlag, TUnk_A70410* in_pGameObj);
void fn_7100A9A140(AkUInt32 in_busID, AkUInt32 in_uValue, bool in_bFlag, TUnk_A70410* in_pGameObj);
void fn_7100A9A240(AkUInt32 in_busID, TUnk_A70410* in_pGameObj);
// The bus node's slot 28 (TUnk_E59980) hands it its id, the property id and the value: fn_71009FA770 on the contexts
// of the lower engine's nodes of bus in_busID (roles unproven).
void fn_7100A9A340(AkUInt32 in_busID, AkUInt32 in_id, AkReal32 in_fValue);
// fn_7100A02060 hands it a bus id: the contexts of the lower engine's nodes of bus in_busID get their slot 5
// (fn_710097BCA0) with (false, 4) (roles unproven).
void fn_7100A99FA0(AkUInt32 in_busID);
// The bus node's fn_71009FF400 hands it its id and a property change (TUnk_975C60Params): for property ids 4 and
// 13..15 the contexts of the lower engine's nodes of bus in_busID get it through slot 4 (target {0, true, true,
// m_uValue}), for the others their slot 5 gets (true, the id) (roles unproven; not written: 21 words, see the
// lane notes).
struct TUnk_975C60Params;  // unit_7100A48490.h
void fn_7100A99E40(AkUInt32 in_busID, TUnk_975C60Params& in_rParams);
// fn_71009CF680 calls it when the mode g_uParamMode changes: clears bit 0 of byte +0x1F8 of the context (+8) of
// every lower-engine node (g_lengineNodes) and voice (g_lengineVoices) (role unproven).
void fn_7100A99C80();

// fn_7100A949A0 / fn_7100A94A40 hand them a loaded bank (in_pSlot) or media data (in_pData) about to go: every mixing
// node's effect whose first input's context still uses it (TUnk_E5EBB8's fn_7100AA0480 / fn_7100AA0540) loses that
// input (fn_7100ABB190(0)); roles inferred from the bodies.
class TUnk_9EB7D0;
void fn_7100A9A3E0(TUnk_9EB7D0* in_pSlot);
void fn_7100A9A4E0(const AkUInt8* in_pData);

// The ProcessPlayCmds job calls it every iteration (walks lbl_71011CBB10 when lbl_71011CBB70 is set; role unproven).
void fn_7100A9C300();

// The lower engine (inferred: the SDK's CAkLEngine, whose names the job names in this unit carry:
// "CAkLEngine::ProcessHwVoices", "CAkLEngine::SoftwarePerformEpilogue"). Its functions stay fn_<addr> until evidence
// names them; the globals below have proposed names (not the original's).

class AkJobResult;      // AkAudiolib/Common/AkHashTable.h
class CAkLock;          // AK/Tools/Common/AkLock.h
class TUnk_A9FDF0;      // unit_7100A9FDC0.h
class TUnk_E5F2D0;      // unit_7100ABA820.h
class TUnk_E5F870;      // unit_7100ABA820.h: a voice of the voice list (g_lengineVoices)
struct TUnk_A3FA40;     // unit_7100ABA820.h
class TUnk_E5FD28;      // unit_7100ACC4D0.h: the voice pipeline's source nodes

// A growable array of the lower engine (items, length, reserved; its blocks come from pool T_POOL: 5 for the engine's
// own lists, whose term (fn_7100A988F0) gives them back to pool 5; 0 for the voice's m_outputs). No destructor: the
// static initializer only clears the three. Inferred: the SDK's AkArray, T_POOL its allocator policy (lead:
// ArrayPoolLEngineDefault); the names are not the original's.
template <typename T, int T_POOL = 0>
struct LEngineArray {
    LEngineArray() : m_pItems(0), m_uLength(0), m_uReserved(0) {}

    // A position in the array (the SDK's AkArray::Iterator role; as AkNodeArray's, unit_7100A48490.h).
    struct Iterator {
        T* pItem;
    };
    // Removes the item, the later ones move down (the SDK's AkArray::Erase role: memmove).
    Iterator Erase(Iterator& in_rIter) {
        T* pItem = in_rIter.pItem;
        T* pLastItem = m_pItems + (m_uLength - 1);
        if (pItem < pLastItem) {
            AKPLATFORM::AkMemMove(pItem, pItem + 1, (AkUInt32)(pLastItem - pItem) * sizeof(T));
        }
        m_uLength--;
        return in_rIter;
    }

    // Grows the reserve by in_uGrowBy items from pool T_POOL (the SDK's AkArray::GrowArray role, as AkNodeArray's in
    // unit_7100A48490.h: reallocates a block it has, else allocates one and moves the items over by assignment).
    bool GrowArray(AkUInt32 in_uGrowBy) {
        AkUInt32 uNewReserve = m_uReserved + in_uGrowBy;
        size_t cbNewSize = sizeof(T) * uNewReserve;
        T* pNewItems;
        if (m_pItems) {
            pNewItems = static_cast<T*>(fn_710096C390(T_POOL, m_pItems, cbNewSize));
            if (!pNewItems) {
                return false;
            }
        } else {
            AkUInt32 cItems = m_uLength;
            pNewItems = static_cast<T*>(fn_710096C370(T_POOL, cbNewSize));
            if (!pNewItems) {
                return false;
            }
            if (m_pItems && m_pItems != pNewItems) {
                for (size_t i = 0; i < cItems; ++i) {
                    AkPlacementNew(pNewItems + i) T;
                    pNewItems[i] = m_pItems[i];
                    m_pItems[i].~T();
                }
                fn_710096C3B0(T_POOL, m_pItems);
            }
        }
        m_pItems = pNewItems;
        m_uReserved = uNewReserve;
        return true;
    }
    // By half the reserve, at least one item (proportional policy; out of line for m_outputs: fn_7100ACAC20).
    bool GrowArray() { return GrowArray(m_uReserved == 0 ? 1 : m_uReserved + (m_uReserved >> 1)); }
    // A default-built item at the end, null when the array cannot grow (the SDK's AkArray::AddLast role).
    T* AddLast() {
        AkUInt32 cItems = m_uLength;
        if (cItems >= m_uReserved && !GrowArray()) {
            return 0;
        }
        if (cItems < m_uReserved) {
            T* pEnd = m_pItems + m_uLength++;
            AkPlacementNew(pEnd) T;
            return pEnd;
        }
        return 0;
    }
    // A free item at in_uIndex, the later ones moved up (grown from pool T_POOL when full); null when it cannot grow
    // (the SDK's AkArray::Insert role; out of line: fn_7100A9AC20 for g_lengineVoices, not written; inline in
    // LEngineKeyArray::Set, fn_7100ACAA40).
    T* Insert(AkUInt32 in_uIndex);

    // Gives the items back (pool T_POOL) and empties the array (the SDK's AkArray::Term role).
    void Term() {
        if (m_pItems) {
            m_uLength = 0;
            fn_710096C3B0(T_POOL, m_pItems);
            m_pItems = 0;
            m_uReserved = 0;
        }
    }

    T* m_pItems;
    AkUInt32 m_uLength;
    AkUInt32 m_uReserved;
};

// LEngineArray kept sorted by a key (items carry it in m_key; inferred: the SDK's AkSortedKeyArray, whose
// BinarySearch this is). Role name, not the original's.
template <typename T, typename T_KEY>
struct LEngineKeyArray : LEngineArray<T> {
    // The item with the key (out_bFound set), else where it would go.
    T* BinarySearch(T_KEY in_key, bool& out_bFound) {
        AkInt32 iBase = 0;
        AkUInt32 uNumToSearch = this->m_uLength;
        while (uNumToSearch > 0) {
            AkInt32 iPivot = iBase + (uNumToSearch >> 1);
            T* pPivot = this->m_pItems + iPivot;
            T_KEY pivotKey = pPivot->m_key;
            if (pivotKey == in_key) {
                out_bFound = true;
                return pPivot;
            }
            if (pivotKey < in_key) {
                iBase = iPivot + 1;
                uNumToSearch--;
            }
            uNumToSearch >>= 1;
        }
        out_bFound = false;
        return this->m_pItems + iBase;
    }
    T* Exists(T_KEY in_key) {
        bool bFound;
        T* pItem = BinarySearch(in_key, bFound);
        return bFound ? pItem : 0;
    }
    // BinarySearch with the pivot kept as an index (as AkNodeSortedKeyArray::BinarySearchSet, unit_7100A61E00.h).
    T* BinarySearchSet(T_KEY in_key, bool& out_bFound) {
        AkUInt32 uNumToSearch = this->m_uLength;
        AkInt32 iBase = 0;
        AkInt32 iPivot = 0;
        while (uNumToSearch > 0) {
            iPivot = iBase + (uNumToSearch >> 1);
            T_KEY pivotKey = this->m_pItems[iPivot].m_key;
            if (pivotKey == in_key) {
                out_bFound = true;
                return this->m_pItems + iPivot;
            }
            if (pivotKey < in_key) {
                iBase = iPivot + 1;
                uNumToSearch--;
            }
            uNumToSearch >>= 1;
        }
        out_bFound = false;
        return this->m_pItems + iBase;
    }
    // The item with the key, else a default-built one inserted in its place (at the end while there is no block)
    // with the key set; null when the array cannot grow. *out_pbExists: whether it was there (inferred the SDK's
    // AkSortedKeyArray::Set; out of line for the voice's m_outputs: fn_7100ACAA40).
    T* Set(T_KEY in_key, bool* out_pbExists) {
        T* pItem = BinarySearchSet(in_key, *out_pbExists);
        if (!*out_pbExists) {
            if (pItem) {
                pItem = this->Insert((AkUInt32)(pItem - this->m_pItems));
            } else {
                pItem = this->AddLast();
            }
            if (pItem) {
                pItem->m_key = in_key;
            }
        }
        return pItem;
    }
};

template <typename T, int T_POOL>
T* LEngineArray<T, T_POOL>::Insert(AkUInt32 in_uIndex) {
    AkUInt32 cItems = m_uLength;
    if (cItems >= m_uReserved && !GrowArray()) {
        return 0;
    }
    if (cItems < m_uReserved) {
        T* pItem = m_pItems + in_uIndex;
        if (in_uIndex < m_uLength) {
            AKPLATFORM::AkMemMove(pItem + 1, pItem, (m_uLength - in_uIndex) * sizeof(T));
        }
        AkPlacementNew(pItem) T;
        ++m_uLength;
        return m_pItems + in_uIndex;
    }
    return 0;
}

// A singly linked list that keeps its last item before its first (items link through pNextItem). Inferred: the SDK's
// AkListBare with AkLastPolicyWithLast (its m_pLast base before m_pFirst); the name is not the original's.
template <typename T>
struct LEngineList {
    struct IteratorEx {
        T* pItem;
        T* pPrevItem;
    };

    IteratorEx FindEx(T* in_pItem) {
        IteratorEx it;
        it.pPrevItem = 0;
        it.pItem = m_pFirst;
        while (it.pItem != 0 && it.pItem != in_pItem) {
            it.pPrevItem = it.pItem;
            it.pItem = it.pItem->pNextItem;
        }
        return it;
    }
    void RemoveItem(T* in_pItem, T* in_pPrevItem) {
        T* pNext = in_pItem->pNextItem;
        if (in_pItem == m_pFirst) {
            m_pFirst = pNext;
        } else {
            in_pPrevItem->pNextItem = pNext;
        }
        if (in_pItem == m_pLast) {
            m_pLast = in_pPrevItem;
        }
    }
    void Remove(T* in_pItem) {
        IteratorEx it = FindEx(in_pItem);
        if (it.pItem != 0) {
            RemoveItem(it.pItem, it.pPrevItem);
        }
    }

    T* m_pLast;
    T* m_pFirst;
};

// lbl_71011CB0D8 (unit_7100A1F7E0's .bss): the voices whose source is not ready yet (fn_7100A9B2C0 takes them out;
// fn_7100A22760 deletes the rest). Proposed name (lead: the SDK's CAkLEngineCmds::m_listSrcsNotConnected).
extern LEngineList<TUnk_E5F870> g_lengineVoicesNotConnected;
class TUnk_E5BE80;  // unit_7100979E10.h
// Tries to start in_pVoice for in_pCtx (TUnk_E5F870::fn_7100AC55F0): AK_FormatNotReady leaves it waiting in
// g_lengineVoicesNotConnected; otherwise it leaves that list and is added (fn_7100A9AB20) or deleted (AK_Fail).
// Called by the voice manager's fn_7100A221E0 with the context's m_pSourceNode (role inferred from the body).
AKRESULT fn_7100A9B2C0(TUnk_E5BE80* in_pCtx, TUnk_E5F870* in_pVoice);

// The voice-graph jobs' shared indexes (lbl_71011CBB40): set to the voice count, each job takes the next voice by
// counting one down. fn_7100A9E450 passes the first (slot argument 10), the ProcessHwVoices job the second (11). The
// names are not the original's.
struct TUnk_1CBB40 {
    AkInt32 m_iNextVoice;    // +0x0
    AkInt32 m_iNextHwVoice;  // +0x4
};

extern TUnk_A9FDF0 g_lengineVoiceMatrix;                // lbl_71011CBB00: the bit matrix Init sizes 0x40 x 0x40
extern LEngineArray<TUnk_E5F2D0*, 5> g_lengineNodes;    // lbl_71011CBB10: the mixing nodes
extern LEngineArray<TUnk_E5F870*, 5> g_lengineVoices;   // lbl_71011CBB20: the voices
extern TUnk_E5F870** g_ppLengineHwVoices;               // lbl_71011CBB38: the voices fn_7100AD0610 sorts out
extern TUnk_1CBB40 g_lengineVoiceJobs;                  // lbl_71011CBB40
extern CAkLock g_lengineLock;                           // lbl_71011CBB50
extern LEngineArray<void*, 5> g_lengineDeferred;        // lbl_71011CBB78 (element type not recovered)

// Initializes the lower engine's software side (the platform output, the stream manager's checks, ...): AK_Fail
// (2) stops fn_7100AD0310 before the hardware voices' init (role inferred; not written).
AKRESULT fn_7100A98850();
// Terms the lower engine: frees its node, voice and deferred lists, then deletes the platform output (fn_7100AD0480;
// fn_7100AD0460 calls it; role inferred from the body, the SDK's CAkLEngine::Term).
void fn_7100A988F0();
// Empty functions nothing references (their callers were compiled out; roles unproven).
void fn_7100A99A70();
void fn_7100A99A80();
void fn_7100A9D710();
// True when jobs of type 1 may run on more than one worker (role unproven).
bool fn_7100A99AA0();
// Deletes every voice of g_lengineVoices (fn_7100A228D0), then fn_7100A99BA0 and fn_7100A22760 (role unproven).
void fn_7100A99AE0();
// Adds a voice to g_lengineVoices (sorted by its source's slot 30 value) after restarting its pitch node when its
// first source ended (TUnk_E5F870::fn_7100AC7780), then connects it (fn_7100A9AE20): AK_Success; else the voice is
// deleted (fn_7100A228D0) and AK_Fail (roles inferred from the body).
AKRESULT fn_7100A9AB20(TUnk_E5F870* in_pVoice);
// Connects a voice to its output buses (not written; role unproven).
void fn_7100A9AE20(TUnk_E5F870* in_pVoice);
// Destroys the lower engine's nodes, last first (pool 5), and empties g_lengineNodes (not written; role unproven).
void fn_7100A99BA0();
// Processes a mixing node that has an output (size 0x10D0; not written).
void fn_7100A989A0(TUnk_E5F2D0* in_pNode, TUnk_A3FA40* in_pOutput);
// Processes a voice of the voice graph (not written).
void fn_7100A9DBA0(TUnk_E5F870* in_pVoice);
// Splits in_uCount voices of in_ppVoices over at most fn_7100A214F0(1) "VoiceGraph" jobs of slot argument in_uArg
// that count io_pIndex down; answers the job that waits for them. in_dependency is not read.
AkJobResult fn_7100A9EA40(AkJobResult in_dependency, TUnk_E5F870** in_ppVoices, AkInt32* io_pIndex,
                          AkUInt32 in_uCount, AkUInt32 in_uArg);
// The voice jobs, and the job again ("CAkLEngine::ProcessHwVoices") while fn_7100AD0610 asks for it.
AkJobResult fn_7100A9EB70(AkUInt32 in_uArg);
// Node in_uIndex of g_lengineNodes: processed now, or by a job after the one it waits for.
AkJobResult fn_7100A9EDC0(AkUInt32 in_uIndex);

// lbl_71011CBB70: a mode of the lower engine: 2 stays (fn_7100A9A6D0 sets it), else fn_7100A9A6F0 sets 2 or 1;
// fn_7100A9C300 walks the nodes while it is set (proposed name, role unproven).
extern AkUInt32 g_uLengineMode;
// The bus's callers (TUnk_E59980::fn_7100A011B0, fn_7100A012F0) pass the node's m_key in w0; the body never reads it.
void fn_7100A9A6D0(AkUInt32 in_key);
void fn_7100A9A6F0(bool in_bFull);
// lbl_71011CBB30: the "CAkLEngine::ReleaseBuffersAndFeedback" job calls the nodes' fn_7100AC0640 when it is set;
// lbl_71011CBB31: fn_7100A9E780 makes no bus graph when it is set (proposed names, roles unproven).
extern bool g_bLengineReleaseFeedback;
extern bool g_bLengineSkipBusGraph;
// The "AK BusTask Graph": a job per node of g_lengineNodes (fn_7100A9EDC0), each waiting for the nodes that feed it
// (g_lengineVoiceMatrix) and, when the bus edges do not cover its inputs, for in_dependency; then the
// "CAkLEngine::ReleaseBuffersAndFeedback" job. in_dependency itself when there is no node or g_bLengineSkipBusGraph.
AkJobResult fn_7100A9E780(AkJobResult in_dependency);
// lbl_71011CBB48: set by fn_7100A9E450 when it makes the voice jobs, cleared by the SoftwarePerformEpilogue and
// ReleaseBuffersAndFeedback jobs (proposed name, role unproven).
extern bool g_bLengineVoiceJobsStarted;
// Sorts the voices for fn_7100A9E450 (not written): the software range ends before *out_puFirst / *out_puEnd (-1 when
// unbounded), *out_pbJoin asks for the "CAkLEngine::JoinSwHwVoices" job (roles unproven).
void fn_7100A9DF80(bool in_bSoftware, AkUInt32* out_puFirst, AkUInt32* out_puEnd, bool* out_pbJoin);
// The "CAkLEngine::PostRunVpls" job's work (not written).
void fn_7100A9DD20();
// Makes the voice jobs of a frame: the hardware sources' pre-process, the voice graph (software voices when
// in_bSoftware), the hardware voices, their post-process, and "CAkLEngine::PostRunVpls" after all of them.
AkJobResult fn_7100A9E450(bool in_bSoftware);

// Run each frame before the voice jobs (not written; roles unproven).
void fn_7100A9C720();
// The "CAkLEngine::SoftwarePerformEpilogue" job's last call (not written; role unproven).
void fn_7100A9DA40();
// The epilogue job's voice clean-up: every voice gets fn_7100AC86D0 and fn_7100AC7F40 (and fn_7100ACA320 or
// fn_7100AC86C0 by state), those with m_eReleaseState 2 leave the list and go to fn_7100A228D0; then
// g_ppLengineHwVoices is cleared (role inferred).
void fn_7100A9ECA0();

// Starts a frame's software pipeline (inferred the SDK's CAkLEngine software perform; its job name
// "CAkLEngine::SoftwarePerformEpilogue"): notes the frame tick, prepares the devices, makes the voice jobs
// (fn_7100A9E450; software voices unless the output is in state 2 and not signaled), the bus graph after them when
// software, and the epilogue job last: voice clean-up, the first starved device sink's report, fn_7100A404E0.
AkJobResult fn_7100A9DE40();

class TUnk_A2AB10;  // AkAudiolib/Common/AkHashTable.h
// The node of g_lengineNodes whose m_output equals in_key (device, id and object), null when none (fn_7100A3B300
// asks with a key fn_7100A2A730 made; role inferred).
TUnk_E5F2D0* fn_7100A9B3A0(const TUnk_A2AB10& in_key);

#endif
