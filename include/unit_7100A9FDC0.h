#ifndef UNIT_7100A9FDC0_H
#define UNIT_7100A9FDC0_H

#include "AK/SoundEngine/Common/IAkPlugin.h"
#include "unit_71009CF7B0.h"
#include "unit_7100A48490.h"
#include "unit_7100A66EA0.h"
#include "unit_71009F6DB0.h"  // TUnk_9FA300 (base of TUnk_E5EE00)

// The mixing nodes' header comes last (below): their TUnk_E5F358 holds a TUnk_AA0020 by value.
class TUnk_A2AB10;     // AkAudiolib/Common/AkHashTable.h
class TUnk_E5A620;     // unit_7100A02D00.h
class TUnk_E5F870;     // unit_7100ABA820.h
class TUnk_E5F358;     // unit_7100ABA820.h
class TUnk_AA0A00;     // unit_7100ABA820.h
struct TUnk_AA0A20Out;  // unit_7100ABA820.h
struct TUnk_AA0CC0Arg;  // unit_7100ABA820.h

struct TUnk_ABF600Record;  // unit_7100ABA820.h

// What a plug-in context's slot 19 fills (0x18 bytes): asked with uNumObjects 0, it answers the effect's object
// count; otherwise it hands out up to uNumObjects buffers and their object records (TUnk_E5F358::fn_7100ABDE80).
// Lead (inferred, not applied): the SDK's AkAudioObjects (uNumObjects, ppObjectBuffers, ppObjects). Role names, not
// the original's.
struct TUnk_ABDE80Objects {
    AkUInt32 uNumObjects;                 // +0x0
    AkAudioBuffer** ppObjectBuffers;      // +0x8
    TUnk_ABF600Record** ppObjects;        // +0x10
};

// Wwise (Audiokinetic) mixing routines with no symbols; placeholders of unit_7100A9FDC0. The plug-in services' mixer
// (TUnk_E5CAE8 in AkPluginServices.h) forwards its entries here unchanged. Pointer parameters whose pointee type
// is not recovered stay void*; their names are roles.
struct AkRamp;

// Mixes in_pSrc into io_pDst through the routine table fn_7100AA1740 fills, picked by both buffers' channel masks
// (mono, stereo, 5.1, 7.1, other) and in_bFlag.
void fn_7100AA1810(AkAudioBuffer* in_pSrc, AkAudioBuffer* io_pDst, bool in_bFlag);
// Picks one of two mixing routines by a flag (it tests bit 0 only: a bool).
void fn_7100AA1920(AkAudioBuffer* in_pSrc, AkAudioBuffer* io_pDst, bool in_bFlag);
// Ramped mix of one channel: in_uNumFrames frames from in_fGain stepping by in_fStep per frame.
void fn_7100AA1930(void* in_pSrc, void* io_pDst, AkUInt32 in_uNumFrames, AkReal32 in_fGain, AkReal32 in_fStep);
// Mixes a buffer into a buffer of the given channel setup (the services pass it without the LFE) with a gain ramp;
// the last argument is 1 / the output buffer's maximum frame count.
void fn_7100AA1940(AkAudioBuffer* in_pInput, AkAudioBuffer* in_pOutput, AkChannelConfig in_channelConfig,
                   const AkRamp& in_gain, void* in_pArg4, void* in_pArg5, AkReal32 in_fOneOverNumFrames);
// Mixes a buffer into another with a gain ramp; the last argument is 1 / the input's valid frame count.
void fn_7100AA1950(AkAudioBuffer* in_pInput, AkAudioBuffer* in_pOutput, const AkRamp& in_gain,
                   AkReal32 in_fOneOverNumFrames);
void fn_7100AA1980(void* in_pArg0, void* in_pArg1, void* in_pArg2, void* in_pArg3, AkUInt32 in_uArg4);
void fn_7100AA1B80(void* in_pArg0, void* in_pArg1, void* in_pArg2, void* in_pArg3, void* in_pArg4, AkUInt32 in_uArg5,
                   AkUInt32 in_uArg6);
