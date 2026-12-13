#ifndef UNIT_7100A987D0_H
#define UNIT_7100A987D0_H

#include "AK/SoundEngine/Common/IAkPlugin.h"

// Wwise (Audiokinetic) code of unit_7100A987D0 with no symbols or RTTI; the names are not the original's.

// Three calls TUnk_E5A830 (unit_7100A02D00) makes with its plug-in id (+0x30) and its index id (+0x10): each walks the
// list at lbl_71011CB458+0x10. Arguments as the callers pass them; roles unproven.
void fn_7100A9A720(AkUInt32 in_pluginID, AkUInt32 in_id, AkUInt8 in_index);
void fn_7100A9A7A0(AkUInt32 in_pluginID, AkUInt32 in_id, bool in_bFlag);
void fn_7100A9A820(AkUInt32 in_pluginID, AkUInt32 in_id, AkUInt8 in_index, AkUInt8 in_value);
// The bus node's slot 2 (TUnk_E59980, unit_71009F7060) hands it its id and both slot arguments: it walks the lower
// engine's nodes (g_lengineNodes) whose bus id is in_busID (role unproven).
void fn_7100A9A5E0(AkUInt32 in_busID, AkUInt8 in_index, const void* in_pData);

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

// A growable array of the lower engine (items, length, reserved; its blocks come from pool 5 and the engine's term
// gives them back). No destructor: the static initializer only clears the three. Inferred: the SDK's AkArray; the
// name is not the original's.
template <typename T>
struct LEngineArray {
    LEngineArray() : m_pItems(0), m_uLength(0), m_uReserved(0) {}

    T* m_pItems;
    AkUInt32 m_uLength;
    AkUInt32 m_uReserved;
};

// A voice of the lower engine's voice list (lbl_71011CBB20; its type is not recovered). Named after that global; the
// names are not the original's.
class TUnk_1CBB20Item {
    AkUInt8 pad_0[0x13C];

public:
    AkUInt32 m_eState;  // +0x13C: the voice-graph jobs process the voices in state 0x2B (role unproven)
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

#endif
