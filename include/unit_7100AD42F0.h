#ifndef UNIT_7100AD42F0_H
#define UNIT_7100AD42F0_H

#include "AK/SoundEngine/Common/IAkPlugin.h"
#include "AK/SoundEngine/unit_7100B28E90.h"
#include "AK/Tools/Common/AkLock.h"
#include "unit_71009CF7B0.h"
#include "unit_7100A66EA0.h"
#include "AkAudiolib/Common/AkHashTable.h"  // AkJobResult
#include "source/SpatialAudio/Common/AkGeometrySet.h"  // SpatialVec3f, SpatialVec3d

// Wwise (Audiokinetic) spatial-audio file after the hardware Opus file unit_7100AD1A60 (settings helpers, the manager
// job fn_7100AD43A0, the handlers fn_7100AD6D00 registers, component builders, out-of-line template instances), with
// no symbols, RTTI or donor. One file from fn_7100AD42F0 to fn_7100ADFDC0, its only _GLOBAL__sub_I: the tables of the
// lambda jobs fn_7100AD43A0 / fn_7100AD69B0 make (lbl_7100E60408 / lbl_7100E604A0) hold run slots placed after
// fn_7100ADA550 (fn_7100ADD2A0, fn_7100ADD800), and a table and its slots come from one object. It starts after the
// last in-class virtual of the Opus codec (fn_7100AD42E0, emitted at the end of its file). Type names are roles (the
// names are not the original's) and the functions stay fn_<addr>.

// An entry of the spatial manager's hash (fn_7100B15380 finds it by its key; role name, not the original's).
struct SpatialHashEntry {
    AkUInt8 pad_0[0x78];
    AkUInt64 m_key;            // +0x78
    SpatialHashEntry* m_pNext;  // +0x80: the next entry of the bucket
    AkUInt8 pad_88[0x8C];
    AkInt32 m_iLimit;  // +0x114: set by the same message as TUnk_E60678::m_iLimit (fn_7100ADA550; role unproven)
};

// What fn_7100B13DA0 takes (message 9, fn_7100AD7B70): three arrays with 16-bit counts; fn_7100B13DA0 takes them
// over and clears the fields (it frees each +0x20 entry's +0x8 pointer). The layout reads like Wwise's
// AkGeometryParams (triangles, vertices, surfaces; inferred). The names are not the original's.
struct TUnk_B13DA0 {
    void* m_pTriangles;        // +0x0
    AkUInt16 m_uNumTriangles;  // +0x8
    void* m_pVertices;         // +0x10
    AkUInt16 m_uNumVertices;   // +0x18
    void* m_pSurfaces;         // +0x20: 0x10-byte entries
    AkUInt16 m_uNumSurfaces;   // +0x28
};
// What fn_7100B142C0 takes (message 11, fn_7100AD7CD0): the set id it looks up at +0x40 (-1: none). The layout reads
// like Wwise's AkGeometryInstanceParams (a transform and scale, then the geometry set id; inferred). The names are not
// the original's.
struct TUnk_B142C0 {
    AkUInt8 pad_0[0x40];
    AkUInt64 m_geometrySetID;  // +0x40
};
// Messages 9 and 11 (fn_7100AD6D00): an id, then the parameters handed on by address.
struct TUnk_AD7B70 {
    AkUInt64 m_id;
    TUnk_B13DA0 m_params;  // +0x8
};
struct TUnk_AD7CD0 {
    AkUInt64 m_id;
    TUnk_B142C0 m_params;  // +0x8
};

// The spatial-audio manager behind lbl_71011CE678 (AkSink.cpp's unit .bss): 0x2F0 bytes from pool 9, built by
// fn_7100AD6D00 (its first 0xD0 bytes by fn_7100B15AA0). Role name, not the original's.
class SpatialManager {
public:
    // The entry keyed in_key in the hash at +0x0, or null (fn_7100B15380, AkGeometrySet.cpp's unit; its class there
    // is not known: declared here).
    SpatialHashEntry* fn_7100B15380(AkUInt64 in_key);
    // AkGeometrySet.cpp's unit, called by the message handlers fn_7100AD6D00 registers (roles unproven):
    void fn_7100B198E0(AkUInt64 in_idA, AkUInt64 in_idB, AkReal32 in_fValue);  // message 8: finds both ids
    void fn_7100B14680(AkUInt64 in_id);  // message 10: looks in_id up in the hash at +0x30
    void fn_7100B14780(AkUInt64 in_id);  // message 12
    AKRESULT fn_7100B13DA0(AkUInt64 in_id, TUnk_B13DA0* in_pParams);  // message 9 (fn_7100AD7B70)
    AKRESULT fn_7100B142C0(AkUInt64 in_id, TUnk_B142C0* in_pParams);  // message 11 (fn_7100AD7CD0)
    void fn_7100B15950(AkUInt64 in_idA, AkUInt64 in_idB, AkReal32 in_fValue);  // message 25 (fn_7100AD8120)
    void fn_7100B15A20(AkUInt64 in_id);  // message 16 (fn_7100AD8170)
    void fn_7100B18B00(AkUInt64 in_id);  // message 18 (fn_7100AD8290)

