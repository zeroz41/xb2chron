#ifndef UNIT_7100A2B760_H
#define UNIT_7100A2B760_H

#include "AK/SoundEngine/Common/IAkPlugin.h"
#include "AK/SoundEngine/Common/AkIndexable.h"
#include "unit_710096A780.h"   // fn_710096C370 / fn_710096C3B0, AkNew
#include "unit_7100A48490.h"   // AkNodeArray
#include "unit_7100A66EA0.h"   // TUnk_A6AAE0
#include "unit_7100A13620.h"   // TUnk_E5B5A0Key, TUnk_SwitchRtpcKey
#include "unit_7100A61E00.h"   // AkNodeSortedKeyArray

// Wwise (Audiokinetic) 2024.1 code with no symbols or RTTI; the names are placeholders and roles, not the original's.
// The index-6 objects of types 20, 21 and 22 made by fn_7100A2B9B0 (lead, inferred: the SDK's LFO, envelope and time
// modulators; their contexts are unit_7100A31FE0's TUnk_E5B720 family, made from kinds 0, 1 and 2 the same way).

class TUnk_E5B720;
struct TUnk_E5B720Target;  // unit_7100A31FE0.h
class TUnk_SwitchAware;  // unit_710097EF80.h
struct TUnk_9FA500Record;  // unit_71009F6DB0.h: the trigger parameters
struct TUnk_A34460Subscriber;  // unit_7100A34280.h
class TUnk_A39CA0;  // unit_7100A39CA0.h

// A value kept per game-object key (the +0x58 tree of TUnk_E5B5A0): five levels keyed by the key's object (64 bits),
// playing id, target id, channel and note, then leaves keyed by a pointer (the fields of TUnk_SwitchRtpcKey; lead: the
// SDK's AkRTPCNestedSearchTree). Every node is 0x28 bytes: key, value, whether the value is set, the next level's
// nodes sorted by key. Role names, not the original's.
template <typename TKey, typename TValue>
struct TUnk_E5B5A0Leaf {
    // Both zeroed (a new leaf of the sorted Set: fn_7100A30FE0 stores 0 to the key and the value).
    TUnk_E5B5A0Leaf() : m_key(), m_value() {}

    TKey m_key;
    TValue m_value;
};

// A node's key, a base of its own: the nodes' assignment copies it apart from the value and flag (their arrays'
// GrowArray, fn_7100A1CE00 and on). Role name, not the original's.
template <typename TKey>
struct TUnk_E5B5A0NodeKey {
    TKey m_key;
};

// The last node level (its children are leaves): its term clears the flag before it gives the leaves back.
template <typename TKey, typename TValue, typename TLeafKey>
struct TUnk_E5B5A0LastNode : TUnk_E5B5A0NodeKey<TKey> {
    typedef TKey KeyType;
    typedef TUnk_E5B5A0LeafKey<TLeafKey> SearchKey;

    // Key 0, no value, no leaves; the value is left as it is (the sorted Set's new items: fn_7100A1D920).
    TUnk_E5B5A0LastNode() : TUnk_E5B5A0NodeKey<TKey>(), m_bValueSet(false) {}

    // The value for the key, made when missing: the wildcard key gives this node's own value (zeroed when it was not
    // set), else the leaf for the key (added when missing); *out_pbExists whether it was there, io_ppParent gets
    // this node's value when it is set. Null when a leaf cannot be added (inferred AkRTPCNestedSearchTree::Set).
    TValue* Set(SearchKey& in_key, bool* out_pbExists, TValue** io_ppParent) {
        if (in_key.IsAny()) {
            if (!m_bValueSet) {
                m_value = TValue();
            }
            *out_pbExists = m_bValueSet;
            m_bValueSet = true;
            return &m_value;
        }
        if (io_ppParent && m_bValueSet) {
            *io_ppParent = &m_value;
        }
        TUnk_E5B5A0Leaf<TLeafKey, TValue>* pLeaf = m_children.Set(in_key.m_key, out_pbExists);
        return pLeaf ? &pLeaf->m_value : 0;
    }

    // The value of the leaf for the key (no wildcard retry at this level), else this node's own value (the key is
    // then set to the wildcard); null when it has none. Inlined into fn_7100A2F5C0.
    TValue* Get(SearchKey& io_key) {
        if (!io_key.IsAny()) {
            TUnk_E5B5A0Leaf<TLeafKey, TValue>* pLeaf = m_children.Exists(io_key.m_key);
            if (pLeaf) {
                return &pLeaf->m_value;
            }
        }
        io_key.SetAny();
        return m_bValueSet ? &m_value : 0;
    }

