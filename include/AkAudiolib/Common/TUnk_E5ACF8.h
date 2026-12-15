#ifndef AKAUDIOLIB_COMMON_TUNK_E5ACF8_H
#define AKAUDIOLIB_COMMON_TUNK_E5ACF8_H

#include "AkAudiolib/Common/TUnk_E5B198.h"
#include "unit_7100A276B0.h"  // TUnk_E5B138

// Wwise (Audiokinetic) 2024.1 code with no symbols or RTTI (unit_7100A227E0): the container of table lbl_7100E5ACF8.
// It holds TUnk_E5B138 children (inferred the SDK's CAkLayer) and has type id 7 next to the switch container's 6
// (inferred the SDK's CAkLayerCntr). The class name is a placeholder and the member names roles: none is the
// original's.

// What the container keeps at +0x118 (the element type is not recovered).
struct TUnk_E5ACF8Item;

// table 0x7100E5ACF8 (constructor fn_7100A24200, destructor fn_7100A24260, deleting destructor fn_7100A24370; made by
// fn_7100A25970 from pool 2); 0x130 bytes; type id 7 (slot fn_7100A083D0), 1 from fn_7100A083C0.
class TUnk_E5ACF8 : public TUnk_E5B8A0 {
public:
    TUnk_E5ACF8();
    // Clears every layer's owner and releases it, then empties both arrays.
    virtual ~TUnk_E5ACF8();
    static TUnk_E5ACF8* fn_7100A25970();
    // Reads its bank data (unit_7100A227E0, not written; the bank reader TUnk_9F3320::fn_71009F0760 calls it on a new object;
    // inferred the SDK's SetInitialValues).
    AKRESULT fn_7100A24CC0(AkUInt8* in_pData, AkUInt32 in_ulDataSize);

    void fn_7100A4BFC0() override;                               // slot 5: fn_7100A24420 (not written)
    bool fn_7100977330(AkNodeActionParams& io_params) override;  // slot 21: fn_7100A259C0 (not written)
    bool fn_71009772D0(AkNodeActionParams& io_params) override;  // slot 22: fn_7100A25D50, fn_7100A25AE0's
    AKRESULT fn_7100A4ACF0(TUnk_A4ACF0Params& io_params, bool in_bNewInstance, bool in_bSwitchingBus) override;  // slot 37: fn_7100A26420 (not written)
    void fn_7100A4AE90(TUnk_A4ACF0Params& io_params) override;  // slot 38: fn_7100A265A0 (not written)
    bool fn_7100A52050(AkUInt16 in_uForwardFlags) override;      // slot 39: fn_7100A267A0 (not written)
    void fn_7100A52140(bool in_bBoth) override;                  // slot 40: fn_7100A26800 (not written)
    // Slot 46 (fn_7100A25800): for every layer whose list holds in_params' id (+0) and that is in m_contexts, hands
    // in_params to the modulator manager for the layer; then the base's.
    void fn_7100A4CE90(const TUnk_9FA500Record& in_params, const TUnk_A4CE90Scope& in_scope,
                       TUnk_A39CA0* io_pData) override;
    void fn_7100A488A0() override;                               // slot 48: fn_7100A25180 (not written)
    AKRESULT fn_71009F7400(TUnk_97A5F0Params& in_rParams) override;  // slot 87: fn_7100A25D60 (not written)
    // Marks the contexts (m_contexts) io_params selects by its type, game object and playing id (+0x78 set to 1);
    // 1 when one was found (0x264 bytes, not written; slots 21 and 22 call it; role unproven).
    bool fn_7100A25AE0(AkNodeActionParams& io_params);
    AkUInt32 fn_7100A083C0() override { return 1; }
    AkUInt32 fn_7100A083D0() override { return 7; }

    AkNodeArray<TUnk_E5B138*> m_layers;               // +0x108: the children (fn_7100A24CC0 sets their owner)
    AkNodeArray<TUnk_E5ACF8Item*> m_contexts;         // +0x118 (role unproven)
    bool m_bContinuousValidation;                     // +0x128 (role unproven)
};

#endif
