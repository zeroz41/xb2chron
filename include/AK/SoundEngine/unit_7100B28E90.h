#ifndef AK_SOUNDENGINE_UNIT_7100B28E90_H
#define AK_SOUNDENGINE_UNIT_7100B28E90_H

#include "AK/SoundEngine/Common/IAkPlugin.h"
#include "unit_710096A780.h"
#include "unit_71009F6DB0.h"
#include "unit_7100A70AE0.h"

// Wwise (Audiokinetic) spatial-audio code after AkGeometrySet.cpp, with no symbols, RTTI or donor (neither Switch 1
// nor the 2.0.0 dump holds it). The classes are known by their tables only (TUnk_<table>); other type names are
// roles (the names are not the original's) and the functions stay fn_<addr>.

// The base of the per-game-object components (role name, not the original's): its table holds two destructors
// and fn_71009DA480 (unit_71009CF7B0, returns AK_Success), the slot every component table here (E60678, E606A0,
// E606C8, E606F0) and TUnk_E5E048's share; the game object is at +0x8 in all of them.
class SpatialComponentBase {
public:
    virtual ~SpatialComponentBase() {}
    virtual AKRESULT fn_71009DA480(AkUInt64 in_id);

    TUnk_A70410* m_pGameObj;
};

// A counted two-way list of components (count, first, last); the components link through m_pPrev / m_pNext.
// (role name, not the original's)
template <typename T>
struct SpatialComponentList {
    AkUInt32 m_uCount;
    T* m_pFirst;
    T* m_pLast;

    void Remove(T* in_pItem) {
        T* pNext = in_pItem->m_pNext;
        if (in_pItem->m_pPrev)
            in_pItem->m_pPrev->m_pNext = pNext;
        if (in_pItem == m_pLast)
            m_pLast = in_pItem->m_pPrev;
        else
            pNext->m_pPrev = in_pItem->m_pPrev;
        if (in_pItem == m_pFirst)
            m_pFirst = pNext;
        --m_uCount;
    }

    // Links a new component in front (the components' constructors, e.g. unit_7100A64F90's fn_7100A65C00).
    void AddFirst(T* in_pItem) {
        in_pItem->m_pNext = m_pFirst;
        if (m_pLast == NULL)
            m_pLast = in_pItem;
        else
            m_pFirst->m_pPrev = in_pItem;
        m_pFirst = in_pItem;
        ++m_uCount;
    }
};

// table 0x7100E606C8 (no RTTI): a component kept in the list s_list (lbl_71011CE6A0, in AkSink.cpp's unit .bss);
// 0x20 bytes (its deleting destructor), the base of TUnk_E60678.
class TUnk_E606C8 : public SpatialComponentBase {
public:
    ~TUnk_E606C8();

    TUnk_E606C8* m_pPrev;
    TUnk_E606C8* m_pNext;

    static SpatialComponentList<TUnk_E606C8> s_list;
};

// table 0x7100E606F0 (no RTTI): the same shape kept in s_list (lbl_71011CE680); the base of TUnk_E606A0.
class TUnk_E606F0 : public SpatialComponentBase {
public:
    ~TUnk_E606F0();

    TUnk_E606F0* m_pPrev;
    TUnk_E606F0* m_pNext;

    static SpatialComponentList<TUnk_E606F0> s_list;
};

// The spatial-audio settings the components read (lbl_7100E90298, unsplit .data; proposed name g_spatialSettings,
// inferred: the engine's copy of its init settings). The names are not the original's.
struct SpatialAudioSettings {
    AkUInt8 pad_0[0xC];
    AkUInt32 m_uTrackerTest;     // +0xC: when 0, TUnk_E60678::fn_7100B3CFA0 answers false (role unproven)
    AkUInt8 pad_10[0x4];
    AkUInt32 m_uDefaultLimit;    // +0x14: what a component's m_iLimit of -1 stands for (role unproven)
};
extern SpatialAudioSettings g_spatialSettings;

