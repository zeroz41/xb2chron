#ifndef UNIT_71009D4A80_H
#define UNIT_71009D4A80_H

#include "AK/SoundEngine/Common/IAkPlugin.h"
#include "AkAudiolib/Common/AkHashTable.h"  // TUnk_A29DC0
#include "unit_71009F6DB0.h"                // TUnk_9FA300, TUnk_A70410, TUnk_9FAD10Out
#include "unit_7100A64F90.h"                // AkNodePool4HybridArray
#include "unit_7100A70AE0.h"                // SpatialListedComponent

// Wwise (Audiokinetic) 2024.1 code of unit_71009D4A80 with no symbols, no RTTI. The class and field names are not the
// original's.

class TUnk_E601B8;
class TUnk_E60148;

// The ids of the game objects whose listener changed since the last pass (sorted; fn_71009D4E80 hands them to the
// registry and empties it). Proposed name for lbl_71011CAA90 (in unit_71009CF7B0's .bss by the split).
extern AkNodePool4HybridArray<AkUInt64, 0x10> g_listenerChangedIDs;

// Hands lbl_71011CAA90 to g_pObjectRegistry's fn_7100A69B20 when its count (+0x18) is not 0 (the ProcessPlayCmds job;
// role unproven).
void fn_71009D4E80();

// Empties lbl_71011CAA90 (giving its block back) and deletes the shared TUnk_E59930 (lbl_71011CACD0), clearing it
// (no code reference found; inferred a term step of the listener side, role unproven).
void fn_71009D4DD0();

// An empty function at the start of the unit (no code or data reference; role unknown).
void fn_71009D4A80();

class TUnk_E5D3F0;

// The 0x78-byte record TUnk_E58128's slot 11 fills and fn_7100B0F8A0 builds (inferred: the SDK's
// AkEmitterListenerPair). Only the fields this unit reads are named; the names are not the original's.
struct TUnk_D9B00Out {
    TUnk_9FAD10Out m_emitter;  // +0x0: the emitter's transform (fn_7100B0F8A0 writes front, top, position doubles)
    AkReal32 m_fDistance;      // +0x30: fn_71009D9730 divides it by the scaling
    // +0x34 / +0x38: the fast arc cosines fn_71009D9770 stores, of the emitter's front against the direction to the
    // listener and of the listener's front against the direction to the emitter (inferred fEmitterAngle /
    // fListenerAngle)
    AkReal32 m_fEmitterAngle;
    AkReal32 m_fListenerAngle;
    AkUInt8 pad_3C[0x24];
    AkReal32 m_fScaling;       // +0x60: the scaling fn_71009D9730 applied
    AkUInt8 pad_64[0xC];
    // +0x70: the listener's game object id (TUnk_E57D28::fn_71009D0CE0 looks its listener component up by it;
    // inferred m_uListenerID)
    AkUInt64 m_listenerID;
};

// A listener's state as TUnk_9FA300::fn_71009FAD60 hands it out: the transform, a scaling and a flag (inferred: the
// SDK's AkListener, whose constructor sets scalingFactor 1 and bSpatialized). The constructor makes it non-POD: a
// copy moves only its 0x35 bytes of data, not the tail padding, as fn_71009FAD60 does. The names are not the original's.
struct TUnk_9FAD60Out {
    TUnk_9FAD60Out() : m_fScaling(1.0f), m_bFlag(true) {}

    TUnk_9FAD10Out m_transform;  // +0x0
    AkReal32 m_fScaling;         // +0x30
    bool m_bFlag;                // +0x34 (role unproven)
};

// The listener component of a game object (table lbl_7100E58100, 0xA0 bytes; its listed base's table is
// lbl_7100E581B8 with list lbl_71011CAA60): a transform with its rotation rows, a scaling and an optional game object
// whose first position it follows. Every change adds the game object's id to lbl_71011CAA90. Inferred: the SDK's
// listener component; the name is not the original's.
class TUnk_E58100 : public SpatialListedComponent<TUnk_E58100> {
public:
    TUnk_E58100();           // fn_71009D4A90
    virtual ~TUnk_E58100();  // fn_71009D4CE0 (D0 fn_71009D4DA0)
    // Slot 2: takes the transform and the scaling of the game object's first position when it has one; AK_Success.
    AKRESULT fn_71009DA480(AkUInt64 in_id) override;

