#ifndef UNIT_7100AB7B20_H
#define UNIT_7100AB7B20_H

#include "AK/SoundEngine/Common/IAkPlugin.h"
#include "unit_7100ACD620.h"  // TUnk_E60148

// Wwise (Audiokinetic) code of unit_7100AB7B20 with no symbols, no RTTI. The names are not the original's.

class TUnk_9FA300;  // the voice context (unit_71009F6DB0.h)
class TUnk_A29DC0;  // an input of the node (AkAudiolib/Common/AkHashTable.h)

// table lbl_7100E5F240+0x10 (D2 fn_7100AB7DE0, D0 fn_7100AB7FC0; 0x60 bytes: TUnk_E5F870 has its second base at
// +0x60): the base of the voice pipeline's mixing nodes (TUnk_E5F2D0, TUnk_E5F870), answering the game object's
// information slots (TUnk_E60148's, fn_7100ABA690..fn_7100ABA7E0, not declared here) from its voice context. The
// name is not the original's.
class TUnk_E5F250 : public TUnk_E60148 {
public:
    virtual ~TUnk_E5F250();
    // slot 12: null here; TUnk_E5F870 answers its TUnk_E601B8 base (fn_7100ACA8C0), so the voice information.
    virtual TUnk_E601B8* fn_7100ABA7F0();
    virtual AkReal32 fn_7100ABA800();  // slot 13: 0.0f here

    // The first input of m_pInputs whose +0x1A4 is 0, else null (the effect context's slots 11 and 14 read it).
    TUnk_A29DC0* fn_7100AB81A0();

    TUnk_9FA300* m_pCtx;  // +0x8: the voice context (the name is not the original's)

private:
    AkUInt8 pad_10[4];

public:
    AkReal32 m_fVolumeDB;  // +0x14: the effect contexts' slot 10 turns it into a gain (the name is not the original's)

private:
    AkUInt8 pad_18[0x10];

public:
    // +0x28: how many inputs feed it; the lower engine's "AK BusTask Graph" makes a node's job wait for the voices too
    // when fewer bus edges than this lead into it (the name is not the original's; role unproven).
    AkInt32 m_cInputs;

private:
    AkUInt8 pad_2C[0x4];

public:
    TUnk_A29DC0* m_pInputs;  // +0x30: a list linked through the inputs' +0x18 (the name is not the original's)

private:
    AkUInt8 pad_38[0x28];
};

#endif
