#ifndef UNIT_71009F6DB0_H
#define UNIT_71009F6DB0_H

#include "AK/SoundEngine/Common/IAkPlugin.h"
#include "unit_710096A780.h"  // fn_710096C3B0 (TUnk_A65590::Term)
#include "unit_7100A48490.h"
#include "unit_7100A13620.h"  // TUnk_E5ACA8 (base of TUnk_E5BF98)
#include "unit_7100A17480.h"  // TUnk_A1ECE0 (TUnk_9FA300::m_positioning)
#include "unit_7100A39CA0.h"  // TUnk_A39CA0 (TUnk_9FA300::m_paramSet)
#include "AK/SoundEngine/Common/AkIndexable.h"

// Wwise (Audiokinetic) 2024.1 code of unit_71009F6DB0 with no symbols, no RTTI. The class and field names are not
// the original's; the roles are read from the code of unit_7100A6FA10.

class TUnk_E5DE88;
class TUnk_E5E048;
class TUnk_E5E978;
class TUnk_E5D488;

// What TUnk_A70410::m_pTracked points to: a counted entry with a key (TUnk_E5DEF8 adds and drops a reference).
class TUnk_A70860 {
public:
    AkUInt8 pad_0[0x28];
    AkUInt32 m_uKey;      // +0x28: compared with TUnk_9FA300::fn_71009FAC30's value
    AkUInt32 m_uRefCount;  // +0x2C
};

// One position of the game object, handed out by TUnk_9FA300::fn_71009FAD10 (0x30 bytes, copied as a whole; inferred:
// the SDK's AkWorldTransform with a 64-bit position). The names are not the original's.
// The 64-bit position of TUnk_9FAD10Out (inferred: the SDK's AkVector64). The name is not the original's.
struct TUnk_9FAD10Pos {
    double X;
    double Y;
    double Z;
};
// The orientations come first: the listener component (unit_71009D4A80) builds its rotation rows from the floats at
// +0x0..+0x18 of a copied entry and reads the position as doubles at +0x18.
struct TUnk_9FAD10Out {
    AkReal32 m_orientationFront[3];  // +0x0
    AkReal32 m_orientationTop[3];    // +0xC
    TUnk_9FAD10Pos m_position;       // +0x18
};

// An entry of TUnk_A66440::m_pEmitters (0x38 bytes: the stride fn_71009FAD10 indexes with; inferred: the
// SDK's AkChannelEmitter). The names are not the original's.
struct TUnk_A70410PositionEntry {
    TUnk_9FAD10Out m_transform;  // +0x0
    AkUInt32 m_uInputChannels;   // +0x30 (role unproven)
};

// What TUnk_A70410::m_pPositions points to (the game object's positions component, unit_7100A64F90).
class TUnk_E5D3F0;
// What TUnk_A70410::m_pOtherComponent points to (the listeners component, classes/TUnk_E59930.h).
class TUnk_E59930;
// What TUnk_A70410::m_pListener points to (the listener component, unit_71009D4A80.h).
class TUnk_E58100;

// What TUnk_A70410::fn_7100A65590 hands out: a set whose +0x10 array holds 64-bit listener ids (the source plug-in
// node's +0x30 slot 7 copies them out). The names are not the original's.
class TUnk_A65590 {
public:
    // The listener id in_id when the set holds it, else null (a search of the sorted ids, as AkNodeHybridArray's
    // BinarySearch; fn_71009FAE20 runs it; inferred: the SDK's AkSortedKeyArray::Exists). Role name.
    AkUInt64* Exists(AkUInt64 in_id) const {
        AkInt32 iBase = 0;
        AkUInt32 uNumToSearch = m_listeners.m_length;
        while (uNumToSearch > 0) {
            AkInt32 iPivot = iBase + (uNumToSearch >> 1);
            AkUInt64* pPivot = m_listeners.m_items + iPivot;
            if (*pPivot == in_id) {
                return pPivot;
            }
            if (*pPivot < in_id) {
                iBase = iPivot + 1;
                uNumToSearch--;
            }
            uNumToSearch >>= 1;
        }
        return 0;
    }

    // Empties the set and gives a block from pool 4 back (not the inside room); TUnk_E59930::fn_7100A05280 runs it
    // (the SpatialHybridArray::Term form). Role name, not the original's.
    void Term() {
        if (m_listeners.m_items) {
            m_listeners.m_length = 0;
            if (static_cast<void*>(m_listeners.m_items) != m_buffer) {
                fn_710096C3B0(4, m_listeners.m_items);
            }
            m_listeners.m_items = 0;
            m_listeners.m_reserved = 0;
        }
    }

    AkUInt8 m_buffer[0x10];             // +0x0: room for two ids inside (a pool-4 hybrid array, TUnk_E59930::m_listC)
    AkNodeArray<AkUInt64> m_listeners;  // +0x10
};

// The game object a voice context plays on (TUnk_9FA300::m_rtpcKey.m_pGameObj). Its tracker (TUnk_E5E048) is made from pool 4
// on first use and given the object's id (m_id). It is also the game object an action is posted on
// (AkActionPending::m_pGameObj): the switch / RTPC actions store that pointer into TUnk_SwitchRtpcKey::m_pGameObj.
// Inferred: the SDK's CAkRegisteredObj (reference count, registry, positions, listeners); not proven, so the
// placeholder name stays.
// The game object's components at +0x8..+0x50 (ten slots; its destructor fn_7100A136B0 runs slot 0 of each one set
// and gives it back to pool 4, then clears the slot): SpatialComponentBase, unit_7100A70AE0.h (inferred: the SDK's
// CAkRegisteredObj::m_Components).
class SpatialComponentBase;

class TUnk_A70410 {
public:
    // fn_7100A13620 (unit_7100A13620): every component slot empty, the id, one reference (the registry's:
    // m_bInRegistry). The registry (fn_7100A67860) makes the object from pool 4 with a derived table (E5D428, 0x78
    // bytes).
    TUnk_A70410(AkUInt64 in_id);

    // The number of the object's emitter-listener pairs (unit_7100A64F90; role from the source plug-in node's +0x30
    // slot 1).
    AkUInt32 fn_7100A65650();
    // The object's listener set (unit_7100A64F90).
    TUnk_A65590* fn_7100A65590();
    // The listeners component of slot 1, else TUnk_E59930's shared one (made on first use; unit_7100A64F90). Read
    // like the SDK's GetComponentOrDefault (inferred, not proven).
    TUnk_E59930* fn_7100A654D0();
    // Sets bit in_uBit - 1 of the linked component's mask, making the component first when missing; refreshes it
    // (fn_7100A97DF0) when the bit was new or the positions are dirty, then clears that flag (unit_7100A64F90; caller
    // the switch manager's fn_7100A14C60; role unproven).
    void fn_7100A65720(AkUInt32 in_uBit);
    // A new component of type T (pool 4, value-initialised) put in io_pSlot for this object; its slot 2 runs with m_id
    // and, when that fails, it is deleted and the slot cleared (null). Inline in fn_7100A65720 and TUnk_E5D3F0's
    // fn_7100A66110 for m_pLinkedComp. Inferred: the SDK's CAkRegisteredObj::CreateComponent; role name.
    template <typename T>
    T* CreateComponent(T*& io_pSlot) {
        T* pComp = AkNew(4, T());
        if (pComp) {
            io_pSlot = pComp;
            pComp->m_pGameObj = this;
            if (pComp->fn_71009DA480(m_id) != AK_Success) {
                AkDelete(4, pComp);
                io_pSlot = 0;
                return 0;
            }
        }
        return pComp;
    }

