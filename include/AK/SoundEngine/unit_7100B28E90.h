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
struct TUnk_AEE500;  // AkGeometrySet.h: the side item a TUnk_E60AA8 keeps
class SpatialManager;  // unit_7100AD42F0.h: the slot-3 argument of the tasks
class SpatialNodeOwner;        // AkGeometrySet.h: the owners TUnk_B3D500::m_owners holds
struct SpatialVisitContext;    // AkGeometrySet.h

// The slot a task is scheduled through (fn_7100B3E0F0 fills it in; the task points back at it through m_slot).
// m_value is set through the task's slot 5. (role name, not the original's)
struct SpatialTaskSlot {
    SpatialTaskSlot() : m_task(0), m_value(0) {}

    TUnk_E60718* m_task;
    AkUInt32 m_value;  // (role unproven; not the original's name)

    void fn_7100B3E0C0();                   // marks the task 4 (cancelled, inferred) and detaches it
    void fn_7100B3E0F0(TUnk_E60718* task);  // m_task = task

    // Builds a T (pool 9) from in_args into this slot and queues it on in_pManager (SpatialManager::fn_7100B3F550)
    // with its slot-6 priority plus ten times the manager's m_iTaskBias when m_value is set (priority 0 when the task's
    // flag bit 0 is set); deletes it again when it cannot be queued. With a task already in the slot it only makes a
    // waiting one (state 2) scheduled again. Answers whether a task was queued. Defined in unit_7100AD42F0.h (needs
    // the manager). Its instances: fn_7100ADB1E0 (TUnk_E60970), fn_7100ADC2B0 (TUnk_E60838), fn_7100ADC3F0
    // (TUnk_E607D0), fn_7100ADC530 (TUnk_E608A0), fn_7100ADC670 (TUnk_E60908), fn_7100AEE3C0
    // (TUnk_E60B10), fn_7100B08B30 (TUnk_E60AA8); one template is inferred from their identical code. Roles read
    // from its code; the name is not the original's.
    template <class T, class... A>
    bool fn_7100ADB1E0(SpatialManager* in_pManager, const A&... in_args);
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
        m_owners.Term();
    }
    // Releases every game object and empties both arrays (role name, not the original's).
    void ReleaseAll() {
        for (SpatialGameObjEntry* it = m_objects.m_pItems; it != m_objects.m_pItems + m_objects.m_uLength; ++it)
            it->m_pGameObj->release();
        m_objects.RemoveAll();
        m_owners.RemoveAll();
    }
    // Runs SpatialNodeOwner::fn_7100B01BA0 on every owner of m_owners (fn_7100ADD2A0 passes the TUnk_E606A0 holding
    // it as the context).
    void fn_7100B3BF60(SpatialVisitContext* io_pCtx);

    AkPoolArray<SpatialGameObjEntry, 9> m_objects;  // +0x0
    // +0x10: the owners fn_7100B3BF60 visits (item type from it; the name is not the original's)
    AkPoolArray<SpatialNodeOwner*, 9> m_owners;
};

// The items of TUnk_E606A0::m_children: defined in TUnk_E60558.h (it holds a TUnk_E604D8).
class TUnk_ADCB20;

// A game-object position as the spatial maths' double vector, field by field (inferred: the SDK's Ak3DVector64
// built from an AkVector64; role name, not the original's). fn_7100B3BE30 and SpatialItemProcessor::fn_7100B4DBA0
// load the doubles through d registers where a same-type copy moves them as a block.
inline SpatialVec3d::SpatialVec3d(const TUnk_9FAD10Pos& in_pos) : X(in_pos.X), Y(in_pos.Y), Z(in_pos.Z) {}