    // The leaf's value for the key exactly; io_ppParent gets this node's own value when it is set, out_pbHasChildren
    // whether it has leaves for the wildcard key, false for a leaf key. Null when there is none (inlined into
    // fn_7100A32160).
    TValue* GetExact(SearchKey& in_key, TValue** io_ppParent, bool* out_pbHasChildren) {
        if (in_key.IsAny()) {
            if (out_pbHasChildren) {
                *out_pbHasChildren = m_children.m_length != 0;
            }
            // A named local (-g), as in Get.
            TValue* pValue = &m_value;
            return m_bValueSet ? pValue : 0;
        }
        if (io_ppParent && m_bValueSet) {
            *io_ppParent = &m_value;
        }
        if (out_pbHasChildren) {
            *out_pbHasChildren = false;
        }
        TUnk_E5B5A0Leaf<TLeafKey, TValue>* pLeaf = m_children.Exists(in_key.m_key);
        return pLeaf ? &pLeaf->m_value : 0;
    }

    // Drops the leaf for the key (the leaves' block goes when none is left), or with the wildcard key clears this
    // node's own value; whether there was one. Inlined into fn_7100A316C0.
    bool Unset(SearchKey& in_key) {
        if (in_key.IsAny()) {
            bool bWasSet = m_bValueSet;
            m_bValueSet = false;
            return bWasSet;
        }
        bool bFound;
        TUnk_E5B5A0Leaf<TLeafKey, TValue>* pLeaf = m_children.BinarySearch(in_key.m_key, bFound);
        if (bFound) {
            typename AkNodeGrowArray<TUnk_E5B5A0Leaf<TLeafKey, TValue> >::Iterator it;
            it.pItem = pLeaf;
            m_children.Erase(it);
        }
        if (m_children.m_length == 0) {
            m_children.term();
        }
        return bFound;
    }

    void Term() {
        m_bValueSet = false;
        m_children.term();
    }

    // Calls in_func on this node's value (whatever the leaf key) and on the leaves' values for the key (all of them
    // for the wildcard), io_key holding the leaf key while it calls; see TUnk_E5B5A0Node::ForEach (inlined into
    // fn_7100A31D20). Role name, not the original's.
    template <typename TRootKey, typename TFunc>
    inline void ForEach(SearchKey& in_key, TRootKey& in_rootKey, SearchKey& io_key, TFunc in_func) {
        if (m_bValueSet) {
            in_func(m_value, in_rootKey);
        }
        if (!in_key.IsAny()) {
            TUnk_E5B5A0Leaf<TLeafKey, TValue>* pLeaf = m_children.Exists(in_key.m_key);
            if (pLeaf) {
                io_key.m_key = in_key.m_key;
                in_func(pLeaf->m_value, in_rootKey);
            }
        } else {
            for (typename AkNodeSortedKeyArray<TUnk_E5B5A0Leaf<TLeafKey, TValue>, TLeafKey>::Iterator it =
                     m_children.Begin();
                 it != m_children.End(); ++it) {
                io_key.m_key = (*it).m_key;
                in_func((*it).m_value, in_rootKey);
            }
        }
        io_key.SetAny();
    }

    TValue m_value;
    bool m_bValueSet;
    AkNodeSortedKeyArray<TUnk_E5B5A0Leaf<TLeafKey, TValue>, TLeafKey> m_children;
};

template <typename TKey, typename TValue, typename TChild>
struct TUnk_E5B5A0Node : TUnk_E5B5A0NodeKey<TKey> {
    typedef TKey KeyType;
    // The rest of the key from the children's level on (each level is given the key from its own field on).
    typedef TUnk_E5B5A0Key<typename TChild::KeyType, typename TChild::SearchKey> SearchKey;

    // Key 0, no value, no children; the value is left as it is (the sorted Set's new items: fn_7100A1CC00 and on).
    TUnk_E5B5A0Node() : TUnk_E5B5A0NodeKey<TKey>(), m_bValueSet(false) {}

