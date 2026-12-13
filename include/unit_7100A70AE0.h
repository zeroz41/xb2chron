#ifndef UNIT_7100A70AE0_H
#define UNIT_7100A70AE0_H

#include "AK/SoundEngine/Common/IAkPlugin.h"
#include "AkAudiolib/Common/TUnk_A28B20.h"
#include "unit_710096A780.h"
#include "unit_7100ACC4D0.h"
#include "unit_7100A85790.h"
#include "unit_7100A867D0.h"

// Wwise (Audiokinetic) 2024.1 code of unit_7100A70AE0 with no symbols, no RTTI. The names are not the original's.
// The unit holds several library files (placement leads in the lane notes): the game-object tracker and its
// components (0x7100A70AE0..), DSP tables and bodies (0x7100A75E00..) and a codec-driven source node (0x7100A840E0..,
// table lbl_7100E5E160).

class TUnk_A70410;
class TUnk_A72000;
class TUnk_E5DE88;
class TUnk_E5DFD8;
class TUnk_E5DF68;

// The base of the per-game-object components (role name, not the original's): its table holds two destructors
// and fn_71009DA480 (unit_71009CF7B0, returns AK_Success), the slot every component table (E5E070, E5E098, E5E0C0,
// E60678, E606A0, E606C8, E606F0) and TUnk_E5E048's share; the game object is at +0x8 in all of them. Moved here
// from AK/SoundEngine/unit_7100B28E90.h (which includes this header): TUnk_E5E048 derives from it.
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
    // The lists of SpatialListedComponent are built by guarded initializers of their own (fn_7100A747E0,
    // fn_7100A74820 in .init_array, guards lbl_71011CB758 / lbl_71011CB778): a class template's static member.
    SpatialComponentList() : m_uCount(0), m_pFirst(0), m_pLast(0) {}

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

// A component that keeps itself in its class's list (role name, not the original's). Instances: the tracker's base
// (table lbl_7100E5E098, list lbl_71011CB740; D2 fn_7100A74C20, D0 fn_7100A74C90) and TUnk_E5E070's base (table
// lbl_7100E5E0C0, list lbl_71011CB760, also walked by AkSink.cpp's unit and TUnk_E60558's; D2 fn_7100A75D20, D0
// fn_7100A75D90). The constructor (inline in the tracker's) pushes it at the front.
template <typename T>
class SpatialListedComponent : public SpatialComponentBase {
public:
    SpatialListedComponent() : m_pPrev(0) {
        m_pGameObj = 0;
        ++s_list.m_uCount;
        m_pNext = s_list.m_pFirst;
        s_list.m_pFirst = this;
        if (s_list.m_pLast)
            m_pNext->m_pPrev = this;
        else
            s_list.m_pLast = this;
    }
    virtual ~SpatialListedComponent() { s_list.Remove(this); }

    SpatialListedComponent* m_pPrev;  // +0x10
    SpatialListedComponent* m_pNext;  // +0x18

    static SpatialComponentList<SpatialListedComponent> s_list;
};

template <typename T>
SpatialComponentList<SpatialListedComponent<T> > SpatialListedComponent<T>::s_list;

// A component (vtable lbl_7100E5E070, 0x30 bytes, built by fn_7100AFFB40) that publishes its game object through a
// pointer it was given and clears it when it goes. The name is not the original's.
class TUnk_E5E070 : public SpatialListedComponent<TUnk_E5E070> {
public:
    virtual ~TUnk_E5E070();  // fn_7100A74700 (D0 fn_7100A747B0)
    // Stores the game object through in_ppOut (or clears the pointer it had) and keeps in_ppOut.
    void fn_7100A74780(TUnk_A70410** in_ppOut);

    TUnk_A70410** m_ppOut;  // +0x20 (the name is not the original's)
    AkUInt64 m_uUnused28;   // +0x28: no reader known (role unproven)
};

// A per-game-object tracker of TUnk_E5DE88 objects (vtable lbl_7100E5E048, 0x110 bytes from pool 4, made on demand
// by TUnk_E5DFD8::fn_7100A70410 and TUnk_E5DF68::fn_7100A708C0 and kept in the game object's m_pTracker). It counts
// the objects whose slots 6..9 answer true (+0xD0..+0xDC) and keeps them in a list (+0xC8) and a table keyed by
// their TUnk_E5DFD8::fn_7100A70840 value (+0x20).
class TUnk_E5E048 : public SpatialListedComponent<TUnk_E5E048> {
public:
    TUnk_E5E048();                                   // fn_7100A71030
    virtual ~TUnk_E5E048();                          // fn_7100A710E0 (D0 fn_7100A71550)

