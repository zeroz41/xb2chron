#ifndef UNIT_7100A8C4F0_H
#define UNIT_7100A8C4F0_H

#include "AkAudiolib/Common/TUnk_E5B198.h"

// Wwise (Audiokinetic) 2024.1 code with no symbols or RTTI: the switch container (inferred SDK CAkSwitchCntr). The
// class names are placeholders (TUnk_<table>) and the member names roles: none is the original's.

// One switch of the container (0x20 bytes): its id and the ids of the nodes it plays (inferred CAkSwitchPackage).
struct TUnk_SwitchPackage {
    AkUInt32 m_switchId;
    AkNodeHybridArray<AkUInt32, 8> m_nodeIds;
};

// The container's switches (inferred CAkKeyArray of CAkSwitchPackage).
struct TUnk_SwitchList : AkNodeArray<TUnk_SwitchPackage> {
    // Empties every switch's node list, then the array (fn_7100A8C600; the destructor's call).
    void fn_7100A8C600() {
        for (TUnk_SwitchPackage* it = m_items; it != m_items + m_length; ++it) {
            it->m_nodeIds.term();
        }
        term();
    }
};

// What the container keeps at +0x128 and in its list at +0x140 (types not recovered).
struct TUnk_SwitchParam;
struct TUnk_SwitchContext;

// table 0x7100E5E418 (constructor fn_7100A8C500, destructor fn_7100A8C570, deleting destructor fn_7100A8C720; made by
// fn_7100A8D7E0 from pool 2); 0x148 bytes; type id 6 (slot fn_7100A083D0), 1 from fn_7100A083C0.
class TUnk_E5E418 : public TUnk_E5B8A0 {
public:
    TUnk_E5E418();
    virtual ~TUnk_E5E418();
    static TUnk_E5E418* fn_7100A8D7E0();
    // Reads its bank data (unit_7100A8C4F0, not written; the bank reader TUnk_9F3320::fn_71009F0760 calls it on a new object;
    // inferred the SDK's SetInitialValues).
    AKRESULT fn_7100A8C7E0(AkUInt8* in_pData, AkUInt32 in_ulDataSize);

    bool fn_7100A3A190() override;  // slot 92: m_bFlag
    AkUInt32 fn_7100A083C0() override { return 1; }
    AkUInt32 fn_7100A083D0() override { return 6; }
    AKRESULT fn_71009F7400(TUnk_97A5F0Params& in_rParams) override;  // slot 87: fn_7100A8D820 (not written)
    bool fn_7100A53120(TUnk_E54428* in_pNode) override;  // slot 86: fn_7100A8F0C0
    bool fn_71009772D0(AkNodeActionParams& io_params) override;  // slot 22: fn_7100A8E610, fn_7100A8E3E0's tail call
    // The shared body of slots 21 and 22 (fn_7100A8E3E0, not written: it reads io_params' kind, +8 and +0x10 and calls
    // fn_7100A8D260).
    bool fn_7100A8E3E0(AkNodeActionParams& io_params);

    // Role names below are inferred from use and the SDK's switch container; none is the original's.
    AkUInt32 m_ulGroupID;          // +0x108 (role unproven)
    AkUInt8 m_eGroupType;          // +0x10C: 2 from the constructor (role unproven)
    AkUInt32 m_ulDefaultSwitch;    // +0x110 (role unproven)
    AkUInt8 m_bContinuousValidation;  // +0x114: compared with 1 by the teardown (slot 5) (role unproven)
    bool m_bFlag;                  // +0x115: slot 92 returns it, slot 86 answers true when set (role unproven)
    TUnk_SwitchList m_switchList;  // +0x118
    AkNodeArray<TUnk_SwitchParam*> m_params;  // +0x128 (role unproven)
    AkUInt32 m_uContextCount;      // +0x138: the length of the list at +0x140 (role unproven)
    TUnk_SwitchContext* m_pFirstContext;  // +0x140 (role unproven)
};

#endif
