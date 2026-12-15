#ifndef AK_SOUNDENGINE_UNIT_7100B28E90_H
#define AK_SOUNDENGINE_UNIT_7100B28E90_H

#include "AK/SoundEngine/Common/IAkPlugin.h"
#include "unit_710096A780.h"
#include "unit_71009F6DB0.h"
#include "unit_7100A70AE0.h"
#include "unit_7100A96F30.h"
#include "unit_7100B49580.h"

// Wwise (Audiokinetic) spatial-audio code after AkGeometrySet.cpp, with no symbols, RTTI or donor (neither Switch 1
// nor the 2.0.0 dump holds it). The classes are known by their tables only (TUnk_<table>); other type names are
// roles (the names are not the original's) and the functions stay fn_<addr>.

// SpatialComponentBase and SpatialComponentList are declared in unit_7100A70AE0.h (TUnk_E5E048 derives from them).

// table 0x7100E606C8 (no RTTI; D2 fn_7100B3D7D0, D0 fn_7100B3D840) is SpatialListedComponent<TUnk_E60678>, the base of
// TUnk_E60678 (unit_7100A70AE0.h), 0x20 bytes; its list is lbl_71011CE6A0 (AkSink.cpp's unit .bss). Its D0 inlines
// the D2 body: the destructor is inline, emitted with the table where TUnk_E60678's destructor inlines it.

// table 0x7100E606F0 (no RTTI; D2 fn_7100B3DB30, D0 fn_7100B3D8B0) is SpatialListedComponent<TUnk_E606A0>, the base of
// TUnk_E606A0; its list is lbl_71011CE680 (guard lbl_71011CE698, built by fn_7100ADC7C0 in AkSink.cpp's unit). Like
// SpatialListedComponent<TUnk_E60678>, its D0 inlines the D2 body.

class TUnk_E60718;
class SpatialManager;  // unit_7100AD42F0.h: the slot-3 argument of the tasks

// The slot a task is scheduled through (fn_7100B3E0F0 fills it in; the task points back at it through m_slot).
// m_value is set through the task's slot 5. (role name, not the original's)
struct SpatialTaskSlot {
    SpatialTaskSlot() : m_task(0), m_value(0) {}

    TUnk_E60718* m_task;
    AkUInt32 m_value;  // (role unproven; not the original's name)

    void fn_7100B3E0C0();                   // marks the task 4 (cancelled, inferred) and detaches it
    void fn_7100B3E0F0(TUnk_E60718* task);  // m_task = task
};

// An entry of TUnk_B3D500::m_objects (0x10 bytes; role name, not the original's): a counted game object.
struct SpatialGameObjEntry {
    TUnk_A70410* m_pGameObj;
    AkUInt8 pad_8[0x8];
};

// What TUnk_E606A0 holds at +0x20 (TUnk_<destructor>: no table; role unknown, the name is not the original's): the
// game objects it counts and a second pool-9 array. fn_7100B3D500 is its destructor (out of line where
// TUnk_E606A0's destructor runs it, after inlining ReleaseAll once).
class TUnk_B3D500 {
public:
    ~TUnk_B3D500() {
        ReleaseAll();
        m_objects.Term();
        m_second.Term();
    }
    // Releases every game object and empties both arrays (role name, not the original's).
    void ReleaseAll() {
        for (SpatialGameObjEntry* it = m_objects.m_pItems; it != m_objects.m_pItems + m_objects.m_uLength; ++it)
            it->m_pGameObj->release();
        m_objects.RemoveAll();
        m_second.RemoveAll();
    }

    AkPoolArray<SpatialGameObjEntry, 9> m_objects;  // +0x0
    AkPoolArray<AkUInt64, 9> m_second;              // +0x10: item type unknown
};

// The items of TUnk_E606A0::m_children (TUnk_<destructor>: no table; role unknown, the name is not the original's).
// fn_7100ADCB20 (AkSink.cpp's unit) is its destructor: it terms both arrays, empties the paths, terms the slot, then
// the members' destructors run. At least 0x110 bytes.
class TUnk_ADCB20 {
public:
    ~TUnk_ADCB20();

    AkUInt8 pad_0[0x38];
    AkPoolArray<AkUInt64, 9> m_first;   // +0x38: item type unknown
    AkPoolArray<AkUInt64, 9> m_second;  // +0x48: item type unknown
    SpatialPathPoolRef m_poolRef;       // +0x58
    SpatialPathSet m_paths;             // +0x60
    SpatialTaskSlot m_slot;             // +0x100
};

