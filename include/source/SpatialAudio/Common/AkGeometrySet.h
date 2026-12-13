#ifndef SOURCE_SPATIALAUDIO_COMMON_AKGEOMETRYSET_H
#define SOURCE_SPATIALAUDIO_COMMON_AKGEOMETRYSET_H

#include "unit_710096A780.h"
#include "AK/Tools/NX/AkPlatformFuncs.h"
#include "AK/SoundEngine/unit_7100195770.h"  // AkPlacementNew

#define AkForceInline inline __attribute__((always_inline))

// Wwise (Audiokinetic) spatial-audio code with no symbols, RTTI or donor (neither Switch 1 nor the 2.0.0 dump
// holds it); the unit is named after the "D:/wwise/SDK/source/SpatialAudio/Common/AkGeometrySet.cpp" string it
// holds (used only by fn_7100B1FD00, fn_7100B233C0, fn_7100B27F80), and it spans several of the library's files.
// The classes below are known by their tables only (TUnk_<table>). Every destructor pair in the unit's tables has
// the deleting destructor with the body inlined, so the destructors are inline here: they are emitted with the
// tables wherever a constructor is (fn_7100B15DF0 for TUnk_E605B8 / TUnk_E605D8 so far). type names that are not TUnk_ are roles (the
// names are not the original's) and the functions stay fn_<addr>.

// A growable array of plain items: m_items from a pool (pool 0 unless TPool says otherwise; fn_710096C3B0 frees it),
// m_length in use of m_capacity. term() empties it and gives the block back. (role name, not the original's)
template <typename T, int TPool = 0>
struct SpatialPodArray {
    T* m_items;
    unsigned int m_length;
    unsigned int m_capacity;

    // Grows the reserve by half (at least one item): reallocates a block it has, else allocates one and moves the
    // items over (the SDK's AkArray::GrowArray role with the proportional policy).
    bool GrowArray() {
        unsigned int uNewReserve = m_capacity + (m_capacity == 0 ? 1 : m_capacity + (m_capacity >> 1));
        T* pNewItems;
        unsigned long cItems = m_length;
        if (m_items) {
            pNewItems = static_cast<T*>(fn_710096C390(TPool, m_items, sizeof(T) * uNewReserve));
            if (!pNewItems) {
                return false;
            }
        } else {
            pNewItems = static_cast<T*>(fn_710096C370(TPool, sizeof(T) * uNewReserve));
            if (!pNewItems) {
                return false;
            }
            if (m_items && m_items != pNewItems) {
                for (unsigned long i = 0; i < cItems; ++i) {
                    AkPlacementNew(pNewItems + i) T;
                    pNewItems[i] = m_items[i];
                }
                fn_710096C3B0(TPool, m_items);
            }
        }
        m_items = pNewItems;
        m_capacity = uNewReserve;
        return true;
    }
    // Appends a default item (the SDK's AkArray::AddLast role): null when the array cannot grow.
    AkForceInline T* AddLast() {
        unsigned long cItems = m_length;
        if (cItems >= m_capacity && !GrowArray()) {
            return 0;
        }
        if (cItems < m_capacity) {
            T* pEnd = m_items + m_length++;
            AkPlacementNew(pEnd) T;
            return pEnd;
        }
        return 0;
    }
    AkForceInline T* AddLast(const T& in_rItem) {
        T* pItem = AddLast();
        if (pItem) {
            *pItem = in_rItem;
        }
        return pItem;
    }

    void term() {
        if (m_items) {
            m_length = 0;
            fn_710096C3B0(TPool, m_items);
            m_items = 0;
            m_capacity = 0;
        }
    }
};

// The items of the TUnk_E60558 / TUnk_E60578 arrays (not read yet; role name, not the original's).
struct SpatialQueryItem;

// table 0x7100E60558 (no RTTI; slots fn_7100B0B050, fn_7100B0B0A0). Built by fn_7100B0AD40 and fn_7100B16BE0;
// 0x1A0 bytes (the deleting destructor's sized delete). An array of 0x190 bytes of unknown use, then m_array.
class TUnk_E60558 {
public:
    virtual ~TUnk_E60558() { m_array.term(); }

private:
    unsigned char pad_8[0x188];
    SpatialPodArray<SpatialQueryItem> m_array;  // the name is not the original's
};

// table 0x7100E60578 (no RTTI; slots fn_7100B0C930, fn_7100B0C980). Built by fn_7100B0C660; 0x1A0 bytes, the
// same shape as TUnk_E60558.
class TUnk_E60578 {
public:
    virtual ~TUnk_E60578() { m_array.term(); }

private:
    unsigned char pad_8[0x188];
    SpatialPodArray<SpatialQueryItem> m_array;  // the name is not the original's
};