void fn_7100AA1BC0(void* in_pArg0, void* in_pArg1, void* in_pArg2, void* in_pArg3, void* in_pArg4, void* in_pArg5,
                   AkUInt32 in_uArg6);
void fn_7100AA1E50(void* in_pArg0, void* in_pArg1, void* in_pArg2, void* in_pArg3, void* in_pArg4, void* in_pArg5,
                   void* in_pArg6, AkUInt32 in_uArg7, AkUInt32 in_uArg8);
// A forwarder with no caller in the binary (as fn_7100AA1B80): the parameter kinds are read from how the callee
// fn_7100AA3AE0 uses its registers (x0..x4 arrays of pointers, w5 converted unsigned, w6/w7 counts).
void fn_7100AA1960(void* in_pArg0, void* in_pArg1, void* in_pArg2, void* in_pArg3, void* in_pArg4, AkUInt32 in_uArg5,
                   AkUInt32 in_uArg6, AkUInt32 in_uArg7);
// The implementations the entries above forward to unchanged (same parameters).
void fn_7100AA3AE0(void* in_pArg0, void* in_pArg1, void* in_pArg2, void* in_pArg3, void* in_pArg4, AkUInt32 in_uArg5,
                   AkUInt32 in_uArg6, AkUInt32 in_uArg7);
void fn_7100AA4260(void* in_pSrc, void* io_pDst, AkUInt32 in_uNumFrames, AkReal32 in_fGain, AkReal32 in_fStep);
void fn_7100AA37A0(AkAudioBuffer* in_pInput, AkAudioBuffer* in_pOutput, const AkRamp& in_gain,
                   AkReal32 in_fOneOverNumFrames);
void fn_7100AA3320(AkAudioBuffer* in_pSrc, AkAudioBuffer* io_pDst);
void fn_7100AA34E0(AkAudioBuffer* in_pSrc, AkAudioBuffer* io_pDst);
void fn_7100AA4140(AkAudioBuffer* in_pInput, AkAudioBuffer* in_pOutput, AkChannelConfig in_channelConfig,
                   const AkRamp& in_gain, void* in_pArg4, void* in_pArg5, AkReal32 in_fOneOverNumFrames);
void fn_7100AA5F00(void* in_pArg0, void* in_pArg1, void* in_pArg2, void* in_pArg3, void* in_pArg4, AkUInt32 in_uArg5,
                   AkUInt32 in_uArg6);

struct TUnk_A9FDF0Iter;

// A bit matrix of m_uRows x m_uCols bits (row-major, 32-bit words from pool 5). The lower engine (unit_7100A987D0)
// keeps one at lbl_71011CBB00 and builds it with the out-of-line constructor/destructor here. Named after its
// constructor; the names are not the original's.
class TUnk_A9FDF0 {
public:
    TUnk_A9FDF0();   // fn_7100A9FDF0
    ~TUnk_A9FDF0();  // fn_7100A9FE00

    // Gives the words back and empties it.
    void fn_7100A9FE40();
    // Takes cleared words for in_uRows x in_uCols bits: AK_InvalidParameter for an empty size, AK_InsufficientMemory.
    AKRESULT fn_7100A9FE80(AkUInt32 in_uRows, AkUInt32 in_uCols);
    // Sets bit (in_uRow, in_uCol).
    void fn_7100A9FF00(AkUInt32 in_uRow, AkUInt32 in_uCol);
    // Clears every bit.
    void fn_7100A9FF30();
    // Resizes (pool 5 realloc) and clears; on failure it is emptied and answers AK_InsufficientMemory.
    AKRESULT fn_7100A9FF60(AkUInt32 in_uRows, AkUInt32 in_uCols);
    // The first set bit / the end (unit_7100A9FC40; the lower engine's "AK BusTask Graph" walks the set bits).
    TUnk_A9FDF0Iter fn_7100A9FC40() const;
    TUnk_A9FDF0Iter fn_7100A9FDA0() const;