// Moves io_position just out of the shape the tracker's first item is in, when it is inside it (unit_7100B37200;
// callers TUnk_E606A0::fn_7100B3D7A0 and TUnk_E60678::fn_7100B3CFE0): finds the owner of the tracker's owner key and
// its shape of the first item's key, and when the point is in the shape's box (and fn_7100AED400 answers false)
// puts it on the closest point of the owner's side 0.01 along the shape's normal (role read from the code; a free
// function: both callers pass the manager and the tracker).
void fn_7100B3BE30(SpatialManager* in_pManager, TUnk_E5E048* in_pTracker, TUnk_9FAD10Pos& io_position);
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
    // Starts over (fn_7100ADAE00, AkSink.cpp's unit; caller fn_7100AD43A0): resets m_paths but keeps its pair group,
    // empties both queues' items (role read from the code).
    void fn_7100ADAE00();
    // The same with the pair group dropped when in_bPairs, then deletes m_children and terms the array
    // (fn_7100ADAEE0, AkSink.cpp's unit; caller fn_7100AD43A0; role read from the code).
    void fn_7100ADAEE0(bool in_bPairs);

    // The followed object's (or its own) tracker owner key (role read from its code; fn_7100B06840 / fn_7100B06A00 call it).
    AkUInt64 fn_7100B07D70();
    // Takes m_position from the game object's listener and moves it out of its shape (fn_7100B3BE30; caller
    // fn_7100AD43A0; role read from the code).
    void fn_7100B3D7A0(SpatialManager* in_pManager);

    // The names below are not the original's (roles unproven unless said).
    TUnk_B3D500 m_objects;         // +0x20
    AkUInt32 m_uLinkCount;  // +0x40: how many TUnk_E60678::m_pLinked point here (fn_7100B3D1E0, fn_7100B3C200; role unproven)
    AkUInt32 m_uBuiltA;     // +0x44: 0 when built (fn_7100ADA8B0; role unknown)
    AkUInt32 m_uBuiltB;     // +0x48: 0 when built (fn_7100ADA8B0; role unknown)
    AkUInt8 pad_4C[0x4];
    SpatialPathPoolRef m_poolRef;  // +0x50: what m_paths.m_pPoolRef points at (fn_7100ADA8B0)
    SpatialPathSet m_paths;        // +0x58: traced by SpatialItemProcessor::fn_7100B4DBA0 (the name is not the original's)
    // +0xF8: where its traces start (fn_7100B4DBA0); the listener's position (fn_7100B3D7A0 copies it as a block).
    // Role unproven, not the original's name.
    TUnk_9FAD10Pos m_position;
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
    AkUInt8 pad_2C[0x4];
    // +0x30: the time constant of the TUnk_B0EA20 that have none of their own (set by fn_7100ADA760 for id -1;
    // role unproven, not the original's name)
    AkReal32 m_fTimeConstant;
    AkUInt8 pad_34[0x4];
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

// The items below hold what looks like the SDK's image sources (inferred from the shape only: keyed by an id within
// a key that is 0 for a default list, a 0x2A-byte parameter block, a 0x14-byte block of a count and four ids, and a
// pool-9 string; AkImageSourceParams / AkImageSourceTexture / AkString). Role names, not the original's.

// A string that owns its pool-9 copy when m_bOwner (inferred: the SDK's AkString; fn_7100B2A790 assigns one).
struct SpatialOwnedString {
    SpatialOwnedString() : m_pStr(0), m_bOwner(false) {}
    // Points at in_pStr without owning it (inferred AkString's constructor from a string; TUnk_B1F1B0::fn_7100B1F060
    // builds one on its stack for SpatialNameRef::fn_7100B24800).
    SpatialOwnedString(const char* in_pStr) : m_pStr(const_cast<char*>(in_pStr)), m_bOwner(false) {}
    ~SpatialOwnedString() { Term(); }
    void Term() {
        if (m_pStr && m_bOwner) {
            fn_710096C3B0(9, m_pStr);
            m_bOwner = false;
        }
        m_pStr = 0;
    }
    // Points at in_pStr, then copies it into a pool-9 block of its own (inferred AkString's assignment and AllocCopy;
    // an empty string leaves it null, a failed allocation leaves it null and not owned).
    SpatialOwnedString& operator=(const char* in_pStr) {
        Term();
        m_pStr = const_cast<char*>(in_pStr);  // owned only once AllocCopy has copied it
        AllocCopy();
        return *this;
    }
    void AllocCopy() {
        if (m_pStr && !m_bOwner) {
            const char* pRefStr = m_pStr;
            AkUInt32 uLen = (AkUInt32)strlen(pRefStr);
            if (uLen > 0) {
                m_pStr = static_cast<char*>(fn_710096C370(9, uLen + 1));
                if (m_pStr == 0) {
                    return;
                }
                memcpy(m_pStr, pRefStr, uLen + 1);
                m_bOwner = true;
            } else {
                m_pStr = 0;
            }
        }
    }
    // Takes in_rFrom's string, leaving it empty (inferred AkString::Transfer).
    void Transfer(SpatialOwnedString& in_rFrom) {
        Term();
        m_pStr = in_rFrom.m_pStr;
        in_rFrom.m_pStr = 0;
        m_bOwner = in_rFrom.m_bOwner;
        in_rFrom.m_bOwner = false;
    }

    char* m_pStr;
    bool m_bOwner;
};