    // Adds / removes a TUnk_E5DFD8 (counts its slot 6..9 answers, links it).
    void fn_7100A71580(TUnk_E5DFD8* in_pObj);
    void fn_7100A71700(TUnk_E5DFD8* in_pObj);
    void fn_7100A71920(TUnk_E5DFD8* in_pObj);
    void fn_7100A72000(TUnk_A72000* in_pArg);
    // Adds / removes a TUnk_E5DF68.
    void fn_7100A71B90(TUnk_E5DF68* in_pObj);
    void fn_7100A71C00(TUnk_E5DF68* in_pObj);
    void fn_7100A73E00(TUnk_A72000* in_pArg, AkUInt32 in_uKey, AkReal32 in_fGain);
    // Whether the tracker holds an entry for a key (TUnk_9FA300::fn_71009FAC30's value).
    bool fn_7100A74440(AkUInt32 in_uKey);
    // Read by the spatial-audio component TUnk_E60678 (unit_7100B28E90) through its game object's m_pTracker.
    bool fn_7100A71D30();      // +0x5C > 0 and (+0xD0 > 0 or +0x58 != 0)
    bool fn_7100A71D70();      // +0xD4 > 0
    bool fn_7100A71D80();      // +0xD8 > 0
    AkReal32 fn_7100A71F20();
    void fn_7100A737C0();
    // m_iCount9 > 0, else fn_7100A71DC0's answer (caller fn_7100B01140).
    bool fn_7100A71D90();
    bool fn_7100A71DC0();
    // Sets m_fLevel and m_bLevelChanged when the level changes (caller fn_7100AD83C0).
    void fn_7100A71400(AkReal32 in_fLevel);
    // Whether the pool-9 block at +0x100 holds items (callers fn_7100B02C20, fn_7100B03380).
    bool fn_7100A746C0();

    AkUInt8 pad_20[0x38];
    AkUInt32 m_uExtraActive;  // +0x58: 0 from the constructor; fn_7100A71D30 tests it (role unproven)
    AkReal32 m_fLevel;        // +0x5C: 1.0 from the constructor (role unproven)
    AkUInt8 pad_60[0x70];
    // +0xD0..+0xDC: how many tracked objects answer true to their slots 6, 7, 8 and 9 (roles unproven)
    AkInt32 m_iCount6;
    AkInt32 m_iCount7;
    AkInt32 m_iCount8;
    AkInt32 m_iCount9;
    AkUInt8 pad_E0[0x14];
    bool m_bLevelChanged;     // +0xF4: 1 from the constructor (role unproven)
    AkUInt8 pad_F5[0xB];
    // +0x100: an array block from pool 9 with its length and reserve (the destructor frees it; roles unproven)
    AkUInt8* m_pPendingItems;
    AkUInt32 m_uPendingCount;
    AkUInt32 m_uPendingReserved;
};

class TUnk_E5E160;

// The codec a TUnk_E5E160 source decodes through (role name, not the original's; inferred SDK file codec
// interface): made by the factory the source's constructor gets (fn_7100AD4050 for Opus), deleted to pool 5.
// TUnk_E56D98 (unit_7100990A50.h, the Opus decoder) is one implementation: the slots are named after its bodies;
// it does not derive from this class yet because its slot signatures there lack the arguments seen here.
class SourceCodec {
public:
    virtual ~SourceCodec() {}
    virtual void fn_7100990AC0() = 0;
    virtual bool fn_7100991E50() = 0;
    virtual void fn_7100990E60() = 0;  // slot 4: run before the codec is deleted (inferred Term)
    virtual void fn_7100991E60() = 0;
    virtual void fn_7100990EE0() = 0;
    virtual void fn_7100991E70(TUnk_A867D0* io_pStream) = 0;  // slot 7: the source's buffer release forwards to it
    virtual void fn_7100991E80() = 0;
    virtual void fn_7100991F00() = 0;
    virtual void fn_71009910C0() = 0;
    virtual void fn_7100991170() = 0;
    virtual void fn_71009912D0(TUnk_A86010* io_pPosition) = 0;  // slot 12: after the stream is ready
    virtual bool fn_7100991F10() = 0;
};

// The factory a TUnk_E5E160 makes its codec with (fn_7100AD4050 for Opus; role name, not the original's).
typedef SourceCodec* (*SourceCodecFactory)();

