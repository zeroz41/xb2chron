#ifndef UNIT_7100A867D0_H
#define UNIT_7100A867D0_H

#include "AK/SoundEngine/Common/IAkPlugin.h"

// Wwise (Audiokinetic) code of unit_7100A867D0 with no symbols or RTTI; the names are not the original's.

template <typename T>
struct AkNodeArray;
struct TUnk_A13410;

// One entry of TUnk_A13410 (4 bytes): an id and a flag, applied through TUnk_E5A620::fn_7100A0FA00. Moved here from
// unit_7100A02D00.h: the node base's block (TUnk_NodeStateBlock, unit_7100A48490.h) holds an array of them too.
struct TUnk_A13410Entry {
    AkUInt16 m_id;  // +0x0
    bool m_bOn;     // +0x2 (the name is not the original's)
};

// The start TUnk_E5E320's two blocks share (TUnk_A13410 of TUnk_E5ABD0, TUnk_NodeStateBlock of TUnk_E54470): slots
// 19/20 give the block as this. Role name, not the original's.
struct TUnk_TargetBlock {
    TUnk_TargetBlock() : m_pTarget(0) {}

    // +0x0: tested before the entries are applied, cleared before the block is given back (the name is not the
    // original's).
    void* m_pTarget;
};

// An abstract interface (table lbl_7100E5E320: two destructors and 19 slots, 12 of them pure). TUnk_E54470 of
// unit_7100A48490.h (the node classes' base at +0x28) derives from it: its constructor runs this one's, its destructor
// ends in this one's, and fn_7100A87630 / fn_7100A87670 / fn_7100A87160 / fn_7100A87BA0 sit in its table. Its constructor
// fn_7100A86F40 sets the flag at +8; its destructor fn_7100A86F60 is out of line (the derived destructors call it).
// Pure slots are named after their first overrider (TUnk_E5ABD0 of unit_7100A02D00).
class TUnk_E5E320 {
public:
    TUnk_E5E320();           // fn_7100A86F40
    virtual ~TUnk_E5E320();  // fn_7100A86F60, D0 fn_7100A86F70
    virtual bool fn_7100A12E00() = 0;  // slot 2
    virtual void fn_7100A12E10() = 0;
    virtual void fn_7100A87630();
    virtual void fn_7100A87670();
    virtual void fn_7100A87700();
    virtual void fn_7100A876F0();
    virtual void fn_7100A87160();
    virtual AkNodeArray<TUnk_A13410Entry>* fn_7100A12E20() = 0;
    virtual AkNodeArray<TUnk_A13410Entry>* fn_7100A12E40() = 0;
    virtual void fn_7100A135A0() = 0;
    virtual void fn_7100A13520() = 0;
    virtual void fn_7100A135E0() = 0;
    virtual void fn_7100A87BA0();
    virtual void fn_7100A13480() = 0;
    virtual void fn_7100A87D00();
    virtual bool fn_7100A13410() = 0;
    virtual bool fn_7100A12E60() = 0;
    virtual TUnk_TargetBlock* fn_7100A12E70() = 0;
    virtual TUnk_TargetBlock* fn_7100A12E80() = 0;

    // Called by TUnk_E5ABD0's destructor while its block at +0x10 is still set (0x10C bytes; role unknown).
    void fn_7100A86F80();

    bool m_bEnabled;  // +0x8: 1 from the constructor (role unproven; the name is not the original's)
};

class TUnk_E61678;  // AK/SoundEngine/unit_7100B66060.h

// The media stream of a TUnk_E5E160 source (its +0x40, 0x58 bytes; role name after its first function, the
// release fn_7100A867D0; not the original's).
class TUnk_A867D0 {
public:
    void fn_7100A867D0();       // releases the stream (inferred Term)
    AKRESULT fn_7100A86BE0();   // AK_Success once the stream is ready (role unproven)
    bool fn_7100A86E50();
    AKRESULT fn_7100A86E70(AkUInt8* in_pNewMedia, AkUInt8* in_pOldMedia);  // relocates the media

    // The fields fn_7100A86BE0 reads and writes; they read like TUnk_E5F058's (unit_7100AA8E90.h) streaming fields.
    // The names are not the original's.
    TUnk_E61678* m_pStream;     // +0x0: an automatic stream
    AkUInt8 pad_8[0x10];
    // +0x18..+0x28: the read cursor in the stream's buffer, the bytes left there and the stream offset it reads at;
    // the PCM codec's slot 7 (fn_7100A85E30) moves all three past what it consumed (roles as TUnk_E5F058's
    // m_pReadCursor / m_uBytesLeft / m_uReadOffset; the names are not the original's).
    AkUInt8* m_pReadCursor;
    AkUInt32 m_uBytesLeft;
    AkUInt8 pad_24[0x4];
    AkUInt64 m_uReadOffset;
    AkUInt64 m_uBlockOffset;    // +0x30: stream offset of the block
    AkUInt64 m_uDataEndOffset;  // +0x38: the end of the data in the stream (role inferred)
    AkUInt8 pad_40[0x8];
    AkUInt64 m_uLoopEndOffset;  // +0x48
    AkUInt16 m_uStreamLoopCount;  // +0x50: the loop count when streaming started
    AkUInt8 m_bEndReached : 1;    // +0x52 bit 0: the data's end was read
    AkUInt8 m_bMemoryStream : 1;  // +0x52 bit 1 (TUnk_E5F058's m_bMemoryStream role)
    // +0x52 bit 2 (role unproven; tested and cleared where TUnk_E5F058 tests and clears m_bLooped)
    AkUInt8 m_bTwoBlocks : 1;
    // +0x52 bits 3..5: a state; the PCM codec's slot 7 turns 2 into 3 when the buffer is used up instead of releasing
    // it (role unproven; the name is not the original's).
    AkUInt8 m_uBufferState : 3;
    AkUInt8 pad_52_6 : 2;
    AkUInt8 pad_53[0x5];
};

#endif
