#ifndef UNIT_7100990A50_H
#define UNIT_7100990A50_H

#include "unit_7100AA8E90.h"
#include "unit_7100A02D00.h"
#include "unit_7100A85790.h"

// Wwise (Audiokinetic) Opus decoder code of unit_7100990A50 (see AK/SoundEngine/unit_710098CF00.h: its .data sits
// between that unit's, so the two are likely one file). No symbols, no RTTI. The names are not the original's.

#include "opus/opusfile.h"  // OggOpusFile

// The Opus streamed source (vtable lbl_7100E56E60, 0xC8 bytes from pool 5, built by fn_7100990860 over the voice
// context). It keeps a stream handle (+0xA0) whose read/tell/close callbacks (table lbl_7100E56E40: read, no seek,
// tell, close) read the base's streamed data.
class TUnk_E56E60 : public TUnk_E5F058 {
public:
    TUnk_E56E60(TUnk_E5BE80* in_pCtx);  // fn_7100992050
    virtual ~TUnk_E56E60();      // fn_71009920A0 (D0 fn_71009920F0)
    virtual void fn_7100AAE5A0() {}
    virtual void fn_7100AAE5B0(AkUInt32 in_eBehavior);  // fn_7100993210
    virtual AKRESULT fn_7100AAE5C0(AkUInt32 in_eBehavior, bool in_bUseSourceOffset);  // fn_7100993280
    virtual AKRESULT fn_7100AAEAD0(AkUInt8* in_pBuffer, AkUInt32 in_uBufferSize);  // fn_7100992A90
    virtual void fn_7100AADEB0();  // fn_7100992A40: frees the handle and the buffer
    virtual void fn_7100992120(TUnk_ACD4B0State& io_state);
    AKRESULT fn_7100AAF6A0() override { return fn_7100AAF170(); }
    AKRESULT fn_7100AAE600(bool in_bEnd) override;  // fn_71009932C0
    virtual void fn_7100992F80();
    AKRESULT fn_7100993200(AkUInt32 in_uSourceOffset, AkUInt32& io_uOffset, AkUInt64& out_uStreamOffset) override {
        return AK_NotImplemented;
    }
    AKRESULT fn_7100AAEE20(AkUInt8* in_pBuffer, bool in_bPrefetch) override;  // fn_7100992F10
    AKRESULT fn_7100AAF4C0(AkUInt32 in_uSourceOffset, AkUInt32& out_uOffset) override;  // fn_71009933A0

    // The handle's tell and close callbacks.
    static AkUInt64 fn_7100992030(TUnk_E56E60* in_pStream);
    static int fn_7100992040(TUnk_E56E60* in_pStream);

    OggOpusFile* m_pHandle;  // +0xA0 (the name is not the original's)
    // +0xA8: a position for fn_71009B5820 on the handle, -1 for none; set to the base's +0x40 when looping (the
    // name is not the original's).
    AkUInt32 m_uPendingSeek;
    AkUInt32 m_uDataOffset;  // +0xAC: the base's +0x38, added to positions by fn_71009934D0 (the name is not the original's)
    bool m_bNotReady;        // +0xB0: set when the base's slot 6 answers other than AK_Success (the name is not the original's)
    AkUInt8* m_pBuffer;      // +0xB8: from pool 5 (the name is not the original's)
    AkUInt32 m_uBufferSize;  // +0xC0 (the name is not the original's)
};

// The Opus WEM decoder (vtable lbl_7100E56D98, 0xB8 bytes; constructor fn_7100990A50, also called by fn_7100AD4050
// and by the second codec's file codec slot fn_71009916A0). Slot 4 releases everything slot 8 does and the block at
// +0x48; the destructor runs slot 4.
class TUnk_E56D98 {
public:
    TUnk_E56D98();
    virtual ~TUnk_E56D98();
    virtual void fn_7100990AC0();
    virtual bool fn_7100991E50() { return true; }
    virtual void fn_7100990E60();
    virtual bool fn_7100991E60() { return true; }
    virtual void fn_7100990EE0();
    virtual void fn_7100991E70() {}
    virtual void fn_7100991E80();
    virtual void fn_7100991F00() { fn_7100990D20(); }
    virtual void fn_71009910C0();
    virtual void fn_7100991170();
    virtual void fn_71009912D0();
    virtual bool fn_7100991F10() { return true; }

    void fn_7100990D20();

    AkUInt8 pad_8[8];
    AkUInt8* m_pBlock;          // +0x10: from pool 5 (the name is not the original's)
    TUnk_A04380 m_buffer;       // +0x18 (the name is not the original's)
    TUnk_A86360 m_block;        // +0x48 (the name is not the original's)
    AkUInt8 pad_60[0x38];
    AkUInt8* m_pData;           // +0x98: from pool 5 when m_bOwnsData (the name is not the original's)
    AkUInt8* m_pDataCursor;     // +0xA0: cleared with m_pData (the name is not the original's)
    bool m_bOwnsData;           // +0xA8 (the name is not the original's)
    AkUInt8* pad_B0;
};

#endif
