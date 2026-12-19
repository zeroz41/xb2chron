#ifndef UNIT_7100A8C4F0_H
#define UNIT_7100A8C4F0_H

#include "AkAudiolib/Common/TUnk_E5B198.h"

// Wwise (Audiokinetic) 2024.1 code with no symbols or RTTI: the switch container (inferred SDK CAkSwitchCntr). The
// class names are placeholders (TUnk_<table>) and the member names roles: none is the original's.

// One switch of the container (0x20 bytes): its id and the ids of the nodes it plays (inferred CAkSwitchPackage).
struct TUnk_SwitchPackage {
    // Whether in_nodeID is one of the switch's nodes (the SDK's AkArray::Exists role on m_nodeIds; role name).
    bool HasNode(AkUInt32 in_nodeID) const {
        for (AkUInt32* it = m_nodeIds.m_items; it != m_nodeIds.m_items + m_nodeIds.m_length; ++it) {
            if (*it == in_nodeID) {
                return true;
            }
        }
        return false;
    }

    AkUInt32 m_switchId;
    AkNodeHybridArray<AkUInt32, 8> m_nodeIds;
};

// The container's switches (inferred CAkKeyArray of CAkSwitchPackage).
struct TUnk_SwitchList : AkNodeArray<TUnk_SwitchPackage> {
    // The switch with in_switchId, null when there is none (the SDK's AkSortedKeyArray::Exists role: halves a signed
    // index range).
    TUnk_SwitchPackage* Exists(AkUInt32 in_switchId) const {
        AkInt32 iBase = 0;
        AkUInt32 uNumToSearch = m_length;
        while (uNumToSearch > 0) {
            AkInt32 iPivot = iBase + (uNumToSearch >> 1);
            AkUInt32 pivotKey = m_items[iPivot].m_switchId;
            if (pivotKey == in_switchId) {
                return m_items + iPivot;
            }
            if (pivotKey < in_switchId) {
                iBase = iPivot + 1;
                uNumToSearch--;
            }
            uNumToSearch >>= 1;
        }
        return 0;
    }
    // Empties every switch's node list, then the array (fn_7100A8C600; the destructor's call).
    void fn_7100A8C600() {
        for (TUnk_SwitchPackage* it = m_items; it != m_items + m_length; ++it) {
            it->m_nodeIds.term();
        }
        term();
    }
};

// A node's switch parameters (0x10 bytes, sorted by node id; inferred the SDK's AkSwitchNodeParams: the bank reader
// fn_7100A8C7E0 fills them from two flag bits and two times). Role names, not the original's.
struct TUnk_SwitchNodeParams {
    AkUInt32 m_nodeID;          // +0x0
    AkUInt32 m_fadeOutTime;     // +0x4 (role unproven)
    AkUInt32 m_fadeInTime;      // +0x8 (role unproven)
    bool m_bIsFirstOnly;        // +0xC: flag bit 0, also ORed into the container's +0x114 (role unproven)
    bool m_bContinuePlayback;   // +0xD: flag bit 1; a node of both switches keeps playing (role unproven)
};

// The container's node parameters (inferred the SDK's AkSortedKeyArray of AkSwitchNodeParams). Role name.
struct TUnk_SwitchNodeParamsList : AkNodeArray<TUnk_SwitchNodeParams> {
    // The parameters of in_nodeID, null when there are none (halves a signed index range, as TUnk_SwitchList).
    TUnk_SwitchNodeParams* Exists(AkUInt32 in_nodeID) const {
        AkInt32 iBase = 0;
        AkUInt32 uNumToSearch = m_length;
        while (uNumToSearch > 0) {
            AkInt32 iPivot = iBase + (uNumToSearch >> 1);
            AkUInt32 pivotKey = m_items[iPivot].m_nodeID;
            if (pivotKey == in_nodeID) {
                return m_items + iPivot;
            }
            if (pivotKey < in_nodeID) {
                iBase = iPivot + 1;
                uNumToSearch--;
            }
            uNumToSearch >>= 1;
        }
        return 0;
    }
};

class TUnk_A70410;  // the game object (unit_71009F6DB0.h)
class TUnk_E5E418;

// A game object's switch state of the container (its list at +0x140; inferred the SDK's CAkSwitchCntrInfo role).
// Role names, not the original's.
struct TUnk_SwitchContext {
private:
    AkUInt8 pad_0[0x10];

public:
    TUnk_E5E418* m_pContainer;  // +0x10
    AkUInt32 m_ulSwitch;        // +0x18: the switch it plays (fn_7100A8F360 compares the new one with it)

private:
    AkUInt8 pad_1c[0x18];

public:
    AkUInt32 m_playingID;       // +0x34: passed with the game object to the stop (role unproven)
    TUnk_A70410* m_pGameObj;    // +0x38
};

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

    // A node's parameters: a copy of its entry, else zeroes for in_nodeID (inline; returned by value: the callers test
    // the continue flag as bit 40 of the copy's second word; inferred the SDK's GetAllParams role).
    TUnk_SwitchNodeParams GetAllParams(AkUInt32 in_nodeID) {
        TUnk_SwitchNodeParams params;
        TUnk_SwitchNodeParams* pParams = m_params.Exists(in_nodeID);
        if (pParams) {
            params = *pParams;
        } else {
            params.m_nodeID = in_nodeID;
            params.m_fadeOutTime = 0;
            params.m_fadeInTime = 0;
            params.m_bIsFirstOnly = false;
            params.m_bContinuePlayback = false;
        }
        return params;
    }
    // Stops what in_pPrev plays and in_pNext does not keep (unit_7100A8C4F0, not written; 0x210 bytes).
    void fn_7100A8ECE0(TUnk_SwitchPackage* in_pPrev, TUnk_SwitchPackage* in_pNext, TUnk_A70410* in_pGameObj,
                       AkUInt32 in_playingID);
    // Plays node in_nodeID for io_pCtx (unit_7100A8C4F0, not written; 0x300 bytes).
    void fn_7100A8E820(AkUInt32 in_nodeID, TUnk_SwitchContext* io_pCtx);
    // Moves io_pCtx to switch in_switchTo (the default switch when it has none, else none): stops the previous switch's
    // nodes, then plays the new one's, except a node of both that continues playing (inferred the SDK's
    // PerformSwitchChange role; fn_7100A8F360 calls it).
    void fn_7100A8F100(TUnk_SwitchContext* io_pCtx, AkUInt32 in_switchTo);

    // Role names below are inferred from use and the SDK's switch container; none is the original's.
    AkUInt32 m_ulGroupID;          // +0x108 (role unproven)
    AkUInt8 m_eGroupType;          // +0x10C: 2 from the constructor (role unproven)
    AkUInt32 m_ulDefaultSwitch;    // +0x110 (role unproven)
    AkUInt8 m_bContinuousValidation;  // +0x114: compared with 1 by the teardown (slot 5) (role unproven)
    bool m_bFlag;                  // +0x115: slot 92 returns it, slot 86 answers true when set (role unproven)
    TUnk_SwitchList m_switchList;  // +0x118
    TUnk_SwitchNodeParamsList m_params;  // +0x128
    AkUInt32 m_uContextCount;      // +0x138: the length of the list at +0x140 (role unproven)
    TUnk_SwitchContext* m_pFirstContext;  // +0x140 (role unproven)
};

#endif
