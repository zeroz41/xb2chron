#ifndef AKAUDIOLIB_COMMON_TUNK_A37780VECTOR_H
#define AKAUDIOLIB_COMMON_TUNK_A37780VECTOR_H

// In a header of its own (it was in unit_7100A35800.h) so unit_7100A70AE0.h can use it without the node headers.
#include "AK/SoundEngine/Common/IAkPlugin.h"  // AKRESULT
#include "AK/SoundEngine/unit_7100195770.h"  // AkPlacementNew
#include "unit_710096A780.h"                 // fn_710096C380 / fn_710096C3A0 / fn_710096C3B0

// Growable array with 16-byte aligned blocks from pool 0 (AkNodeArray's members over fn_710096C380 / fn_710096C3A0;
// inferred the SDK's AkArray with its aligned SIMD allocator). Named after its instance fn_7100A37780; the name is not
// the original's.
template <typename T>
struct TUnk_A37780Vector {
    T* m_items;
    AkUInt32 m_length;
    AkUInt32 m_reserved;

    TUnk_A37780Vector() : m_items(0), m_length(0), m_reserved(0) {}

    bool GrowArray(AkUInt32 in_uGrowBy) {
        AkUInt32 uNewReserve = m_reserved + in_uGrowBy;
        size_t cbNewSize = sizeof(T) * uNewReserve;
        T* pNewItems;
        if (m_items) {
            pNewItems = static_cast<T*>(fn_710096C3A0(0, m_items, cbNewSize, 16));
            if (!pNewItems) {
                return false;
            }
        } else {
            AkUInt32 cItems = m_length;
            pNewItems = static_cast<T*>(fn_710096C380(0, cbNewSize, 16));
            if (!pNewItems) {
                return false;
            }
            if (m_items && m_items != pNewItems) {
                for (AkUInt32 i = 0; i < cItems; ++i) {
                    AkPlacementNew(pNewItems + i) T;
                    pNewItems[i] = m_items[i];
                }
                fn_710096C3B0(0, m_items);
            }
        }
        m_items = pNewItems;
        m_reserved = uNewReserve;
        return true;
    }
    // By half the reserve, at least one item.
    bool GrowArray() { return GrowArray(m_reserved == 0 ? 1 : m_reserved + (m_reserved >> 1)); }
    AKRESULT Reserve(AkUInt32 in_uReserve) {
        if (in_uReserve > m_reserved && !GrowArray(in_uReserve - m_reserved)) {
            return AK_InsufficientMemory;
        }
        return AK_Success;
    }
    // A default-built item at the end, null when the array cannot grow.
    T* AddLast() {
        AkUInt32 cItems = m_length;
        if (cItems >= m_reserved && !GrowArray()) {
            return 0;
        }
        if (cItems < m_reserved) {
            T* pEnd = m_items + m_length++;
            AkPlacementNew(pEnd) T;
            return pEnd;
        }
        return 0;
    }
    void removeAll() {
        for (T *it = m_items, *end = m_items + m_length; it != end; ++it) {
            it->~T();
        }
        m_length = 0;
    }
    void term() {
        if (m_items) {
            removeAll();
            fn_710096C3B0(0, m_items);
            m_items = 0;
            m_reserved = 0;
        }
    }
    // Terms it and takes in_rSource's block, leaving in_rSource empty (the SDK's AkArray::Transfer role;
    // TUnk_A82990ListEntry's assignment, unit_7100A70AE0).
    void Transfer(TUnk_A37780Vector& in_rSource) {
        term();
        m_items = in_rSource.m_items;
        m_length = in_rSource.m_length;
        m_reserved = in_rSource.m_reserved;
        in_rSource.m_items = 0;
        in_rSource.m_length = 0;
        in_rSource.m_reserved = 0;
    }
    // Sets the length to in_uiSize, growing the reserve to exactly that and building the new items (the SDK's
    // AkArray::Resize role; fn_7100A76820).
    bool Resize(AkUInt32 in_uiSize) {
        AkUInt32 cItems = m_length;
        if (in_uiSize < cItems) {
            for (AkUInt32 i = in_uiSize; i < cItems; ++i) {
                m_items[i].~T();
            }
            m_length = in_uiSize;
            return true;
        }
        if (in_uiSize > m_reserved) {
            if (!GrowArray(in_uiSize - m_reserved)) {
                return false;
            }
        }
        for (AkUInt32 i = cItems; i < in_uiSize; ++i) {
            AkPlacementNew(m_items + i) T;
        }
        m_length = in_uiSize;
        return true;
    }
};

#endif