    // Bytes of the words for in_uRows x in_uCols bits.
    static AkUInt32 SizeOf(AkUInt32 in_uRows, AkUInt32 in_uCols) { return (in_uCols * in_uRows + 31) / 32 * 4; }

    AkUInt32 m_uRows;
    AkUInt32 m_uCols;
    AkUInt32* m_pBits;
};

// A walk over the set bits of a TUnk_A9FDF0 (0x20 bytes, returned by its fn_7100A9FC40 / fn_7100A9FDA0; unit_7100A9FC40
// steps it): the bit's row and column, the matrix's size, the word being read, its bits left and the words. Named after
// the matrix; the names are not the original's.
struct TUnk_A9FDF0Iter {
    // Out of line (fn_7100A9FDC0): the position in_matrix's fn_7100A9FC40 / fn_7100A9FDA0 start from.
    TUnk_A9FDF0Iter(const TUnk_A9FDF0& in_matrix, AkUInt32 in_uRow, AkUInt32 in_uCol, AkUInt32 in_uWord,
                    AkUInt32 in_uBitsLeft);

    // The next set bit (row-major), or the end.
    void fn_7100A9FD20();

    bool operator!=(const TUnk_A9FDF0Iter& in_other) const {
        return !(m_pBits == in_other.m_pBits && m_uRow == in_other.m_uRow && m_uCol == in_other.m_uCol);
    }

    AkUInt32 m_uRow;      // +0x0
    AkUInt32 m_uCol;      // +0x4
    AkUInt32 m_uRows;     // +0x8
    AkUInt32 m_uCols;     // +0xC
    AkUInt32 m_uWord;     // +0x10: the index of the word being read
    AkUInt32 m_uBitsLeft; // +0x14: its set bits not visited yet
    AkUInt32* m_pBits;    // +0x18
};

// One plug-in media of an effect context: its index and the bank manager's handle on it (0x28 bytes). The names are
// not the original's.
// The bank manager's handle on a plug-in media and the media id it was filled from (+0x1C, in the handle's tail
// padding: fn_7100AA00A0 stores it, fn_7100AA0320 fills a new handle from it). The name is not the original's.
struct TUnk_AA0320 : public TUnk_9EB340 {
    // Refills the handle from its media id when in_pPlugin supports media relocation (slot 5) and accepts the move
    // to the new data (slot 6, RelocateMedia; the "PLUG" containers of both checked by fn_7100A0E9E0 first): the new
    // handle replaces this one, true. False otherwise (role inferred from the body).
    bool fn_7100AA0320(AK::IAkPlugin* in_pPlugin);

    AkUInt32 m_uMediaID;  // +0x1C (the name is not the original's)
};

struct TUnk_E5EBB8Media {
    AkUInt32 m_uIndex;
    TUnk_AA0320 m_media;  // +0x8
};

// The plug-in media an effect context holds (role name, not the original's). Its destructor is out of line
// (fn_7100AA0020; the contexts' and other units' destructors call it).
class TUnk_AA0020 : public AkNodeArray<TUnk_E5EBB8Media> {
public:
    ~TUnk_AA0020();

    // The media of index in_uIndex, or the end.
    TUnk_E5EBB8Media* Find(AkUInt32 in_uIndex) {
        TUnk_E5EBB8Media* it = m_items;
        for (TUnk_E5EBB8Media* end = m_items + m_length; it != end; ++it) {
            if (it->m_uIndex == in_uIndex) {
                break;
            }
        }
        return it;
    }
    TUnk_E5EBB8Media* End() { return m_items + m_length; }