// A source node that decodes its media through a SourceCodec (vtable lbl_7100E5E160, 0xF8 bytes from pool 5; built by
// fn_71009908E0, fn_7100A0CA30, fn_7100AB7390 and fn_7100B6BE10 with constructor fn_7100A840E0, whose third argument
// is the codec factory). The name is not the original's.
class TUnk_E5E160 final : public TUnk_E5FD28 {
public:
    // In the class: the deleting destructor fn_7100A856A0 repeats its body (the markers' destructor).
    virtual ~TUnk_E5E160() {}
    void fn_7100AAE5A0() override;                    // fn_7100A84F30
    AKRESULT fn_7100ACD4B0(AkUInt32& io_uFrames) override;  // fn_7100A85010
    void fn_7100AAE5B0(AkUInt32 in_eBehavior) override;     // fn_7100A850C0
    AKRESULT fn_7100AAE5C0(AkUInt32 in_eBehavior, bool in_bUseSourceOffset) override;  // fn_7100A851A0
    AKRESULT fn_7100ACD470() override;                // fn_7100A85410
    AkReal32 fn_7100993B60() override;                // fn_7100A854D0
    void fn_7100AAEAD0() override;                    // fn_7100A84180
    void fn_7100AADEB0() override;                    // fn_7100A84CC0
    void fn_7100992120() override;                    // fn_7100A84D60
    AkReal32 fn_7100AAE050() override;                // fn_7100A85390
    AKRESULT fn_7100AADEC0() override;                // fn_7100A853A0
    TUnk_ChannelIndexFunc fn_7100993B90() override;   // fn_7100A85530
    bool fn_7100993BD0() override;                    // fn_7100A85670
    AkUInt32 fn_7100993BE0(TUnk_E5FD28* in_pOther) override;  // fn_7100A85590
    bool fn_7100AAE5D0() override { return true; }    // fn_7100A856E0
    AKRESULT fn_7100AAE5E0(AkUInt8* in_pNewMedia, AkUInt8* in_pOldMedia) override;  // fn_7100A85520
    bool fn_7100993C10() override;                    // fn_7100A856F0
    bool fn_7100AAE5F0() override;                    // fn_7100A85710
    AKRESULT fn_7100AAF6A0() override;                // fn_7100A85490
    AkReal32 fn_7100ACD610(AkUInt32 in_uBackFrames) override;  // fn_7100A85500
    AkUInt32 fn_7100993C20() override;                // fn_7100A85730
    bool fn_7100993C30() override;                    // fn_7100A85760
    void fn_7100993C70() override;                    // fn_7100A84F50
    void fn_7100AAE550(TUnk_BufferPosInfo& out_info) override;  // fn_7100A85560

    // Read the media header into a position and a count / set them (slot 28's helpers).
    void fn_7100A849A0(AkUInt32* out_puPos, AkUInt16* out_puCount);
    AKRESULT fn_7100A84AC0(AkUInt32 in_uPos, AkUInt16 in_uCount);

    TUnk_A86010 m_position;        // +0x24: the decode position (the name is not the original's)
    TUnk_A867D0 m_stream;          // +0x40: the media stream (the name is not the original's)
    TUnk_A86180 m_analysisCursor;  // +0x98: reads m_pAnalysis (the name is not the original's)
    AkUInt8 pad_A0[0x10];
    TUnk_A28B20 m_markers;         // +0xB0
    SourceCodecFactory m_pfnCreateCodec;  // +0xC0 (the name is not the original's)
    SourceCodec* m_pCodec;         // +0xC8 (the name is not the original's)
    AkUInt32 m_uDataSize;          // +0xD0: cleared with m_pData (the name is not the original's)
    AkUInt8* m_pData;              // +0xD8: from pool 5 (the name is not the original's)
    AkUInt8 pad_E0[0x8];
    // +0xE8 (the names are not the original's; roles unproven)
    AkUInt16 m_bLooping : 1;       // bit 0: slots 30 and 31
    AkUInt16 m_bRelocatable : 1;   // bit 1: slot 26
    AkUInt16 m_bRateLocked : 1;    // bit 2: slots 8 and 22
    AkUInt16 m_bPrefetch : 1;      // bit 3: slot 22 with bit 2
    AkUInt16 m_bLoopEnd : 1;       // bit 4: slots 30 and 31
    AkUInt16 pad_E8_5 : 11;
    AkUInt8 pad_EA[0x6];
    // +0xF0 (the names are not the original's; roles unproven)
    AkUInt8 m_eChannelMap : 3;        // bits 0..2: 1..3 pick fn_7100A04430 / fn_7100A04440 / fn_7100A044A0
    AkUInt8 m_bAnalysisNotOwned : 1;  // bit 3: slot 14 does not free m_pAnalysis
    AkUInt8 m_bSameMedia : 1;         // bit 4: slot 23
    AkUInt8 m_bRateFree : 1;          // bit 5: slot 8
    AkUInt8 pad_F0_6 : 1;
    AkUInt8 m_bPendingStart : 1;      // bit 7: cleared by slot 33, slot 31 needs it clear
    AkUInt8 pad_F1[0x7];
};

#endif
