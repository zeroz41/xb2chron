#ifndef UNIT_7100AB7B20_H
#define UNIT_7100AB7B20_H

#include "AK/SoundEngine/Common/IAkPlugin.h"
#include "unit_7100ACD620.h"  // TUnk_E60148

// Wwise (Audiokinetic) code of unit_7100AB7B20 with no symbols, no RTTI. The names are not the original's.

class TUnk_9FA300;  // the voice context (unit_71009F6DB0.h)
class TUnk_A29DC0;  // an input of the node (AkAudiolib/Common/AkHashTable.h)
class SourceCodec;  // unit_7100A85790.h
struct TUnk_WaveFormatEx;  // unit_7100ACD620.h

// The ADPCM codec's factory: a TUnk_E5F1C0 (unit_7100AA8E90.h) from pool 5 (the SourceCodecFactory the ADPCM source
// gives its source node; as fn_7100A0C9F0 is the PCM codec's).
SourceCodec* fn_7100AB7B20();
// Whether a format is standard ADPCM: format tag 2, channels, 4 bits a sample and 36 bytes a channel in a block
// (16-bit compare); the ADPCM codec's slot 2 fn_7100AB7400 asks it next to fn_7100ACFF60 (role inferred).
bool fn_7100AB7B60(const TUnk_WaveFormatEx* in_pFormat);

// table lbl_7100E5F240+0x10 (D2 fn_7100AB7DE0, D0 fn_7100AB7FC0; 0x60 bytes: TUnk_E5F870 has its second base at
// +0x60): the base of the voice pipeline's mixing nodes (TUnk_E5F2D0, TUnk_E5F870), answering the game object's
// information slots (TUnk_E60148's, fn_7100ABA690..fn_7100ABA7E0, not declared here) from its voice context. The
// name is not the original's.
class TUnk_E5F250 : public TUnk_E60148 {
public:
    virtual ~TUnk_E5F250();
    // TUnk_E60148's slots 2..11 (fn_7100ABA690..fn_7100ABA7E0), answered from the voice context and its game object
    // as the source plug-in node's (TUnk_E5FE50's fn_7100ACEA20..fn_7100ACEB60) are.
    AkUInt64 fn_7100ACEA20() override;
    AkUInt32 fn_7100ACEA30() override;
    AKRESULT fn_7100ACEA40(AkUInt32 in_uIndex, TUnk_9FAEF0Out& out_rRecord) override;
    AkUInt16 fn_7100ACEA50() override;
    AKRESULT fn_7100ACEAB0(AkUInt32 in_uIndex, TUnk_9FAD10Out& out_rRecord) override;
    AkUInt32 fn_7100ACEA70() override;
    AkReal32 fn_7100ACEA90() override;
    bool fn_7100ACEAC0(AkUInt64* out_aListenerIDs, AkUInt32& io_uSize) override;
    AKRESULT fn_7100ACEB50(AkUInt64 in_listenerID, TUnk_9FAD60Out& out_rRecord) override;
    AKRESULT fn_7100ACEB60(AkUInt64 in_listenerID, TUnk_9FAE20Out& out_rRecord) override;
    // slot 12: null here; TUnk_E5F870 answers its TUnk_E601B8 base (fn_7100ACA8C0), so the voice information (fn_7100ABA7F0).
    virtual TUnk_E601B8* fn_7100ABA7F0();
    virtual AkReal32 fn_7100ABA800();  // slot 13: 0.0f here (fn_7100ABA800; TUnk_E5F870's is fn_7100ACA8D0)

    // The first input of m_pInputs whose +0x1A4 is 0, else null (the effect context's slots 11 and 14 read it).
    TUnk_A29DC0* fn_7100AB81A0();
    // Resets the inputs of m_pInputs for the next frame: each input's entries get their gains set to 1.0f and their
    // buffer released (slot 3 of the entry's +0x80 object); the lower engine's voices (TUnk_E5F870::fn_7100AC86D0)
    // and TUnk_E5F2D0::fn_7100ABFAE0 call it (role unproven).
    void fn_7100AB8000();
    // Sets bit 1 (m_bFlagB) of every input of m_pInputs to in_bFlag (TUnk_E5F870's fn_7100AC6EA0 passes true;
    // role unproven).
    void fn_7100ABA600(bool in_bFlag);

    TUnk_9FA300* m_pCtx;  // +0x8: the voice context (the name is not the original's)

private:
    AkUInt8 pad_10[4];

public:
    AkReal32 m_fVolumeDB;  // +0x14: the effect contexts' slot 10 turns it into a gain (the name is not the original's)

public:
    // +0x18 / +0x20: the inputs that feed the node, linked through their m_pNextFeed; fn_7100ABA3E0 appends one,
    // m_cInputs counts them; TUnk_E5F2D0::fn_7100AC0040 walks them (lead: an AkListBare with last and count
    // policies; roles unproven, the names are not the original's)
    TUnk_A29DC0* m_pLastFeed;
    TUnk_A29DC0* m_pFirstFeed;

    // +0x28: how many inputs feed it; the lower engine's "AK BusTask Graph" makes a node's job wait for the voices too
    // when fewer bus edges than this lead into it (the name is not the original's; role unproven).
    AkInt32 m_cInputs;

private:
    AkUInt8 pad_2C[0x4];

public:
    TUnk_A29DC0* m_pInputs;  // +0x30: a list linked through the inputs' +0x18 (the name is not the original's)

private:
    AkUInt8 pad_38[0x20];

public:
    // +0x58 bit 0: set by TUnk_E5F870::fn_7100AC54B0 after it ended the first source and released the nodes (role
    // unproven; the name is not the original's)
    AkUInt8 m_bSourceEnded : 1;

private:
    AkUInt8 pad_59[7];
};

#endif