    // The value for the key, made when missing: the wildcard key gives this node's own value (zeroed when it was not
    // set), else the child for the key's field (added when missing) answers; *out_pbExists whether it was there,
    // io_ppParent gets the deepest set value above it. Null when a child cannot be added (fn_7100A1C8A0 object
    // level, fn_7100A1D1E0 target level; inferred AkRTPCNestedSearchTree::Set).
    TValue* Set(SearchKey& in_key, bool* out_pbExists, TValue** io_ppParent) {
        if (in_key.IsAny()) {
            // A named local (-g), as in Get: the value's address is formed before the flag test (fn_7100A18760).
            TValue* pValue = &m_value;
            if (!m_bValueSet) {
                *pValue = TValue();
            }
            *out_pbExists = m_bValueSet;
            m_bValueSet = true;
            return pValue;
        }
        if (io_ppParent && m_bValueSet) {
            *io_ppParent = &m_value;
        }
        TChild* pChild = m_children.Set(in_key.m_key, out_pbExists);
        return pChild ? pChild->Set(in_key.m_next, out_pbExists, io_ppParent) : 0;
    }

    // The value for the key: the child for the key's field (else, unless the field is the wildcard, the child for the
    // wildcard, the field then set to it) answers first; else this node's own value, the key then set to the wildcard
    // from this level on. Null when there is none (fn_7100A2C100 root, fn_7100A2F220..fn_7100A2F5C0 levels).
    TValue* Get(SearchKey& io_key) {
        if (!io_key.IsAny()) {
            TChild* pChild = m_children.Exists(io_key.m_key);
            if (!pChild && io_key.m_key != TUnk_E5B5A0WildcardKey<typename TChild::KeyType>()) {
                io_key.m_key = TUnk_E5B5A0WildcardKey<typename TChild::KeyType>();
                pChild = m_children.Exists(io_key.m_key);
            }
            if (pChild) {
                TValue* pValue = pChild->Get(io_key.m_next);
                if (pValue) {
                    return pValue;
                }
            }
        }
        io_key.SetAny();
        // A named local (-g): the address is taken after the key's stores, as in the original.
        TValue* pValue = &m_value;
        return m_bValueSet ? pValue : 0;
    }

    // The value kept for the key exactly (no wildcard retry): io_ppParent gets the deepest set value above the
    // answering node, out_pbHasChildren (wildcard key) whether that node has children. Null when there is none
    // (fn_7100A2CFC0 root; fn_7100A31FE0 / fn_7100A32160 the target and channel levels).
    TValue* GetExact(SearchKey& in_key, TValue** io_ppParent, bool* out_pbHasChildren) {
        if (in_key.IsAny()) {
            if (out_pbHasChildren) {
                *out_pbHasChildren = m_children.m_length != 0;
            }
            // A named local (-g), as in Get.
            TValue* pValue = &m_value;
            return m_bValueSet ? pValue : 0;
        }
        if (io_ppParent && m_bValueSet) {
            *io_ppParent = &m_value;
        }
        TChild* pChild = m_children.Exists(in_key.m_key);
        if (!pChild) {
            return 0;
        }
        return pChild->GetExact(in_key.m_next, io_ppParent, out_pbHasChildren);
    }

    // Clears the value for the key: the child for the key's field answers, and goes (termed, taken out) when it is
    // left with no value and no children; with no such child, or the wildcard key, this node's own value is cleared.
    // Whether a value was set (fn_7100A2CAE0 root, fn_7100A31220 / fn_7100A313C0 / fn_7100A31540 / fn_7100A316C0
    // levels).
    bool Unset(SearchKey& in_key) {
        bool bWasSet;
        TChild* pChild = in_key.IsAny() ? 0 : m_children.Exists(in_key.m_key);
        if (pChild) {
            bWasSet = pChild->Unset(in_key.m_next);
            if (!pChild->m_bValueSet && pChild->m_children.m_length == 0) {
                pChild->Term();
                m_children.Unset(in_key.m_key);
            }
        } else {
            bWasSet = m_bValueSet;
            m_bValueSet = false;
        }
        return bWasSet;
    }

    // Terms the children from the last one, gives their block back and clears the value (fn_7100A2EF40 object level,
    // fn_7100A2F100 target level).
    void Term() {
        for (AkInt32 i = (AkInt32)m_children.m_length - 1; i >= 0; --i) {
            m_children.m_items[i].Term();
        }
        m_children.term();
        m_bValueSet = false;
    }