// A pool array of items that move by their Transfer, kept sorted by key (inferred: the SDK's AkSortedKeyArray over
// an AkArray with the transfer move policy; role name, not the original's). Set, Insert and GrowArray are out of line
// as the original has them for TUnk_B29D00Item (fn_7100B2AE20, fn_7100B2AFA0, fn_7100B2B160).
template <typename KEY, typename T, int TPool>
struct SpatialTransferKeyArray : public AkPoolSortedKeyArray<KEY, T, TPool> {
    // Grows the reserve by in_uGrowBy items, moving the items into a new block (the GrowArray role). Not identical
    // (fn_7100B2B160 / fn_7100B2B600: the original schedules the pool argument's mov before the add, 2 instructions);
    // kept as the one definition Set, Insert and AddLast call.
    __attribute__((noinline)) bool GrowArray(AkUInt32 in_uGrowBy) {
        size_t cItems = this->m_uLength;
        AkUInt32 uNewReserve = this->m_uReserved + in_uGrowBy;
        T* pNewItems = static_cast<T*>(fn_710096C370(TPool, sizeof(T) * uNewReserve));
        if (!pNewItems) {
            return false;
        }
        if (this->m_pItems && this->m_pItems != pNewItems) {
            for (size_t i = 0; i < cItems; ++i) {
                AkPlacementNew(pNewItems + i) T;
                pNewItems[i].Transfer(this->m_pItems[i]);
                this->m_pItems[i].~T();
            }
            fn_710096C3B0(TPool, this->m_pItems);
        }
        this->m_pItems = pNewItems;
        this->m_uReserved = uNewReserve;
        return true;
    }
    T* AddLast() {
        AkUInt32 cItems = this->m_uLength;
        if (cItems >= this->m_uReserved &&
            !GrowArray(this->m_uReserved == 0 ? 1 : this->m_uReserved + (this->m_uReserved >> 1))) {
            return 0;
        }
        if (cItems < this->m_uReserved) {
            T* pEnd = this->m_pItems + this->m_uLength++;
            AkPlacementNew(pEnd) T;
            return pEnd;
        }
        return 0;
    }
    // Inserts a default-built item at in_uIndex, moving the following ones up one by one (the Insert role).
    __attribute__((noinline)) T* Insert(AkUInt32 in_uIndex) {
        AkUInt32 cItems = this->m_uLength;
        if (cItems >= this->m_uReserved &&
            !GrowArray(this->m_uReserved == 0 ? 1 : this->m_uReserved + (this->m_uReserved >> 1))) {
            return 0;
        }
        if (cItems < this->m_uReserved) {
            T* pItemLast = this->m_pItems + this->m_uLength++;
            AkPlacementNew(pItemLast) T;
            for (T* pItem = pItemLast; pItem > this->m_pItems + in_uIndex; --pItem) {
                pItem[0].Transfer(pItem[-1]);
            }
            this->m_pItems[in_uIndex].~T();
            AkPlacementNew(this->m_pItems + in_uIndex) T;
            return this->m_pItems + in_uIndex;
        }
        return 0;
    }
    // Takes in_rSource's block and items, leaving it empty (inferred AkArray::Transfer).
    void Transfer(SpatialTransferKeyArray& in_rSource) {
        this->Term();
        this->m_pItems = in_rSource.m_pItems;
        this->m_uLength = in_rSource.m_uLength;
        this->m_uReserved = in_rSource.m_uReserved;
        in_rSource.m_pItems = 0;
        in_rSource.m_uLength = 0;
        in_rSource.m_uReserved = 0;
    }
    T* Set(KEY in_key) {
        bool bExists;
        return Set(in_key, bExists);
    }
    // The item of in_key, inserted with that key when missing (the Set role).
    __attribute__((noinline)) T* Set(KEY in_key, bool& out_bExists) {
        T* pItem = this->BinarySearchSet(in_key, out_bExists);
        if (!out_bExists) {
            pItem = pItem ? Insert((AkUInt32)(pItem - this->m_pItems)) : AddLast();
            if (pItem) {
                pItem->m_uKey = in_key;
            }
        }
        return pItem;
    }
};

// What TUnk_B29D00's items hold besides their id (copied as two parts: 0x2A bytes, then 0x14 at +0x30).
struct SpatialImageParams {
    // As every item is built (fn_7100B2AE20's AddLast, fn_7100B2AFA0): position 0, 1.0, 1.0, then zeros.
    SpatialImageParams() : m_fScaleA(1.0f), m_fScaleB(1.0f), m_fValue(0), m_uValue(0), m_uSideA(0), m_uSideB(0) {
        m_position[0] = 0;
        m_position[1] = 0;
        m_position[2] = 0;
    }