// What TUnk_E60678 holds at +0x70 (role name, not the original's; known only by the calls below).
class SpatialComponentPart {
public:
    void fn_7100B2A790();
    void fn_7100B2A8C0();
    void fn_7100B2A940();

    AkUInt8 pad_0[0x24];
};

// table 0x7100E60678 (no RTTI): the component built by fn_7100ADAA20 (AkSink.cpp's unit), 0x118 bytes (its deleting
// destructor fn_7100B3C380). The subject of the TUnk_E607D0 / TUnk_E60838 tasks.
class TUnk_E60678 : public TUnk_E606C8 {
public:
    AkUInt32 fn_7100B3CC80();  // m_iLimit (or the settings' default), at most 32
    // noinline (also fn_7100B3CFA0): the tasks' tally entries call both; they sit in an earlier file of the library
    // that this unit merges with the tasks' file
    __attribute__((noinline)) bool fn_7100B3CE60();  // the limit is not 0 and the tracker's fn_7100A71D70
    AkReal32 fn_7100B3CE90();  // the tracker's fn_7100A71F20 plus m_fOffset
    bool fn_7100B3CED0();      // the tracker's fn_7100A71D80
    void fn_7100B3CEE0();
    void fn_7100B3CF20();
    void fn_7100B3CF60();
    __attribute__((noinline)) bool fn_7100B3CFA0();  // the settings' m_uTrackerTest and the tracker's fn_7100A71D30

    AkUInt8 pad_20[0x50];
    SpatialComponentPart m_part;  // +0x70 (the name is not the original's)
    AkReal32 m_fOffset;           // +0x94 (role unproven; not the original's name)
    AkInt32 m_iLimit;             // +0x98: -1 for the settings' default (role unproven; not the original's name)
    AkUInt8 pad_9C[0x7C];
};

class TUnk_E60718;

// The work tally the tasks' slot-4 entry adds to: one counter per task kind (the derived classes below bump one
// each; TUnk_E607D0 adds a count of its subject's items to m_counts[2]). (role name, not the original's)
struct SpatialTaskTally {
    AkUInt32 m_counts[6];
};

// The slot a task is scheduled through (fn_7100B3E0F0 fills it in; the task points back at it through m_slot).
// m_value is set through the task's slot 5. (role name, not the original's)
struct SpatialTaskSlot {
    TUnk_E60718* m_task;
    AkUInt32 m_value;  // (role unproven; not the original's name)

    void fn_7100B3E0C0();                   // marks the task 4 (cancelled, inferred) and detaches it
    void fn_7100B3E0F0(TUnk_E60718* task);  // m_task = task
};

// table 0x7100E60718 (no RTTI): the abstract base of the 0x28..0x48-byte task objects pool 9 holds (tables
// 0x7100E607D0..0x7100E60B10). Constructed inline (fn_7100ADC3F0 and its siblings in AkSink.cpp's unit).
// Slots 2, 8 and 9 are pure; slot names follow their first overrider.
class TUnk_E60718 {
public:
    // noinline: the original's derived deleting destructors call it (it sits in an earlier file of the library
    // that this unit merges with them)
    __attribute__((noinline)) virtual ~TUnk_E60718();
    virtual void fn_7100B403A0(void* in_pArg) = 0;  // slot 2: run (inferred: fn_7100B3F880 calls it per task)
    virtual void fn_7100B3F7F0(void* in_pArg) {}  // slot 3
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
    void fn_7100B403A0(void* in_pArg);
    void fn_7100B3F7F0(void* in_pArg);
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
    void fn_7100B403A0(void* in_pArg);
    void fn_7100B3F7F0(void* in_pArg);
    AkUInt32 fn_7100B3F810(bool in_bArg) { return 1; }
    AkUInt32 fn_7100B42500() { return 18; }
    AkUInt32 fn_7100B42510() { return 1; }

    TUnk_E60678* m_pSubject;  // (the name is not the original's)
};