    // The component in io_pSlot, made first (CreateComponent) when the slot is empty; null when it cannot be made
    // (inline in the registry's setters, unit_7100A66EA0; inferred: the SDK's GetComponent-or-create role).
    template <typename T>
    T* GetOrCreateComponent(T*& io_pSlot) {
        T* pComp = io_pSlot;
        if (!pComp) {
            pComp = CreateComponent(io_pSlot);
        }
        return pComp;
    }

    // Slot 0 of its table: the MIDI context's release calls it before giving the object back to pool 4.
    virtual ~TUnk_A70410();

    // Reference counting on m_lRef (the SDK's CAkRegisteredObj::AddRef/Release roles, inferred; inline: the MIDI
    // context's constructor and destructor run them on its game object). A count back at 1 with m_bInRegistry set
    // means only the registry holds the object. Role names, not the original's.
    bool isOnlyInRegistry() const { return m_lRef < 2 && m_bInRegistry; }
    // Both directions test the same state before and after the count changes (the original reads the flag after
    // the add: the old-state test folds into cmp old,#1 and a tbz on the flag).
    void addRef() {
        bool bWasOnlyInRegistry = isOnlyInRegistry();
        ++m_lRef;
        if (bWasOnlyInRegistry && !isOnlyInRegistry())
            fn_7100A138A0();
    }
    // The test before the decrement is what the original evaluates (cmp old,#2; cset lo; and; ccmp): the object
    // leaves when its count reaches 0 or when this release leaves only the registry's reference.
    void release() {
        bool bWasOnlyInRegistry = isOnlyInRegistry();
        if (--m_lRef == 0 || (!bWasOnlyInRegistry && isOnlyInRegistry())) {
            fn_7100A138C0();
            if (m_lRef == 0) {
                this->~TUnk_A70410();
                fn_710096C3B0(4, this);
            }
        }
    }
    // Hand the object to the registry at lbl_71011CA628 (fn_7100A67C20 / fn_7100A67D20; unit_7100A13620).
    void fn_7100A138A0();
    void fn_7100A138C0();

    // +0x8..+0x50: the component slots (SpatialComponentBase); the ones other code reads are typed by their use.
    TUnk_E5D3F0* m_pPositions;            // +0x8: slot 0 (the name is not the original's)
    // +0x10: slot 1, the listeners component (fn_7100A654D0 falls back to TUnk_E59930's shared one; the name is not
    // the original's).
    TUnk_E59930* m_pOtherComponent;
    // +0x18: slot 2, the component of table 0x7100E5E978 (unit_7100A96F30); TUnk_E60678's slot 2 (fn_7100B3BFC0)
    // builds it when null and its destructor (fn_7100B3C200) resets it (role unproven; the name is not the original's).
    TUnk_E5E978* m_pLinkedComp;
    // +0x20: slot 3, the listener component (TUnk_E58100; the registry's fn_7100A68CC0 makes it from pool 4 when
    // null; TUnk_E58100::fn_71009D4E50 reads it). The name is not the original's.
    TUnk_E58100* m_pListener;
    SpatialComponentBase* m_pMidComponent;  // +0x28: slot 4 (no reader seen yet)
    // +0x30: slot 5, the keyed-values component of table 0x7100E5D488 (unit_7100A66EA0): the registry's
    // fn_7100A69700 builds it when null (role name, not the original's).
    TUnk_E5D488* m_pKeyedValues;
    TUnk_E5E048* m_pTracker;                   // +0x38: slot 6
    SpatialComponentBase* m_pLateComponents[2];  // +0x40, +0x48: slots 7, 8 (no reader seen yet)
    TUnk_A70860* m_pTracked;                   // +0x50: slot 9
    AkUInt64 m_id;            // +0x58
    AkUInt32 m_lRef;          // +0x60: the reference count (unsigned: release compares the old count with
                              // cmp #2; cset lo) (the name is not the original's)
    bool m_bInRegistry;       // +0x64 (a bool, not a bit: release ands it with the compare's cset unmasked; role
                              // unproven; the name is not the original's)
};

// What TUnk_9FA300::fn_71009DA4A0 hands out (inferred: the context's attenuation, the SDK's CAkAttenuation): table
// 0x7100E593C8, 0x220 bytes from pool 2 (fn_71009F7630), index 5 (fn_71009F8040), type 24 (fn_71009F8030); 19 curves
// (+0x30, 0x18 bytes each), the index of the curve each use takes (+0x1F8, 0xFF for none) and a list at +0x210. The
// names are not the original's.
class TUnk_9DA4A0 : public TUnk_E5AB90 {
public:
    // A curve point (12 bytes; inferred AkRTPCGraphPoint: the distance, the value, the interpolation).
    struct Point {
        AkReal32 m_fFrom;  // +0x0
        AkReal32 m_fTo;    // +0x4
        AkUInt32 m_eInterp;  // +0x8
    };
    // A curve (0x18 bytes; inferred CAkConversionTable).
    struct Curve {
        Curve() : m_pPoints(0), m_uNumPoints(0), m_eScaling(0), m_uState(1) {}
        // Gives the points back to pool 0 and resets the curve (inferred: CAkConversionTable::Unset).
        void Unset() {
            if (m_pPoints) {
                fn_710096C3B0(0, m_pPoints);
            }
            m_pPoints = 0;
            m_uNumPoints = 0;
            m_eScaling = 0;
            m_uState = 1;
        }
        // Sets the points from bank data (in_uNumPoints of them, scaling in_eScaling; fn_7100984B20, unit_71009827E0,
        // inferred CAkConversionTable::Set): AK_Success when they changed, AK_PartialSuccess when equal (TUnk_E5B138
        // keeps its ranges then), else a failure.
        AKRESULT fn_7100984B20(Point* in_pPoints, AkUInt32 in_uNumPoints, AkUInt8 in_eScaling);
        // Reworks the points' values in place with pi / 2 and pi constants (unit_71009827E0, not written; TUnk_A0DB30's
        // fn_7100A0DD00 runs it after dropping scaling 2; role unproven).
        void fn_7100984CE0();
        // The curve's value at in_fValue, starting the point search at io_uIndex and leaving the found point there
        // (unit_71009743E0, 0x2F0 bytes, not written; 22 callers; inferred CAkConversionTable::Convert).
        void fn_71009779E0(AkReal32 in_fValue, AkUInt32& io_uIndex, AkReal32& out_fValue);
        // Inline (no copy): fn_71009779E0 from the last point (m_uState), 0 without points; TUnk_E56BF8::fn_710098F600
        // and TUnk_SwitchMgr::fn_7100A14C60 inline it. Role name, not the original's.
        AkReal32 Convert(AkReal32 in_fValue) {
            if (m_pPoints) {
                AkUInt32 uIndex = m_uState;
                AkReal32 fValue = 0.0f;
                fn_71009779E0(in_fValue, uIndex, fValue);
                m_uState = uIndex;
                return fValue;
            }
            return 0.0f;
        }