    // Adds the media in_uMediaID as index in_uIndex (0x208 bytes; not written); null when it cannot.
    TUnk_9EB340* fn_7100AA00A0(AkUInt32 in_uIndex, AkUInt32 in_uMediaID, bool in_bFlag);
};

class TUnk_E60148;  // unit_7100ACD620.h
class TUnk_E601B8;  // unit_7100ACD620.h

// table lbl_7100E5EBB8 (lbl_7100E5EBA8 + 0x10; abstract: its deleting destructor fn_7100AA02D0 traps): the sound
// engine's plug-in context base over the effect plug-in context interface, with the plug-in's media (+0x10). Slots
// 3..19 are pure here and named after TUnk_E5EC78's overriders; their roles follow the SDK's IAkPluginContextBase
// (lead from the overriders and AK::IAkSourcePluginContext's matching slots, not applied as names). The name is not
// the original's.
class TUnk_E5EBB8 : public AK::IAkEffectPluginContext {
public:
    TUnk_E5EBB8() : m_uID(0) {}
    virtual ~TUnk_E5EBB8();  // fn_7100AA02B0

    // Fills the media from the plug-in's parameters (the effect node's fn_7100ACBAD0).
    AKRESULT fn_7100AA0650(TUnk_E5A620* in_pFx, AkUInt32 in_uArg);
    // The lower engine's fn_7100A9A3E0 / fn_7100A9A4E0 ask the mixing nodes' first effect inputs' contexts whether
    // their media still use a loaded bank (in_pSlot) or data (in_pData): true when a media of it could not be moved
    // (fn_7100AA0320 answered false); fn_7100AA0540 without in_bRelocate only looks for the data. Roles inferred.
    bool fn_7100AA0480(TUnk_9EB7D0* in_pSlot, AK::IAkPlugin* in_pPlugin);
    bool fn_7100AA0540(const AkUInt8* in_pData, AK::IAkPlugin* in_pPlugin, bool in_bRelocate);

    virtual TUnk_E60148* fn_7100AA0980() = 0;  // 3: the game object's information (lead)
    virtual AKRESULT fn_7100AA06E0(AkUInt32& out_uOutputID, AkUInt32& out_uDevicePlugin) = 0;  // 4
    virtual void fn_7100AA0720(AkUInt32 in_uIndex, AkUInt8*& out_rpData, AkUInt32& out_rDataSize) = 0;  // 5: media
    virtual void fn_7100AA07D0(void*& out_rpData, AkUInt32& out_rDataSize) = 0;  // 6: custom game data (lead)
    virtual AKRESULT fn_7100AA06F0(void* in_pData, AkUInt32 in_uDataSize) = 0;   // 7: monitor data (lead)
    virtual bool fn_7100AA0700() = 0;                                            // 8: can post monitor data (lead)
    // 9: the monitor message (lead: PostMonitorMessage); the stub post answers 4.
    virtual AKRESULT fn_7100AA0300(const char* in_pszError, AkUInt32 in_eErrorLevel);
    virtual AkReal32 fn_7100AA07E0() = 0;                                   // 10: downstream gain (lead)
    virtual AKRESULT fn_7100AA0890(AkChannelConfig& out_channelConfig) = 0;  // 11: parent channel config (lead)
    virtual TUnk_A6C1C0* fn_7100AA0640();                                   // 12
    virtual AkUInt32 fn_7100AA06D0() = 0;                                   // 13
    virtual AKRESULT fn_7100AA08E0(AkUInt32& out_uValue, TUnk_ACE5D0Out& out_rRecord) = 0;  // 14
    virtual AkUInt16 fn_7100AA06C0() = 0;                                   // 15
    virtual TUnk_E601B8* fn_7100AA0960() = 0;                               // 16: the voice's information (lead)
    virtual TUnk_AA0A00* fn_7100AA0D00() = 0;                               // 17
    virtual AkUInt32 fn_7100AA0D10(AkUInt32 in_uArg, TUnk_AA0A20Out* out_pRecord) = 0;  // 18
    virtual void fn_7100AA0D20(TUnk_ABDE80Objects& io_objects) = 0;          // 19: the effect's objects (lead)
    virtual AK::IAkStreamMgr* fn_7100AA02E0();  // 20 (lead: GetStreamMgr)
    virtual bool fn_7100AA02F0();               // 21 (lead: IsRenderingOffline)