    double m_position[3];    // +0x0: what sets the 8-byte alignment (inferred: a double-precision position)
    // The names below are not the original's (roles inferred from the SDK's AkImageSourceParams, unproven).
    AkReal32 m_fScaleA;  // +0x18: 1.0 when built (inferred fDistanceScalingFactor)
    AkReal32 m_fScaleB;  // +0x1C: 1.0 when built (inferred fLevel)
    AkReal32 m_fValue;   // +0x20: 0 when built (inferred fDiffraction)
    AkUInt32 m_uValue;   // +0x24: 0 when built (role unknown)
    AkUInt8 m_uSideA;    // +0x28: 0 when built (inferred uDiffractionEmitterSide)
    AkUInt8 m_uSideB;    // +0x29: 0 when built (inferred uDiffractionListenerSide)
};
struct SpatialImageTexture {
    // One texture of id 0 (fn_7100B2AE20's AddLast leaves the other three ids alone; inferred AkImageSourceTexture).
    SpatialImageTexture() : m_uNumTexture(1) { m_textureIDs[0] = 0; }
    AkUInt32 m_uNumTexture;  // +0x0 (inferred)
    AkUInt32 m_textureIDs[4];  // +0x4 (inferred)
};
struct SpatialImageSettings {
    SpatialImageParams m_params;    // +0x0
    SpatialImageTexture m_texture;  // +0x30
};

// An item of TUnk_B29D00 (0x60 bytes, sorted by m_uKey; role name, not the original's).
struct TUnk_B29D00Item {
    TUnk_B29D00Item() : m_uKey(0) {}
    AkUInt32 GetKey() const { return m_uKey; }
    // Takes in_rFrom's values and string (inferred: the item's Transfer, as the array moves it).
    void Transfer(TUnk_B29D00Item& in_rFrom) {
        m_uKey = in_rFrom.m_uKey;
        m_settings.m_params = in_rFrom.m_settings.m_params;
        m_settings.m_texture = in_rFrom.m_settings.m_texture;
        m_name.Transfer(in_rFrom.m_name);
    }

    AkUInt32 m_uKey;                  // +0x0
    SpatialImageSettings m_settings;  // +0x8
    SpatialOwnedString m_name;        // +0x50
};

// A pool-9 array of TUnk_B29D00Item sorted by key (TUnk_<function>: no table; inferred: the SDK's AkSortedKeyArray,
// whose Erase moves the following items down one by one). Held by SpatialComponentPart and by lbl_71011CE880.
struct TUnk_B29D00 : public SpatialTransferKeyArray<AkUInt32, TUnk_B29D00Item, 9> {
    // Erases the item keyed in_uKey; false without one (unit_7100B28E90, not written yet; the Unset role).
    bool fn_7100B29D00(AkUInt32 in_uKey);
};

// An item of SpatialComponentPart::m_byKey (0x30 bytes, sorted by m_uKey; role name, not the original's).
struct TUnk_B2A600 {
    TUnk_B2A600() : m_uKey(0), m_uBlockCount(0), m_pBlock(0), m_bActive(false) {}
    // fn_7100B2A600 (unit_7100B28E90, not written yet): frees m_pBlock and clears m_uBlockCount.
    ~TUnk_B2A600();
    AkUInt32 GetKey() const { return m_uKey; }
    // Takes in_rFrom's values, block and items, leaving it empty (as fn_7100B2B420 moves the items).
    void Transfer(TUnk_B2A600& in_rFrom) {
        m_uKey = in_rFrom.m_uKey;
        m_pBlock = in_rFrom.m_pBlock;
        m_uBlockCount = in_rFrom.m_uBlockCount;
        m_bActive = in_rFrom.m_bActive;
        m_items.Transfer(in_rFrom.m_items);
        in_rFrom.m_uKey = 0;
        in_rFrom.m_pBlock = 0;
        in_rFrom.m_uBlockCount = 0;
    }
    // Hands m_uKey to fn_7100A06F20 and the owner's tracker, then terms m_items (unit_7100B28E90, not written yet;
    // run by SpatialComponentPart::fn_7100B2A640 on every item).
    void fn_7100B2A520(TUnk_E60678* in_pOwner);
    // Run by SpatialComponentPart::fn_7100B2AD20 on every item with the owner, its m_default and
    // g_spatialImageSources (unit_7100B28E90, not written yet; role unproven).
    void fn_7100B29E80(TUnk_E60678* in_pOwner, TUnk_B29D00* in_pDefault, TUnk_B29D00* in_pShared);