        Point* m_pPoints;      // +0x0
        AkUInt32 m_uNumPoints;  // +0x8
        AkUInt8 m_eScaling;    // +0xC: 0 when unset (role unproven; the name is not the original's)
        AkUInt32 m_uState;     // +0x10: 1 when unset; fn_71009779E0's last point (role name, not the original's)
    };

    TUnk_9DA4A0();  // fn_71009F7670
    ~TUnk_9DA4A0() override;  // fn_71009F77E0 (D0 fn_71009F7A90)
    static TUnk_9DA4A0* fn_71009F7630();  // made from pool 2
    // Reads its bank data (unit_71009F7060, not written; the bank reader TUnk_9F3320::fn_71009F0760 calls it on a new object;
    // inferred the SDK's SetInitialValues).
    AKRESULT fn_71009F7AC0(AkUInt8* in_pData, AkUInt32 in_ulDataSize);
    AkUInt32 fn_7100A083C0() override;  // fn_71009F8020: 0
    AkUInt32 fn_7100A083D0() override;  // fn_71009F8030: type 24
    void fn_7100A08420() override;      // fn_71009F8040: index 5

    AkUInt8 pad_18[0x18];
    Curve m_aCurves[19];          // +0x30
    // +0x1F8: [0] the dry volume's, [1] the auxiliary sends' (inferred), 0xFF for none.
    AkUInt8 m_aCurveToUse[19];
    AkUInt8 pad_20B[0x5];
    // +0x210: emptied first by the destructor (role unproven; the name is not the original's).
    TUnk_A6AAE0 m_list;
};

// A voice context (made at fn_71009FA300's callers; fn_71009FA300 stores TUnk_E5DE88's factory result in
// m_pVoiceTracker). Fields: m_params.VolumeDB() is a level in dB (TUnk_E5DFD8 turns it into a gain the SDK's fast
// 10^(x/20) way and compares it with the -96.3 dB threshold); m_params.m_uTrackKey is the key TUnk_E5E048 files the
// tracked object under.
//
// The voice context is polymorphic: TUnk_E5BE80 holds it at +0x18 (its sub-table lbl_7100E5BF98 there, 24 slots) with
// a second table at its +0x68 (sub-table lbl_7100E5C068, 7 slots). The slots are known from TUnk_E5BE80's tables
// only; each is named after the entry there. Slots 0, 8 and 19-23 (5 and 6 at TUnk_A44420) and the +0x68 base's
// slots 2-6 are inline (their one copy is in unit_7100979E10).
// Out records of TUnk_9FA300's lookups (types not read here).
struct TUnk_9FAEF0Out;
struct TUnk_9FAD60Out;
// fn_71009FAE20's out record: the first position's transform of the game object a listener follows (the 0x30 bytes
// it copies; inferred: the SDK's AkWorldTransform, the type of TUnk_9FAD10Out). The name is not the original's.
struct TUnk_9FAE20Out {
    TUnk_9FAD10Out m_transform;  // +0x0
};

class TUnk_9CD6A0;
class TUnk_E5BE80;
class TUnk_A55350;

// A 12-byte record the voice keeps at +0x34C; the source plug-in node's +0x28 slot 15 returns it by value (in x0/x1).
// Its first byte is a MIDI status (0x80/0x90, the voice's constructor tests it; inferred the SDK's AkMidiEventEx).
// The names are not the original's.
struct TUnk_E5BE80Event {
    // A note-off, note-on or note-aftertouch status (0x80, 0x90, 0xA0; inferred: the SDK's
    // AkMidiEventEx::IsNoteEvent).
    bool IsNoteEvent() const { return m_byType == 0x80 || m_byType == 0x90 || m_byType == 0xA0; }
    // The note (0xFF unless a note event) and the channel (inferred: the SDK's AkMidiEventEx::GetNoteAndChannel).
    void GetNoteAndChannel(AkUInt8& out_byNote, AkUInt8& out_byChan) const {
        out_byNote = IsNoteEvent() ? m_byNote : 0xFF;
        out_byChan = m_byChan;
    }

    AkUInt8 m_byType;  // +0x0: the MIDI status (0 for none)
    AkUInt8 m_byChan;  // +0x1: the channel (0xFF for none; TUnk_9FA500Record's constructor sets both)
    AkUInt8 pad_2[0x2];
    // +0x4: the note of a note event (the layer context reads this byte alone; role unproven)
    AkUInt8 m_byNote;
    // +0x5: the velocity of a note event (fn_71009CE810 takes a note-on only with one; role unproven)
    AkUInt8 m_byVelocity;
    AkUInt8 pad_6[0x2];
    AkUInt32 m_uC;
};

// What the voice context's slot 13 fills (fn_71009FA500 the game object and the kind; the voice's fn_7100A44420 all
// of it; inferred the SDK's AkModulatorTriggerParams). The node root's slot 46 takes one (TUnk_E56BF8's slots 7 and
// 14 build it with the constructor below). The names are not the original's.
struct TUnk_9FA500Record {
    // The defaults TUnk_E56BF8's slots 7/14 store (0xFF00 into the event's first two bytes, zeroes elsewhere). The
    // kind starts at 1: the layer context's fn_7100A229A0 stores 1 there before its own value (its record escapes
    // in a loop, so the store stays).
    TUnk_9FA500Record()
        : m_pGameObj(nullptr), m_pNote(nullptr), m_uTargetKey(0), m_uTargetNodeID(0), m_playingID(0),
          m_uSeekPosition(0), m_eKind(1) {
        m_event.m_byType = 0;
        m_event.m_byChan = 0xFF;
        m_pVoice = nullptr;  // in the body: the callers store +0x28 before +0x38
    }

    TUnk_A70410* m_pGameObj;   // +0x0
    TUnk_E5BE80Event m_event;  // +0x8: the voice's m_event
    TUnk_9CD6A0* m_pNote;      // +0x18: the voice's m_pNote
    AkUInt32 m_uTargetKey;     // +0x20: the context's m_rtpcKey.m_uTarget
    // +0x24: the node root's slot 46 compares the node's id with it (TUnk_E56BF8's slot 14 stores its slot 13's
    // answer; role unproven).
    AkUInt32 m_uTargetNodeID;
    AkUInt32 m_playingID;      // +0x28: the voice's m_playingID
    AkUInt32 m_uSeekPosition;  // +0x2C: the voice's m_uSeekPosition
    AkUInt32 m_eKind;          // +0x30: 1 or 2 (0 from a voice without bit 7 of +0x306) (role unproven)
    TUnk_E5BE80* m_pVoice;     // +0x38: the voice that filled it
};