// Node types of the tree-shaped classes below, known only through the functions that free them.
struct TUnk_E60598_Node;
struct TUnk_E605B8_Node;
struct TUnk_E605D8_Node;
struct TUnk_E605F8_Node;
struct TUnk_E60618_Node;

// table 0x7100E60598 (no RTTI; slots fn_7100B10650, fn_7100B114F0). Built by fn_7100B10360; 0x20 bytes. Its
// destructor hands m_root to fn_7100B11540, which walks the node's children (pointers at +0x300, counts at
// +0x380/+0x384) and frees each node.
class TUnk_E60598 {
public:
    virtual ~TUnk_E60598() {
        if (m_root) {
            fn_7100B11540(m_root);
            m_root = 0;
        }
    }
    void fn_7100B11540(TUnk_E60598_Node* node);  // frees node and its subtree

private:
    TUnk_E60598_Node* m_root;  // the name is not the original's
    unsigned char pad_10[0x10];
};

// A SpatialPodArray of pointers kept sorted by the pointer value (role name, not the original's; inferred: the SDK's
// AkSortedKeyArray keyed by the item itself). The search halves an index range; Unset moves the following items down.
template <typename T, int TPool = 0>
struct SpatialSortedPtrArray : public SpatialPodArray<T*, TPool> {
    T*& Last() { return *(this->m_items + this->m_length - 1); }
    T** BinarySearch(T* in_key, bool& out_bFound) const {
        int iBase = 0;
        unsigned int uNumToSearch = this->m_length;
        while (uNumToSearch > 0) {
            int iPivot = iBase + (uNumToSearch >> 1);
            T* pivotKey = this->m_items[iPivot];
            if (pivotKey == in_key) {
                out_bFound = true;
                return this->m_items + iPivot;
            }
            if (pivotKey < in_key) {
                iBase = iPivot + 1;
                uNumToSearch--;
            }
            uNumToSearch >>= 1;
        }
        out_bFound = false;
        return 0;
    }
    void Erase(T** in_pItem) {
        T** pItemLast = this->m_items + (this->m_length - 1);
        if (in_pItem < pItemLast) {
            AKPLATFORM::AkMemMove(in_pItem, in_pItem + 1, (AkUInt32)(pItemLast - in_pItem) * sizeof(T*));
        }
        --this->m_length;
    }
    // Finds in_key, else inserts it in order (out_bExists says which); null when the array cannot grow (the SDK's
    // AkSortedKeyArray::Set role; out of line at fn_7100B11960 for SpatialGraphNode's children, not written yet).
    T** Set(T* in_key, bool& out_bExists);
    bool Unset(T* in_key) {
        bool bFound;
        T** pItem = BinarySearch(in_key, bFound);
        if (bFound) {
            Erase(pItem);
        }
        return bFound;
    }
};

class SpatialNodeOwner;

// Something that joins owners (role name, not the original's): m_owners (+0x58, length +0x60) lists them; an owner
// keeps the ones it is in at its own +0x58.
struct SpatialNodeShape {
    // unit_7100ADFE40: true when it has two owners whose trees' roots differ (compares their roots' ids).
    bool fn_7100AECBA0();
};

// A node of a tree of SpatialNodeOwner objects, held at +0xB0 of its owner (role name, not the original's; no table,
// no RTTI). m_parent's m_children holds it sorted by address; a change anywhere marks the root's m_dirty, and the
// root rebuilds (fn_7100B10840) before its shapes are read. The functions keep their fn_<addr> names.
class SpatialGraphNode {
public:
    ~SpatialGraphNode();  // fn_7100B10360: detaches itself and its children, frees its arrays