    // Sets the transform and its rotation rows, then marks the game object (AK_Success).
    AKRESULT fn_71009D4C00(const TUnk_9FAD10Out& in_transform);
    // Sets m_fScaling, then marks the game object (AK_Success).
    AKRESULT fn_71009D4CA0(AkReal32 in_fScaling);
    // Follows in_pObj's first position (reference counted; registered with fn_7100A66710), then marks the game object.
    void fn_71009D4FD0(TUnk_A70410* in_pObj);
    void fn_71009D4D90();  // fn_71009D4FD0(null)
    // The position: the followed object's first position when there is one, else the transform's.
    TUnk_9FAD10Pos fn_71009D50F0();
    TUnk_A70410* fn_71009D5120();  // m_pFollowed
    // The distance from the transform's position to the followed object's first position (0 without one).
    AkReal32 fn_71009D5130();
    // Recomputes every listed listener's rotation rows from its transform and marks its game object.
    static void fn_71009D4EE0();
    // The listener component of the registered game object in_id (its component slot 3, +0x20), or null.
    static TUnk_E58100* fn_71009D4E50(AkUInt64 in_id);
    // The rotation rows (m_matrix) of in_id's listener component, or null (fn_7100A553E0).
    static AkReal32* fn_71009D4F70(AkUInt64 in_id);
    // Scales out_pair's distance by the listener's scaling, times in_pEmitter's when the emitter is another game
    // object, and keeps that scaling in the pair (fn_7100B0F8A0, for an emitter flagged at +0xBA).
    void fn_71009D9730(TUnk_E5D3F0* in_pEmitter, TUnk_D9B00Out& io_pair, AkReal32 in_fDistance);
    // Fills io_pair's distance (to the followed object's first position when it follows one), its two angles and its
    // scaling (fn_71009D9730) from the pair's emitter transform (callers fn_71009FB400, fn_7100A971C0, fn_7100B0F8A0;
    // inferred the SDK's listener ray computation; not written: wip near miss in lane v163).
    void fn_71009D9770(TUnk_E5D3F0* in_pEmitter, TUnk_D9B00Out& io_pair);
    // The azimuth and elevation of in_pair's emitter in the listener's rotation rows (0, 0 at no distance; the distance
    // from its own position when it follows an object); callers TUnk_E57D28::fn_71009D0CE0 (the global plug-in
    // context), fn_7100A977A0. Inferred the SDK's listener-relative spherical coordinates (not written: lane v163 wip).
    void fn_71009D94C0(const TUnk_D9B00Out& in_pair, AkReal32& out_fAzimuth, AkReal32& out_fElevation);

    // The rows of the rotation (side = top x front, top, front).
    void UpdateMatrix(const TUnk_9FAD10Out& in_transform) {
        AkReal32 x = in_transform.m_orientationTop[1] * in_transform.m_orientationFront[2] -
                     in_transform.m_orientationTop[2] * in_transform.m_orientationFront[1];
        AkReal32 y = in_transform.m_orientationTop[2] * in_transform.m_orientationFront[0] -
                     in_transform.m_orientationTop[0] * in_transform.m_orientationFront[2];
        AkReal32 z = in_transform.m_orientationTop[0] * in_transform.m_orientationFront[1] -
                     in_transform.m_orientationTop[1] * in_transform.m_orientationFront[0];
        m_matrix[0][0] = x;
        m_matrix[0][1] = y;
        m_matrix[0][2] = z;
        m_matrix[1][0] = m_listener.m_transform.m_orientationTop[0];
        m_matrix[1][1] = m_listener.m_transform.m_orientationTop[1];
        m_matrix[1][2] = m_listener.m_transform.m_orientationTop[2];
        m_matrix[2][0] = m_listener.m_transform.m_orientationFront[0];
        m_matrix[2][1] = m_listener.m_transform.m_orientationFront[1];
        m_matrix[2][2] = m_listener.m_transform.m_orientationFront[2];
    }