// table 0x7100E5C1F0: the base of every context the node root lists (11 slots, constructor fn_7100A47060, destructor
// fn_7100A470C0, deleting destructor fn_7100A47150 a trap: abstract; code in unit_7100A46060); 0x68 bytes. Derived:
// the voice context TUnk_9FA300 (tables E59818, E5EE00, TUnk_E5BE80's +0x18), the MIDI clip context's +0x70 base
// (table E57AD0) and table E5C650 (constructor fn_7100A4B600). Slots 0..10 are the same in all of them; slots
// 11..23 are TUnk_9FA300's own. It derives from TUnk_E5ACA8: the constructor runs that one's inline constructor (the
// key's 0/0xFF defaults and the empty array, stored before the key is copied over them) and the destructor ends in
// ~TUnk_E5ACA8 (fn_7100A16A60); slot 0 is the base's (the one body fn_710097BC90).
// An entry of TUnk_E5BF98::m_entries (0x18 bytes): a group the context registered for one owned entry of a node
// (fn_7100A6B620 matches +0x8 with the item's id at +0x4 and the group with the item's +0x0/+0xD; the voice context's
// list at +0x1D0 hands fn_7100A6B620 its +0x10 item). Role names, not the original's.
struct TUnk_A6B620Item {
    TUnk_SwitchArg m_group;    // +0x0: registered with the switch manager (fn_7100A16DE0 unregisters it)
    AkUInt32 m_itemID;         // +0x8: the item's id
    TUnk_A6AAE0Item* m_pItem;  // +0x10
};

// TUnk_E5BF98::m_entries, kept sorted by group (named after its first member; it reads like an SDK sorted-key array,
// inferred). The name is not the original's. Both members are in unit_7100A66EA0.
struct TUnk_A6B620 : AkNodeArray<TUnk_A6B620Item> {
    // Takes out the entry with in_pItem's id; out_bGroupUsed: another entry still has in_pItem's group (false when the
    // group is unset: kind 8 or id 0). True when an entry was taken out.
    bool fn_7100A6B620(TUnk_A6AAE0Item* in_pItem, bool* out_bGroupUsed);
    // Adds an entry for in_pItem (its group, its id and the item; sorted insert fn_7100A6BD20): AK_Success, or
    // AK_InsufficientMemory.
    AKRESULT fn_7100A6B5C0(TUnk_A6AAE0Item* in_pItem);
    // Takes out entry in_uIndex; out_bGroupUsed as in fn_7100A6B620 (its group is still at that index or the one before).
    void fn_7100A6B7A0(AkUInt32 in_uIndex, bool* out_bGroupUsed);
};

class TUnk_E5BF98 : public TUnk_E5ACA8 {
public:
    TUnk_E5BF98(const TUnk_SwitchRtpcKey& in_key);  // fn_7100A47060
    // Slot 1 (fn_7100A473A0, not written): overrides the base's slot 1; the body reads the 2nd argument as a 40-bit
    // group by value and the 4th/5th as float pointers (TUnk_SwitchAware's slot 1, the base's).
    void fn_710097F0E0(TUnk_SwitchArg in_arg, TUnk_SwitchRtpcKey* in_pKey, const AkUInt32* in_pOldValue,
                       const AkUInt32* in_pValue) override;
    virtual ~TUnk_E5BF98();
    // Slot 4: the node root's slots 82/83 call it for a listed context; forwards to slot 10 (the id becomes 13 when it
    // is 4 and io_pTarget's node key is not that of the node at +0x50).
    virtual void fn_7100A47350(AkNodeParamTarget* io_pTarget, AkUInt32 in_id, AkReal32 in_fValue, AkReal32 in_fDelta);
    // Slots 5/6: the node root's slots 84/85 hand both of their arguments on (an id / a mask of ids). Empty in the
    // base (fn_7100A47E30, fn_7100A47E40).
    virtual void fn_710097BCA0(bool in_bFlag, AkUInt32 in_uValue);  // slot 5
    virtual void fn_710097BCB0(bool in_bFlag, const AkUInt64& in_uMask);  // slot 6
    // slot 7: a 64-bit mask (0x0103FFFA47FFFFFF in TUnk_9FA300's fn_71009FD660); pure in the base
    virtual AkUInt64 fn_71009FD660() const = 0;
    virtual bool fn_71009CAE10() { return true; }  // slot 8 (the one copy is in unit_71009C9530)
    // Slot 9: drops the entries whose item has no m_uUseCount (unregistering a group no other entry uses), then lists
    // the context with its node again (fn_7100A47620 with slot 7's mask and slot 8's answer).
    virtual void fn_7100A47680();
    // slot 10: pure in the base (named after TUnk_E5BE80's entry)
    // slot 10: pure in the base (named after TUnk_E5BE80's entry). Slot 4 hands its io_pTarget on as the first
    // argument, its possibly changed id as in_paramID and the id it was called with as in_uArg2.
    virtual void fn_7100A43800(AkNodeParamTarget* io_pTarget, AkUInt32 in_paramID, AkUInt32 in_uArg2,
                               AkReal32 in_fValue, AkReal32 in_fArg) = 0;

    // Hands slot 7's mask and slot 8's answer on (unit_7100A46060; callers pass a pointer to the mask).
    void fn_7100A47790(const AkUInt64* in_pMask, bool in_bFlag);

    // Lists the context with in_pNode (once: sets m_pNode and adds it to g_akNodeContexts; fn_7100A47160).
    void fn_7100A47160(TUnk_A4BE10* in_pNode);
    // Hands the mask and flag to in_pNode's fn_7100A519C0, then lists the context with it (fn_7100A47620).
    void fn_7100A47620(TUnk_A4BE10* in_pNode, const AkUInt64* in_pMask, bool in_bFlag);

    // +0x48: the next context listed under the same node (g_akNodeContexts's bucket lists; role from
    // fn_7100A471A0 / fn_7100A47800).
    TUnk_E5BF98* m_pNextListed;
    TUnk_A4BE10* m_pNode;  // +0x50: the node it is listed with (null when not listed)
    // Adds an entry for in_pItem and registers its group (fn_7100A16B00) when the entry went in; a kind-4 item with
    // value 0 or 5 is skipped when fn_7100A34A00 answers true for its group id. The node root's slot 79
    // (fn_7100A51C60) calls it for its owned entries.
    void fn_7100A47A00(TUnk_A6AAE0Item* in_pItem);
    // Drops in_pItem's entry and unregisters its group when no other entry uses it (the node root's slot 80,
    // fn_7100A51EC0, hands it every owned entry; formerly declared on AkNodeAuxTarget, which is this class).
    void fn_7100A47A80(TUnk_A6AAE0Item* in_pItem);

    // +0x58: the groups registered for owned entries of nodes (fn_7100A47680 walks it backwards; the destructor
    // frees it).
    TUnk_A6B620 m_entries;
};

// The node -> listed contexts table at lbl_71011CB4A0 (unit_7100A46060; its static constructor zeroes +0x8..+0x1C and
// registers the destructor with atexit). Buckets are chosen by an FNV-1 hash of the 8 bytes of the context's m_pNode;
// each bucket entry heads a list of the contexts listed with that node (through m_pNextListed). Role names, the names
// are not the original's (lead: an SDK AkHashList of the parameter-node targets).
struct TUnk_NodeContextBucket {
    TUnk_NodeContextBucket* m_pNext;
    AkUInt32 m_uHash;
    TUnk_E5BF98* m_pFirst;
};

