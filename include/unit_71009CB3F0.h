#ifndef UNIT_71009CB3F0_H
#define UNIT_71009CB3F0_H

#include "unit_71009CAE20.h"

class TUnk_9CD990;
class TUnk_9CD6A0;

// An entry of TUnk_E57CC8::m_entries (0x30 bytes): the context it was made for (node, game object, the source's
// m_uC) and the notes it holds. The names are not the original's.
struct TUnk_E57CC8Entry {
    TUnk_A4BE10* m_pNode;       // +0x0: TUnk_E57C70::m_pNode
    TUnk_A70410* m_pGameObj;    // +0x8: TUnk_E57C70::m_pGameObj
    AkUInt32 m_uKey;            // +0x10: TUnk_E57C70::m_source.m_uC
    AkUInt8 pad_14[0x4];
    TUnk_9CD990* m_pLastNote;   // +0x18 (role unproven)
    TUnk_9CD990* m_pFirstNote;  // +0x20: the entry stays while it holds notes
    AkUInt8 pad_28[0x8];
};

// table 0x7100E57CC8: the MIDI manager base (inferred the SDK's CAkMidiBaseMgr; constructor fn_71009CB3F0, destructor
// fn_71009CB420, neither virtual: the table has no destructor slots); 0x30 bytes. It keeps the MIDI contexts
// (TUnk_E57C70) in a list through their m_pNextCtx, an entry per context key, and the notes it plays (TUnk_9CD990) in a
// list. Slot 1 is pure (named after TUnk_E57CE8's overrider; its arguments are unproven).
class TUnk_E57CC8 {
public:
    TUnk_E57CC8();
    ~TUnk_E57CC8();
    // Slot 0: drops the note that holds in_pVoices (clears its link, unlinks and releases the note).
    virtual void fn_71009CC720(TUnk_9CD6A0* in_pVoices);
    virtual void fn_71009CCF80(const AkUInt64* in_pArg, TUnk_E57C70* in_pCtx) = 0;

    void fn_71009CB540(TUnk_E57C70* in_pCtx);  // adds the context first in the list
    void fn_71009CB560(TUnk_E57C70* in_pCtx);  // unlinks the context
    // Called when a MIDI clip context pauses / resumes (TUnk_E57AD0's E54098 slots 3 and 4); not written.
    void fn_71009CC8C0(TUnk_E57C70* in_pCtx);
    void fn_71009CBE00(TUnk_E57C70* in_pCtx);  // TUnk_E57C70::fn_71009CB300 calls it; not written
    void fn_71009CC9E0(TUnk_E57C70* in_pCtx);
    // Called when a MIDI clip context mutes (TUnk_E57AD0::fn_71009CA100): for the context's entry, posts a 0x80
    // event for each of its due notes (role inferred: note-offs); not written.
    void fn_71009CC3C0(TUnk_E57C70* in_pCtx);

    TUnk_E57C70* m_pFirstCtx;                // +0x8 (the name is not the original's)
    AkNodeArray<TUnk_E57CC8Entry> m_entries;  // +0x10 (the name is not the original's)
    TUnk_9CD990* m_pLastNote;                // +0x20 (the name is not the original's)
    TUnk_9CD990* m_pFirstNote;               // +0x28: linked through TUnk_9CD990::m_pNext (the name is not the original's)
};

#endif