// table 0x7100E608A0, 0x28 bytes.
class TUnk_E608A0 : public TUnk_E60718 {
public:
    void fn_7100B403A0(void* in_pArg);
    AkUInt32 fn_7100B3F810(bool in_bArg) { return 1; }
    AkUInt32 fn_7100B42500() { return 19; }
    AkUInt32 fn_7100B42510() { return 2; }
    bool fn_7100B3F830() { return false; }

    AkUInt8 pad_20[0x8];
};

// table 0x7100E60908, 0x30 bytes.
class TUnk_E60908 : public TUnk_E60718 {
public:
    void fn_7100B403A0(void* in_pArg);
    AkUInt32 fn_7100B3F810(bool in_bArg) { return 2; }
    AkUInt32 fn_7100B42500() { return 21; }
    AkUInt32 fn_7100B42510() { return 3; }
    bool fn_7100B3F830() { return false; }

    AkUInt8 pad_20[0x10];
};

// table 0x7100E60970, 0x28 bytes.
class TUnk_E60970 : public TUnk_E60718 {
public:
    // declared first: this file defines it, so the table is emitted here
    void fn_7100B3F800(SpatialTaskTally* io_pTally);
    void fn_7100B403A0(void* in_pArg);
    AkUInt32 fn_7100B3F810(bool in_bArg) { return 0; }
    AkUInt32 fn_7100B42500() { return 22; }
    AkUInt32 fn_7100B42510() { return 5; }

    AkUInt8 pad_20[0x8];
};

// table 0x7100E609D8, 0x38 bytes. Its slot 5 (fn_7100B408A0) also calls fn_71009DA1E0 on lbl_71011CAA90 when the
// byte at +0x30 is 1.
class TUnk_E609D8 : public TUnk_E60718 {
public:
    // declared first: this file defines it, so the table is emitted here
    void fn_7100B3F800(SpatialTaskTally* io_pTally);
    void fn_7100B403A0(void* in_pArg);
    void fn_7100B3F7F0(void* in_pArg);
    void fn_7100B3E140(AkUInt32 in_uValue);
    AkUInt32 fn_7100B3F810(bool in_bArg) { return 1; }
    AkUInt32 fn_7100B42500() { return 23; }
    AkUInt32 fn_7100B42510() { return 6; }

    AkUInt8 pad_20[0x18];
};

// table 0x7100E60A40, 0x38 bytes.
class TUnk_E60A40 : public TUnk_E60718 {
public:
    // declared first: this file defines it, so the table is emitted here
    void fn_7100B3F800(SpatialTaskTally* io_pTally);
    void fn_7100B403A0(void* in_pArg);
    void fn_7100B3F7F0(void* in_pArg);
    AkUInt32 fn_7100B3F810(bool in_bArg) { return 3; }
    AkUInt32 fn_7100B42500() { return 24; }
    AkUInt32 fn_7100B42510() { return 7; }

    AkUInt8 pad_20[0x18];
};

// table 0x7100E60AA8, 0x48 bytes.
class TUnk_E60AA8 : public TUnk_E60718 {
public:
    // declared first: this file defines it, so the table is emitted here
    void fn_7100B3F800(SpatialTaskTally* io_pTally);
    void fn_7100B403A0(void* in_pArg);
    void fn_7100B3F7F0(void* in_pArg);
    AkUInt32 fn_7100B3F810(bool in_bArg) { return 3; }
    AkUInt32 fn_7100B42500() { return 25; }
    AkUInt32 fn_7100B42510() { return 8; }

    AkUInt8 pad_20[0x28];
};

// table 0x7100E60B10, 0x38 bytes.
class TUnk_E60B10 : public TUnk_E60718 {
public:
    // declared first: this file defines it, so the table is emitted here
    void fn_7100B3F800(SpatialTaskTally* io_pTally);
    void fn_7100B403A0(void* in_pArg);
    AkUInt32 fn_7100B3F810(bool in_bArg) { return 2; }
    AkUInt32 fn_7100B42500() { return 26; }
    AkUInt32 fn_7100B42510() { return 9; }

    AkUInt8 pad_20[0x18];
};

#endif