class TUnk_NodeContextTable {
public:
    // Gives every bucket entry back (pool 0), then the bucket array (inline: fn_7100A47AE0 is this on the one table).
    void Term() {
        for (AkUInt32 i = 0; i < m_buckets.m_length; ++i) {
            TUnk_NodeContextBucket* pBucket = m_buckets.m_items[i];
            while (pBucket) {
                TUnk_NodeContextBucket* pNext = pBucket->m_pNext;
                fn_710096C3B0(0, pBucket);
                pBucket = pNext;
            }
            m_buckets.m_items[i] = 0;
        }
        m_uCount = 0;
        m_buckets.term();
    }

    TUnk_NodeContextTable() : m_uCount(0) {}
    ~TUnk_NodeContextTable() { m_buckets.term(); }  // fn_7100A46C60

    bool fn_7100A471A0(TUnk_E5BF98* in_pContext);  // adds the context under its node (rehashes past 0.9 load)
    bool fn_7100A47800(TUnk_E5BF98* in_pContext);  // takes the context out of its node's list
    void fn_7100A47E60();                          // grows and rehashes the buckets

private:
    AkUInt8 pad_0[0x8];  // not set by the static constructor; no reader seen

public:
    AkNodeArray<TUnk_NodeContextBucket*> m_buckets;  // +0x8
    AkUInt32 m_uCount;                               // +0x18: entries in the buckets
};

// Empties the node -> listed contexts table (g_akNodeContexts, static in unit_7100A46060; fn_71009D1AC0 calls it).
// Free: it takes no object, the table is the TU's own.
void fn_7100A47AE0();

// table 0x7100E5C650 (in unit_7100A48490's data; destructor fn_7100A4B600, deleting destructor fn_7100A4B650 with 0x98
// bytes; made inline by fn_7100A4D160 and fn_7100A52800): a context of the node root for property 0x35 only (slot 7's
// mask is bit 0x35; slot 10 keeps the value of id 0x35). Named after its table, the name is not the original's.
class TUnk_E5C650 : public TUnk_E5BF98 {
public:
    // Unlists the context for its mask's ids (bit 0x35, with true), then the base destructor.
    virtual ~TUnk_E5C650();
    AkUInt64 fn_71009FD660() const override;  // slot 7 (fn_7100A53EC0, unit_7100A4F7A0, not written): bit 0x35
    // Slot 10 (fn_7100A53ED0, unit_7100A4F7A0, not written): for id 0x35, the value as a 16-bit integer at +0x78.
    void fn_7100A43800(AkNodeParamTarget* io_pTarget, AkUInt32 in_paramID, AkUInt32 in_uArg2, AkReal32 in_fValue,
                       AkReal32 in_fArg) override;

private:
    AkUInt8 pad_68[0x10];

public:
    AkInt16 m_iProp35Value;  // +0x78: slot 10's value of id 0x35, as a 16-bit integer (role unproven)

private:
    AkUInt8 pad_7A[0x1E];
};

// The voice context's second base, at its +0x68 (sub-table lbl_7100E5C068 of TUnk_E5BE80): destructors and five
// inline slots. The destructor is inline and empty: ~TUnk_9FA300 (fn_71009F95A0) goes from its members straight to
// ~TUnk_E5BF98, and the binary has no table of this class's own.
class TUnk_E5C068 {
public:
    virtual ~TUnk_E5C068() {}
    virtual AKRESULT fn_710097BD40() { return AK_Fail; }
    virtual void* fn_710097BD50() { return 0; }
    virtual AKRESULT fn_710097BD60() { return AK_Fail; }
    virtual AKRESULT fn_710097BD70() { return AK_Fail; }
    virtual AKRESULT fn_710097BD80() { return AK_Fail; }
};

class TUnk_A44420;  // below
// What slot 14 (fn_7100A445A0) compares with its node's fn_7100A4CE20 pair (+0x228/+0x230; type not recovered,
// inferred the SDK's AkInitialSoundParams; TUnk_E5FD28's start passes null). The name is not the original's.
struct TUnk_A445A0Params;
class TUnk_E5EE00;  // unit_7100A9FDC0.h

class TUnk_E5AA88;  // the plug-in context (unit_7100A0C9D0.h)

// An item of TUnk_9FA300's +0x190 and +0x1A8 arrays (trivially destroyed; no reader found in the context's unit, so
// neither its type nor its size is recovered: the size here is a placeholder). The name is not the original's.
struct TUnk_9FA300Item {
    AkUInt8 pad_0[0x8];
};

// An item of TUnk_9FA300Params::m_offsets: the parameter id (byte +0; ids above 30 use slot 26) and the offset
// (+0xC) TUnk_E5EE00's slot 15 raises the value of that id's slot to (bytes +1..+0xB are the rest of fn_710097BDC0's
// 12-byte key, not read yet). The name is not the original's.
struct TUnk_9FA300ParamOffset {
    AkUInt8 m_uID;
    AkUInt8 pad_1[0xB];
    AkReal32 m_fValue;
};

// TUnk_9FA300Params' member at +0xF0 of the context: an array whose own destructor ends it (the context's destructor
// ends it after m_positioning, as a member of m_params). The name is not the original's.
struct TUnk_9FA300List {
    ~TUnk_9FA300List() { m_items.term(); }

    AkNodeArray<TUnk_9FA300ParamOffset> m_items;
};

// Slot of each parameter id 0..30 in TUnk_9FA300Params::m_fValues (26 for the ids without one; lbl_7100C448DC,
// 0x7C bytes of unsplit .rodata). Proposed name; the name is not the original's.
extern const AkUInt32 g_aParamSlotOfId[31];

// TUnk_9FA300's parameters at +0x88 (0xA4 bytes, 0xA8 with the tail pad): the constructor runs Clear() after its
// member initializers, and TUnk_E5EE00's slot 14 (fn_7100AA1030) runs the same Clear() inline. Named after its owner;
// the name is not the original's.
struct TUnk_9FA300Params {
    TUnk_9FA300Params() : m_pExtra(0), m_uParamMask(0x3FFC00C) { Clear(); }

    void Clear() {
        for (AkUInt32 i = 0; i < 26; ++i) {
            m_fValues[i] = 0.0f;
        }
        m_offsets.m_items.removeAll();
        m_uSourceFlag = 0;
        for (AkUInt32 i = 0; i < 4; ++i) {
            m_uAux[i] = 0;
        }
        m_uTrackKey = 0;
        m_fFadeRatio = 1.0f;
        m_bAlwaysTracked = false;
        m_uOtherFlags = 0;
        m_bNormalizeLoudness = false;
        m_uOtherFlags2 = 0;
        m_bOffsetsDirty = false;
    }
    // +0xE8 (slot 24): the volume in dB the mixer-input context turns into a gain (unit_7100ABA820) and the tracker
    // compares with the threshold (unit_7100A6FA10) (role from those readers; the name is not the original's).
    AkReal32 VolumeDB() const { return m_fValues[24]; }