    // Calls in_func (value, in_rootKey) on every value set under the key: this node's own for the wildcard key, then
    // the child's for the key's field, or every child's for the wildcard field. io_key is the key of the walk from
    // this level on (each level writes its field while it walks its children and puts the wildcard back), in_rootKey
    // the whole of it. fn_7100A2CCE0 (root, inlined), fn_7100A31920 / fn_7100A31A80 / fn_7100A31BC0 /
    // fn_7100A31D20 levels. Role name, not the original's.
    template <typename TRootKey, typename TFunc>
    void ForEach(SearchKey& in_key, TRootKey& in_rootKey, SearchKey& io_key, TFunc in_func) {
        if (in_key.IsAny() && m_bValueSet) {
            in_func(m_value, in_rootKey);
        }
        if (in_key.m_key != TUnk_E5B5A0WildcardKey<typename TChild::KeyType>()) {
            TChild* pChild = m_children.Exists(in_key.m_key);
            if (pChild) {
                io_key.m_key = in_key.m_key;
                pChild->ForEach(in_key.m_next, in_rootKey, io_key.m_next, in_func);
            }
        } else {
            AkInt32 cChildren = (AkInt32)m_children.m_length;
            for (AkInt32 i = 0; i < cChildren; ++i) {
                TChild& rChild = m_children.m_items[i];
                io_key.m_key = rChild.m_key;
                rChild.ForEach(in_key.m_next, in_rootKey, io_key.m_next, in_func);
            }
        }
        io_key.m_key = TUnk_E5B5A0WildcardKey<typename TChild::KeyType>();
    }

    TValue m_value;
    bool m_bValueSet;
    AkNodeSortedKeyArray<TChild, typename TChild::KeyType> m_children;
};

// The modulator tree's value: a context pointer that starts null. A new node of this tree has its value zeroed
// (the sorted Set and GrowArray instances fn_7100A2F700..fn_7100A30B80), where the u16 tree's (unit_7100A17480,
// same templates) is left as it is; copies are plain, the context's count is kept by its users (fn_7100A2C4C0,
// fn_7100A2CDE0). Lead, inferred: the SDK's CAkSmartPtr<CAkModulatorCtx> role. Role name, not the original's.
class TUnk_E5B720Ptr {
public:
    TUnk_E5B720Ptr() : m_pCtx(0) {}
    TUnk_E5B720Ptr(TUnk_E5B720* in_pCtx) : m_pCtx(in_pCtx) {}
    // Also from a non-const reference, as the nodes' own assignment takes one (their children arrays hand their
    // items over): the node copy then keeps the value and flag as one block copy, as the GrowArray instances do.
    TUnk_E5B720Ptr& operator=(TUnk_E5B720Ptr&) = default;
    TUnk_E5B720Ptr& operator=(const TUnk_E5B720Ptr&) = default;
    TUnk_E5B720* operator->() const { return m_pCtx; }
    operator TUnk_E5B720*() const { return m_pCtx; }

private:
    TUnk_E5B720* m_pCtx;
};

typedef TUnk_E5B5A0LastNode<AkUInt8, TUnk_E5B720Ptr, void*> TUnk_E5B5A0NoteNode;
typedef TUnk_E5B5A0Node<AkUInt8, TUnk_E5B720Ptr, TUnk_E5B5A0NoteNode> TUnk_E5B5A0ChannelNode;
typedef TUnk_E5B5A0Node<AkUInt32, TUnk_E5B720Ptr, TUnk_E5B5A0ChannelNode> TUnk_E5B5A0TargetNode;
typedef TUnk_E5B5A0Node<AkUInt32, TUnk_E5B720Ptr, TUnk_E5B5A0TargetNode> TUnk_E5B5A0PlayingNode;
typedef TUnk_E5B5A0Node<TUnk_A70410*, TUnk_E5B720Ptr, TUnk_E5B5A0PlayingNode> TUnk_E5B5A0ObjectNode;
typedef TUnk_E5B5A0Node<AkUInt64, TUnk_E5B720Ptr, TUnk_E5B5A0ObjectNode> TUnk_E5B5A0Tree;

// A property block (pool 0): a count byte, that many property ids, then (from the next 4-byte boundary) one value of
// type T per id (lead: the SDK's AkPropBundle). Role names, not the original's.
template <class T>
struct TUnk_E5B5A0Props {
    TUnk_E5B5A0Props() : m_pProps(0) {}
    ~TUnk_E5B5A0Props() {
        if (m_pProps) {
            fn_710096C3B0(0, m_pProps);
        }
        m_pProps = 0;
    }
    // The value of in_id, or null (the same do-while as AkNodePropBlock::FindProp: the first id is compared even when
    // the count is 0).
    T* FindProp(AkUInt8 in_id) const {
        if (m_pProps) {
            AkUInt8 cProps = m_pProps[0];
            AkUInt32 i = 0;
            do {
                if (m_pProps[i + 1] == in_id)
                    return (T*)(m_pProps + ((cProps & ~3) + 4) + i * sizeof(T));
            } while (++i < cProps);
        }
        return 0;
    }
    // The value of in_id, in_default when it has none.
    T GetPropValue(AkUInt8 in_id, T in_default) const {
        T* pValue = FindProp(in_id);
        return pValue ? *pValue : in_default;
    }