    AkUInt32 m_uKey;      // +0x0
    TUnk_B29D00 m_items;  // +0x8
    // The names below are not the original's (roles unproven).
    AkUInt32 m_uBlockCount;  // +0x18: cleared with m_pBlock
    void* m_pBlock;          // +0x20: a pool-9 block the destructor frees
    bool m_bActive;          // +0x28: set by fn_7100B2AD20 for the tracker's active keys
};

class SpatialComponentPart {
public:
    // Hands every item of m_byKey to in_pOwner (fn_7100B2A520), then terms both arrays (the owner's destructor runs it
    // first; role unproven).
    void fn_7100B2A640(TUnk_E60678* in_pOwner);
    // Sets the item in_uId of the list in_uKey (m_default for 0) to in_settings and in_pName, adding the list and the
    // item when missing (role read from its code).
    void fn_7100B2A790(AkUInt32 in_uKey, AkUInt32 in_uId, const SpatialImageSettings& in_settings, const char* in_pName);
    // Erases the item in_uId of the list in_uKey (m_default for 0; role read from its code).
    void fn_7100B2A8C0(AkUInt32 in_uKey, AkUInt32 in_uId);
    // Adds a list for every active key of the owner's tracker (m_keyRefs) and marks it active, then hands every
    // list to fn_7100B29E80 (caller fn_7100B3C0E0; role read from its code).
    void fn_7100B2AD20(TUnk_E60678* in_pOwner);
    // Empties the list in_uKey; for 0, m_default and every keyed list (role read from its code).
    void fn_7100B2A940(AkUInt32 in_uKey);

    SpatialTransferKeyArray<AkUInt32, TUnk_B2A600, 9> m_byKey;  // +0x0 (the name is not the original's)
    TUnk_B29D00 m_default;                                  // +0x10: the key-0 list (the name is not the original's)
};

// lbl_71011CE880 (this unit's .bss; proposed name g_spatialImageSources, role inferred): the list every key shares.
extern TUnk_B29D00 g_spatialImageSources;
// Sets in_uId of g_spatialImageSources to in_settings and in_pName (caller fn_7100AD7720; the name is not the original's).
void fn_7100B2AB60(AkUInt32 in_uId, const SpatialImageSettings& in_settings, const char* in_pName);
// Erases in_uId from g_spatialImageSources (caller fn_7100AD7880; the name is not the original's).
void fn_7100B2AC60(AkUInt32 in_uId);
// Terms g_spatialImageSources (callers fn_7100AD6A60, fn_7100AD7900).
void fn_7100B2AC80();

// TUnk_B0EA20 (TUnk_E60678::m_blocks) is in AkGeometrySet.h: SpatialNodeOwner holds one too.

// The 0x128-byte items of TUnk_E60678::m_records (TUnk_<destructor>), laid out in unit_7100AD42F0.h: its members
// need TUnk_E60558.h, which includes this header.
class TUnk_B3D920;

// The handler TUnk_E60678's slot 2 hands the game object's TUnk_E5E978 (unit_7100B37200, not written).
// TUnk_E5E978::fn_7100A97DF0 calls it with the game object (whose slot-7 component, +0x40, it reads as the
// TUnk_E60678) and a stack record; declared without them like TUnk_E5E978Handler until that typedef is fixed.
void fn_7100B3C0E0();

// table 0x7100E60678 (no RTTI): the component built by fn_7100ADAA20 (AkSink.cpp's unit), 0x118 bytes (its deleting
// destructor fn_7100B3C380, its destructor fn_7100B3C200). The subject of the TUnk_E607D0 / TUnk_E60838 tasks. Its
// base's table is 0x7100E606C8.
class TUnk_E60678 : public SpatialListedComponent<TUnk_E60678> {
public:
    // Inline in fn_7100ADAA20 (AkSink.cpp's unit), the one place that builds it.
    TUnk_E60678()
        : m_uValueA(0), m_uValueB(0), m_uValueC(0), m_iIndex(-1), m_bFlag(false), m_pLinked(0), m_part(), m_fValueA(0), m_fOffset(0),
          m_iLimit(-1), m_bProcessed(0), m_bSecondFlag(0) {}
    virtual ~TUnk_E60678();
    // slot 2 (fn_7100B3BFC0): builds the game object's TUnk_E5E978 when it has none and hands it fn_7100B3C0E0.
    virtual AKRESULT fn_71009DA480(AkUInt64 in_id);