    // +0x88: the values by slot (g_aParamSlotOfId; TUnk_E5EE00's slot 10 adds to them, slot 15 raises them to
    // m_offsets) (role unproven; the name is not the original's).
    AkReal32 m_fValues[26];
    // +0xF0: per-id offsets (0x10-byte items: id byte, value +0xC; fn_710097BDC0 finds or adds one) (role unproven).
    TUnk_9FA300List m_offsets;
    // +0x100: the product of the voice's gains and fades, at least 0 (the voice's slot 15 and the context level's slot
    // 16 compute it; inferred the SDK's fade ratio; the name is not the original's).
    AkReal32 m_fFadeRatio;
    // +0x104: Clear() zeroes them; TUnk_9FA300::fn_71009FD4D0 tests them as words (any set keeps the context
    // tracked; role unproven, the name is not the original's)
    AkUInt32 m_uAux[4];
    AkUInt32 m_uTrackKey;  // +0x114
    void* m_pExtra;  // +0x118: 0 from the constructor only (type not recovered; role unproven)
    // +0x120: a mask of parameters (0x3FFC00C from the constructor; slot 10 tests bit 0) (role unproven; the name is
    // not the original's)
    AkUInt64 m_uParamMask;
    // +0x128: the flag the voice's fn_7100A43E40 keeps (node slot 33 passes it on; stored as 16 bits; role unproven,
    // the name is not the original's)
    AkUInt16 m_uSourceFlag;
    AkUInt16 m_bAlwaysTracked : 1;  // +0x12A bit 0
    AkUInt16 m_uOtherFlags : 4;     // bits 1..4: Clear() zeroes them (no reader found yet; role unproven)
    // bit 5: TUnk_E5F870::fn_7100ACA7C0 applies the analysis data's loudness gain only when set (role inferred: the
    // SDK's loudness normalization switch; the name is not the original's)
    AkUInt16 m_bNormalizeLoudness : 1;
    AkUInt16 m_uOtherFlags2 : 4;    // bits 6..9: Clear() zeroes them (no reader found yet; role unproven)
    // bit 10: TUnk_E5EE00's slot 10 sets it when it adds an offset, slot 15 applies the offsets and clears it
    AkUInt16 m_bOffsetsDirty : 1;
    AkUInt16 pad_12A_11 : 5;
};

class TUnk_A54640;  // unit_7100A54B80.h (a path)
struct TUnk_A54AE0Target;  // unit_7100A54B80.h (what a path moves)

template <typename T, AkUInt32 N>
struct AkNodePool4HybridArray;  // unit_7100A64F90.h
struct TUnk_D9B00Out;           // unit_71009D4A80.h

// What TUnk_9FA300::fn_71009FD5A0 fills per plug-in context (0x10 bytes; the callers fn_7100AC1B20 / fn_7100AC6EA0 keep
// an array of them). Role names, not the original's.
struct TUnk_9FD5A0Item {
    AkUInt32 m_uID;                 // +0x0: the context's slot 2 answer (role unproven)
    AkUInt32 m_uReserved;           // +0x4: 0 (role unproven)
    AK::IAkPluginParam* m_pParam;   // +0x8: the context's parameters
};

class TUnk_9FA300 : public TUnk_E5BF98, public TUnk_E5C068 {
public:
    // fn_71009F93A0 (not written: the near-miss is in lane w40's wip): the context of in_pNode played on in_pGameObj.
    // The voice passes its parameters' +0x10 and its node, fn_7100ABF370 the same two; the body stores in_pNode at
    // m_pNode, counts it (+0x24: its TUnk_A1F340 count) and m_rtpcKey's game object (TUnk_A70410::addRef).
    TUnk_9FA300(TUnk_A70410* in_pGameObj, TUnk_A4BE10* in_pNode);
    // fn_71009F95A0 (out of line: TUnk_E5BE80's and TUnk_E5EE00's destructors call it): drops the owned entries'
    // groups, lists the context again, unregisters its groups, then ends the arrays and members.
    ~TUnk_9FA300() override;
    // The voice level this context is: only TUnk_A44420 runs slot 11's base body (TUnk_E5EE00 overrides it).
    // Defined after TUnk_A44420. Role name, not the original's.
    inline TUnk_A44420* AsVoice();
    // The key of the context's entry (reads +0x20 of the object at +0x1C0).
    AkUInt32 fn_71009FAC30();
    // One item per plug-in context of m_fxContexts into out_pItems (in_uUnused is not read; callers fn_7100AC1B20,
    // fn_7100AC6EA0).
    void fn_71009FD5A0(TUnk_9FD5A0Item* out_pItems, AkUInt32 in_uUnused);
    // Whether the context stays tracked: m_bAlwaysTracked or an aux word set, else (with a voice tracker and a game
    // object tracker) the tracker's flags with the voice tracker's slot 6 or its level and key, else its key flags
    // (callers fn_7100AA1030, fn_7100AB8DA0; role from the body; not written: block-layout near miss).
    bool fn_71009FD4D0();
    bool fn_71009F9F80(TUnk_A445A0Params* in_pParams);
    // The attenuation when m_bScaleDistance is set (cached at +0x188, else looked up by the id at +0x16C under the
    // engine's lock; unit_71009CF7B0), else NULL.
    TUnk_9DA4A0* fn_71009DA4A0();
    // The attenuation's curve 5 / curve 6 (by m_aCurveToUse) at in_fDistance, 0 without an attenuation or that curve
    // (the callers fn_71009D9BF0 / fn_71009D9D20 are not written; inferred: the SDK's spread and focus curves).
    AkReal32 fn_71009FB080(AkReal32 in_fDistance);
    AkReal32 fn_71009FB100(AkReal32 in_fDistance);
    // Clears m_bCacheValid and sets m_bHeld to in_bFlag (in_bUnused is passed, never read).
    void fn_71009FAA50(bool in_bFlag, bool in_bUnused);
    // Hands the object at +0x130 and m_pNode's fn_7100A537C0 value to g_pTickedArray's fn_7100A56190 when there is one
    // (unit_71009F7060, placeholder; the voice's fn_7100A42AC0 calls it once).
    void fn_71009FA480();
    // Pauses (in_bPause) or resumes the path at +0x130 when there is one (g_pTickedArray's fn_7100A56320 /
    // fn_7100A56370; the voice's fn_7100A430F0, fn_7100A434F0 and fn_7100A435C0 call it) (role from those calls).
    void fn_71009FD4A0(bool in_bPause);
    // m_paramSet's shared object's fn_7100A39560 with 0 when there is one, else m_paramSet.m_iId = 0 (the voice's
    // fn_7100A42B20 calls it; role unproven).
    void fn_71009FA520();
    // A property change of the context's node (the voice-level node's slot 24, fn_7100A6F100, hands it to each pending
    // context): slot 4 (fn_7100A47350) with a target built from in_rParams (its m_uValue as the node key, its
    // m_bIsFromBus as the bus flag). Lead, inferred: the SDK's CAkPBI::ParamNotification.
    void fn_71009FA540(TUnk_975C60Params& in_rParams);
    // Adds in_fValue to the context's property in_id (a switch over the ids 0x23.. into its offsets; unit_71009F7060,
    // placeholder; the voice-level node's slot 28, fn_7100A6F3A0, hands it to each pending context).
    void fn_71009FA770(AkUInt32 in_id, AkReal32 in_fValue);
    // Lookups the source plug-in node's +0x30 slots 2, 4, 8 and 9 forward to (out records of unknown types).
    AKRESULT fn_71009FAEF0(AkUInt32 in_uIndex, TUnk_9FAEF0Out& out_rRecord);
    AKRESULT fn_71009FAD10(AkUInt32 in_uIndex, TUnk_9FAD10Out& out_rRecord);
    AKRESULT fn_71009FAD60(AkUInt64 in_id, TUnk_9FAD60Out& out_rRecord);
    AKRESULT fn_71009FAE20(AkUInt64 in_id, TUnk_9FAE20Out& out_rRecord);
    // Members of unit_71009F7060 (placeholders; roles from the bodies, the names are not the original's):
    void fn_71009FA300();  // m_pVoiceTracker = TUnk_E5DE88's factory result for this context
    void fn_71009FAA30();  // m_pVoiceTracker's slot 4 (fn_7100A702C0) when there is one
    void fn_71009FAC40();  // m_pNode's slot 36 (fn_7100A4CDF0)
    // Slot 11's second half (fn_7100A422C0 and TUnk_E5EE00's run it last and answer its result; not written).
    AKRESULT fn_71009FA140();
    // m_pVoiceTracker's slot 7 answer (2), else m_pGameObj's multi-position type.
    AkUInt32 fn_71009FAC50();
    bool fn_71009FACB0();  // m_pVoiceTracker's slot 7 (fn_7100A702F0), false without one
    bool fn_71009FACD0();  // m_pVoiceTracker's slot 11 (fn_7100A70A30), false without one
    bool fn_71009FACF0();  // m_pVoiceTracker's slot 10 (fn_7100A70A20), false without one
    // The number of emitter-listener pairs for the listeners in in_listeners (in_eMode 0 from the mixer-input
    // context's slot 10, fn_71009D9A60; unit_71009F7060, not written; inferred: the SDK's pair count by listener set).
    AkUInt32 fn_71009FC300(const AkNodePool4HybridArray<AkUInt64, 0x10>& in_listeners, AkUInt32 in_eMode);
    // The in_uIndex-th pair record for those listeners (0x88 bytes; the first 0x78 are the TUnk_D9B00Out the mixer-input
    // context's slot 11 copies out), null when there is none (unit_71009F7060, not written).
    TUnk_D9B00Out* fn_71009FC560(const AkNodePool4HybridArray<AkUInt64, 0x10>& in_listeners, AkUInt32 in_eMode,
                                 AkUInt32 in_uIndex);

