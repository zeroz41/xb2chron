#ifndef UNIT_7100A276B0_H
#define UNIT_7100A276B0_H

#include "AK/SoundEngine/Common/IAkPlugin.h"
#include "AK/SoundEngine/Common/AkIndexable.h"
#include "unit_710096A780.h"
#include "unit_7100A48490.h"   // TUnk_E54410, AkNodeArray
#include "unit_7100A66EA0.h"   // TUnk_A6AAE0
#include "unit_71009F6DB0.h"   // TUnk_9DA4A0::Curve
#include "unit_710097EF80.h"   // g_pSwitchMgr, TUnk_SwitchArg
#include "unit_7100A89490.h"   // AkStateMap

// Wwise (Audiokinetic) 2024.1 code with no symbols or RTTI; the names are placeholders and roles, not the original's.

// A value range of a TUnk_A28420 (8 bytes; fn_7100A283A0 tests min <= value <= max). Role names.
struct TUnk_A28420Range {
    AkReal32 m_fMin;
    AkReal32 m_fMax;
};

// One child's curve of TUnk_E5B138 (0x20 bytes from pool 16; constructor fn_7100A28420, destructor fn_7100A28440, given
// back with AkDelete). The curve is set from bank data by fn_7100984B20; on success fn_7100A284C0
// derives the value ranges. Named after its constructor; the names are not the original's.
struct TUnk_A28420 {
    TUnk_A28420();  // fn_7100A28420
    // fn_7100A28440: gives the ranges (their block to pool 0, the array to pool 2) and the curve's points back. A
    // destructor: TUnk_E5B138 calls it out of line (the complete-object symbol is an alias, which clang never inlines).
    ~TUnk_A28420();
    // Builds m_pRanges from the curve (not written).
    void fn_7100A284C0();
    // Whether the curve has ranges and in_fValue lies in none of them.
    bool fn_7100A283A0(AkReal32 in_fValue);

    TUnk_9DA4A0::Curve m_curve;                 // +0x0
    AkNodeArray<TUnk_A28420Range>* m_pRanges;  // +0x18 (pool 2)
};

// The container of table lbl_7100E5ACF8 (constructor fn_7100A24200; its destructor fn_7100A24260 clears its children's
// owner, fn_7100A24CC0 sets it). Not declared yet.
class TUnk_E5ACF8;

// table 0x7100E5B138 (constructor fn_7100A276B0, made from pool 2 by fn_7100A277F0; destructor fn_7100A27700, D0
// fn_7100A277C0); 0x50 bytes; an index-4 object of type 8. TUnk_E54410 at +0x18 (sub-table +0x58: thunk fn_7100A27860).
// It keeps a curve per child id and a switch group whose value picks the children whose ranges hold it (lead,
// inferred: the SDK's blend-track layer, CAkLayer). Named after its table; the names are not the original's.
class TUnk_E5B138 : public TUnk_E5AB90, public TUnk_E54410 {
public:
    TUnk_E5B138();
    ~TUnk_E5B138() override;
    static TUnk_E5B138* fn_7100A277F0();

    AkUInt32 fn_7100A083C0() override;  // fn_7100A286D0: 0
    AkUInt32 fn_7100A083D0() override;  // fn_7100A286E0: type 8
    void fn_7100A08420() override;      // fn_7100A286F0: index 4
    AKRESULT fn_7100A4CFA0(AkNodeArray<TUnk_A34BC0Item>* io_pOut, AkUInt32 in_uID) override;  // fn_7100A27830

    // Sets (or with no points removes) the curve of child in_childID from bank data; AK_InsufficientMemory when the
    // child's entry cannot be made.
    AKRESULT fn_7100A27DE0(AkUInt32 in_childID, TUnk_9DA4A0::Point* in_pPoints, AkUInt32 in_uNumPoints);
    void fn_7100A28200(TUnk_E5ACF8* in_pOwner);
    // Whether the group's value for in_pKey lies outside all of the child's ranges (false without a group, a curve or
    // ranges).
    bool fn_7100A28220(AkUInt32 in_childID, TUnk_SwitchRtpcKey* in_pKey);
    TUnk_A28420* fn_7100A28340(AkUInt32 in_childID);
    // The child id at in_uIndex; its curve entry in *out_ppEntry when given.
    AkUInt32 fn_7100A28400(AkUInt32 in_uIndex, TUnk_A28420** out_ppEntry);

    TUnk_A6AAE0 m_rtpcs;                              // +0x20 (role unproven)
    AkStateMap<AkUInt32, TUnk_A28420*> m_children;   // +0x30: curve per child id
    TUnk_E5ACF8* m_pOwner;                           // +0x40: the container holding it
    TUnk_SwitchArg m_group;                          // +0x48: kind 8 without one
};

// A 64-bit counter (lbl_71011CB228; proposed name, not the original's): fn_7100A29550 hands out its next value cut
// to 56 bits, the entry constructor fn_7100A29630 takes its id from it.
extern AkUInt64 g_uNextEntryID;

// The lower engine's init (fn_7100A98850) calls it last: clears g_uNextEntryID (a release store; role unproven).
void fn_7100A29540();
// The next id of g_uNextEntryID (atomic increment, low 56 bits; callers in the lower engine's mixing nodes).
AkUInt64 fn_7100A29550();

#endif
