#ifndef UNIT_7100ACAA40_H
#define UNIT_7100ACAA40_H

#include "AK/SoundEngine/Common/IAkPlugin.h"

// Wwise (Audiokinetic) voice pipeline node root of unit_7100ACAA40, no symbols, no RTTI. The names are not the
// original's.

// Gives the pipeline index of a channel of a configuration (fn_7100A04430, fn_7100A04440; inferred SDK
// AkChannelMappingFunc). The name is not the original's.
// The index is a byte: the bodies mask it (and #0xff, uxtb) before using it.
typedef AkUInt8 (*TUnk_ChannelIndexFunc)(const AkChannelConfig& in_config, AkUInt8 in_uIndex);

struct TUnk_ACD4B0State;  // unit_7100ACC4D0.h: the pipeline state (inferred AkVPLState)

// The voice pipeline node (inferred SDK CAkVPLNode): every node keeps the node it pulls from at +0x8. No table of its
// own survives; the slots below are shared by the tables of its subclasses (sources lbl_7100E5FD28, lbl_7100E5EF18,
// lbl_7100E5F058, lbl_7100E56E60; filters lbl_7100E5F988, lbl_7100E5F9F8, lbl_7100E5FA68, lbl_7100E5FB18,
// lbl_7100E5FBC8, lbl_7100E5FC78, lbl_7100E60248): fn_7100993B50/B70/B90 sit at the same slots in all of them. A slot
// keeps the name the source node (TUnk_E5FD28) gave it first: the root's own bodies are fn_7100ACADF0 (slot 6),
// fn_7100ACAE10 (7), fn_7100ACAE30 (8) and fn_7100ACADC0 (11). Roles are inferred from the bodies.
class TUnk_ACADC0 {
public:
    // Clears the input (fn_7100AC8F80 stores it with the table, before its members are built).
    TUnk_ACADC0() : m_pInput(0) {}
    virtual ~TUnk_ACADC0() {}
    // Slot 2: runs after a node's buffer was used (TUnk_E5FC78's hands its output buffer on in io_state; inferred
    // the SDK's ProcessDone(AkVPLState&)).
    virtual void fn_7100993B50(TUnk_ACD4B0State& io_state) {}
    virtual void fn_7100AAE5A0() = 0;  // releases the buffer it handed out (inferred ReleaseBuffer)
    // Skips frames; AK_DataReady, or AK_NoMoreData at the end (inferred TimeSkip).
    virtual AKRESULT fn_7100ACD4B0(AkUInt32& io_uFrames) = 0;
    virtual void fn_7100AAE5B0(AkUInt32 in_eBehavior) = 0;  // goes virtual (inferred VirtualOn)
    // Comes back from virtual (inferred VirtualOff); AK_Success without an input. Body fn_7100ACADF0.
    virtual AKRESULT fn_7100AAE5C0(AkUInt32 in_eBehavior, bool in_bUseSourceOffset) {
        if (!m_pInput) {
            return AK_Success;
        }
        return m_pInput->fn_7100AAE5C0(in_eBehavior, in_bUseSourceOffset);
    }
    // Seeks (inferred Seek); AK_Fail without an input. Body fn_7100ACAE10.
    virtual AKRESULT fn_7100ACD470() {
        if (!m_pInput) {
            return AK_Fail;
        }
        return m_pInput->fn_7100ACD470();
    }
    // The input's rate, 0 without an input (sources read it from their voice context). Body fn_7100ACAE30.
    virtual AkReal32 fn_7100993B60() {
        if (!m_pInput) {
            return 0.0f;
        }
        return m_pInput->fn_7100993B60();
    }
    virtual void fn_7100993B70(AkUInt32 in_uFrames) {
        if (m_pInput) {
            m_pInput->fn_7100993B70(in_uFrames);
        }
    }
    // The input's channel index function, null without an input.
    virtual TUnk_ChannelIndexFunc fn_7100993B90() {
        if (m_pInput) {
            return m_pInput->fn_7100993B90();
        }
        return nullptr;
    }
    // Sets the input (inferred Connect). Body fn_7100ACADC0, out of line: TUnk_E5F870::fn_7100AC86E0 calls it
    // directly on its pass-through node.
    virtual void fn_7100ACD490(TUnk_ACADC0* in_pInput);

    void fn_7100ACADD0();  // clears the input (inferred Disconnect)

    TUnk_ACADC0* m_pInput;  // +0x8: the node this one pulls from (the name is not the original's)
};

#endif
