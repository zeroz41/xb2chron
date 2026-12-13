#ifndef TUNK_E60558_H
#define TUNK_E60558_H

#include "source/SpatialAudio/Common/AkGeometrySet.h"
#include "AK/SoundEngine/unit_7100B28E90.h"

// Wwise (Audiokinetic) spatial-audio code after AkGeometrySet.cpp's unit (0x7100AF71C0..0x7100B0E1C0), with no
// symbols, RTTI or donor: the unit is named after its first table it owns (0x7100E60558). Type names are roles (the
// names are not the original's) and the functions stay fn_<addr>. Inferred (SDK, unproven): the code walks rooms and
// portals (SpatialNodeOwner / SpatialNodeShape) for paths and image sources.

// An item of a SpatialOwnerEntry's array (not read yet; role name, not the original's).
struct SpatialOwnerEntryItem;

// A pool-11 object a SpatialNodeOwner's m_entries lists (role name, not the original's): fn_7100B00140 releases its
// array (pool 9) and its task slot before giving it back.
struct SpatialOwnerEntry {
    unsigned char pad_0[0x40];
    SpatialPodArray<SpatialOwnerEntryItem, 9> m_items;  // +0x40 (the name is not the original's)
    SpatialTaskSlot m_task;                             // +0x50 (the name is not the original's)
};

// A path record of 0x138 bytes (role name, not the original's; inferred: the SDK's diffraction path info). Its
// default state (fn_7100AFE870's AddLast) is all zero with m_fValue134 100.0f; fields not read yet.
struct SpatialPathA {
    unsigned char pad_0[0x138];
};

// A path record of 0x268 bytes that starts like SpatialPathA (role name, not the original's; inferred: the SDK's
// reflection/image-source path info). At +0x218 a small array: up to eight items kept inline, more from pool 11.
struct SpatialPathB {
    // fn_7100AFF050 (0x19C bytes, not written yet): copies in_other over it (the assignment role).
    void fn_7100AFF050(const SpatialPathB& in_other);
    // Gives the array block back (unless it is the inline one) and empties the array.
    ~SpatialPathB() {
        if (m_items) {
            m_length = 0;
            if (m_items != m_localItems) {
                fn_710096C3B0(11, m_items);
            }
            m_items = 0;
            m_capacity = 0;
        }
    }

    unsigned char pad_0[0x218];
    unsigned long long m_localItems[8];  // +0x218 (item type unproven; the name is not the original's)
    unsigned long long* m_items;         // +0x258
    unsigned int m_length;               // +0x260
    unsigned int m_capacity;             // +0x264
};

// table 0x7100E604D8 (no RTTI, no destructor slots; set up by fn_7100B02120): a list of SpatialPathA behind six
// virtual functions (roles read from their code; the names stay fn_<addr>).
class TUnk_E604D8 {
public:
    virtual SpatialPathA* fn_7100AFE870();  // appends a default path (AddLast role)
    virtual unsigned int fn_7100AFE940();   // the path count
    virtual void fn_7100AFE950();           // forgets every path (the block stays)
    virtual SpatialPathA* fn_7100AFB4A0();  // inserts a default path first (0x2E0 bytes, not written yet)
    virtual SpatialPathA* fn_7100AFB780();  // the paths
    virtual void fn_7100AFB790();           // removes the first path (moves the others down)

private:
    unsigned char pad_8[0x28];
    SpatialPodArray<SpatialPathA> m_paths;  // +0x30 (pool not read: it grows out of line; the name is not the original's)
};

// table 0x7100E60518 (no RTTI, no destructor slots; set up by fn_7100B14800): the same list of SpatialPathB.
class TUnk_E60518 {
public:
    virtual SpatialPathB* fn_7100AFE960();  // appends a default path (AddLast role)
    virtual unsigned int fn_7100AFEA70();   // the path count
    virtual void fn_7100AFEA80();           // destroys every path (the block stays)
    virtual SpatialPathB* fn_7100AFACE0();  // inserts a default path first (0x22C bytes, not written yet)
    virtual SpatialPathB* fn_7100AFAF10();  // the paths
    virtual void fn_7100AFAF20();           // removes the first path (assigns the others down, destroys the last)

private:
    unsigned char pad_8[0x28];
    SpatialPodArray<SpatialPathB> m_paths;  // +0x30 (pool not read: it grows out of line; the name is not the original's)
};

#endif