    AkUInt32 fn_7100B3CC80();  // m_iLimit (or the settings' default), at most 32
    bool fn_7100B3CE60();  // the limit is not 0 and the tracker's fn_7100A71D70
    AkReal32 fn_7100B3CE90();  // the tracker's fn_7100A71F20 plus m_fOffset
    bool fn_7100B3CED0();      // the tracker's fn_7100A71D80
    // m_part.fn_7100B2A790, then the tracker
    void fn_7100B3CEE0(AkUInt32 in_uKey, AkUInt32 in_uId, const SpatialImageSettings& in_settings, const char* in_pName);
    void fn_7100B3CF20(AkUInt32 in_uKey, AkUInt32 in_uId);  // m_part.fn_7100B2A8C0, then the tracker
    void fn_7100B3CF60(AkUInt32 in_uKey);  // m_part.fn_7100B2A940, then the tracker
    bool fn_7100B3CFA0();  // the settings' m_uTrackerTest and the tracker's fn_7100A71D30
    // Refreshes the paths of m_records[in_uIndex] towards in_pEmitter (the TUnk_E607D0 / TUnk_E60838 tasks' slot 3
    // runs it for every position); true when they were traced (role read from its code, not written yet).
    bool fn_7100B3FFC0(AkUInt32 in_uIndex, TUnk_E606A0* in_pEmitter, SpatialManager* in_pManager);
    // Links the component to the emitter of game object in_emitterId (-1: none): drops the old link unless it is that
    // object's and it is registered, makes the object's listener and tracker components and finds its TUnk_E606A0
    // (fn_7100ADA8B0), counting the link in its m_uLinkCount; deletes the object's slot-8 component when one is
    // missing. Then resizes m_records to the position count (AK_Success / AK_Fail; caller fn_7100B3C0E0, roles read
    // from the code).
    AKRESULT fn_7100B3C3B0(AkUInt64 in_emitterId);
    // Resizes m_positions to the game object's position count and copies each position in, moved out of its shape
    // (fn_7100B3BE30; caller fn_7100AD43A0; role read from the code).
    void fn_7100B3CFE0(SpatialManager* in_pManager);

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
    AkReal32 m_fValueA;  // +0x90: set with m_fOffset by message 26 (fn_7100ADA630; role unproven)
    AkReal32 m_fOffset;                        // +0x94
    AkInt32 m_iLimit;                          // +0x98: -1 for the settings' default
    AkUInt8 pad_9C[0x4];
    SpatialTaskSlot m_slots[3];                // +0xA0: termed last to first by the destructor
    // +0xD0: the destructor's first term; one per game-object position, each moved out of its shape
    // (fn_7100B3CFE0; role read from the code, not the original's name)
    AkPoolArray<TUnk_9FAD10Pos, 9> m_positions;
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
    // Inline in the task starters (fn_7100ADC2B0 etc.).
    TUnk_E60718() : m_next(0), m_slot(0), m_state(0), m_flags(0) {}
    virtual ~TUnk_E60718();
    virtual void fn_7100B403A0(SpatialManager* in_pManager) = 0;  // slot 2: run (inferred: fn_7100B3F880 calls it per task)
    // slot 3: refreshes the task's paths against the manager's shapes (the overrides look up shapes and owners on it)
    virtual void fn_7100B3F7F0(SpatialManager* in_pManager) {}
    virtual void fn_7100B3F800(SpatialTaskTally* io_pTally) {}  // slot 4: adds to the tally
    virtual void fn_7100B3E140(AkUInt32 in_uValue);  // slot 5: sets m_slot->m_value
    // slot 6: the base priority SpatialTaskSlot::fn_7100ADB1E0 queues a task with (no argument: the task starters pass
    // none in w1)
    virtual AkUInt32 fn_7100B3F810() { return 9; }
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
    explicit TUnk_E607D0(TUnk_E60678* in_pSubject) : m_pSubject(in_pSubject) {}  // inline in fn_7100ADC3F0
    // declared first: this file defines it, so the table is emitted here
    void fn_7100B3F800(SpatialTaskTally* io_pTally);
    void fn_7100B403A0(SpatialManager* in_pManager);
    void fn_7100B3F7F0(SpatialManager* in_pManager);
    AkUInt32 fn_7100B3F810() { return 1; }
    AkUInt32 fn_7100B42500() { return 20; }
    AkUInt32 fn_7100B42510() { return 4; }

    TUnk_E60678* m_pSubject;  // (the name is not the original's)
};

