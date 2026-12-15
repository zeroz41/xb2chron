#ifndef UNIT_7100A96F30_H
#define UNIT_7100A96F30_H

#include "unit_7100A70AE0.h"
#include "unit_7100A03900.h"  // TUnk_A03900Writer

// Wwise spatial-audio code with no symbols, RTTI or donor; the class is known by its table only (TUnk_<table>) and
// the functions stay fn_<addr>.

// What TUnk_E5E978::fn_7100A97E40 keeps at +0x40 (TUnk_E60678's slot 2 passes fn_7100B3C0E0, its destructor null).
// The arguments are not read yet (role name, not the original's).
typedef void (*TUnk_E5E978Handler)();

class TUnk_E614D0;  // AK/SoundEngine/unit_7100B66060.h

// One entry of TUnk_E5E978's first array (0x88 bytes; fn_7100A96F40 compares the float at +0x30). Named after the
// class; the name is not the original's.
struct TUnk_E5E978Record {
    AkUInt8 pad_0[0x88];
};

// table 0x7100E5E978 (no RTTI; D2 fn_7100A97D00, D0 fn_7100A97DC0): a listed component of a game object (its base's
// table 0x7100E5E9A0, list lbl_71011CAB30), 0x50 bytes from pool 4 (built inline by TUnk_E60678's slot 2,
// fn_7100B3BFC0, and TUnk_A70410::CreateComponent), kept at TUnk_A70410::m_pLinkedComp. Its default constructor is
// implicit (AkNew(4, TUnk_E5E978()) zero-fills it before the member initialisers run). Two pool-0 arrays at +0x20 / +0x30, the handler at +0x40.
class TUnk_E5E978 : public SpatialListedComponent<TUnk_E5E978> {
public:
    virtual ~TUnk_E5E978();  // fn_7100A97D00 (D0 fn_7100A97DC0)
    void fn_7100A96F30();                                  // empties both arrays (their lengths = 0)
    void fn_7100A97E40(TUnk_E5E978Handler in_pHandler);  // a new handler marks the game object's positions dirty
    // Fills a stack record from this component (fn_7100A96F00), hands it to m_pHandler with the game object when set,
    // then runs fn_7100A96F40 on it (callers: TUnk_A70410::fn_7100A65720, TUnk_E5D3F0::fn_7100A66110; role unproven).
    void fn_7100A97DF0();

    AkPoolArray<TUnk_E5E978Record, 0> m_records;  // +0x20 (the name is not the original's)
    AkPoolArray<AkUInt8, 0> m_recordFlags;         // +0x30: one byte per record (the name is not the original's)
    TUnk_E5E978Handler m_pHandler = 0;             // +0x40
    // +0x48: bit n-1 set by TUnk_A70410::fn_7100A65720 (fn_7100A96F40 reads it; role unproven)
    AkUInt16 m_uBitMask = 0;
    bool m_bEnabled = true;  // +0x4A: true from the inline constructor; fn_7100A96F40 tests it (role unproven)
    AkUInt8 pad_4B[0x5];
};

// The capture writer TUnk_A03900 writes through (TUnk_A03900Writer), on the stream manager (table 0x7100E5E9C8, no RTTI, no destructor slots; 0x10 bytes,
// constructor fn_7100A98530, made by fn_7100A98810; final: its destructor does not store the table pointer again).
// The slots read like the SDK's capture-file interface (inferred:
// StartCapture, StopCapture, SendData); the names are not the original's.
class TUnk_E5E9C8 final : public TUnk_A03900Writer {
public:
    TUnk_E5E9C8();  // fn_7100A98530
    // Closes the stream if open (not virtual: slot 4 runs it, then frees the object; fn_7100A98550).
    ~TUnk_E5E9C8();
    // Opens in_pszFileName for writing (overwrite) and writes the header; AK_Success when already open.
    virtual AKRESULT fn_7100A98590(const char* in_pszFileName, void* in_pHeader, AkUInt32 in_uHeaderSize);
    // Rewinds, writes the header again and closes the stream; AK_Fail when not open.
    virtual AKRESULT fn_7100A986A0(void* in_pHeader, AkUInt32 in_uHeaderSize);
    // Writes in_uSize bytes (slots 2 and 3 have the same body).
    virtual AKRESULT fn_7100A98790(void* in_pData, AkUInt32 in_uSize);
    virtual AKRESULT fn_7100A98750(void* in_pData, AkUInt32 in_uSize);
    // Slot 4 (fn_7100A987D0, split into unit_7100A987D0): destroys the object and frees it (pool 0).
    virtual void fn_7100A987D0();

    TUnk_E614D0* m_pStream;  // +0x8 (inferred AK::IAkStdStream)
};

// The record masks fn_7100A97EA0 starts from (a record counts when its flag byte has a bit of the first and none of
// the second); fn_7100A97E70 sets them. Proposed names for lbl_7100E90260 (0x10) / lbl_71011CBAF9; not the original's.
extern AkUInt8 g_uRecordIncludeMask;
extern AkUInt8 g_uRecordExcludeMask;
// Sets both record masks (caller: the spatial job fn_7100AD43A0).
void fn_7100A97E70(AkUInt8 in_uIncludeMask, AkUInt8 in_uExcludeMask);

#endif
