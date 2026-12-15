#ifndef UNIT_7100A34280_H
#define UNIT_7100A34280_H

#include "AK/SoundEngine/Common/IAkPlugin.h"

// Wwise (Audiokinetic) code of unit_7100A34280 with no symbols: only what other units call so far.

class TUnk_A4BE10;
class TUnk_E54410;
class TUnk_A6AAE0;
struct TUnk_9FA500Record;
class TUnk_A39CA0;
class TUnk_A35840;  // unit_7100A35800.h
struct TUnk_SwitchRtpcKey;  // unit_7100A13620.h

// What fn_7100A34460 takes first (0x18 bytes, built in place by its callers): the node, the part of it (or of its
// layer) that holds the entries, and a kind (0 from the node root's slot 46 and the layer container's, 2 from the
// bus's). Role names, not the original's.
struct TUnk_A34460Subscriber {
    TUnk_A34460Subscriber(TUnk_A4BE10* in_pNode, TUnk_E54410* in_pOwner, AkUInt32 in_eKind)
        : m_pNode(in_pNode), m_pOwner(in_pOwner), m_eKind(in_eKind) {}

    TUnk_A4BE10* m_pNode;   // +0x0
    TUnk_E54410* m_pOwner;  // +0x8
    AkUInt32 m_eKind;       // +0x10 (role unproven)
};

// The object behind lbl_71011CA668 (g_pRenderHook; named after its global): both members forward to the object at its
// +0x0. The name is not the original's.
class TUnk_1CA668 {
public:
    // Runs the engine's fn_7100A35500 when there is one (the sound engine's term fn_71009D1AC0 calls it).
    void fn_7100A34280();
    void fn_7100A34B80();  // passes g_uNumSamplesPerFrame to fn_7100A35840 (the ProcessAllCommands job)
    void fn_7100A34BA0();  // forwards to fn_7100A36B00 (the EndRender job)
    // Empty (fn_7100A34EA0 is a bare return): the modulator's fn_7100A2CDE0 calls it with its id, the dropped
    // context's key and a null third argument (type not recovered).
    void fn_7100A34EA0(AkUInt32 in_id, TUnk_SwitchRtpcKey* in_pKey, const void* in_pUnused);
    // Hands in_params to in_pEntries' entries for in_subscriber (0x9C bytes, not written; the node root's slot 46,
    // the bus's and the layer container's call it; lead, inferred: the SDK's CAkModulatorMgr::Trigger).
    void fn_7100A34460(const TUnk_A34460Subscriber& in_subscriber, TUnk_A6AAE0* in_pEntries,
                       const TUnk_9FA500Record& in_params, TUnk_A39CA0* io_pData);
    // The same for the switch group in_groupID of a kind-4 group (0x1FC bytes, not written; fn_7100A34460 calls it for
    // its kind-4 entries, the layer container's slot 46 for a layer's group).
    void fn_7100A34600(const TUnk_A34460Subscriber& in_subscriber, AkUInt32 in_groupID,
                       const TUnk_9FA500Record& in_params, TUnk_A39CA0* io_pData);

    TUnk_A35840* m_pEngine;  // +0x0: every member forwards to it (role name)
};

// Looks in_id up in the index at g_pIndex +0x2C8 (under its read lock) and answers the found object's bool at +0x94
// (false when none; the reference taken for the read is dropped again). Free: no object is passed.
bool fn_7100A34A00(AkUInt32 in_id);

#endif