// table 0x7100E606A0 (no RTTI): the component built by fn_7100ADA8B0 (AkSink.cpp's unit), 0x1A8 bytes (its deleting
// destructor fn_7100B3D620); its destructor is fn_7100B3D1E0. fn_7100AD43A0 walks its s_list and hands each
// one to the TUnk_E60970 / TUnk_E60908 tasks' constructors (fn_7100ADB1E0 / fn_7100ADC670) as their +0x20 and
// schedules them through the slots at +0x188 / +0x198. Two SpatialItemQueue at +0x120 are used in turn.
class TUnk_E606A0 : public SpatialListedComponent<TUnk_E606A0> {
public:
    // Inline in fn_7100ADA8B0 (AkSink.cpp's unit), the one place that builds it.
    TUnk_E606A0() : m_uLinkCount(0), m_uBuiltA(0), m_uBuiltB(0), m_paths(&m_poolRef), m_uCurrent(0) {}
    virtual ~TUnk_E606A0();
    void fn_7100B3D700(AkUInt32 in_uFrames);  // counts a frame; every in_uFrames empties the queue in use and switches
    TUnk_B3D790* fn_7100B3D790();      // returns null (what the listener's trace in fn_7100B4E150 also passes)
    // Sets in_id in the queue in use's m_taken, else (already there) in the other's; the queue it went into, null when
    // both had it (fn_7100B41320 passes its game object's id).
    SpatialItemQueue* fn_7100B3D650(const AkUInt64& in_id);

    // The names below are not the original's (roles unproven unless said).
    TUnk_B3D500 m_objects;         // +0x20
    AkUInt32 m_uLinkCount;  // +0x40: how many TUnk_E60678::m_pLinked point here (fn_7100B3D1E0, fn_7100B3C200; role unproven)
    AkUInt32 m_uBuiltA;     // +0x44: 0 when built (fn_7100ADA8B0; role unknown)
    AkUInt32 m_uBuiltB;     // +0x48: 0 when built (fn_7100ADA8B0; role unknown)
    AkUInt8 pad_4C[0x4];
    SpatialPathPoolRef m_poolRef;  // +0x50: what m_paths.m_pPoolRef points at (fn_7100ADA8B0)
    SpatialPathSet m_paths;        // +0x58: traced by SpatialItemProcessor::fn_7100B4DBA0 (the name is not the original's)
    SpatialVec3d m_position;       // +0xF8: where its traces start (fn_7100B4DBA0; role unproven, not the original's name)
    AkPoolArray<TUnk_ADCB20*, 9> m_children;  // +0x110: deleted (pool 11) by the destructor
    SpatialItemQueue m_queues[2];  // +0x120 (the name is not the original's)
    AkUInt32 m_uCurrent;           // +0x180: the queue in use (role unproven; not the original's name)
    AkUInt8 pad_184[0x4];
    SpatialTaskSlot m_slots[2];    // +0x188: the TUnk_E60970 / TUnk_E60908 tasks' slots; termed last to first
};

// The spatial-audio settings the components read (lbl_7100E90298, unsplit .data; proposed name g_spatialSettings,
// inferred: the engine's copy of its init settings). The names are not the original's.
struct SpatialAudioSettings {
    AkUInt8 pad_0[0xC];
    AkUInt32 m_uTrackerTest;     // +0xC: when 0, TUnk_E60678::fn_7100B3CFA0 answers false (role unproven)
    AkUInt32 m_uSecond;          // +0x10: fn_7100B4A220 keeps at most 8 of it (role unproven)
    AkUInt32 m_uDefaultLimit;    // +0x14: what a component's m_iLimit of -1 stands for (role unproven)
    AkUInt32 m_uBudget;          // +0x18: shared out among the tasks by fn_7100B41140 (role unproven)
    AkUInt8 pad_1C[0x4];
    AkUInt32 m_uProcessorValue;  // +0x20: handed to SpatialItemProcessor::fn_7100B509F0 (role unproven)
    // +0x24: an angle in degrees, 180 by default: fn_7100AD42F0 turns it into radians, fn_7100AD4310 into a fraction of
    // 180 (role inferred; the defaults match the SDK's AkSpatialAudioInitSettings, whose field here is
    // fMaxDiffractionAngleDegrees)
    AkReal32 m_fMaxAngleDegrees;
    AkReal32 m_fProcessorValue;  // +0x28: handed to the SpatialItemProcessor constructor (role unproven)
    AkUInt8 pad_2C[0xC];
    bool m_bProcessorFlag;  // +0x38: handed to SpatialItemProcessor::fn_7100B50A00 (role unproven; not the original's name)
    AkUInt8 pad_39[0x1];
    AkUInt8 m_uFlag3A;  // +0x3A: set by the message fn_7100ADA740 handles (role unproven; not the original's name)
};
extern SpatialAudioSettings g_spatialSettings;
// lbl_71011CE670 (AkSink.cpp's unit .bss; proposed name, the role is unproven): handed to the SpatialItemProcessor
// constructor by fn_7100B41140.
extern AkUInt32 g_spatialProcessorValue;