    SpatialHashEntry** m_ppBuckets;  // +0x0
    AkUInt32 m_uNumBuckets;          // +0x8
    AkUInt8 pad_C[0x2C8];
    AkUInt8 m_uDirtyFlags;  // +0x2D4: or-ed in by fn_7100ADAB70; any bit makes fn_7100ADACD0 true (role unproven)
    AkUInt8 pad_2D5[0x1B];
};

// lbl_71011CE678 (AkSink.cpp's unit .bss; proposed name, the name is not the original's).
extern SpatialManager* g_pSpatialManager;

// fn_7100ADABC0: posts the manager's listener (or the meter's first one) to lbl_71011CAA90 (role unproven).
void fn_7100ADABC0();
// The manager after or-ing in_uFlags into its dirty flags and posting it (fn_7100ADABC0).
SpatialManager* fn_7100ADAB70(AkUInt8 in_uFlags);
// The manager (lbl_71011CE678).
SpatialManager* fn_7100ADABB0();
// Whether any of the manager's dirty flags is set.
bool fn_7100ADACD0();

// The component of in_pGameObj, built (pool 9, TUnk_E60678) when it has none; null without a game object
// (fn_7100ADAA20; role inferred from fn_7100ADA550 / fn_7100ADA630).
TUnk_E60678* fn_7100ADAA20(TUnk_A70410* in_pGameObj);
// The same for the second late slot (+0x48, TUnk_E606A0; built in pool 4), written first in this file: its list's
// guarded initializer is the unit's first (fn_7100ADC7C0 before fn_7100ADC800 in .init_array).
TUnk_E606A0* fn_7100ADA8B0(TUnk_A70410* in_pGameObj);

// The message fn_7100ADA550 handles (registered by fn_7100AD6D00): a game object id (-1: the default, -4 stands for
// the hash's -1) and a value. Role name, not the original's.
struct SpatialLimitMsg {
    AkUInt64 m_gameObjID;
    AkInt32 m_iValue;
};
// Message 8 (fn_7100AD6D00 registers fn_7100AD7B20 for it): two ids and a value, handed to the manager's
// fn_7100B198E0 (TUnk_<handler>; role unknown, the names are not the original's).
struct TUnk_AD7B20 {
    AkUInt64 m_idA;
    AkUInt64 m_idB;
    AkReal32 m_fValue;
};
// Handlers of messages 8, 10 and 12 (fn_7100AD6D00): each marks the manager dirty (8, 2, 2), posts it
// (fn_7100ADAB70) and hands it the message.
void fn_7100AD7B20(const TUnk_AD7B20* in_pMsg);
void fn_7100AD7B70(TUnk_AD7B70* in_pMsg);
void fn_7100AD7C80(const AkUInt64* in_pID);
void fn_7100AD7CD0(TUnk_AD7CD0* in_pMsg);
void fn_7100AD7D20(const AkUInt64* in_pID);
// Handlers of messages 25, 16 and 18 (fn_7100AD6D00), the same form: dirty flag 2, post, hand over.
void fn_7100AD8120(const TUnk_AD7B20* in_pMsg);
void fn_7100AD8170(const AkUInt64* in_pID);
void fn_7100AD8290(const AkUInt64* in_pID);
// Handlers fn_7100AD6D00 registers (by address): the setting with the message's value.
void fn_7100ADA550(const SpatialLimitMsg* in_pMsg);  // the default limit or one object's limit
void fn_7100ADA610(const AkUInt32* in_pValue);       // g_spatialSettings.m_uBudget
void fn_7100ADA740(const AkUInt8* in_pValue);        // g_spatialSettings.m_uFlag3A

// The table behind lbl_71011CE6C0 (0x28 bytes from pool 9, built by fn_7100ADA840; read by AkGeometrySet.cpp's unit:
// fn_7100B24800 finds and releases a counted item by a 32-bit key). Named after its global; the names are not the
// original's. Plain data: fn_7100ADA840 value-initializes it (all 0x28 bytes cleared).
struct TUnk_1CE6C0 {
    void* m_pFirst;        // +0x0 (role unproven)
    void* m_pLast;         // +0x8 (role unproven)
    void** m_ppBuckets;    // +0x10
    AkUInt32 m_uNumBuckets;  // +0x18
    AkUInt32 m_uReserved;    // +0x1C
    AkUInt32 m_uCount;       // +0x20: items in the table
};
// lbl_71011CE6C0 (proposed name).
extern TUnk_1CE6C0* g_pSpatialRefTable;
// Builds g_pSpatialRefTable: AK_Success, or AK_Fail when it is there already or the pool has no room.
AKRESULT fn_7100ADA840();