    AkUInt8* m_pProps;
};

// A range value of the +0x88 block (8 bytes). Role names.
struct TUnk_E5B5A0Range {
    AkReal32 m_fMin;
    AkReal32 m_fMax;
};

// One entry of a TUnk_E5B5A0List (0x10 bytes): a subscriber and a state byte. Equal when the subscriber is: the
// searches (fn_7100A2BF40, fn_7100A2C220, fn_7100A2CDE0) compare the pointer only. The user-provided constructor
// (it zeroes both: fn_7100A2CDE0, fn_7100A19700) makes copies move the 9 data bytes, not 16. Role names.
template <typename T>
struct TUnk_E5B5A0ListItem {
    TUnk_E5B5A0ListItem() : m_pSubscriber(0), m_eState(0) {}
    bool operator==(const TUnk_E5B5A0ListItem& in_rOther) const { return m_pSubscriber == in_rOther.m_pSubscriber; }

    T* m_pSubscriber;  // +0x0
    AkUInt8 m_eState;  // +0x8: the list's m_uPass when it was added or last told (role unproven)
};

// What TUnk_E5B5A0's +0x30 list and a switch group's entry's +0x78 list hold: fn_7100A2C380 calls their slot 0 with
// (the modulator's id as a group of type 4, a key, the old and the new value). The switch manager's fn_7100A140C0 adds
// a TUnk_E5ACE0 (whose one slot has that shape) to either list, its fn_7100A14680 takes one out of the first. The
// slot is named after TUnk_E5ACE0's overrider; the name is not the original's.
class TUnk_E5B5A0Listener {
public:
    virtual void fn_7100A19450(TUnk_SwitchArg in_param, TUnk_SwitchRtpcKey* in_pKey, const AkReal32* in_pOldValue,
                               const AkReal32* in_pValue) = 0;
};

// A subscriber list with a flag byte (0x18 bytes; fn_7100A2C380 counts in the flag byte's upper bits): the
// modulator's +0x18 and +0x30 lists and each context's +0x48 one. Role names.
template <typename T>
struct TUnk_E5B5A0List {
    TUnk_E5B5A0List() : m_bAbort(false), m_bNotifying(false), m_uPass(0) {}
    ~TUnk_E5B5A0List() { m_items.term(); }

    // Adds in_pSubscriber unless it is listed, with the state from the flags; AK_InsufficientMemory when the array
    // cannot grow (inlined into both branches of fn_7100A2BF40).
    AKRESULT Add(T* in_pSubscriber) {
        TUnk_E5B5A0ListItem<T> item;
        item.m_pSubscriber = in_pSubscriber;
        if (m_items.FindEx(item) == m_items.EndIt()) {
            item.m_eState = m_uPass;
            if (!m_items.AddLast(item)) {
                return AK_InsufficientMemory;
            }
        }
        return AK_Success;
    }
    // Takes in_pSubscriber out when it is listed (the last entry moves into its place; fn_7100A2C220).
    void Remove(T* in_pSubscriber) {
        TUnk_E5B5A0ListItem<T> item;
        item.m_pSubscriber = in_pSubscriber;
        typename AkNodeArray<TUnk_E5B5A0ListItem<T> >::Iterator it = m_items.FindEx(item);
        if (it != m_items.EndIt()) {
            m_items.EraseSwap(it);
        }
    }
    // Moves the subscribers whose key fits in_scope (each level at its wildcard or equal) into io_dest, adding the
    // ones it does not list yet with its state (fn_7100A194E0, out of line in unit_7100A17480; called by
    // fn_7100A17480 and fn_7100A2C4C0 with a key copy). Role name, not the original's.
    void fn_7100A194E0(TUnk_E5B5A0List& io_dest, TUnk_SwitchRtpcKey in_scope);
    // Calls in_func on each subscriber not told in this pass yet, last first (an index past the end after a call
    // goes back to the last one), unless a pass is running; m_bAbort stops it (inlined into fn_7100A181C0,
    // fn_7100A18360, fn_7100A177E0 and fn_7100A2C380). Role name, not the original's.
    template <typename TFunc>
    void Notify(const TFunc& in_func) {
        if (m_bNotifying) {
            return;
        }
        m_bNotifying = true;
        ++m_uPass;
        // The pass works on its own copy of the function object, made once the pass is known to run.
        TFunc func(in_func);
        // An unsigned index tested by its sign: the original's decrements set the flags it tests (subs; b.mi), which a
        // signed int's would not (no-overflow decrements fold into the compare).
        for (AkUInt32 i = m_items.m_length - 1; (AkInt32)i >= 0; --i) {
            if (m_bAbort) {
                break;
            }
            if (m_items.m_items[i].m_eState != m_uPass) {
                m_items.m_items[i].m_eState = m_uPass;
                func(m_items.m_items[i].m_pSubscriber);
            }
            if ((AkInt32)i >= (AkInt32)m_items.m_length) {
                i = m_items.m_length;
            }
        }
        m_bNotifying = false;
    }

