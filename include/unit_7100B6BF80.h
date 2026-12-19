#ifndef UNIT_7100B6BF80_H
#define UNIT_7100B6BF80_H

#include "unit_7100A85790.h"  // SourceCodec
#include "unit_7100B6D5C0.h"  // TUnk_E618D8State, TUnk_1CEA20

// Wwise (Audiokinetic) 2024.1 Vorbis code of unit_7100B6BF80 with no symbols or RTTI. The names are not the original's.

// table lbl_7100E61830 (constructor fn_7100B6BF80, D0 fn_7100B6CC60 = delete 0xE0; its complete destructor is
// SourceCodec's empty one, fn_7100A85F70): the Vorbis file codec (lead, inferred: the SDK's file Vorbis source). It
// keeps the same decoder state as the in-memory source TUnk_E618D8 (at +0x8 here, +0x60 there).
class TUnk_E61830 : public SourceCodec {
public:
    TUnk_E61830();

    // Declared first so that slot 5 (written) is the key function; the table's order is SourceCodec's.
    bool fn_7100991E60() override;  // slot 5: true
    void fn_7100990AC0() override;  // slot 2: fn_7100B6BFE0 reads the format (three arguments; not written)
    bool fn_7100991E50() override;  // slot 3: fn_7100B6C220 (not written)
    // slot 4: frees the decoder state (once set up), the seek table and both buffers, then gives the shared setup back
    // to g_vorbisEntries (inferred Term).
    void fn_7100990E60() override;
    // slot 6: fn_7100B6C780 decodes (not written)
    SourceCodecResult fn_7100990EE0(TUnk_A867D0* io_pStream, AkUInt16 in_uMaxFrames, TUnk_A84D60Output* io_pOutput) override;
    void fn_7100991E70(TUnk_A867D0* io_pStream) override;  // slot 7: clears m_state.m_uPending
    void fn_7100991E80() override;      // slot 8: frees the decoder state and both buffers
    // slot 9: fn_7100B6CAA0 sets the decoder up for its channels (AK_Fail when that fails; not written: the original
    // answers with a 64-bit cinc, see wip)
    AKRESULT fn_7100991F00() override;
    // slot 10: fn_7100B6CAE0 finds the seek table's packet holding in_uSample (the data start for sample 0 or no
    // table; not written: block order, see wip)
    AKRESULT fn_71009910C0(AkUInt32 in_uSample, TUnk_CodecSeekPos* out_pPos) override;
    // slot 11: fn_7100B6CBA0 restarts the decoder at the position
    SourceCodecResult fn_7100991170(TUnk_A867D0* io_pStream, TUnk_CodecSeekPos* in_pPos, AkUInt32 in_uLength,
                                    AkUInt16 in_uLoopCount) override;
    void fn_71009912D0(TUnk_A86010* io_pPosition) override;  // slot 12: takes the loops left
    AKRESULT fn_7100991F10(SourceCodec* in_pOther) override;  // slot 13: AK_Success

private:
    // Gives m_state's owned media copy back (inline in slots 4, 8 and 11).
    void freeMedia() {
        if (m_bOwnsMedia && m_state.m_pMediaPos) {
            fn_710096C3B0(5, m_state.m_pMediaPos);
            m_bOwnsMedia = false;
            m_state.m_pMediaPos = 0;
            m_state.m_pMediaCursor = 0;
        }
    }
    // Gives m_state's owned media copy and the packet buffer back (inline in slots 4 and 8).
    void freeBuffers() {
        freeMedia();
        if (m_pPacketBuffer) {
            fn_710096C3B0(5, m_pPacketBuffer);
            m_pPacketBuffer = 0;
            m_uPacketBufferSize = 0;
        }
    }

    // The names of the members are not the original's.
    TUnk_E618D8State m_state;      // +0x8
    // +0xC8: a pool-5 buffer and its size (slot 6 passes both to fn_7100B6EDB0; role unproven)
    AkUInt8* m_pPacketBuffer;
    AkUInt32 m_uPacketBufferSize;  // +0xD0
    AkUInt32 m_uTotalFrames;       // +0xD4: slot 2 copies it from the format (+0x18) to the output format (role unproven)
    AkUInt16 m_uLoopsLeft;         // +0xD8: TUnk_A86010::m_uBlockCount (slot 12), 1 for the last loop
    bool m_bOwnsMedia;             // +0xDA: m_state.m_pMediaPos is a pool-5 copy to free (role unproven)
};

#endif
