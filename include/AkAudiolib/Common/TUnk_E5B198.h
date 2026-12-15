#ifndef AKAUDIOLIB_COMMON_TUNK_E5B198_H
#define AKAUDIOLIB_COMMON_TUNK_E5B198_H

#include "unit_7100A48490.h"

// Wwise (Audiokinetic) 2024.1 node classes with no symbols or RTTI, named after their tables; their code is in unit
// AkAudiolib/Common/AkHashTable. The names are not the original's.

// table 0x7100E5B198 (constructor fn_7100A288B0, destructor fn_7100A28900, deleting destructor fn_7100A289A0); 0xF8
// bytes: a node with children adding no fields. The base of the random/sequence container (table lbl_7100E5CEB0,
// constructor fn_7100A61220) and of TUnk_E5B8A0 (it reads like the SDK's CAkContainerBase; inferred). Its base
// TUnk_975C60 fills the pure slots (the same functions TUnk_E58FB0's table holds); its own slot 91 is fn_7100A289E0.
class TUnk_E5B198 : public TUnk_975C60 {
public:
    TUnk_E5B198();           // fn_7100A288B0
    virtual ~TUnk_E5B198();  // fn_7100A28900

    AKRESULT fn_71009F7340(TUnk_A4BE10* child) override;  // slot 91: fn_7100A289E0
};

class TUnk_A06E20;  // unit_7100A06DD0.h

// What TUnk_E5B8A0 keeps at +0xF8 (the element type is not recovered).
struct TUnk_E5B8A0Item;

// table 0x7100E5B8A0 (constructor fn_7100A3A080, destructor fn_7100A3A0D0, deleting destructor fn_7100A3A160);
// 0x108 bytes. Adds an array at +0xF8 (its destructor empties it) and slot 92. The base of the switch container
// (TUnk_E5E418) and of table lbl_7100E5ACF8's class (constructor fn_7100A24200); it reads like the SDK's
// CAkMultiPlayNode (inferred).
class TUnk_E5B8A0 : public TUnk_E5B198 {
public:
    TUnk_E5B8A0();           // fn_7100A3A080
    virtual ~TUnk_E5B8A0();  // fn_7100A3A0D0
    virtual bool fn_7100A3A190();  // slot 92: false here
    // Drops one count of in_pList's entry in m_playbacks (a sorted search by the list); at the last count the list is
    // released (TUnk_A06E20::fn_7100A06E20) and the entry removed; AK_Success (not written, unit_7100A39CA0; lead,
    // inferred: the SDK's CAkMultiPlayNode::ContRefRelease).
    AKRESULT fn_7100A3A2C0(TUnk_A06E20* in_pList);

    AkNodeArray<TUnk_E5B8A0Item*> m_playbacks;  // +0xF8 (role unproven)
};

#endif