// The tasks' slot 2 is handed the SpatialManager (unit_7100AD42F0.h): fn_7100B405B0 looks owners up on it
// (SpatialManager::fn_7100B15380) and hands its m_lastItem (+0xB8) to the SpatialItemProcessor constructor, as every
// slot-2 entry does.


// What TUnk_E60678 holds at +0x70 (role name, not the original's; known only by the calls below).
class TUnk_E60678;

class SpatialComponentPart {
public:
    void fn_7100B2A640(TUnk_E60678* in_pOwner);  // what the owner's destructor runs first (role unproven)
    void fn_7100B2A790();
    void fn_7100B2A8C0();
    void fn_7100B2A940();

    AkUInt8 pad_0[0x24];
};

// What TUnk_E60678 keeps at +0xE0 (TUnk_<function>: the class has no table; role name, not the original's): a pool-0
// array of 0x10-byte entries, each owning a pool-11 block at +0x8. fn_7100B0EA20 (AkGeometrySet.cpp's unit, also
// called by fn_7100B00200) frees the blocks, then the array.
class TUnk_B0EA20 {
public:
    TUnk_B0EA20();  // fn_7100B0E9F0 (run by fn_7100ADAA20 when it builds a TUnk_E60678)
    void fn_7100B0EA20();

    AkUInt8 pad_0[0x30];  // 0x30 bytes: fn_7100B0E9F0 clears +0x0..+0x2D and sets the bytes at +0x2D/+0x2E to 1
};

// The 0x128-byte items of TUnk_E60678::m_records (TUnk_<destructor>: no table; role unknown). fn_7100B3D920 is its
// destructor: the pool array's Term runs it on every item (it terms a SpatialPathSet-like member at +0x78).
class TUnk_B3D920 {
public:
    ~TUnk_B3D920();

    AkUInt8 pad_0[0x128];
};

// table 0x7100E60678 (no RTTI): the component built by fn_7100ADAA20 (AkSink.cpp's unit), 0x118 bytes (its deleting
// destructor fn_7100B3C380, its destructor fn_7100B3C200). The subject of the TUnk_E607D0 / TUnk_E60838 tasks. Its
// base's table is 0x7100E606C8.
class TUnk_E60678 : public SpatialListedComponent<TUnk_E60678> {
public:
    // Inline in fn_7100ADAA20 (AkSink.cpp's unit), the one place that builds it.
    TUnk_E60678()
        : m_uValueA(0), m_uValueB(0), m_uValueC(0), m_iIndex(-1), m_bFlag(false), m_pLinked(0), m_part(), m_fOffset(0),
          m_iLimit(-1), m_bProcessed(0), m_bSecondFlag(0) {}
    virtual ~TUnk_E60678();
    // slot 2 (fn_7100B3BFC0): builds the game object's TUnk_E5E978 when it has none and hands it fn_7100B3C0E0.
    virtual AKRESULT fn_71009DA480(AkUInt64 in_id);

    AkUInt32 fn_7100B3CC80();  // m_iLimit (or the settings' default), at most 32
    bool fn_7100B3CE60();  // the limit is not 0 and the tracker's fn_7100A71D70
    AkReal32 fn_7100B3CE90();  // the tracker's fn_7100A71F20 plus m_fOffset
    bool fn_7100B3CED0();      // the tracker's fn_7100A71D80
    void fn_7100B3CEE0();
    void fn_7100B3CF20();
    void fn_7100B3CF60();
    bool fn_7100B3CFA0();  // the settings' m_uTrackerTest and the tracker's fn_7100A71D30
    // Refreshes the paths of m_records[in_uIndex] towards in_pEmitter (the TUnk_E607D0 / TUnk_E60838 tasks' slot 3
    // runs it for every position); true when they were traced (role read from its code, not written yet).
    bool fn_7100B3FFC0(AkUInt32 in_uIndex, TUnk_E606A0* in_pEmitter, SpatialManager* in_pManager);

