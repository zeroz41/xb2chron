#ifndef UNIT_7100A0C9D0_H
#define UNIT_7100A0C9D0_H

#include "unit_7100A02D00.h"
#include "unit_7100A13620.h"
#include "unit_71009F6DB0.h"  // TUnk_9DA4A0::Curve

class TUnk_9FA300;  // unit_71009F7060.h: the voice
class TUnk_A39CA0;  // unit_7100A39CA0.h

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
    virtual void fn_710097F0E0(TUnk_SwitchArg in_arg, TUnk_SwitchRtpcKey* in_pKey, const AkUInt32* in_pOldValue,
                               const AkUInt32* in_pValue);
    // fn_7100A12800: an empty copy assignment, out of line (the array grow fn_71009FDCC0 calls it for each item it
    // moves; inferred from that call, a copy loop's assignment).
    TUnk_E5AA88& operator=(const TUnk_E5AA88& in_rOther);
    // Sets parameter in_id to in_fValue (drops its m_items entries, records it in m_params, passes it to m_pParam's
    // slot 2); 0x230 bytes, not written. The answer is a kind byte (3, 4, 5 seen; role unproven).
    AkUInt8 fn_7100A11A20(AkUInt16 in_id, AkReal32 in_fValue);
    // Copies m_pFx's set entries and subscribes the context for a voice (in_pVoice, its key at +8; or for in_key when
    // null); false makes the callers terminate it (fn_7100A10860, fn_7100A10920; 0x31C bytes, not written).
    bool fn_7100A10A20(TUnk_9FA300* in_pVoice, const TUnk_SwitchRtpcKey& in_key, TUnk_A39CA0* in_pArg);
    // Uses in_pFx's parameters (a pool-6 clone): joins its users' list under its lock, holds a reference, then
    // subscribes for the voice's key (fn_7100A10A20; on failure the context terminates itself, slot 3). Answers the
    // clone (null without in_pFx; unchanged when in_pFx has no parameters). Callers: the voice's effect set-up.
    AK::IAkPluginParam* fn_7100A10860(TUnk_E5A620* in_pFx, TUnk_9FA300* in_pVoice);
    // The same for a key without a voice; subscribes only when in_bSubscribe (fn_7100A10920).
    AK::IAkPluginParam* fn_7100A10920(TUnk_E5A620* in_pFx, const TUnk_SwitchRtpcKey& in_key, TUnk_A39CA0* in_pArg,
                                      bool in_bSubscribe);
    // With parameters: fn_7100A10A20 with no voice and a key of all wildcards (fn_7100A3CCA0 calls it).
    void fn_7100A10D40();
    // Records a change of parameter in_id in m_params (added when missing, 1.0 for kind 3, else 0; kinds 2 and 4 add
    // the difference of the two values) and passes it on (0x350 bytes, not written; grows m_params with
    // fn_7100A12F80, m_items with fn_7100A13180). TUnk_E5ABD0::fn_7100A13520 passes 2, the group, its key masked to
    // 16 bits (the caller masks: the id is 32 bits here) and its values;
    // fn_7100A11440 its own. Roles unproven.
    void fn_7100A116C0(AkUInt32 in_uSource, AkUInt32 in_groupID, AkUInt32 in_id, AkUInt8 in_eKind, AkReal32 in_fOld,
                       AkReal32 in_fNew);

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
// g_bPluginDLLPathOwned and replaces g_initSettings.szPluginDLLPath with its own copy ending in '/') and its term
// (fn_7100A988F0) fn_7100A0D1F0 (gives back both registries' blocks and the owned copy of the path; AK_Success).
// Roles unproven (inferred the SDK's CAkEffectsMgr::Init / Term).
AKRESULT fn_7100A0CA80();
// Registers each plug-in of the list in_pList (codecs with fn_7100A0CDC0, the others with fn_7100A0D140) and runs a
// registered one's callback with AkGlobalCallbackLocation_Register and a stack TUnk_E57D28 context; AK_Success
// (fn_7100A0CA80 passes g_pAKPluginList; inferred the SDK's CAkEffectsMgr::RegisterPluginList).
AKRESULT fn_7100A0CF20(AK::PluginRegistration* in_pList);
AKRESULT fn_7100A0D1F0();
// Whether g_initSettings.szPluginDLLPath is fn_7100A0CA80's pool-0 copy (lbl_71011CAD08; proposed name, not the
// original's).
extern bool g_bPluginDLLPathOwned;