    // Slots 5/6 (fn_71009FD640, fn_71009FD650): clear m_bCacheValid.
    void fn_710097BCA0(bool in_bFlag, AkUInt32 in_uValue) override;
    void fn_710097BCB0(bool in_bFlag, const AkUInt64& in_uMask) override;
    AkUInt64 fn_71009FD660() const override;      // slot 7
    bool fn_71009CAE10() override { return true; }  // slot 8: fn_710097BCE0

    // Its own slots 11..23 (tables E59818, E5EE00 and TUnk_E5BE80's +0x18 sub-table; named after TUnk_E5BE80's
    // entries; table E59818 has its own entries at 11..13 and 16..18 and pure slots 14 and 15).
    virtual AKRESULT fn_7100A422C0();             // slot 11
    virtual void fn_7100A425A0(bool in_bFlag);     // slot 12
    // Slot 13 (base body fn_71009FA500): fills the game object and a kind (1 with in_bFlag, else 2) into io_pRecord.
    virtual void fn_7100A44420(TUnk_9FA500Record* io_pRecord, bool in_bFlag);
    // Slot 14: pure in table E59818; the voice's body (fn_7100A445A0, through the thunk fn_7100A44F40) tests the
    // pointer and reads +0x228/+0x230 from it.
    virtual void fn_7100A445A0(TUnk_A445A0Params* in_pParams) = 0;
    virtual void fn_7100A45020() = 0;  // slot 15: pure in table E59818
    virtual void fn_7100A43D40();  // slot 16 (base body fn_71009FAA70): clears m_bBit4
    // TUnk_E5FD28's start (fn_7100ACD1F0) inlines it: slot 14 with no parameters unless m_bCacheValid, else slot 15
    // and, with m_bBit4, slot 16 (role unproven; the name is not the original's).
    void UpdateParams() {
        if (!m_bCacheValid) {
            fn_7100A445A0(nullptr);
            return;
        }
        fn_7100A45020();
        if (m_bBit4) {
            fn_7100A43D40();
        }
    }
    // Slot 17 (base body fn_71009FA4E0): hands m_pNode's key to io_pTarget's fn_7100A55350.
    virtual void fn_7100A46000(TUnk_A55350* io_pTarget);
    // Slot 18 (base body fn_71009FD670): empty; the voice's sets its priority from a distance (s0) and the
    // attenuation's first curve (x1).
    virtual void fn_7100A45200(AkReal32 in_fDistance, TUnk_9DA4A0* in_pAttenuation);
    virtual void* fn_710097BCF0() { return 0; }          // slot 19
    virtual AKRESULT fn_710097BD00() { return AK_Fail; }  // slot 20
    virtual AKRESULT fn_710097BD10() { return AK_Fail; }
    virtual AKRESULT fn_710097BD20() { return AK_Fail; }
    virtual AKRESULT fn_710097BD30() { return AK_Fail; }  // slot 23

