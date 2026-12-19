#ifndef TUNK_E59930_H
#define TUNK_E59930_H

#include "AK/SoundEngine/Common/IAkPlugin.h"
#include "unit_710096A780.h"  // AkNew
#include "unit_7100A70AE0.h"  // SpatialListedComponent
#include "unit_7100B49580.h"  // SpatialHybridArray
#include "unit_71009F6DB0.h"  // TUnk_A65590 (m_listC)

// Wwise (Audiokinetic) classes of unit_7100A03900 whose destructor sits in unit_71009F7060 (no symbols or RTTI). Kept
// out of unit_7100A03900.h: that header cannot include unit_7100A70AE0.h (include cycle A70AE0 -> ACC4D0 -> A02D00 ->
// A03900).

// The 0x20-byte records fn_7100A047E0 appends (role unknown; only its growth by 0x20 is known). The name is not the
// original's.
struct TUnk_A047E0Record;
// The growable array fn_7100A047E0 appends to: items, length, reserved (the SDK's AkArray layout). The name is not the
// original's.
struct TUnk_A047E0List {
    TUnk_A047E0Record* m_items;
    AkUInt32 m_length;
    AkUInt32 m_reserved;
};

// Two hybrid arrays from pool 4 (0x20 and 0x10 bytes of items inside; 0x50 bytes, no table), held twice by
// TUnk_E59930. The destructor (fn_7100A04610, unit_7100A03900, not written) ends both, the first one first. The item
// types are not recovered (the AkUInt64 items only give the buffer sizes); named after its destructor, the name is not
// the original's.
class TUnk_A04610 {
public:
    // Inline: the arrays start empty (fn_71009FCD60 / fn_7100A05380 build a TUnk_E59930 inline). SpatialHybridArray
    // has no constructor of its own (TUnk_E60558's constructor empties its array the same way).
    TUnk_A04610() {
        m_listA.m_items = 0;
        m_listA.m_length = 0;
        m_listA.m_reserved = 0;
        m_listB.m_items = 0;
        m_listB.m_length = 0;
        m_listB.m_reserved = 0;
    }
    ~TUnk_A04610();  // fn_7100A04610

    // Appends to io_list the 0x20-byte records for the entries of m_listB above the volume threshold, scaled by
    // in_fVolume, with in_other's items (unit_7100A03900, not written; roles inferred from the decompiled body).
    void fn_7100A047E0(TUnk_A047E0List& io_list, const SpatialHybridArray<AkUInt64, 2, 4>& in_other,
                       AkReal32 in_fVolume, AkReal32 in_fA, AkReal32 in_fB);

    // Drops the entries of m_listA whose id in_ids lacks (and their ids from m_listB), then adds each id of in_ids
    // (fn_7100A06A00, m_listB's sorted set); false when an entry could not be made (unit_7100A03900, not written; roles
    // read from the decompiled body). Callers: TUnk_E59930::fn_7100A05DC0.
    bool fn_7100A04DE0(const SpatialHybridArray<AkUInt64, 2, 4>& in_ids);

    SpatialHybridArray<AkUInt64, 4, 4> m_listA;  // +0x0 (role unproven)
    SpatialHybridArray<AkUInt64, 2, 4> m_listB;  // +0x30 (role unproven)
};

// table 0x7100E59930 (D2 fn_71009FD6C0, D0 fn_71009FD760, in unit_71009F7060; 0xF0 bytes from pool 4): a listed
// component (list lbl_71011CA228, whose guarded initializer AkMeterManager.cpp's unit kept). The destructor is inline:
// the original D0 inlines the whole D2, and the table comes out where one is built inline (fn_71009FCD60 here,
// fn_7100A05380 in unit_7100A03900). One is kept at lbl_71011CACD0 (unit_7100A02D00's .bss). Its base's table is
// lbl_7100E59958 (D2 fn_71009FD800, D0 fn_71009FD870, emitted with this destructor). Named after its table; the name
// is not the original's.
class TUnk_E59930 : public SpatialListedComponent<TUnk_E59930> {
public:
    // Both flags take in_bShared: GetShared's one stores 1, 1; a game object's (TUnk_A70410::CreateComponent, inline
    // in the registry's fn_7100A681A0 / fn_7100A68AE0) stores 0, 0 (one halfword store each). Role name.
    TUnk_E59930(bool in_bShared = false) {
        m_bActive = in_bShared;
        m_bCurrent = in_bShared;
    }
    virtual ~TUnk_E59930() { fn_7100A05280(); }
    // Ends the five arrays, then sets m_bCurrent to whether it is the one kept at lbl_71011CACD0 (fn_7100A05280,
    // unit_7100A03900, not written).
    void fn_7100A05280();

    // The one kept at lbl_71011CACD0, made on first use (inline: fn_71009FCD60, fn_71009FC680, fn_7100A05380 build it
    // from pool 4). Role name, not the original's.
    static TUnk_E59930* GetShared() {
        if (!s_pShared) {
            s_pShared = AkNew(4, TUnk_E59930(true));
        }
        return s_pShared;
    }
    // This one where its flag is set, else the shared one's own (role names, not the original's). Recursive: the
    // original loops back to the flag test after making the shared one (tail recursion).
    TUnk_E59930* ForCurrent() { return m_bCurrent ? this : GetShared()->ForCurrent(); }
    TUnk_E59930* ForActive() { return m_bActive ? this : GetShared()->ForActive(); }

    // Rebuilds the lists from the shared one's and m_listC (fn_7100A06500 twice, fn_7100A066C0), and the other listed
    // components' when this is the shared one (unit_7100A03900, not written; roles read from the decompiled body).
    void fn_7100A054E0();
    // Marks it active, takes in_ids into m_listsA (fn_7100A04DE0) and rebuilds (fn_7100A054E0) when that failed or it
    // was not active (callers fn_7100A681A0, fn_7100A685E0; role names, not the original's).
    void fn_7100A05DC0(const SpatialHybridArray<AkUInt64, 2, 4>& in_ids);
    // Add / remove in_ids (the registry's listener operations 1 and 2; fn_7100A05E20, fn_7100A06000 in
    // unit_7100A03900, not written; callers fn_7100A681A0, fn_7100A685E0; role unproven).
    void fn_7100A05E20(const SpatialHybridArray<AkUInt64, 2, 4>& in_ids);
    void fn_7100A06000(const SpatialHybridArray<AkUInt64, 2, 4>& in_ids);
    // Marks it inactive, empties m_listsA's two lists and rebuilds (fn_7100A054E0; caller fn_7100A687C0).
    void fn_7100A06150();

    // fn_71009FC680's step: m_listsB of ForCurrent() appends its records over m_listsA.m_listB of ForActive().
    void fn_71009FCD60(TUnk_A047E0List& io_list, AkReal32 in_fVolume, AkReal32 in_fA, AkReal32 in_fB);

    TUnk_A04610 m_listsA;                        // +0x20 (role unproven)
    TUnk_A04610 m_listsB;                        // +0x70 (role unproven)
    TUnk_A65590 m_listC;  // +0xC0: the listener ids (TUnk_A70410::fn_7100A65590 hands it out); no destructor
    bool m_bActive;                              // +0xE0: 1 from the constructor (role unproven)
    bool m_bCurrent;                             // +0xE1: 1 from the constructor; fn_7100A05280 (role unproven)

    // lbl_71011CACD0 (unit_7100A02D00's .bss; proposed name).
    static TUnk_E59930* s_pShared;

private:
    AkUInt8 pad_E2[0xE];  // up to the 0xF0 bytes the D0 frees (nothing reads it here)
};

#endif
