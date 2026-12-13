#ifndef UNIT_7100A0C9D0_H
#define UNIT_7100A0C9D0_H

#include "unit_7100A02D00.h"
#include "unit_7100A13620.h"

// Wwise (Audiokinetic) 2024.1 plug-in contexts, no symbols or RTTI: known by their tables only, the names are not the
// original's.

// The primary interface of the plug-in contexts: TUnk_E5AA88 and the five tables derived from it (E5AAE0, E5AB38
// here, E5F808 / E5F930 / E601F0 in unit_7100ABA820 and unit_7100ACD620) share its four first slots. It has no table
// of its own (its constructor and destructor are inline and empty), but it must exist: TUnk_E5ACA8 sits at +8 behind
// a primary base. Named after its first own slot's body; the name is not the original's.
class TUnk_A126A0 {
public:
    virtual ~TUnk_A126A0() {}
    // slot 2: the plug-in id of the parameters the context uses (fn_7100A126A0)
    virtual AkUInt32 fn_7100A126A0() = 0;
    // slot 3: lets go of everything the context holds (fn_7100A126C0; the derived contexts first terminate their
    // plug-in, fn_7100A12810 / fn_7100A12930)
    virtual void fn_7100A126C0() = 0;
};

// One value of the context's parameter ramps (0x10 bytes; fn_7100A11A20 appends {0, value, id, 0}; grown by
// fn_7100A13180). Role names, not the original's.
struct TUnk_E5AA88Item {
    AkUInt32 m_uBase;   // +0x0: 0 (role unproven)
    AkReal32 m_fValue;  // +0x4 (role unproven)
    AkUInt16 m_id;      // +0x8: the parameter id (fn_7100A11A20 takes the entries with its id out)
    AkUInt32 m_uExtra;  // +0xC: 0 (role unproven)
};

// One watched group of a context (0x18 bytes; fn_7100A6B380 builds them from its parameters' list: group id 0, kind 8,
// then copies). fn_7100A10A20 registers each m_arg with the switch watcher at +8. Role names, not the original's.
struct TUnk_E5AA88Watch {
    TUnk_SwitchArg m_arg;      // +0x0
    AkUInt32 m_uState;         // +0x8: 0 when built (role unproven)
    TUnk_A6AAE0Item* m_pItem;  // +0x10: the parameters' list entry it follows (role unproven)
};

// A plug-in context (vtable lbl_7100E5AA88, 0x98 bytes; constructor inline: fn_71009FA140 and the array grow
// fn_71009FDCC0 build it). It clones the parameters of a TUnk_E5A620 (lead, inferred: the SDK's CAkFxBase) and joins
// that object's users' list (fn_7100A10860), watches the groups its parameters follow through the TUnk_E5ACA8 at +8.
// Named after its table; the name is not the original's.
class TUnk_E5AA88 : public TUnk_A126A0, public TUnk_E5ACA8 {
public:
    TUnk_E5AA88() : m_pParam(0), m_pFx(0), m_pNextUser(0) {}
    // fn_7100A12A50, D0 fn_7100A12AC0: inline (each D0 holds its whole body), emitted with the table
    virtual ~TUnk_E5AA88() {
        fn_7100A126C0();
        m_watches.term();
    }
    // the key function: the table comes out with it in unit_7100A0C9D0
    virtual AkUInt32 fn_7100A126A0();
    virtual void fn_7100A126C0();
    // slot 4 and TUnk_E5ACA8's slot 1: fn_7100A11440 (thunk fn_7100A116A0); not written.
    virtual void fn_7100990710(TUnk_SwitchRtpcKey* in_pKey, AkUInt32 in_uB, AkUInt32 in_uC,
                               const AkUInt32* in_pValue);
    // fn_7100A12800: an empty copy assignment, out of line (the array grow fn_71009FDCC0 calls it for each item it
    // moves; inferred from that call, a copy loop's assignment).
    TUnk_E5AA88& operator=(const TUnk_E5AA88& in_rOther);
    // Sets parameter in_id to in_fValue (drops its m_items entries, records it in m_params, passes it to m_pParam's
    // slot 2); 0x230 bytes, not written. The answer is a kind byte (3, 4, 5 seen; role unproven).
    AkUInt8 fn_7100A11A20(AkUInt16 in_id, AkReal32 in_fValue);

    AK::IAkPluginParam* m_pParam;           // +0x50: its clone of the parameters (pool 6 allocator)
    TUnk_E5A620* m_pFx;                     // +0x58: whose parameters (reference held, in its users' list)
    AkNodeArray<TUnk_E5A620Entry> m_params;  // +0x60: the set entries of m_pFx (fn_7100A10A20 copies them)
    AkNodeArray<TUnk_E5AA88Item> m_items;    // +0x70 (role unproven)
    TUnk_E5AA88* m_pNextUser;               // +0x80: next in m_pFx's users' list
    AkNodeArray<TUnk_E5AA88Watch> m_watches;  // +0x88
};

// A context that owns its plug-in (vtable lbl_7100E5AAE0, 0xA0 bytes). Named after its table; the name is not the
// original's.
class TUnk_E5AAE0 : public TUnk_E5AA88 {
public:
    // fn_7100A12B30, D0 fn_7100A12BE0 (inline, emitted with the table)
    virtual ~TUnk_E5AAE0() { fn_7100A126C0(); }
    virtual void fn_7100A126C0();  // fn_7100A12810 (the key function): terminates m_pPlugin, then the base's
    // Takes over in_pOther's plug-in, parameters and users' list place (fn_7100A12860; in_pOther is terminated).
    void fn_7100A12860(TUnk_E5AAE0* in_pOther);

    AK::IAkPlugin* m_pPlugin;  // +0x98 (pool 6 allocator)
};

// The other context that owns its plug-in (vtable lbl_7100E5AB38, 0xA8 bytes). Named after its table; the name is not
// the original's.
class TUnk_E5AB38 : public TUnk_E5AA88 {
public:
    // fn_7100A12C90, D0 fn_7100A12D40 (inline, emitted with the table)
    virtual ~TUnk_E5AB38() { fn_7100A126C0(); }
    virtual void fn_7100A126C0();  // fn_7100A12930 (the key function): terminates m_pPlugin, then the base's
    // Takes over in_pOther's plug-in, parameters and users' list place (fn_7100A12980; in_pOther is terminated).
    void fn_7100A12980(TUnk_E5AB38* in_pOther);

    AK::IAkPlugin* m_pPlugin;  // +0x98 (pool 6 allocator)
    AkUInt8 pad_A0[0x8];
};

// The lower engine's init (fn_7100A98850) calls fn_7100A0CA80 (AK_Success or the init stops; it clears
// lbl_71011CAD08 and reads g_initSettings) and its term (fn_7100A988F0) fn_7100A0D1F0 (frees g_registeredPlugins'
// block, pool 0). Not written; roles unproven.
AKRESULT fn_7100A0CA80();
void fn_7100A0D1F0();

#endif