    // The names below are not the original's (roles unproven unless said).
    AkPoolArray<AkUInt64, 9> m_firstArray;     // +0x20: the destructor's last term (item type unknown)
    AkUInt64 m_uValueA;   // +0x30: 0 when built (role unproven)
    AkUInt64 m_uValueB;   // +0x38: 0 when built (role unproven)
    AkUInt64 m_uValueC;   // +0x40: 0 when built (role unproven)
    AkInt64 m_iIndex;     // +0x48: -1 when built (role unproven)
    bool m_bFlag;         // +0x50: false when built (role unproven)
    AkUInt8 pad_51[0x7];
    AkPoolArray<TUnk_B3D920, 11> m_records;    // +0x58
    TUnk_E606A0* m_pLinked;                    // +0x68: counted in its m_uLinkCount (fn_7100B3C0E0 reads it)
    SpatialComponentPart m_part;               // +0x70
    AkReal32 m_fOffset;                        // +0x94
    AkInt32 m_iLimit;                          // +0x98: -1 for the settings' default
    AkUInt8 pad_9C[0x4];
    SpatialTaskSlot m_slots[3];                // +0xA0: termed last to first by the destructor
    AkPoolArray<AkUInt64, 9> m_secondArray;    // +0xD0: the destructor's first term (item type unknown)
    TUnk_B0EA20 m_blocks;                      // +0xE0
    AkUInt8 m_bProcessed;  // +0x110: cleared on every component by fn_7100B41140
    AkUInt8 m_bSecondFlag;  // +0x111: 0 when built (role unproven)
    AkUInt8 pad_112[0x6];
};

// A path query the tasks' helpers (fn_7100B3F920, fn_7100B3FB20, fn_7100B3FDA0, fn_7100B40160) fill on their stack and
// run, 0x60 bytes (TUnk_<function>: no table; role name, not the original's): from, to, the manager's +0xB8 data,
// and what the trace found. fn_7100B42840 picks the tracer by the settings' m_uFlag3A.
class TUnk_B42840 {
public:
    void fn_7100B42840();
    // The three tracers (0x3B0 bytes each, not written yet; roles unproven).
    void fn_7100B428A0(SpatialVec3d in_from, SpatialVec3d in_to, SpatialItemB8* in_pData);
    void fn_7100B42C50(SpatialVec3d in_from, SpatialVec3d in_to, SpatialItemB8* in_pData);
    void fn_7100B43010(SpatialVec3d in_from, SpatialVec3d in_to, SpatialItemB8* in_pData);

    // The names below are not the original's (roles unproven).
    SpatialVec3d m_from;           // +0x0
    SpatialVec3d m_to;             // +0x18
    SpatialVec3d m_hit;            // +0x30: zeroed by the callers, copied out when m_bHit
    SpatialItemB8* m_pData;        // +0x48: the manager's m_lastItem
    AkReal32 m_fValue;             // +0x50: zeroed by the callers, kept when larger than the path's
    AkReal32 m_fFirst;             // +0x54: TUnk_E604D8::fn_7100AF84E0's in_fFirst
    AkReal32 m_fSecond;            // +0x58: TUnk_E604D8::fn_7100AF84E0's in_fSecond
    bool m_bHit;                   // +0x5C
    bool m_bValid;                 // +0x5D: 1 from the callers; the direct path is set only when still 1
    AkUInt8 pad_5E[0x2];
};

// The work tally the tasks' slot-4 entry adds to: one counter per task kind (the derived classes below bump one
// each; TUnk_E607D0 adds a count of its subject's items to m_counts[2]). (role name, not the original's)
struct SpatialTaskTally {
    AkUInt32 m_counts[6];
};