    AkNodeArray<TUnk_E5B5A0ListItem<T> > m_items;  // +0x0
    // +0x10 bit 0: stops the running pass (fn_7100A177E0 sets it; role unproven)
    AkUInt8 m_bAbort : 1;
    AkUInt8 m_bNotifying : 1;  // bit 1: a pass is running (role unproven)
    AkUInt8 m_uPass : 6;       // bits 2..7: the pass count; an item keeps the one it was told in (role unproven)
};

template <typename T>
void TUnk_E5B5A0List<T>::fn_7100A194E0(TUnk_E5B5A0List& io_dest, TUnk_SwitchRtpcKey in_scope) {
    for (typename AkNodeArray<TUnk_E5B5A0ListItem<T> >::Iterator it = m_items.BeginIt(); it != m_items.EndIt();) {
        if ((*it).m_pSubscriber->fn_710097F0C0()->MatchValidFields(in_scope)) {
            if (io_dest.m_items.FindEx(*it) == io_dest.m_items.EndIt()) {
                (*it).m_eState = io_dest.m_uPass;
                io_dest.m_items.AddLast(*it);
            }
            m_items.EraseSwap(it);
        } else {
            ++it;
        }
    }
}

// table lbl_7100E5B5A0 (abstract: D0 fn_7100A2BB20 traps; destructor fn_7100A2EDE0): an index-6 object of 0x98 bytes
// from pool 2, made by fn_7100A2B9B0 as one of its three derived classes. Named after its table; the name is not the
// original's.
class TUnk_E5B5A0 : public TUnk_E5AB90 {
public:
    // The tree is value-initialized (zeroed, padding included, before its arrays' constructors).
    // The derived constructors pass everything: their table store is the last one, which the factory's three cases
    // share.
    TUnk_E5B5A0(AkUInt32 in_eKind, bool in_bFlagA, bool in_bFlagB) : m_ctxs(), m_eKind(in_eKind) {
        m_bFlagA = in_bFlagA;
        m_bFlagB = in_bFlagB;
    }
    // Declared first: the key function (its table and the trapping D0 come out with it).
    ~TUnk_E5B5A0() override;
    // Makes the object of kind in_eKind (0, 1 or 2; null for any other kind or when pool 2 is out of memory). Not
    // handed back (wip): the original reaches the derived tables directly (adrp + add, the +0x10 added in the shared
    // tail), so they are file-local there; ours fold the +0x10 into the reference (19 words).
    static TUnk_E5B5A0* fn_7100A2B9B0(AkUInt32 in_eKind);
    // Reads its bank data (unit_7100A2B760, not written; the bank reader TUnk_9F3320::fn_71009F0760 calls it on a new object;
    // inferred the SDK's SetInitialValues).
    AKRESULT fn_7100A2BB30(AkUInt8* in_pData, AkUInt32 in_ulDataSize);

    AkUInt32 fn_7100A083C0() override { return 6; }               // fn_7100A2ED40
    void fn_7100A08420() override { fn_7100A1F340(this, 6); }     // fn_7100A2ED60: index 6