    // +0x70: the link to the next context of the list the context is on: a voice's is the next voice of its node's
    // AkNodeChildData::m_pPendingList, a bus context's the next one of TUnk_E5EE00::s_pFirst's list (TUnk_E5EE00's
    // slot 12 unlinks through it) (roles unproven; the names are not the original's).
    union {
        TUnk_A44420* m_pNextVoice;
        TUnk_E5EE00* m_pNextBusCtx;
    };
    // +0x78: what fn_7100A39640, fn_7100A39760 and fn_7100A398A0 (unit_7100A35800) read for the voice's
    // pass-through node through m_pShared (TUnk_E60248::fn_7100ACEDB0 skips the voice without it); the constructor
    // builds it (fn_7100A39CA0), the destructor ends it (fn_7100A39CC0) (role unproven, the name is not the original's)
    TUnk_A39CA0 m_paramSet;
    TUnk_9FA300Params m_params;  // +0x88
    // +0x130: the context's path (TUnk_1CA640's fn_7100A56190 starts it with m_pNode's fn_7100A537C0 value,
    // fn_71009FD4A0 pauses or resumes it) (role from those calls; the name is not the original's).
    TUnk_A54640* m_pPath;
    // +0x138: cleared with m_pPath when the voice's slot 0 (fn_7100A433C0) lets the path go (inferred the SDK's
    // PathOwnerID next to the path; the name is not the original's).
    AkUInt32 m_uPathOwnerID;
    AkUInt8 pad_13C[0x4];
    // +0x140: the 2D panner position in percent (the mixer-input context's slot 7 hands it out * 0.01, clamped to
    // -1..1; role from that slot, the name is not the original's)
    AkReal32 m_fPannerPos[3];
    AkReal32 m_fCenterPct;  // +0x14C: percent (the mixer-input context's slot 5 hands it out * 0.01; role unproven)
    AkUInt8 m_ePanningType : 3;  // +0x150 bits 0-2 (the mixer-input context's slot 6; role unproven)
    AkUInt8 m_bTrackable : 1;  // +0x150 bit 3 (also the mixer-input context's slot 8)
    AkUInt8 pad_150_4 : 4;
    AkUInt8 pad_151[3];
    // +0x154: the lower-engine voice's fn_7100ACA320 sets 101.0f when the voice is in state 0x2E (role unproven; the
    // name is not the original's)
    AkReal32 m_fStoppedValue;
    AkUInt8 pad_158[0x10];
    TUnk_A1ECE0 m_positioning;  // +0x168: the attenuation and the kind bits (role unproven; the name is not the original's)
    // +0x190, +0x1A8: arrays the destructor ends first (items not read in the context's unit; role unproven)
    AkNodeArray<TUnk_9FA300Item> m_listA;
    AkUInt8 pad_1A0[0x8];
    AkNodeArray<TUnk_9FA300Item> m_listB;  // +0x1A8
    // +0x1B8: what the paths the context is a user of move (TUnk_A54640's fn_7100A54AE0 adds the path's position to it;
    // the constructor zeroes it; role name, not the original's).
    TUnk_A54AE0Target* m_pPathTarget;
    // +0x1C0: the node the context plays (its m_key is fn_71009FAC30's value; inferred: the SDK's sound node) (role
    // name, not the original's).
    TUnk_A4BE10* m_pNode;
    TUnk_E5DE88* m_pVoiceTracker;  // +0x1C8
    // +0x1D0: entries of m_entries the context owns: the destructor takes each out (fn_7100A6B620) and unregisters its
    // group when no other entry uses it (role unproven; the name is not the original's)
    AkNodeArray<TUnk_A6B620Item> m_ownedEntries;
    AkUInt8 pad_1E0[0x4];
    // +0x1E4: the key the mixing nodes' mixer-context slots (TUnk_E5F358, unit_7100ABA820) hand the panner with (slots
    // 27 / 28) or the direct speaker volumes (slot 17, anonymous output configurations only) (role unproven; the name is
    // not the original's).
    AkUInt32 m_uPannerKey;
    // +0x1E8: the plug-in contexts fn_71009FA140 builds in place (0x98 bytes each, grown by fn_71009FDCC0); the
    // destructor destroys them (role unproven; the name is not the original's)
    AkNodeArray<TUnk_E5AA88> m_fxContexts;
    // +0x1F8: bit 0 is cleared whenever a setting it depends on changes (fn_71009FAA50, TUnk_E54EE0's id-0x21 slot);
    // bit 2 is fn_71009FAA50's flag (the names are not the original's).
    AkUInt8 m_bCacheValid : 1;
    AkUInt8 pad_1F8_1 : 1;
    AkUInt8 m_bHeld : 1;
    AkUInt8 pad_1F8_3 : 1;
    AkUInt8 m_bBit4 : 1;  // bit 4: slot 16's base body clears it (role unproven)
    AkUInt8 pad_1F8_5 : 2;
    // bit 7: set by the voice's fn_7100A45B40 when its below-threshold behavior is 2 (inferred the SDK's forced
    // virtualization; the name is not the original's)
    AkUInt8 m_bForceVirtual : 1;
    AkUInt8 pad_1F9[0xF];
};

// The voice context level between TUnk_9FA300 and the voice TUnk_E5BE80 (at the voice's +0x18). No table of its own
// in the binary (no key function emitted one; inferred: a level whose vtable stores the voice's constructor and
// destructor drop); evidence: the voice's +0x18 sub-table and those of TUnk_E5A360 and TUnk_E54EE0 hold
// fn_710097BCA0/BCB0 and fn_7100A44420, fn_7100A45020, fn_7100A43D40, fn_7100A46000, fn_7100A45200 with no this
// adjustment (a TUnk_E5BE80 override would go through a thunk, as slot 14's fn_7100A44F40 does), where TUnk_9FA300's
// own table E59818 holds fn_71009FD640/FD650 and its base bodies. Bodies in unit_7100A40B70. The name is not the
// original's (named after its slot 13 body).
class TUnk_A44420 : public TUnk_9FA300 {
public:
    void fn_710097BCA0(bool in_bFlag, AkUInt32 in_uValue) override { fn_71009FAA50(in_bFlag, false); }  // slot 5
    void fn_710097BCB0(bool in_bFlag, const AkUInt64& in_uMask) override { fn_71009FAA50(in_bFlag, false); }  // slot 6
    // The voice this level is part of (it is only ever the +0x18 base of TUnk_E5BE80; defined after it, in
    // unit_7100979E10.h). Role name, not the original's.
    TUnk_E5BE80* GetVoice();
    void fn_7100A44420(TUnk_9FA500Record* io_pRecord, bool in_bFlag) override;  // slot 13
    void fn_7100A45020() override;                                              // slot 15
    void fn_7100A43D40() override;                                              // slot 16
    void fn_7100A46000(TUnk_A55350* io_pTarget) override;                       // slot 17
    void fn_7100A45200(AkReal32 in_fDistance, TUnk_9DA4A0* in_pAttenuation) override;  // slot 18
};

inline TUnk_A44420* TUnk_9FA300::AsVoice() { return static_cast<TUnk_A44420*>(this); }

// table 0x7100E58FB0 (constructor fn_71009F7160, made by fn_71009F7300 from pool 2); 0xF8 bytes; type id 4 (slot
// fn_7100A083D0), 0 from fn_7100A083C0. A node with active children (TUnk_975C60, whose bodies fill its slots 2, 3,
// 23, 24, 26..28 and 30..34, and slot 21 fn_71009F7520) adding no fields; slots 87 and 91 are its own.
class TUnk_E58FB0 : public TUnk_975C60 {
public:
    TUnk_E58FB0();
    virtual ~TUnk_E58FB0();
    static TUnk_E58FB0* fn_71009F7300();
    // Reads its bank data (unit_71009F7060, not written; the bank reader TUnk_9F3320::fn_71009F0760 calls it on a new object;
    // inferred the SDK's SetInitialValues).
    AKRESULT fn_71009F7420(AkUInt8* in_pData, AkUInt32 in_ulDataSize);

    AKRESULT fn_71009F7400(TUnk_97A5F0Params& in_rParams) override;  // slot 87: 0
    AKRESULT fn_71009F7340(TUnk_A4BE10* child) override;
    AkUInt32 fn_7100A083C0() override;
    AkUInt32 fn_7100A083D0() override;
};

#endif