    void* m_pBlock;      // +0x20: a pool-4 block the destructor gives back (role unproven)
    AkUInt64 m_uAuxA;    // +0x28: 0 from the constructor (role unproven)
    AkUInt64 m_uAuxB;    // +0x30: 0 from the constructor (role unproven)
    AkUInt32 m_uAuxC;    // +0x38: 0 from the constructor (role unproven)
    AkReal32 m_matrix[3][3];        // +0x3C: identity from the constructor
    // +0x60: the transform (front (0,0,1), top (0,1,0) from the constructor), the scaling (1.0) and the flag (1) at
    // +0x90 / +0x94, copied out as one record by fn_71009FAD60
    TUnk_9FAD60Out m_listener;
    TUnk_A70410* m_pFollowed;       // +0x98: the game object whose first position it follows (role name)
};

// The mixer-input context (table lbl_7100E58128, 16 slots and no destructors; 0x18 bytes on fn_71009D9390's stack,
// handed to the client with the type-0x10 callback): answers for a connection of the voice graph and its voice
// context. Inferred: the SDK's IAkMixerInputContext implementation (slot order GetVoiceInfo, GetGameObjectInfo,
// GetAudioNodeID, GetUserData, SetUserData, GetCenterPerc, GetSpeakerPanningType, GetPannerPosition,
// HasListenerRelativeRouting, Get3DPositionType, GetNum3DPositions, Get3DPosition, GetSpread, GetFocus,
// GetMaxAttenuationDistance, Get3DSpatializationMode). The name is not the original's.
struct TUnk_D9B00Out;  // the 0x78-byte record slot 11 fills (inferred: the SDK's AkEmitterListenerPair)
struct TUnk_E58128Pos {
    AkReal32 X;
    AkReal32 Y;
    AkReal32 Z;
};
class TUnk_E58128 {
public:
    virtual TUnk_E601B8* fn_71009D9960();  // slot 0: the connection's voice information
    virtual TUnk_E60148* fn_71009D9970();  // slot 1: the connection's game-object information
    virtual AkUInt32 fn_71009D9980();      // slot 2: the connection's m_uState
    virtual void* fn_71009D9990();         // slot 3: the connection's m_pUserData
    virtual void fn_71009D99A0(void* in_pUserData);  // slot 4
    virtual AkReal32 fn_71009D99B0();      // slot 5: m_fCenterPct * 0.01
    virtual AkUInt32 fn_71009D99D0();      // slot 6: m_ePanningType
    // Slot 7: m_fPannerPos * 0.01, each clamped to -1..1.
    virtual void fn_71009D99E0(TUnk_E58128Pos& out_position);
    virtual bool fn_71009D9A40();          // slot 8: m_bTrackable
    // Slots 9 and 15 answer 8-bit values (the original loads the 16-bit field's low byte alone: ldrb).
    virtual AkUInt8 fn_71009D9A50();       // slot 9: m_eKind
    virtual AkUInt32 fn_71009D9A60();
    virtual AKRESULT fn_71009D9B00(AkUInt32 in_uIndex, TUnk_D9B00Out& out_rPair);
    virtual AkReal32 fn_71009D9BF0(AkUInt32 in_uIndex);
    virtual AkReal32 fn_71009D9D20(AkUInt32 in_uIndex);
    // Slot 14: the voice context's node's slot 35.
    virtual bool fn_71009D9E50(AkReal32& out_fMaxDistance);
    virtual AkUInt8 fn_71009D9E70();       // slot 15: m_eSpatialMode

    TUnk_A29DC0* m_pConnection;  // +0x8 (the name is not the original's)
    TUnk_9FA300* m_pCtx;         // +0x10: m_pConnection's owner's voice context (the name is not the original's)
};

#endif