    // Whether the modulator applies (false for kind 0, else property 1, true when unset). Callers: fn_7100A32660.
    bool fn_7100A2CC60();
    // Tells m_listB's listeners (slot 0: its id as a group of type 4, in_pKey, the old and the new value) that a
    // context's value went from in_fOld to in_fNew (the Notify pass inlined; unit_7100A2B760, not written). The one
    // caller, TUnk_E5B720::fn_7100A330E0, passes the context's key and its values in s0/s1.
    void fn_7100A2C380(TUnk_SwitchRtpcKey* in_pKey, AkReal32 in_fOld, AkReal32 in_fNew);
    // The value of the context kept for the key (its m_fValue; the key is narrowed to the level that answered), 0 and
    // false when there is none (fn_7100A2C460; the switch manager's fn_7100A15060 passes its key copy).
    bool fn_7100A2C460(TUnk_SwitchRtpcKey& io_key, AkReal32& out_fValue);
    // The same for a key given by pointer: io_pKey, set to in_pKey's key unless it is that key, is the one narrowed;
    // without io_pKey a local copy is (inlined into the switch manager's fn_7100A15060: the copy's stack slot comes
    // before the caller's own locals). Role name, not the original's.
    bool GetValue(const TUnk_SwitchRtpcKey* in_pKey, AkReal32& out_fValue, TUnk_SwitchRtpcKey* io_pKey) {
        if (io_pKey) {
            if (io_pKey != in_pKey) {
                *io_pKey = *in_pKey;
            }
            return fn_7100A2C460(*io_pKey, out_fValue);
        }
        TUnk_SwitchRtpcKey key = *in_pKey;
        return fn_7100A2C460(key, out_fValue);
    }
    // Widens the key to the scope (0 voice, 1 note or playing instance, 2 game object, 3 global; role names): each
    // scope from io_eScope on clears its fields, and an empty voice / note-and-playing / object field moves the scope
    // up. Defined here (inlined into fn_7100A2C4C0); the context's constructor fn_7100A323E0 calls it.
    static void fn_7100A2C8D0(AkInt32& io_eScope, TUnk_SwitchRtpcKey& io_key);
    // Subscribes in_pSubscriber: to the context kept for its key, else to m_listA (once); AK_InsufficientMemory when
    // the list cannot grow (the switch manager's fn_7100A144C0 calls it).
    AKRESULT fn_7100A2BF40(TUnk_SwitchAware* in_pSubscriber);
    // Takes in_pSubscriber out of the list fn_7100A2BF40 would put it in (TUnk_SwitchMgr::fn_7100A14860 calls it).
    AKRESULT fn_7100A2C220(TUnk_SwitchAware* in_pSubscriber);
    // Drops the context kept for in_pCtx's key: its subscribers move to the nearest set context above it (else
    // m_listA), the tree forgets the key, the render hook hears of it and the context loses a reference (deleted at
    // 0). Called by fn_7100A32560.
    void fn_7100A2CDE0(TUnk_E5B720* in_pCtx);
    // The context for a trigger: the key from in_params narrowed to the scope (the larger of in_subscriber's
    // m_eKind and property 0), the tree's slot for it (AK_InsufficientMemory, the slot dropped, when it cannot be
    // made), its context kept or replaced by fn_7100A2C9B0 (AK_Fail with *out_ppCtx null when there is none), then
    // registered with io_pData's shared list (fn_7100A393C0's answer; AK_Success also when the list existed and it
    // answered AK_Success). With *out_pbMoved the subscribers of the nearest set context above it (else m_listA)
    // that fit the key move to it; with *out_pbStarted it starts (fn_7100A32AA0). Callers: TUnk_1CA668's
    // fn_7100A342A0 and fn_7100A34500.
    AKRESULT fn_7100A2C4C0(const TUnk_A34460Subscriber& in_subscriber, const TUnk_9FA500Record& in_params,
                           TUnk_A39CA0* io_pData, TUnk_E5B720** out_ppCtx, bool* out_pbMoved, bool* out_pbStarted);
    // The context to keep for the key: null when the trigger does not apply (slot 9 for a note in scope 1, else
    // kind 3); in_pCtx unless it is missing or finished (state 4), when a new one is made (fn_7100A322C0; null in
    // a scope above 0 for trigger kind 0) and triggered (*out_pbStarted and *out_pbMoved set); an existing one is
    // triggered again (only *out_pbStarted) for trigger kinds 1 and 3 when m_bFlagB is set.
    TUnk_E5B720* fn_7100A2C9B0(TUnk_E5B720* in_pCtx, const TUnk_9FA500Record& in_params,
                               const TUnk_A34460Subscriber& in_subscriber, AkInt32 in_eScope,
                               const TUnk_SwitchRtpcKey& in_key, bool* out_pbMoved, bool* out_pbStarted);
    // Stops every context kept under in_key that has a game object (the wildcard fields match all; m_ctxs.ForEach
    // from a wildcard key).
    // The render hook's fn_7100A34D20 calls it for the modulator it finds by id.
    void fn_7100A2CCE0(TUnk_SwitchRtpcKey& in_key);