    // The id (hash key) of the root's owner.
    unsigned long long fn_7100B106A0();
    // The root of the tree (the node with no parent); B106E0 is the const twin (same bytes).
    SpatialGraphNode* fn_7100B106C0();
    const SpatialGraphNode* fn_7100B106E0() const;
    SpatialGraphNode* fn_7100B10700();  // the parent
    const SpatialGraphNode* fn_7100B10710() const;  // the parent (const twin, same bytes)
    // Whether in_key is the id of this node's owner or of any owner below it.
    bool fn_7100B10720(unsigned long long in_key);
    void fn_7100B10760(bool& io_bFound, const unsigned long long& in_key);
    SpatialNodeOwner* fn_7100B107E0() const;  // the owner
    // The shapes to read: the owner's when the node has no children, else the node's own (rebuilt first if dirty).
    SpatialPodArray<SpatialNodeShape*, 9>* fn_7100B107F0();
    void fn_7100B10840();  // rebuilds the node's shapes and tree
    // Appends to io_shapes the owner's shapes that join two trees, then its children's.
    void fn_7100B10FA0(SpatialPodArray<SpatialNodeShape*, 9>& io_shapes);
    // Depth-first path search over children and parent to the owner with id in_key: io_path[0..io_uCount) holds the
    // owners on the way; true when found.
    bool fn_7100B10990(unsigned long long in_key, SpatialNodeOwner** out_path, unsigned int& out_uCount);
    bool fn_7100B109A0(unsigned long long in_key, SpatialNodeOwner** io_path, unsigned int& io_uCount);
    // The same search to the owner whose shapes hold in_pShape.
    bool fn_7100B10B30(SpatialNodeShape* in_pShape, SpatialNodeOwner** out_path, unsigned int& out_uCount);
    bool fn_7100B10B40(SpatialNodeShape* in_pShape, SpatialNodeOwner** io_path, unsigned int& io_uCount);
    // Makes in_pParent's node the parent: AK_Fail when that would close a loop or the children cannot grow.
    AKRESULT fn_7100B10CE0(SpatialNodeOwner* in_pParent);
    // Takes the node out of its parent's children and marks the tree dirty.
    void fn_7100B10580();
    // Marks the root dirty.
    void fn_7100B10E60();

    SpatialNodeOwner* m_owner;
    SpatialGraphNode* m_parent;
    SpatialSortedPtrArray<SpatialGraphNode> m_children;
    SpatialPodArray<SpatialNodeShape*, 9> m_shapes;  // the name is not the original's
    TUnk_E60598 m_tree;                               // the name is not the original's
    bool m_dirty;                                     // the name is not the original's
};

// The object a SpatialGraphNode belongs to (role name, not the original's): kept in a hash list by m_key
// (fn_7100B15380 finds it; next item at +0x80), its node at +0xB0.
class SpatialNodeOwner {
public:
    unsigned char pad_0[0x58];
    SpatialPodArray<SpatialNodeShape*, 9> m_shapes;  // read when its node has no children (role unproven)
    unsigned char pad_68[0x10];
    unsigned long long m_key;           // the hash list key (an object id; the name is not the original's)
    SpatialNodeOwner* m_pNextItem;      // the hash list link
    unsigned char pad_88[0x28];
    SpatialGraphNode m_node;
};

// The node pool the tree classes below take their nodes from: blocks of four 0x388-byte nodes (children at
// +0x300, counts at +0x380/+0x384) with the next block at +0xE20, a free count at +0xE28 and a free list at +0xE30;
// a block whose four nodes are free goes back to pool 10 (fn_7100B19FA0). (role names, not the original's)
struct SpatialNodeBlock;

// table 0x7100E605B8 (no RTTI; slots fn_7100B19F00, fn_7100B19F50). fn_7100B15DF0 builds two inside
// SpatialItemB8; 0x20 bytes. Its destructor is inline (fn_7100B16480 and fn_7100B15DF0 inline it; the deleting
// destructor inlines it too) and hands m_root to fn_7100B19FA0, which frees the node and its subtree.
class TUnk_E605B8 {
public:
    TUnk_E605B8() : m_root(0), m_blocks(0), m_poolSpare(0) {}
    virtual ~TUnk_E605B8() {
        if (m_root) {
            fn_7100B19FA0(m_root);
            m_root = 0;
        }
    }
    void fn_7100B19FA0(TUnk_E605B8_Node* node);  // frees node and its subtree

private:
    TUnk_E605B8_Node* m_root;     // the name is not the original's
    SpatialNodeBlock* m_blocks;   // node blocks (the name is not the original's)
    unsigned long long m_poolSpare;  // only cleared by the constructor in the code read so far (not the original's name)
};

// table 0x7100E605D8 (no RTTI; slots fn_7100B1A130, fn_7100B1A180). fn_7100B15DF0 builds one inside
// SpatialItemB8; 0x20 bytes, the same shape as TUnk_E605B8 with fn_7100B1A1E0 freeing the nodes.
class TUnk_E605D8 {
public:
    TUnk_E605D8() : m_root(0), m_blocks(0), m_poolSpare(0) {}
    virtual ~TUnk_E605D8() {
        if (m_root) {
            fn_7100B1A1E0(m_root);
            m_root = 0;
        }
    }
    void fn_7100B1A1E0(TUnk_E605D8_Node* node);  // frees node and its subtree

private:
    TUnk_E605D8_Node* m_root;     // the name is not the original's
    SpatialNodeBlock* m_blocks;   // node blocks (the name is not the original's)
    unsigned long long m_poolSpare;  // only cleared by the constructor in the code read so far (not the original's name)
};