// table 0x7100E60838, 0x28 bytes.
class TUnk_E60838 : public TUnk_E60718 {
public:
    explicit TUnk_E60838(TUnk_E60678* in_pSubject) : m_pSubject(in_pSubject) {}  // inline in fn_7100ADC2B0
    // declared first: this file defines it, so the table is emitted here
    void fn_7100B3F800(SpatialTaskTally* io_pTally);
    void fn_7100B403A0(SpatialManager* in_pManager);
    void fn_7100B3F7F0(SpatialManager* in_pManager);
    AkUInt32 fn_7100B3F810() { return 1; }
    AkUInt32 fn_7100B42500() { return 18; }
    AkUInt32 fn_7100B42510() { return 1; }

    TUnk_E60678* m_pSubject;  // (the name is not the original's)
};

// table 0x7100E608A0, 0x28 bytes.
class TUnk_E608A0 : public TUnk_E60718 {
public:
    explicit TUnk_E608A0(TUnk_E60678* in_pSubject) : m_pSubject(in_pSubject) {}  // inline in fn_7100ADC530
    void fn_7100B403A0(SpatialManager* in_pManager);
    AkUInt32 fn_7100B3F810() { return 1; }
    AkUInt32 fn_7100B42500() { return 19; }
    AkUInt32 fn_7100B42510() { return 2; }
    bool fn_7100B3F830() { return false; }

    // +0x20: fn_7100B41320 calls TUnk_E60678::fn_7100B3CE90 on it and reads its m_pLinked (+0x68), as TUnk_E60838's
    // (the name is not the original's)
    TUnk_E60678* m_pSubject;
};

// table 0x7100E60908, 0x30 bytes.
class TUnk_E60908 : public TUnk_E60718 {
public:
    // Inline in fn_7100ADC670.
    TUnk_E60908(TUnk_E606A0* in_pQueues, AkUInt32 in_uNumTasks) : m_pQueues(in_pQueues), m_uNumTasks(in_uNumTasks) {
        m_flags = 1;
    }
    void fn_7100B403A0(SpatialManager* in_pManager);
    AkUInt32 fn_7100B3F810() { return 2; }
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
    // Inline in fn_7100ADB1E0.
    explicit TUnk_E60970(TUnk_E606A0* in_pEmitter) : m_pEmitter(in_pEmitter) { m_flags = 1; }
    // declared first: this file defines it, so the table is emitted here
    void fn_7100B3F800(SpatialTaskTally* io_pTally);
    void fn_7100B403A0(SpatialManager* in_pManager);
    AkUInt32 fn_7100B3F810() { return 0; }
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
    AkUInt32 fn_7100B3F810() { return 1; }
    AkUInt32 fn_7100B42500() { return 23; }
    AkUInt32 fn_7100B42510() { return 6; }

    // The names below are not the original's (roles unproven).
    // +0x20: the emitter's m_children item it refreshes (fn_7100AD43A0 builds the task from one and schedules it
    // through the item's m_slot)
    TUnk_ADCB20* m_pChild;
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
    AkUInt32 fn_7100B3F810() { return 3; }
    AkUInt32 fn_7100B42500() { return 24; }
    AkUInt32 fn_7100B42510() { return 7; }

    // The names below are not the original's (roles unproven).
    TUnk_ADCB20* m_pChild;    // +0x20: as TUnk_E609D8's
    // +0x28: the component whose record m_uIndex the paths lead to (slot 2 calls its fn_7100B3CFA0 / fn_7100B3CE60 /
    // fn_7100B3CC80; fn_7100B3FB20 reads its m_positions; slot 3 marks its game object's positions)
    TUnk_E60678* m_pSubject;
    AkUInt32 m_uIndex;        // +0x30: handed to fn_7100B3FB20 (role unproven)
    AkUInt8 pad_34[0x4];
};

// The traces slot 3 of TUnk_E609D8 / TUnk_E60A40 runs from the emitter to the shape into io_pPaths (0x200 / 0x274
// bytes, not written yet: whether they are members of a class is not known; roles unproven).
bool fn_7100B3F920(TUnk_E606A0* in_pEmitter, SpatialNodeOwner* in_pOwner, TUnk_ADCB20* io_pChild,
                   SpatialNodeShape* in_pShape, SpatialManager* in_pManager);
bool fn_7100B3FB20(TUnk_E60678* in_pSubject, AkUInt32 in_uIndex, SpatialNodeOwner* in_pOwner,
                   TUnk_ADCB20* io_pChild, SpatialNodeShape* in_pShape, SpatialManager* in_pManager);

