#ifndef AK_SOUNDENGINE_UNIT_710098CF00_H
#define AK_SOUNDENGINE_UNIT_710098CF00_H

#include "AK/SoundEngine/Common/IAkPlugin.h"
#include "unit_7100986600.h"

// The Opus decoder unit (codec ids 19 and 20, AKCODECID_AKOPUS / AKCODECID_AKOPUS_WEM in the SDK's AkTypes.h). Its
// two codec descriptors hold these factories; each allocates (pool 5) and constructs one object.
// Opus source decoder (0xC8 bytes, constructed by fn_7100992050 over the context); file and bank source factory.
IAkSoftwareCodec* fn_7100990860(void* in_pCtx);
// File codec object (8 bytes: vtable lbl_7100E56FC8 + 0x10 only).
IAkFileCodec* fn_71009908A0();
// The second codec's source decoder factory.
IAkSoftwareCodec* fn_71009908E0(void* in_pCtx);
// The second codec's file codec object.
IAkFileCodec* fn_7100990930();

// Wwise (Audiokinetic) 2024.1 interactive-music contexts of this unit, no symbols, RTTI or donor: known by their tables
// only (the names are not the original's).

// table 0x7100E568C8 (constructor fn_710098D5C0, called by the segment node's fn_710097C9A0/fn_710097CC20); 0x98 bytes.
// A chain context that plays one segment node (lead, inferred: the SDK's CAkSequencableSegmentCtx).
class TUnk_E568C8 : public TUnk_E565A0 {
public:
    TUnk_E568C8(TUnk_E551D8* in_pNode, TUnk_E565A0* in_pParent);
    ~TUnk_E568C8() override;
    AkUInt32 fn_710097EEE0(AkUInt32 in_uValue) override;  // slot 13: the node id, else the parent's answer
    void* fn_710097EED0() override;                       // slot 27: the node
    bool fn_710098DCB0() override;                         // slot 34: true

private:
    TUnk_E551D8* m_pNode;  // +0x90: referenced while the context lives (the name is not the original's)
};

// table 0x7100E56A60 (constructor fn_710098DCC0, called by the node class lbl_7100E54A90's slot 94 fn_710097A540 and
// fn_710097A5F0); 0xF8 bytes. A chain context that walks a playlist (lead, inferred: the SDK's CAkSequenceCtx). Its
// node is the lbl_7100E54A90 class (not declared yet): held through the node base.
class TUnk_E56A60 : public TUnk_E565A0 {
public:
    TUnk_E56A60(TUnk_E54108* in_pNode, TUnk_E565A0* in_pParent);
    ~TUnk_E56A60() override;
    void fn_710097B7E0(AkUInt64 in_uKey, AkReal32 in_fValue) override;  // slot 5: the base's
    AkUInt32 fn_710097EEE0(AkUInt32 in_uValue) override;  // slot 13: the node id, else the parent's answer
    void fn_71009785B0() override;                         // slot 17: forwarded to the walker
    void* fn_710097EED0() override;                       // slot 27: the node
    bool fn_710098DCB0() override;                         // slot 34: m_bSlot34
    TUnk_ChainItem* fn_710098B960() override;              // slot 37: clears the flags, then the base's
    void fn_7100982560() override;                         // slot 40: empty

private:
    TUnk_E54108* m_pNode;     // +0x90: referenced while the context lives (the name is not the original's)
    TUnk_986F70 m_iterator;   // +0x98 (the name is not the original's)
    bool m_bSlot34;           // +0xF0: true from the constructor, slot 34's answer (role unproven)
};

#endif
