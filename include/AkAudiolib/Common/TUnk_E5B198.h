#ifndef AKAUDIOLIB_COMMON_TUNK_E5B198_H
#define AKAUDIOLIB_COMMON_TUNK_E5B198_H

#include "unit_7100A48490.h"

// Wwise (Audiokinetic) 2024.1 node classes with no symbols or RTTI, named after their tables; their code is in unit
// AkAudiolib/Common/AkHashTable. The names are not the original's.

// table 0x7100E5B198 (constructor fn_7100A288B0, destructor fn_7100A28900, deleting destructor fn_7100A289A0); 0xF8
// bytes: a node with children adding no fields. The base of the random/sequence container (table lbl_7100E5CEB0,
// constructor fn_7100A61220) and of TUnk_E5B8A0 (it reads like the SDK's CAkContainerBase; inferred). It implements
// the pure slots with the same functions TUnk_E58FB0's table holds (slot 2 fn_7100975C60, 23 fn_71009764A0, ...); its
// own slot 91 is fn_7100A289E0.
class TUnk_E5B198 : public TUnk_E54528 {
public:
    TUnk_E5B198();           // fn_7100A288B0
    virtual ~TUnk_E5B198();  // fn_7100A28900

    void fn_7100A10380(AkUInt8 in_index, const void* in_pUnused) override;
    void fn_71009764A0() override;
    void fn_7100975180() override;
    void fn_7100976540() override;
    void fn_7100976700() override;
    void fn_7100976840(AkUInt32 in_id, TUnk_A70410* in_pGameObj, AkReal32 in_fValue) override;
    void fn_7100976980() override;
    void fn_7100976A80() override;
    void fn_7100976BA0(bool in_bFlag, TUnk_A70410* in_pGameObj) override;
    void fn_7100976CE0(AkUInt32 in_uValue, bool in_bFlag, TUnk_A70410* in_pGameObj) override;
    void fn_7100976E20(TUnk_A70410* in_pGameObj) override;
    AKRESULT fn_71009F7340(TUnk_A4BE10* child) override;  // slot 91: fn_7100A289E0
};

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

    AkNodeArray<TUnk_E5B8A0Item*> m_playbacks;  // +0xF8 (role unproven)
};

#endif