// Traces the paths between two shapes into io_pPaths (TUnk_E60AA8's slots 2 and 3 run it; 0x190 bytes, not written
// yet: whether it is a member of a class is not known; roles unproven).
bool fn_7100B40160(SpatialNodeShape* in_pFirst, SpatialNodeShape* in_pSecond, SpatialNodeOwner* in_pOwner,
                   SpatialManager* in_pManager, TUnk_E604D8* io_pPaths);

// The two shape ids of a SpatialOwnerEntry as fn_7100B08940 copies them for a TUnk_E60AA8 (role name, not the
// original's).
struct SpatialShapeIDs {
    AkUInt64 m_firstID;
    AkUInt64 m_secondID;
};

// table 0x7100E60AA8, 0x48 bytes.
class TUnk_E60AA8 : public TUnk_E60718 {
public:
    // fn_7100B08B30 (SpatialTaskSlot's template) builds it from the owner entry's two shape ids, the owner's key, the
    // entry's paths and a side item of the first shape (arguments by value: all are loaded before the stores).
    TUnk_E60AA8(SpatialShapeIDs in_ids, AkUInt64 in_ownerKey, TUnk_E604D8* in_pPaths, TUnk_AEE500* in_pSideItem)
        : m_firstShapeID(in_ids.m_firstID), m_secondShapeID(in_ids.m_secondID), m_ownerKey(in_ownerKey),
          m_pPaths(in_pPaths), m_pSideItem(in_pSideItem) {}
    // declared first: this file defines it, so the table is emitted here
    void fn_7100B3F800(SpatialTaskTally* io_pTally);
    void fn_7100B403A0(SpatialManager* in_pManager);
    void fn_7100B3F7F0(SpatialManager* in_pManager);
    AkUInt32 fn_7100B3F810() { return 3; }
    AkUInt32 fn_7100B42500() { return 25; }
    AkUInt32 fn_7100B42510() { return 8; }

    // Set from fn_7100B08B30's arguments (AkGeometrySet.cpp's unit). The names are not the original's.
    AkUInt64 m_firstShapeID;   // +0x20: looked up with SpatialManager::fn_7100B16820
    AkUInt64 m_secondShapeID;  // +0x28: looked up with SpatialManager::fn_7100B16820
    AkUInt64 m_ownerKey;       // +0x30: looked up with SpatialManager::fn_7100B15380
    TUnk_E604D8* m_pPaths;     // +0x38: the paths between the two shapes
    // +0x40: SpatialNodeShape::fn_7100AEE500's item for the owner's side of the first shape (fn_7100B08940; role
    // unproven)
    TUnk_AEE500* m_pSideItem;
};

// table 0x7100E60B10, 0x38 bytes.
class TUnk_E60B10 : public TUnk_E60718 {
public:
    // fn_7100AEE3C0 (SpatialTaskSlot's template) builds it (arguments by value: all are loaded before the stores).
    TUnk_E60B10(AkUInt64 in_shapeID, AkUInt32 in_uSide, AkUInt32 in_uFirst, AkUInt32 in_uSecond)
        : m_shapeID(in_shapeID), m_uSide(in_uSide), m_uFirst(in_uFirst), m_uSecond(in_uSecond) {}
    // declared first: this file defines it, so the table is emitted here
    void fn_7100B3F800(SpatialTaskTally* io_pTally);
    void fn_7100B403A0(SpatialManager* in_pManager);
    AkUInt32 fn_7100B3F810() { return 2; }
    AkUInt32 fn_7100B42500() { return 26; }
    AkUInt32 fn_7100B42510() { return 9; }
    // Raises m_uFirst / m_uSecond to at least the given values (fn_7100AEE2F0 calls it on the task it already has for
    // the shape and side, after fn_7100AEE3C0, which builds a task of this table from the same four values, found one).
    void fn_7100B40E40(AkUInt32 in_uFirst, AkUInt32 in_uSecond);

    // The names below are not the original's (roles unproven).
    AkUInt64 m_shapeID;   // +0x20: looked up with SpatialManager::fn_7100B16820
    AkUInt32 m_uSide;     // +0x28: which of the shape's two owners (SpatialNodeShape::fn_7100AECAA0) it traces from
    AkUInt32 m_uFirst;    // +0x2C: the SpatialItemProcessor constructor's in_uValue
    AkUInt32 m_uSecond;   // +0x30: the SpatialItemProcessor constructor's in_uSecond
    AkUInt8 pad_34[0x4];
};

#endif