    // Slot 6 (fn_7100A2BB30): takes two property blocks from bank data, then the rest (fn_7100A2BC80). Not written.
    virtual AKRESULT fn_7100A2BB30();
    // Slot 7 (fn_7100A2D160, fn_7100A2DD40, fn_7100A2E740; not written): fills the context's target from the bank
    // properties (fn_7100A32AA0 passes slot 7 of the context and the context).
    virtual void fn_7100A2D160(TUnk_E5B720Target* io_pTarget, TUnk_E5B720* in_pCtx) = 0;
    // Slot 8: whether in_uValue is valid for the class (true / below 2 / below 2).
    virtual bool fn_7100A2ED70(AkInt32 in_uValue) = 0;
    // Slot 9: whether the trigger starts the modulation for the class's scope (property 0x10, 1 by default). The
    // trigger is the record fn_7100A2C9B0 is given (+0x8 the MIDI type: 0, 0x80 note off, 0x90 note on; a note on
    // with velocity 0 counts as a note off).
    virtual bool fn_7100A2DD10(const TUnk_9FA500Record& in_trigger) = 0;

    // +0x18: the switch-aware subscribers with no context for their key (fn_7100A2BF40 adds, fn_7100A2C220 takes out;
    // a context's subscribers move here when it goes; role unproven)
    TUnk_E5B5A0List<TUnk_SwitchAware> m_listA;
    TUnk_E5B5A0List<TUnk_E5B5A0Listener> m_listB;  // +0x30 (role unproven)
    TUnk_A6AAE0 m_rtpcs;                          // +0x48 (role unproven)
    TUnk_E5B5A0Tree m_ctxs;                       // +0x58: a value per game-object key (role unproven)
    TUnk_E5B5A0Props<AkInt32> m_props;            // +0x80 (role unproven)
    TUnk_E5B5A0Props<TUnk_E5B5A0Range> m_ranges;  // +0x88 (role unproven)
    AkUInt32 m_eKind;                             // +0x90: the factory's kind
    bool m_bFlagA : 1;                            // +0x94 bit 0 (role unproven)
    bool m_bFlagB : 1;                            // +0x94 bit 1 (role unproven)
};

// table lbl_7100E5B600: kind 0, type 20 (bits 1, 0).
class TUnk_E5B600 : public TUnk_E5B5A0 {
public:
    TUnk_E5B600() : TUnk_E5B5A0(0, true, false) {}
    // Declared first: the key function (the table, the D0 and the inline slots come out with it).
    bool fn_7100A2DD10(const TUnk_9FA500Record& in_trigger) override;
    AkUInt32 fn_7100A083D0() override { return 20; }  // fn_7100A2ED50
    void fn_7100A2D160(TUnk_E5B720Target* io_pTarget, TUnk_E5B720* in_pCtx) override;  // not written
    bool fn_7100A2ED70(AkInt32 in_uValue) override { return true; }  // fn_7100A2ED70
};

// table lbl_7100E5B660: kind 1, type 21 (bits 1, 1).
class TUnk_E5B660 : public TUnk_E5B5A0 {
public:
    TUnk_E5B660() : TUnk_E5B5A0(1, true, true) {}
    // Declared first: the key function (the table, the D0 and the inline slots come out with it).
    bool fn_7100A2DD10(const TUnk_9FA500Record& in_trigger) override;  // fn_7100A2E680
    AkUInt32 fn_7100A083D0() override { return 21; }  // fn_7100A2EDB0
    void fn_7100A2D160(TUnk_E5B720Target* io_pTarget, TUnk_E5B720* in_pCtx) override;  // fn_7100A2DD40; not written
    bool fn_7100A2ED70(AkInt32 in_uValue) override { return in_uValue < 2; }  // fn_7100A2EDC0
};

// table lbl_7100E5B6C0: kind 2, type 22 (bits 0, 0).
class TUnk_E5B6C0 : public TUnk_E5B5A0 {
public:
    TUnk_E5B6C0() : TUnk_E5B5A0(2, false, false) {}
    // Declared first: the key function (the table, the D0 and the inline slots come out with it).
    bool fn_7100A2DD10(const TUnk_9FA500Record& in_trigger) override;  // fn_7100A2EC60
    AkUInt32 fn_7100A083D0() override { return 22; }  // fn_7100A2EF10
    void fn_7100A2D160(TUnk_E5B720Target* io_pTarget, TUnk_E5B720* in_pCtx) override;  // fn_7100A2E740; not written
    bool fn_7100A2ED70(AkInt32 in_uValue) override { return in_uValue < 2; }  // fn_7100A2EF20
};

#endif