// The PCM codec's file source factory: a TUnk_E5E2A0 from pool 5 (fn_7100A0CA30 hands it to the source constructor
// fn_7100A840E0 as its SourceCodecFactory).
// Makes the parameter object of a registered plug-in key with its parameter factory (out_pParam stays null when it
// has none: AK_Success); 88 for an unknown key, AK_Fail when the factory gives null (inferred the SDK's
// CAkEffectsMgr::AllocParams). TUnk_E5A620's bank read and fn_7100A0F400 call it with g_pool2PluginAlloc.
AKRESULT fn_7100A0D640(AK::IAkPluginMemAlloc* in_pAllocator, AkUInt32 in_pluginKey, AK::IAkPluginParam*& out_pParam);
// Makes the plug-in of a registered key with its factory and g_pool6PluginAlloc, then asks it for its info (its result
// is not looked at): AK_Success, 88 for an unknown key, AK_Fail when the factory gives null (out_pPlugin null).
// Callers: the effect and source contexts' init (fn_7100ABBB40, fn_7100ACD8C0, ...). Inferred the SDK's
// CAkEffectsMgr::Alloc.
AKRESULT fn_7100A0D560(AkUInt32 in_pluginKey, AK::IAkPlugin*& out_pPlugin, AkPluginInfo& out_info);

// Two empty functions at the start of the unit (a bare return each; no caller or table reaches them in the binary).
void fn_7100A0C9D0();
void fn_7100A0C9E0();

class SourceCodec;  // unit_7100A85790.h
SourceCodec* fn_7100A0C9F0();
// Deletes a file codec fn_7100A0D780 made (slot 0, then pool 5); null is ignored, the codec key is not looked at. The
// voice's file decode (fn_71009F3090) passes the key and the codec after its slot-2 decode.
void fn_7100A0D7F0(AkUInt32 in_codecKey, IAkFileCodec* in_pCodec);
// Checks a plug-in's reported info against the type it is registered as: 0 when it fits, 10 for another type, 41 for
// a build version outside 2022.1 .. 2024.1 (0x7E601 .. AK_WWISESDK_VERSION_COMBINED). The key is not looked at. The
// effect and source contexts' init (fn_7100ABBB40, fn_7100ACD8C0, ...) stop on a nonzero answer. The results are
// monitor error codes (0 = no error), not AKRESULTs (inferred); their names are not recovered.
AkUInt32 fn_7100A0D950(AkUInt32 in_pluginKey, AkPluginType in_eType, const AkPluginInfo& in_info);

// The engine's 4 x 3 curve table (0x130 bytes from pool 16, held in lbl_71011CA650): the engine init fn_71009D1520
// builds it (zeroed, each curve unset) and runs fn_7100A0DB30, the term fn_71009D1AC0 runs fn_7100A0DB40 before
// giving it back; fn_71009EF730 reads each enabled flag and curve from bank data, fn_7100A58860 reads them. Named
// after its init; the name is not the original's (lead, inferred: the SDK's obstruction / occlusion curves).
class TUnk_A0DB30 {
public:
    // Clears every enabled flag; AK_Success.
    AKRESULT fn_7100A0DB30();
    // Unsets every curve; AK_Success.
    AKRESULT fn_7100A0DB40();
    // Sets curve [in_uGroup][in_uCurve] from bank data. The first curve of a group, once set, gets scaling 4 when it
    // had none, or loses scaling 2 with 1.0 added to each point's value (then fn_7100984CE0). AK_PartialSuccess (equal
    // points) counts as AK_Success.
    AKRESULT fn_7100A0DD00(AkUInt32 in_uGroup, AkUInt32 in_uCurve, AkUInt32 in_uNumPoints,
                           TUnk_9DA4A0::Point* in_pPoints, AkUInt8 in_eScaling);

    bool m_bEnabled[4][3];  // +0x0: whether the bank gave the curve (role name, not the original's)
    TUnk_9DA4A0::Curve m_curves[4][3];  // +0x10
};

#endif