    AkUInt32 m_uID;        // +0x8: an id the owner sets (the name is not the original's)
    TUnk_AA0020 m_media;   // +0x10
};

// table lbl_7100E5EC78 (constructor fn_7100AA0660, 0x28 bytes, built inline in the effect nodes of
// unit_7100ABA820; set up by fn_7100AA06B0): the effect node's plug-in context. The name is not the original's.
class TUnk_E5EC78 : public TUnk_E5EBB8 {
public:
    TUnk_E5EC78();
    virtual ~TUnk_E5EC78();  // an alias of the base's (empty body)
    // Sets the owner and the id (the effect node's fn_7100ACBAD0).
    void fn_7100AA06B0(TUnk_E5F870* in_pOwner, AkUInt32 in_uID);

    AK::IAkGlobalPluginContext* GlobalContext() const override { return fn_71009D2040(); }
    AkUInt16 fn_7100AA06C0() override;
    AkUInt32 fn_7100AA06D0() override;
    AKRESULT fn_7100AA06E0(AkUInt32& out_uOutputID, AkUInt32& out_uDevicePlugin) override;
    AKRESULT fn_7100AA06F0(void* in_pData, AkUInt32 in_uDataSize) override;
    bool fn_7100AA0700() override;
    AKRESULT fn_7100AA0300(const char* in_pszError, AkUInt32 in_eErrorLevel) override;  // fn_7100AA0710
    void fn_7100AA07D0(void*& out_rpData, AkUInt32& out_rDataSize) override;
    TUnk_E60148* fn_7100AA0980() override;
    void fn_7100AA0720(AkUInt32 in_uIndex, AkUInt8*& out_rpData, AkUInt32& out_rDataSize) override;
    AkReal32 fn_7100AA07E0() override;
    AKRESULT fn_7100AA0890(AkChannelConfig& out_channelConfig) override;
    AKRESULT fn_7100AA08E0(AkUInt32& out_uValue, TUnk_ACE5D0Out& out_rRecord) override;
    TUnk_E601B8* fn_7100AA0960() override;
    TUnk_AA0A00* fn_7100AA0D00() override { return 0; }
    AkUInt32 fn_7100AA0D10(AkUInt32 in_uArg, TUnk_AA0A20Out* out_pRecord) override { return 0; }
    void fn_7100AA0D20(TUnk_ABDE80Objects& io_objects) override { io_objects.uNumObjects = 0; }

    TUnk_E5F870* m_pOwner;  // +0x20 (the name is not the original's)
};

// table lbl_7100E5ED38 (constructor fn_7100AA0990, 0x30 bytes, made by fn_7100ABBB40 from pool 5): the mixer's
// plug-in context, three slots more (lead: the SDK's mixer plug-in context). The name is not the original's.
class TUnk_E5ED38 : public TUnk_E5EBB8 {
public:
    TUnk_E5ED38(TUnk_E5F358* in_pOwner, AkUInt32 in_uID, TUnk_A2AB10* in_pTable);
    virtual ~TUnk_E5ED38();  // an alias of the base's (empty body)