// The reader/writer lock lbl_71011CE6C8 (this file's static; proposed name): fn_7100ADDA00 reads under it,
// fn_7100ADDB00 ends the read.
extern TUnk_96A5E0 g_spatialPairLock;
void fn_7100ADDB00();

// SpatialPairEntry, SpatialPairArray and TUnk_ADE120 are declared in unit_7100B49580.h (SpatialPathSet holds one).
// What fn_7100AE0560 (unit_7100ADFE40) finds: two pair groups (role names, not the original's).
struct SpatialPairRecord {
    // Empties both groups under g_spatialPairLock's write lock (callers in unit_7100ADFE40).
    void fn_7100ADF110();

    TUnk_ADE120 m_first;   // +0x0
    TUnk_ADE120 m_second;  // +0x18
};
class SpatialPairStore {
public:
    SpatialPairRecord* fn_7100AE0560(AkUInt64 in_key);
};
// A value and its key, as fn_7100ADDC90 answers them.
struct SpatialPair {
    AkUInt64 m_value;
    AkUInt64 m_key;
};

// Walks every value of every entry of a SpatialPairArray (role name, not the original's; called from
// unit_7100AF0380's file and unit_7100B4DC40's).
class SpatialPairIter {
public:
    // Reads in_pStore's record of in_key under g_spatialPairLock (the first array, or the second when in_bSecond).
    void fn_7100ADDA00(AkUInt64 in_key, SpatialPairStore* in_pStore, AkInt32 in_bSecond);
    void fn_7100ADDB50(SpatialPairArray* in_pArray);  // starts at in_pArray's first value
    bool fn_7100ADDB90();  // past the last entry
    bool fn_7100ADDBC0();  // past the current entry's last value
    void fn_7100ADDBE0();  // the next value, moving on to the next entry at the end of one
    void fn_7100ADDC30();  // the next value of the entry
    void fn_7100ADDC40();  // the next entry
    AkUInt64 fn_7100ADDC70();  // the entry's key
    AkUInt64 fn_7100ADDC80();  // the value
    SpatialPair fn_7100ADDC90();  // the value and its key

    SpatialPairEntry* m_pEntry;   // +0x0
    AkUInt64* m_pValue;           // +0x8
    SpatialPairArray* m_pArray;   // +0x10
};

// A rotation as a quaternion: the scalar part first (fn_7100ADF6D0 computes W*W - (X*X + Y*Y + Z*Z); role name,
// not the original's; inferred: the SDK's AkQuaternion).
struct SpatialQuat {
    AkReal32 W;
    AkReal32 X;
    AkReal32 Y;
    AkReal32 Z;
};
// A placement: rotation, 64-bit position and per-axis scale (role names, not the original's; read by the helpers of
// TUnk_ADF580 only so far).
struct SpatialScaledTransform {
    AkUInt8 pad_0[0x10];
    SpatialQuat m_rotation;  // +0x10
    SpatialVec3d m_position;  // +0x20
    SpatialVec3f m_scale;     // +0x38
};
// A 16-byte value passed by value to fn_7100B4BDF0 / fn_7100B51460 (copied whole), whose second word is a placement;
// its helpers map points and directions between the placement's local space and the world (callers in
// unit_7100B49580). Role names, not the original's.
struct TUnk_ADF580 {
    // The world point of local point in_v: scaled, rotated, then moved by the position.
    SpatialVec3d fn_7100ADF580(const SpatialVec3f& in_v) const;
    // The local point of world point in_v: moved back, rotated by the inverse, then divided by the scale.
    SpatialVec3f fn_7100ADF630(const SpatialVec3d& in_v) const;
    // The world direction of local direction in_v: scaled, then rotated.
    SpatialVec3f fn_7100ADF6D0(const SpatialVec3f& in_v) const;
    // The local direction of world direction in_v: rotated by the inverse, then divided by the scale.
    SpatialVec3f fn_7100ADF760(const SpatialVec3f& in_v) const;

    AkUInt64 m_uKey;                      // +0x0 (role unproven)
    SpatialScaledTransform* m_pTransform;  // +0x8
};

// Unreferenced external functions over g_spatialSettings.m_fMaxAngleDegrees (roles inferred):
AkReal32 fn_7100AD42F0();  // the angle in radians
AkReal32 fn_7100AD4310();  // the angle as a fraction of 180 degrees
// A falloff for in_fAngle (same unit as fn_7100AD4310): 1 up to a start point, then 1 - t^2 over a range of at least
// 0.25 (role inferred).
AkReal32 fn_7100AD4330(AkReal32 in_fAngle);
// Runs fn_7100AD43A0 on the spatial manager (fn_7100AD6A60 and fn_7100AD6D00 take its address). Both answer an
// AkJobResult (x8 is passed through; fn_7100AD69B0, the same kind of function, builds one).
AkJobResult fn_7100AD4390();
AkJobResult fn_7100AD43A0(SpatialManager* in_pManager);

#endif