// table 0x7100E60718 (no RTTI): the abstract base of the 0x28..0x48-byte task objects pool 9 holds (tables
// 0x7100E607D0..0x7100E60B10). Constructed inline (fn_7100ADC3F0 and its siblings in AkSink.cpp's unit).
// Slots 2, 8 and 9 are pure; slot names follow their first overrider.
class TUnk_E60718 {
public:
    virtual ~TUnk_E60718();
    virtual void fn_7100B403A0(SpatialManager* in_pManager) = 0;  // slot 2: run (inferred: fn_7100B3F880 calls it per task)
    // slot 3: refreshes the task's paths against the manager's shapes (the overrides look up shapes and owners on it)
    virtual void fn_7100B3F7F0(SpatialManager* in_pManager) {}
    virtual void fn_7100B3F800(SpatialTaskTally* io_pTally) {}  // slot 4: adds to the tally
    virtual void fn_7100B3E140(AkUInt32 in_uValue);  // slot 5: sets m_slot->m_value
    virtual AkUInt32 fn_7100B3F810(bool in_bArg) { return 9; }  // slot 6
    virtual bool fn_7100B3F820() { return true; }  // slot 7
    virtual AkUInt32 fn_7100B42500() = 0;  // slot 8: 18..26 by class (a kind id, inferred)
    virtual AkUInt32 fn_7100B42510() = 0;  // slot 9: 1..9 by class (inferred: an index)
    virtual bool fn_7100B3F830() { return true; }  // slot 10

    TUnk_E60718* m_next;      // cleared by the constructors (role unproven; not the original's name)
    SpatialTaskSlot* m_slot;  // the slot pointing back at this task (the name is not the original's)
    AkUInt8 m_state;          // 1 scheduled, 2, 4 cancelled (inferred from fn_7100ADC3F0 / fn_7100B3E0C0)
    AkUInt8 m_flags;          // bit 0 checked by fn_7100ADC3F0 (role unproven; not the original's name)
};

// table 0x7100E607D0, 0x28 bytes.
class TUnk_E607D0 : public TUnk_E60718 {
public:
    // declared first: this file defines it, so the table is emitted here
    void fn_7100B3F800(SpatialTaskTally* io_pTally);
    void fn_7100B403A0(SpatialManager* in_pManager);
    void fn_7100B3F7F0(SpatialManager* in_pManager);
    AkUInt32 fn_7100B3F810(bool in_bArg) { return 1; }
    AkUInt32 fn_7100B42500() { return 20; }
    AkUInt32 fn_7100B42510() { return 4; }

    TUnk_E60678* m_pSubject;  // (the name is not the original's)
};

// table 0x7100E60838, 0x28 bytes.
class TUnk_E60838 : public TUnk_E60718 {
public:
    // declared first: this file defines it, so the table is emitted here
    void fn_7100B3F800(SpatialTaskTally* io_pTally);
    void fn_7100B403A0(SpatialManager* in_pManager);
    void fn_7100B3F7F0(SpatialManager* in_pManager);
    AkUInt32 fn_7100B3F810(bool in_bArg) { return 1; }
    AkUInt32 fn_7100B42500() { return 18; }
    AkUInt32 fn_7100B42510() { return 1; }

    TUnk_E60678* m_pSubject;  // (the name is not the original's)
};

// table 0x7100E608A0, 0x28 bytes.
class TUnk_E608A0 : public TUnk_E60718 {
public:
    void fn_7100B403A0(SpatialManager* in_pManager);
    AkUInt32 fn_7100B3F810(bool in_bArg) { return 1; }
    AkUInt32 fn_7100B42500() { return 19; }
    AkUInt32 fn_7100B42510() { return 2; }
    bool fn_7100B3F830() { return false; }

    AkUInt8 pad_20[0x8];
};

// table 0x7100E60908, 0x30 bytes.
class TUnk_E60908 : public TUnk_E60718 {
public:
    void fn_7100B403A0(SpatialManager* in_pManager);
    AkUInt32 fn_7100B3F810(bool in_bArg) { return 2; }
    AkUInt32 fn_7100B42500() { return 21; }
    AkUInt32 fn_7100B42510() { return 3; }
    bool fn_7100B3F830() { return false; }

    TUnk_E606A0* m_pQueues;      // (the name is not the original's)
    AkUInt32 m_uNumTasks;        // what the settings' m_uBudget is divided by (role unproven; not the original's name)
    AkUInt8 pad_2C[0x4];
};

// table 0x7100E60970, 0x28 bytes.
class TUnk_E60970 : public TUnk_E60718 {
public:
    // declared first: this file defines it, so the table is emitted here
    void fn_7100B3F800(SpatialTaskTally* io_pTally);
    void fn_7100B403A0(SpatialManager* in_pManager);
    AkUInt32 fn_7100B3F810(bool in_bArg) { return 0; }
    AkUInt32 fn_7100B42500() { return 22; }
    AkUInt32 fn_7100B42510() { return 5; }

    TUnk_E606A0* m_pEmitter;  // +0x20: the component it traces from (as TUnk_E60908::m_pQueues; not the original's name)
};