    AK::IAkGlobalPluginContext* GlobalContext() const override { return fn_71009D2040(); }
    AKRESULT fn_7100AA06F0(void* in_pData, AkUInt32 in_uDataSize) override;              // fn_7100AA0A80
    bool fn_7100AA0700() override;                                                        // fn_7100AA0A90
    AKRESULT fn_7100AA0300(const char* in_pszError, AkUInt32 in_eErrorLevel) override;  // fn_7100AA0AA0
    TUnk_E601B8* fn_7100AA0960() override { return 0; }
    // Overriders below are named after the base's slot names (their own addresses are in renames_fn.tsv).
    TUnk_E60148* fn_7100AA0980() override;                                                           // AA0CB0
    AKRESULT fn_7100AA06E0(AkUInt32& out_uOutputID, AkUInt32& out_uDevicePlugin) override;           // AA0A60
    void fn_7100AA0720(AkUInt32 in_uIndex, AkUInt8*& out_rpData, AkUInt32& out_rDataSize) override;  // AA0AC0
    void fn_7100AA07D0(void*& out_rpData, AkUInt32& out_rDataSize) override;                         // AA0BC0
    AkReal32 fn_7100AA07E0() override;                                                               // AA0BE0
    AKRESULT fn_7100AA0890(AkChannelConfig& out_channelConfig) override;                             // AA0C90
    AkUInt32 fn_7100AA06D0() override;                                                               // AA09F0
    AKRESULT fn_7100AA08E0(AkUInt32& out_uValue, TUnk_ACE5D0Out& out_rRecord) override;             // AA0CA0
    AkUInt16 fn_7100AA06C0() override;                                                               // AA09E0
    TUnk_AA0A00* fn_7100AA0D00() override;                                                           // AA0A00
    AkUInt32 fn_7100AA0D10(AkUInt32 in_uArg, TUnk_AA0A20Out* out_pRecord) override;                  // AA0A20
    void fn_7100AA0D20(TUnk_ABDE80Objects& io_objects) override;                                     // AA0A40
    virtual AkUInt32 fn_7100AA0D50() { return g_uNumSamplesPerFrame; }  // 22 (lead: GetMaxBufferLength)
    virtual void fn_7100AA0CC0(AkUInt32 in_uArg1, AkUInt32 in_uArg2, AkUInt32 in_uArg3, TUnk_AA0CC0Arg* in_pArg4,
                               AkUInt32 in_uArg5);       // 23
    // 24: the owner's slot 17 (lead: ComputeSpeakerVolumesDirect)
    virtual AKRESULT fn_7100AA0CD0(AkChannelConfig in_inputConfig, AkChannelConfig in_outputConfig,
                                   AkReal32 in_fCenterPerc, AkReal32* out_pVolumes);

    TUnk_E5F358* m_pOwner;   // +0x20 (the name is not the original's)
    TUnk_A2AB10* m_pTable;   // +0x28: the owner's +0x68 (the name is not the original's)
};

#include "unit_7100ABA820.h"

class TUnk_E59980;  // unit_71009F7060.h