// A 0xB8-byte object from pool 9 holding two TUnk_E605B8 and one TUnk_E605D8 and a double-precision box that
// starts empty (min DBL_MAX, max -DBL_MAX). fn_7100B2B720 sets it up (1 = AK_Success), fn_7100B2BAB0 releases what
// it holds (its destructor calls it). Owners chain them through m_next. (role name, not the original's)
class SpatialItemB8 {
public:
    SpatialItemB8()
        : m_firstCount(0), m_secondCount(0), m_flags(0), m_limit(16) {
        m_boxMin[0] = m_boxMin[1] = m_boxMin[2] = 1.7976931348623157e308;
        m_boxMax[0] = m_boxMax[1] = m_boxMax[2] = -1.7976931348623157e308;
    }
    ~SpatialItemB8() { fn_7100B2BAB0(); }
    int fn_7100B2B720();   // unit_7100B28E90: sets the item up, returns an AKRESULT
    void fn_7100B2BAB0();  // unit_7100B28E90: releases what the item holds

    SpatialItemB8* m_next;  // the owner's chain (the name is not the original's)

private:
    TUnk_E605B8 m_treeA;  // the name is not the original's
    TUnk_E605B8 m_treeB;  // the name is not the original's
    TUnk_E605D8 m_treeC;  // the name is not the original's
    unsigned long long m_firstCount;   // cleared by the constructor (role unproven; not the original's name)
    unsigned long long m_secondCount;  // cleared by the constructor (role unproven; not the original's name)
    unsigned int m_flags;              // cleared by the constructor (role unproven; not the original's name)
    unsigned char pad_7C[4];
    unsigned char m_limit;             // 16 from the constructor (role unproven; not the original's name)
    double m_boxMin[3];
    double m_boxMax[3];
};

// The object fn_7100B15DF0 / fn_7100B16480 work on: a chain of SpatialItemB8 at +0xC0. (role name, not the
// original's; nothing else of it is known)
class SpatialItemOwner {
public:
    // Allocates an item from pool 9 and sets it up; on success puts it first in the chain, else deletes it and
    // returns 0.
    SpatialItemB8* fn_7100B15DF0();
    // Creates an item (fn_7100B15DF0) into m_lastItem: AK_Success, or AK_InsufficientMemory when none was made.
    AKRESULT fn_7100B15DB0();
    // Releases item, unchains it and gives it back to pool 9.
    void fn_7100B16480(SpatialItemB8* item);

private:
    unsigned char pad_0[0xB8];
    SpatialItemB8* m_lastItem;  // the item fn_7100B15DB0 made last (the name is not the original's)
    SpatialItemB8* m_items;  // the name is not the original's
};

// table 0x7100E605F8 (no RTTI; slots fn_7100B1ACE0, fn_7100B1AD30). Built by fn_7100B13DA0 and fn_7100B14160;
// 0x20 bytes, the same shape with fn_7100B1AD80 freeing the nodes.
class TUnk_E605F8 {
public:
    virtual ~TUnk_E605F8() {
        if (m_root) {
            fn_7100B1AD80(m_root);
            m_root = 0;
        }
    }
    void fn_7100B1AD80(TUnk_E605F8_Node* node);  // frees node and its subtree

private:
    TUnk_E605F8_Node* m_root;  // the name is not the original's
    unsigned char pad_10[0x10];
};

// table 0x7100E60618 (no RTTI; slots fn_7100B1AF10, fn_7100B1AF60). Built by fn_7100B13DA0, fn_7100B14160,
// fn_7100B2CDE0 and fn_7100B2DFB0; 0x20 bytes, the same shape with fn_7100AE7080 freeing the nodes.
class TUnk_E60618 {
public:
    virtual ~TUnk_E60618() {
        if (m_root) {
            fn_7100AE7080(m_root);
            m_root = 0;
        }
    }
    void fn_7100AE7080(TUnk_E60618_Node* node);  // frees node and its subtree

private:
    TUnk_E60618_Node* m_root;  // the name is not the original's
    unsigned char pad_10[0x10];
};

// table 0x7100E604B8 (no RTTI; slots fn_7100AEEC70, fn_7100AEEC80). Used by fn_7100AEDA30 and fn_7100B1FD00;
// 0x68 bytes, its destructor does nothing.
class TUnk_E604B8 {
public:
    virtual ~TUnk_E604B8() {}

private:
    unsigned char pad_8[0x60];
};

// table 0x7100E60638 (no RTTI; slots fn_7100B1BF60, fn_7100B1BF50). fn_7100B14FA0 keeps one on its stack;
// 0x180 bytes, its destructor does nothing.
class TUnk_E60638 {
public:
    virtual ~TUnk_E60638() {}

private:
    unsigned char pad_8[0x178];
};

#endif
