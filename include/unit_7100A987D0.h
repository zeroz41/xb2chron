#ifndef UNIT_7100A987D0_H
#define UNIT_7100A987D0_H

#include "AK/SoundEngine/Common/IAkPlugin.h"
#include "AK/Tools/NX/AkPlatformFuncs.h"

// Wwise (Audiokinetic) code of unit_7100A987D0 with no symbols or RTTI; the names are not the original's.

// Three calls TUnk_E5A830 (unit_7100A02D00) makes with its plug-in id (+0x30) and its index id (+0x10): each walks the
// list at lbl_71011CB458+0x10. Arguments as the callers pass them; roles unproven.
void fn_7100A9A720(AkUInt32 in_pluginID, AkUInt32 in_id, AkUInt8 in_index);
void fn_7100A9A7A0(AkUInt32 in_pluginID, AkUInt32 in_id, bool in_bFlag);
void fn_7100A9A820(AkUInt32 in_pluginID, AkUInt32 in_id, AkUInt8 in_index, bool in_bValue);
// The bus node's slot 2 (TUnk_E59980, unit_71009F7060) hands it its id and both slot arguments: it walks the lower
// engine's nodes (g_lengineNodes) whose bus id is in_busID (role unproven).
void fn_7100A9A5E0(AkUInt32 in_busID, AkUInt8 in_index, const void* in_pData);
// The bus node's slots 32..34 (TUnk_E59980) hand them its id and their arguments: each walks the lower engine's nodes
// of bus in_busID, all of them or those of in_pGameObj (its m_id against the node's; roles unproven).
class TUnk_A70410;
void fn_7100A9A040(AkUInt32 in_busID, bool in_bFlag, TUnk_A70410* in_pGameObj);
void fn_7100A9A140(AkUInt32 in_busID, AkUInt32 in_uValue, bool in_bFlag, TUnk_A70410* in_pGameObj);
void fn_7100A9A240(AkUInt32 in_busID, TUnk_A70410* in_pGameObj);
// The bus node's slot 28 (TUnk_E59980) hands it its id, the property id and the value: fn_71009FA770 on the contexts
// of the lower engine's nodes of bus in_busID (roles unproven).
void fn_7100A9A340(AkUInt32 in_busID, AkUInt32 in_id, AkReal32 in_fValue);

// The ProcessPlayCmds job calls it every iteration (walks lbl_71011CBB10 when lbl_71011CBB70 is set; role unproven).
void fn_7100A9C300();

// The lower engine (inferred: the SDK's CAkLEngine, whose names the job names in this unit carry:
// "CAkLEngine::ProcessHwVoices", "CAkLEngine::SoftwarePerformEpilogue"). Its functions stay fn_<addr> until evidence
// names them; the globals below have proposed names (not the original's).

class AkJobResult;      // AkAudiolib/Common/AkHashTable.h
class CAkLock;          // AK/Tools/Common/AkLock.h
class TUnk_A9FDF0;      // unit_7100A9FDC0.h
class TUnk_E5F2D0;      // unit_7100ABA820.h
struct TUnk_A3FA40;     // unit_7100ABA820.h
class TUnk_E5FD28;      // unit_7100ACC4D0.h: the voice pipeline's source nodes

// A growable array of the lower engine (items, length, reserved; its blocks come from pool 5 and the engine's term
// gives them back). No destructor: the static initializer only clears the three. Inferred: the SDK's AkArray; the
// name is not the original's.
template <typename T>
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
};

// A voice of the lower engine's voice list (lbl_71011CBB20; its type is not recovered). Named after that global; the
// names are not the original's. The voices (TUnk_E5BE80) keep theirs as m_pSourceNode (inferred: the SDK's
// CAkVPLSrcCbxNode, which both CAkLEngine's source list and CAkPBI::m_pCbx hold): fn_7100AC9420, which the voice's
// fn_7100A43E70 calls on it, reads m_pSource at +0xD0 as the list's voices do.
class TUnk_1CBB20Item {
public:
    // What m_outputs' entries point to (type not recovered; the names are not the original's).
    struct Output {
        AkUInt8 pad_0[0xDA];
        AkUInt16 m_uValue;  // +0xDA: set by fn_7100AC9320 and fn_7100AC9420 (role unproven)
    };
    // An entry of m_outputs (16 bytes): sorted by the 8-bit key (the names are not the original's).
    struct OutputEntry {
        AkUInt8 m_key;
        Output* m_pOutput;  // +0x8
    };

    // What the voice's forwarders call (fn_7100A45820, fn_7100A43E50, fn_7100A43E70, fn_7100A45830; roles unproven):
    // fn_7100AC88A0 adds or removes the entry of in_uID (an id of -1 is ignored); fn_7100AC9320 sets in_uValue on
    // the entry of in_uID's output.
    void fn_7100AC88A0(AkUInt32 in_uID);
    void fn_7100AC9320(AkUInt32 in_uID, AkUInt16 in_uValue);
    void fn_7100AC9420();
    void fn_7100AC9B20();

    // Sends the hardware source's commands (fn_7100ACA140, unit_7100ABA820; the PostProcess job calls it for each
    // voice whose source's slot 31 answers 1; role unproven).
    void fn_7100ACA140();