// table 0x7100E5EE00 (this unit's .data): a voice context (TUnk_9FA300) for a bus node, 0x218 bytes from pool 5
// (fn_7100ABF370 makes it; constructor fn_7100AA0D70). The contexts are listed at s_pFirst: the next one through the
// base's m_pNextBusCtx, the previous at m_pPrev (slot 12 unlinks it, slot 14 lists it first). Named after its
// table; the names are not the original's.
class TUnk_E5EE00 : public TUnk_9FA300 {
public:
    TUnk_E5EE00(TUnk_A70410* in_pGameObj, TUnk_A4BE10* in_pNode);  // fn_7100AA0D70
    // fn_7100AA0DC0 (D0 fn_7100AA0DE0; thunks fn_7100AA0DD0 / fn_7100AA0E10 from the +0x68 base): empty, its D2
    // tail-calls ~TUnk_9FA300 (fn_71009F95A0). The key function: the table comes out with it.
    ~TUnk_E5EE00() override;
    // Slots 5/6 (fn_7100AA0FF0 / fn_7100AA1010): clear m_bCacheValid and set bits 4 and 5 of the bus's +0x18C.
    void fn_710097BCA0(bool in_bFlag, AkUInt32 in_uValue) override;
    void fn_710097BCB0(bool in_bFlag, const AkUInt64& in_uMask) override;
    AkUInt64 fn_71009FD660() const override;  // slot 7 (fn_7100AA0FD0): the mask of ids it follows
    // Slot 10 (fn_7100AA1400, not written).
    void fn_7100A43800(AkNodeParamTarget* io_pTarget, AkUInt32 in_paramID, AkUInt32 in_uArg2, AkReal32 in_fValue,
                       AkReal32 in_fArg) override;
    // Slot 11 (fn_7100AA0E50): the bus's slot 39 (flags 1) first; AK_Fail when it fails.
    AKRESULT fn_7100A422C0() override;
    // Slot 12 (fn_7100AA0EF0): hands slot 7's mask and slot 8's answer on (fn_7100A47790), the bus's slot 40 (both
    // kinds), takes the context off s_pFirst's list, then the base's.
    void fn_7100A425A0(bool in_bFlag) override;
    void fn_7100A445A0(TUnk_A445A0Params* in_pParams) override;  // slot 14 (fn_7100AA1030, not written)
    // Slot 15 (fn_7100AA1360): when m_params.m_bOffsetsDirty is set, raises each offset's value slot to it (resets
    // slots 2, 3 and 12..23 first when g_uParamMode is 1); clears the flag.
    void fn_7100A45020() override;

    // The node as the bus it is (fn_7100ABF370 makes the context for a bus; slots 5/6 write the bus's +0x18C).
    TUnk_E59980* GetBus() const;

    void* m_pLinked;         // +0x208: 0 from the constructor; slot 10 reads it (role unproven, type not recovered)
    TUnk_E5EE00* m_pPrev;    // +0x210: the previous context of s_pFirst's list (role name)

    // The first context of the bus contexts' list (lbl_71011CBB88, this unit's .bss; slot 14 lists a context first,
    // slot 12 and fn_7100AA1680 read it; the name is not the original's).
    static TUnk_E5EE00* s_pFirst;
};


// An empty function between the effect contexts and the bus context (no caller, no table refers to it; role unproven).
void fn_7100AA0D60();

// The mixing routines fn_7100AA1810 dispatches to (role names, not the original's): a source and a destination
// buffer.
typedef void (*TUnk_AA1810Fn)(AkAudioBuffer* in_pSrc, AkAudioBuffer* io_pDst);
void fn_7100AA1EA0(AkAudioBuffer* in_pSrc, AkAudioBuffer* io_pDst);
void fn_7100AA2500(AkAudioBuffer* in_pSrc, AkAudioBuffer* io_pDst);
void fn_7100AA2A40(AkAudioBuffer* in_pSrc, AkAudioBuffer* io_pDst);
void fn_7100AA2B00(AkAudioBuffer* in_pSrc, AkAudioBuffer* io_pDst);
void fn_7100AA2C60(AkAudioBuffer* in_pSrc, AkAudioBuffer* io_pDst);
void fn_7100AA2D60(AkAudioBuffer* in_pSrc, AkAudioBuffer* io_pDst);
void fn_7100AA2E60(AkAudioBuffer* in_pSrc, AkAudioBuffer* io_pDst);
void fn_7100AA2FA0(AkAudioBuffer* in_pSrc, AkAudioBuffer* io_pDst);
void fn_7100AA30E0(AkAudioBuffer* in_pSrc, AkAudioBuffer* io_pDst);
void fn_7100AA31E0(AkAudioBuffer* in_pSrc, AkAudioBuffer* io_pDst);

// The lower engine's init (fn_7100A98850) calls it second: fills fn_7100AA1810's routine table (lbl_71011CBB90): the
// generic pair (fn_7100AA2500 / fn_7100AA1EA0) everywhere, then the routines of the mono, stereo, 5.1 and 7.1 pairs.
void fn_7100AA1740();

#endif