// table 0x7100E609D8, 0x38 bytes. Its slot 5 (fn_7100B408A0) also calls fn_71009DA1E0 on lbl_71011CAA90 when the
// byte at +0x30 is 1.
class TUnk_E609D8 : public TUnk_E60718 {
public:
    // declared first: this file defines it, so the table is emitted here
    void fn_7100B3F800(SpatialTaskTally* io_pTally);
    void fn_7100B403A0(SpatialManager* in_pManager);
    void fn_7100B3F7F0(SpatialManager* in_pManager);
    void fn_7100B3E140(AkUInt32 in_uValue);
    AkUInt32 fn_7100B3F810(bool in_bArg) { return 1; }
    AkUInt32 fn_7100B42500() { return 23; }
    AkUInt32 fn_7100B42510() { return 6; }

    // The names below are not the original's (roles unproven).
    AkUInt8 pad_20[0x8];
    // +0x28: the emitter component its paths start from (fn_7100B3F920 reads its m_position)
    TUnk_E606A0* m_pEmitter;
    // +0x30: when 1, slot 5 also marks the emitter's game object in g_listenerChangedIDs
    AkUInt8 m_uNotify;
    AkUInt8 pad_31[0x7];
};

// table 0x7100E60A40, 0x38 bytes.
class TUnk_E60A40 : public TUnk_E60718 {
public:
    // declared first: this file defines it, so the table is emitted here
    void fn_7100B3F800(SpatialTaskTally* io_pTally);
    void fn_7100B403A0(SpatialManager* in_pManager);
    void fn_7100B3F7F0(SpatialManager* in_pManager);
    AkUInt32 fn_7100B3F810(bool in_bArg) { return 3; }
    AkUInt32 fn_7100B42500() { return 24; }
    AkUInt32 fn_7100B42510() { return 7; }

    AkUInt8 pad_20[0x18];
};

// Traces the paths between two shapes into io_pPaths (TUnk_E60AA8's slots 2 and 3 run it; 0x190 bytes, not written
// yet: whether it is a member of a class is not known; roles unproven).
bool fn_7100B40160(SpatialNodeShape* in_pFirst, SpatialNodeShape* in_pSecond, SpatialNodeOwner* in_pOwner,
                   SpatialManager* in_pManager, TUnk_E604D8* io_pPaths);

// table 0x7100E60AA8, 0x48 bytes.
class TUnk_E60AA8 : public TUnk_E60718 {
public:
    // declared first: this file defines it, so the table is emitted here
    void fn_7100B3F800(SpatialTaskTally* io_pTally);
    void fn_7100B403A0(SpatialManager* in_pManager);
    void fn_7100B3F7F0(SpatialManager* in_pManager);
    AkUInt32 fn_7100B3F810(bool in_bArg) { return 3; }
    AkUInt32 fn_7100B42500() { return 25; }
    AkUInt32 fn_7100B42510() { return 8; }

    // Set from fn_7100B08B30's arguments (AkGeometrySet.cpp's unit). The names are not the original's.
    AkUInt64 m_firstShapeID;   // +0x20: looked up with SpatialManager::fn_7100B16820
    AkUInt64 m_secondShapeID;  // +0x28: looked up with SpatialManager::fn_7100B16820
    AkUInt64 m_ownerKey;       // +0x30: looked up with SpatialManager::fn_7100B15380
    TUnk_E604D8* m_pPaths;     // +0x38: the paths between the two shapes
    AkUInt8 pad_40[0x8];
};

// table 0x7100E60B10, 0x38 bytes.
class TUnk_E60B10 : public TUnk_E60718 {
public:
    // declared first: this file defines it, so the table is emitted here
    void fn_7100B3F800(SpatialTaskTally* io_pTally);
    void fn_7100B403A0(SpatialManager* in_pManager);
    AkUInt32 fn_7100B3F810(bool in_bArg) { return 2; }
    AkUInt32 fn_7100B42500() { return 26; }
    AkUInt32 fn_7100B42510() { return 9; }

    // The names below are not the original's (roles unproven).
    AkUInt64 m_shapeID;   // +0x20: looked up with SpatialManager::fn_7100B16820
    AkUInt32 m_uSide;     // +0x28: which of the shape's two owners (SpatialNodeShape::fn_7100AECAA0) it traces from
    AkUInt32 m_uFirst;    // +0x2C: the SpatialItemProcessor constructor's in_uValue
    AkUInt32 m_uSecond;   // +0x30: the SpatialItemProcessor constructor's in_uSecond
    AkUInt8 pad_34[0x4];
};

#endif
