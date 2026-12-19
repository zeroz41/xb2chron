#ifndef UNIT_7100A6C1C0_H
#define UNIT_7100A6C1C0_H

#include "AK/SoundEngine/Common/IAkPlugin.h"

// Wwise (Audiokinetic) code of unit_7100A6C1C0 with no symbols or RTTI; the names are not the original's.

class TUnk_A0B2C0;
class TUnk_A4BE10;
class TUnk_A70410;  // unit_71009F6DB0.h (the game object)

// The object TUnk_A6C5A0 keeps at +8 and per key (handed out by fn_7100A6C680); its layout is in unit_7100A02D00.h, next to the
// entry list it holds.
struct TUnk_A6C680;
struct TUnk_A0B8D0Entry;
struct TUnk_A0B8D0;
template <typename T>
struct AkNodeArray;  // unit_7100A48490.h
struct TUnk_A6C5A0Map;  // unit_7100A48490.h (after AkNodeArray)

// One entry of TUnk_A6C5A0's map: the object for one key (game object). Role names, not the original's.
struct TUnk_A6C5A0Item {
    const void* m_pKey;        // +0x0
    TUnk_A6C680* m_pObject;    // +0x8 (pool 4)
};

// A member that follows a TUnk_A0B2C0 (0x18 bytes: the TUnk_A0B2C0 it serves at +0, an object of its own at +8). A
// member of TUnk_E5A830 (unit_7100A02D00) at +0xB0 and of the node root TUnk_A4BE10 (unit_7100A48490) at +0xB0; both
// destructors call fn_7100A6C5A0 out of line. Named after its destructor; the name is not the original's.
class TUnk_A6C5A0 {
public:
    TUnk_A6C5A0(TUnk_A0B2C0* in_pOwner) : m_pOwner(in_pOwner), m_pTarget(0), m_pMap(0) {}
    ~TUnk_A6C5A0();  // fn_7100A6C5A0
    // The object at +8, made when in_bCreate (keys compared by address; TUnk_E5A830 passes null for both).
    TUnk_A6C680* fn_7100A6C680(const void* in_pKey1, const void* in_pKey2, bool in_bCreate);
    // Sets entry in_index of the object at +8; true on a change.
    bool fn_7100A6D120(AkUInt8 in_index, AkUInt32 in_id, bool in_bFlag);
    // Entry in_index of the object at +8 (TUnk_E5A830 passes null as the key), or null.
    TUnk_A0B8D0Entry* fn_7100A6D080(AkUInt8 in_index, const void* in_pKey);
    // What the node root's slot 65 answers for in_pKey: the entry list of the object kept for the key at +0x10, else
    // +0x8's, else the owner's block's.
    TUnk_A0B8D0* fn_7100A6D000(const void* in_pKey);
    // Entry in_index's value for in_pNode: the node's own value of property 0x30 | in_index << 8 (fn_7100A4B320,
    // converted), else m_value of fn_7100A6D080's entry for in_pGameObj. TUnk_A4BE10::fn_7100A51290 forwards to it.
    // The keys are game objects: the node's value is asked for in_pGameObj's TUnk_SwitchRtpcKey.
    AkInt32 fn_7100A6CE60(AkUInt8 in_index, TUnk_A70410* in_pGameObj, TUnk_A4BE10* in_pNode);
    // The node's own value of property 0x31 (fn_7100A4B320, converted), else the list flag of the object kept for
    // in_pGameObj, else +0x8's, else the owner's (TUnk_A4BE10::fn_7100A4EF80 forwards to it).
    AkInt32 fn_7100A6CD20(TUnk_A70410* in_pGameObj, TUnk_A4BE10* in_pNode);
    // Sets the list flag of the object at +8 and of every object in the map; AK_Success.
    AKRESULT fn_7100A6D240(bool in_bFlag);
    // As fn_7100A6D240, *out_pbChanged true when one of them had the other value.
    AKRESULT fn_7100A6D2A0(bool in_bFlag, bool* out_pbChanged);
    // Sets m_value of entry in_index of the object at +8 and of every object in the map (added when in_bValue);
    // AK_InsufficientMemory when one cannot be added, *out_pbChanged true when one changed.
    AKRESULT fn_7100A6D360(AkUInt8 in_index, bool in_bValue, bool* out_pbChanged);
    // fn_7100A6D360 without the change flag.
    AKRESULT fn_7100A6D330(AkUInt8 in_index, bool in_bValue);
    // Makes the lists of the object at +8 and of every object in the map take over in_pList; true on a change.
    bool fn_7100A6D4E0(const TUnk_A0B8D0* in_pList);

    TUnk_A0B2C0* m_pOwner;   // +0x0
    TUnk_A6C680* m_pTarget;  // +0x8 (the name is not the original's)
    // +0x10: the objects per key, made on demand from pool 4 (the name is not the original's)
    TUnk_A6C5A0Map* m_pMap;
};

// Sets the sound engine's buffer settings: g_uSampleRate, g_uNumSamplesPerFrame, the buffer tick and its quarter
// g_uQuarterBufferTickMs and two derived counts (inferred AkAudioLibSettings::SetAudioBufferSettings; not written).
void fn_7100A6D590(AkUInt32 in_uSampleRate, AkUInt32 in_uNumSamplesPerFrame);
// Set by fn_7100A6D590: 128 samples at 48 kHz scaled to the sample rate, rounded up to a multiple of 8, and the number
// of those blocks in a frame (proposed names for lbl_7100E90108 / lbl_7100E90104; not the original's).
extern AkUInt32 g_uSamplesPerSubFrame;
extern AkUInt16 g_uSubFramesPerFrame;

#endif