    // Slot 0 (the class has a table: fn_7100A228D0 runs slot 0 before giving the voice back to pool 5; body not
    // written).
    virtual ~TUnk_1CBB20Item();
    // Hands in_uArg to both sources' slot 12, deletes the first (pool 5), runs fn_7100AC91A0, sets bit 0 of +0x58,
    // then does the same for the second (unit_7100ABA820, not written; role unproven).
    void fn_7100AC54B0(AkUInt32 in_uArg);

private:
    AkUInt8 pad_8[0xA0];

public:
    LEngineKeyArray<OutputEntry, AkUInt8> m_outputs;  // +0xA8 (role unproven; the name is not the original's)

private:
    AkUInt8 pad_B8[0x18];

public:
    // +0xD0 / +0xD8: the voice's sources (fn_7100ACA140 calls TUnk_E5FD28's slots 23, 30 and 33 on them; the second
    // may be null; inferred the SDK's CAkVPLSrcCbxNode sources; the names are not the original's).
    TUnk_E5FD28* m_pSource;
    TUnk_E5FD28* m_pNextSource;

    // The part at +0x110 fn_7100AC7F40 and fn_7100ACA320 take; its +0x2C is the voice's state (the names are not
    // the original's).
    struct VoiceState {
        // +0x0: tested non-null before the +0xB8 node's fn_7100ACEDB0 runs (role unproven; the name is not the
        // original's)
        void* m_pData;
        AkUInt8 pad_8[0x24];
        AkUInt32 m_eState;  // +0x13C of the voice: the voice-graph jobs process the voices in state 0x2B (role unproven)
    };

    // fn_7100ACA320, fn_7100AC86C0 (calls slot 3 of the object at +0x70), fn_7100AC86D0, fn_7100AC7F40 (all
    // unit_7100ABA820): the "CAkLEngine::SoftwarePerformEpilogue" job's clean-up calls them on every voice: the first
    // in state 0x2E, the second unless in state 0x2C or 0x2E (roles unproven).
    void fn_7100ACA320(VoiceState* in_pState);
    void fn_7100AC86C0();
    void fn_7100AC86D0();
    void fn_7100AC7F40(VoiceState* in_pState);

private:
    AkUInt8 pad_E0[0x8];

public:
    AkUInt32 m_eReleaseState;  // +0xE8: 2 when the epilogue removes the voice from the list (role unproven)

private:
    AkUInt8 pad_EC[0x24];

public:
    VoiceState m_state;  // +0x110
};

// The voice-graph jobs' shared indexes (lbl_71011CBB40): set to the voice count, each job takes the next voice by
// counting one down. fn_7100A9E450 passes the first (slot argument 10), the ProcessHwVoices job the second (11). The
// names are not the original's.
struct TUnk_1CBB40 {
    AkInt32 m_iNextVoice;    // +0x0
    AkInt32 m_iNextHwVoice;  // +0x4
};

extern TUnk_A9FDF0 g_lengineVoiceMatrix;                // lbl_71011CBB00: the bit matrix Init sizes 0x40 x 0x40
extern LEngineArray<TUnk_E5F2D0*> g_lengineNodes;       // lbl_71011CBB10: the mixing nodes
extern LEngineArray<TUnk_1CBB20Item*> g_lengineVoices;  // lbl_71011CBB20: the voices
extern TUnk_1CBB20Item** g_ppLengineHwVoices;           // lbl_71011CBB38: the voices fn_7100AD0610 sorts out
extern TUnk_1CBB40 g_lengineVoiceJobs;                  // lbl_71011CBB40
extern CAkLock g_lengineLock;                           // lbl_71011CBB50
extern LEngineArray<void*> g_lengineDeferred;           // lbl_71011CBB78 (element type not recovered)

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
// Processes a mixing node that has an output (size 0x10D0; not written).
void fn_7100A989A0(TUnk_E5F2D0* in_pNode, TUnk_A3FA40* in_pOutput);
// Processes a voice of the voice graph (not written).
void fn_7100A9DBA0(TUnk_1CBB20Item* in_pVoice);
// Splits in_uCount voices of in_ppVoices over at most fn_7100A214F0(1) "VoiceGraph" jobs of slot argument in_uArg
// that count io_pIndex down; answers the job that waits for them. in_dependency is not read.
AkJobResult fn_7100A9EA40(AkJobResult in_dependency, TUnk_1CBB20Item** in_ppVoices, AkInt32* io_pIndex,
                          AkUInt32 in_uCount, AkUInt32 in_uArg);
// The voice jobs, and the job again ("CAkLEngine::ProcessHwVoices") while fn_7100AD0610 asks for it.
AkJobResult fn_7100A9EB70(AkUInt32 in_uArg);
// Node in_uIndex of g_lengineNodes: processed now, or by a job after the one it waits for.
AkJobResult fn_7100A9EDC0(AkUInt32 in_uIndex);

// lbl_71011CBB70: a mode of the lower engine: 2 stays (fn_7100A9A6D0 sets it), else fn_7100A9A6F0 sets 2 or 1;
// fn_7100A9C300 walks the nodes while it is set (proposed name, role unproven).
extern AkUInt32 g_uLengineMode;
void fn_7100A9A6D0();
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
