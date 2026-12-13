#ifndef UNIT_7100B49580_H
#define UNIT_7100B49580_H

#include "AK/SoundEngine/Common/IAkPlugin.h"

// Wwise (Audiokinetic) spatial-audio code after unit_7100B28E90, with no symbols, RTTI or donor. Known only through
// what unit_7100B28E90's tasks call; type names are roles (the names are not the original's) and the functions stay
// fn_<addr>.

struct SpatialQueueItemData;  // what an item holds at +0x8 (released by fn_7100B49970)
class SpatialQueueSource;     // the counted object an item holds at +0x10 (count at +0x60, pool 4)
struct SpatialContextData;    // what the processor keeps at +0x0 (the task context's m_pData)
struct SpatialTaskContext;    // unit_7100B28E90: what the tasks' slot 2 is handed

// A 0x20-byte item of the spatial queues (role name, not the original's): fn_7100B41140 keeps the items in a heap
// ordered by m_fKey, the smallest first. Its constructor is inline (fn_7100B41140 clears +0x8 and +0x10 for its
// temporary); the assignment and the destructor are not.
class SpatialQueueItem {
public:
    SpatialQueueItem() : m_pData(0), m_pSource(0) {}
    ~SpatialQueueItem();                                             // fn_7100B498D0
    SpatialQueueItem& operator=(const SpatialQueueItem& in_rOther);  // fn_7100B49AE0

    double m_fKey;                  // the heap's order (role unproven; not the original's name)
    SpatialQueueItemData* m_pData;  // (the name is not the original's)
    SpatialQueueSource* m_pSource;  // (the name is not the original's)
    AkUInt8 pad_18[0x8];
};

// A queue of items (0x30 bytes; role name, not the original's): an array (items, length, reserved) whose first
// m_uHeapSize items fn_7100B41140 orders as a heap; fn_7100B3D700 empties it every in_uFrames calls.
struct SpatialItemQueue {
    SpatialQueueItem* m_pItems;
    AkUInt32 m_uLength;
    AkUInt32 m_uReserved;
    AkUInt32 m_uHeapSize;  // (role unproven; not the original's name)
    AkUInt8 pad_14[0xC];
    AkUInt32 m_uTaken;     // +0x20: the length of a second array at +0x18 (pool 9, freed by fn_7100B3D1E0), cleared by
                           // fn_7100B3D700 (role unproven; not the original's name)
    AkUInt8 pad_24[0x4];
    AkUInt32 m_uFrames;    // counted up by fn_7100B3D700 (role unproven; not the original's name)
    AkUInt8 pad_2C[0x4];

    // The SDK's AkArray::RemoveAll form (inferred): destroys the items, keeps the block.
    void RemoveAll() {
        for (SpatialQueueItem *pItem = m_pItems, *pEnd = m_pItems + m_uLength; pItem != pEnd; ++pItem)
            pItem->~SpatialQueueItem();
        m_uLength = 0;
    }
};

// The object fn_7100B41140 builds on its stack to work through a queue (0x38 bytes; role name, not the original's).
class SpatialItemProcessor {
public:
    // fn_7100B4A220: m_pData = in_pData, +0x8 = min(in_uFirst, 4), +0xC = min(in_uSecond, 8), +0x10 = the settings'
    // +0x14 (at most 31), +0x14 = 100000, +0x18 = in_fFirst, +0x1C = in_uValue, +0x28 / +0x2C = in_fSecond /
    // in_fThird, +0x20 / +0x24 / +0x30 cleared.
    SpatialItemProcessor(AkUInt32 in_uValue, AkUInt32 in_uFirst, AkUInt32 in_uSecond, SpatialContextData* in_pData,
                         AkReal32 in_fFirst, AkReal32 in_fSecond, AkReal32 in_fThird);
    ~SpatialItemProcessor();                    // fn_7100B4A280 (does nothing)
    void fn_7100B509F0(AkUInt32 in_uValue);     // +0x20 = in_uValue
    void fn_7100B50A10(AkUInt32 in_uValue);     // +0x14 = in_uValue
    // Works through a queue: the items, the task context and how many items it may take.
    void fn_7100B4F640(SpatialItemQueue* io_pQueue, SpatialTaskContext* in_pCtx, AkUInt32 in_uLimit);

    SpatialContextData* m_pData;  // (the name is not the original's)
    AkUInt8 pad_8[0x30];
};

#endif
