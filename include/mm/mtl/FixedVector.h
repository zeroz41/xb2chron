#ifndef MM_MTL_FIXEDVECTOR_H
#define MM_MTL_FIXEDVECTOR_H

#include "mm/MMStdBase.h"
#include "mm/mtl/Algorithm.h"
#include "string.h"
#include <new>

// mm_lib's fixed_vector.h as its includer's project named it: eflib's (MM_LIB_FROM_EFLIB), the other libraries'
// under libs/ (MM_LIB_FROM_LIBS: skd::addApplyDetectJobs cites it so) or the game's
#if defined(MM_LIB_FROM_EFLIB)
#define MM_MTL_FIXED_VECTOR_PATH \
    "D:/Monolithsoft/BF2/prog/libs/eflib/proj/windows/../../../mcl/mm_lib/source\\mm_mtl/fixed_vector.h"
#elif defined(MM_LIB_FROM_MONOLIB_MM)
// monolib_mm's (ml::DevTouch::itDown cites it so)
#define MM_MTL_FIXED_VECTOR_PATH \
    "D:/Monolithsoft/BF2/prog/libs/monolib_mm/proj/windows/../../../MCL/mm_lib/source\\mm_mtl/fixed_vector.h"
#elif defined(MM_LIB_FROM_LIBS)
#define MM_MTL_FIXED_VECTOR_PATH "../../../mcl/mm_lib/source\\mm_mtl/fixed_vector.h"
#else
#define MM_MTL_FIXED_VECTOR_PATH \
    "D:/Monolithsoft/BF2/prog/application/BF2//../../libs/mcl/mm_lib/source\\mm_mtl/fixed_vector.h"
#endif

namespace mm { namespace mtl {

// room for one element of Size bytes aligned to Align, as libc++'s aligned_storage's general form: a union of an
// unsigned type of that alignment and the bytes (FixedVector's room is an array of them; the names are not the
// original's)
template <unsigned long Align>
struct FixedVectorAligner;
template <>
struct FixedVectorAligner<1> {
    typedef unsigned char type;
};
template <>
struct FixedVectorAligner<2> {
    typedef unsigned short type;
};
template <>
struct FixedVectorAligner<4> {
    typedef unsigned int type;
};
template <>
struct FixedVectorAligner<8> {
    typedef unsigned long type;
};
template <>
struct FixedVectorAligner<16> {
    typedef long double type;
};
template <unsigned long Size, unsigned long Align>
struct FixedVectorStorage {
    union type {
        typename FixedVectorAligner<Align>::type m_align;
        unsigned char m_data[(Size + Align - 1) / Align * Align];
    };
};
// FixedVector's room for N elements (the names are not the original's): for an arithmetic T (int, unsigned
// short...) an array of one-element storages, so a cast of the room to T* is the first storage's field and the n-th
// element the n-th storage (the original folds erase's and assign's `first <= last` to `size >= 0` but not their
// pointer difference: GfMenuSequence<., N>::wait, GfMenuObjBalloon::OpenSelectMoneyParam's copy; and indexes
// push_back's and operator[]'s element from the object: GfMenuStrLinker's constructor, GfMenuObjTitle::moveCursor);
// for any other T (Delegate, IntrusivePtr, structs) an array of element-sized byte units, which the const operator[]
// indexes from the object (fw::SoundPack::findSourceFromID: one this + i * 8 for both of its vectors), while the
// other accesses address the bytes (GfMenuObjBalloon::update's erase, FixedVector<IntrusivePtr<.>, 6>::resize,
// GfFileSizePool::recalcFileSizeCache's operator[], the destructors' clear). stride: cursor's units per element
// For a T whose size is a power of two the room is an array of words (an unsigned integer as wide as the element's
// alignment, up to eight bytes) and element() addresses it in words: an element's byte offset divided by the word's
// size (MemManager::clear: its `and #0x1ffffffffffffffc; lsl #3` of the 32-byte HandleRegion's offset in 8-byte
// words). Other sizes keep the byte units: gmk::GmkEnemyWave::create reads its 24-byte Entry's field at +0x14 from the
// object ([this, #0x15c]), which a word room cannot express (the field stays on begin(), kept in a register).
// The size rule is measured on the matched functions, not known from the original header.
template <typename T, unsigned long N, bool Arithmetic = __is_arithmetic(T),
          bool Words = (sizeof(T) & (sizeof(T) - 1)) == 0>
struct FixedVectorRoom {
    typedef typename FixedVectorAligner<(alignof(T) < 8 ? alignof(T) : 8)>::type word;
    typedef word type[N * sizeof(T) / sizeof(word)];
    static T* element(type& room, unsigned long index) {
        return reinterpret_cast<T*>(&room[index * sizeof(T) / sizeof(word)]);
    }
    static const T* element(const type& room, unsigned long index) {
        return reinterpret_cast<const T*>(&room[index * sizeof(T) / sizeof(word)]);
    }
};
template <typename T, unsigned long N>
struct FixedVectorRoom<T, N, false, false> {
    struct unit {
        alignas(T) unsigned char m_data[sizeof(T)];
    };
    typedef unit type[N];
    static T* element(type& room, unsigned long index) {
        return reinterpret_cast<T*>(reinterpret_cast<unsigned char*>(room) + index * sizeof(T));
    }
    static const T* element(const type& room, unsigned long index) {
        return reinterpret_cast<const T*>(&room[index]);
    }
};
template <typename T, unsigned long N, bool Words>
struct FixedVectorRoom<T, N, true, Words> {
    typedef typename FixedVectorStorage<sizeof(T), alignof(T)>::type unit;
    typedef unit type[N];
    static T* element(type& room, unsigned long index) {
        return reinterpret_cast<T*>(&room[index * sizeof(T) / sizeof(T)]);
    }
    static const T* element(const type& room, unsigned long index) {
        return reinterpret_cast<const T*>(&room[index * sizeof(T) / sizeof(T)]);
    }
};

// mm_lib's fixed_vector.h: room for N elements in place, then their count (its iterators are pointers into the room,
// which erase's code shows: it compares the end with the iterator it was given, not with the room)
template <typename T, unsigned long N>
class FixedVector {
public:
    typedef T* iterator;
    typedef const T* const_iterator;
    typedef unsigned long size_type;

#ifdef XC2_SW2
    // Switch 2's zeroes its room first: SCOM_FIELD_VOICE::createHitonowaGet stores zero into the three slots its
    // two push_backs leave empty
    FixedVector() : m_buffer(), m_size(0) {}
#else
    FixedVector() : m_size(0) {}
#endif
    ~FixedVector() {
        clear();
    }
    // a copy of another's elements (ui::UIInputLayer's and ui::UIInputPad's constructors copy their setup's)
    FixedVector(const FixedVector& other) : m_size(0) {
        *this = other;
    }
    // GfAppendInfo's copy (gf_obj_info) clears before assign's assertion and again after it
    FixedVector& operator=(const FixedVector& other) {
        if (this != &other) {
            clear();
            assign(other.begin(), other.end());
        }
        return *this;
    }

    iterator begin() {
        return reinterpret_cast<T*>(m_buffer);
    }
    iterator end() {
        return begin() + m_size;
    }
    const_iterator begin() const {
        return reinterpret_cast<const T*>(m_buffer);
    }
    const_iterator end() const {
        return begin() + m_size;
    }
    unsigned long size() const {
        return m_size;
    }
    unsigned long capacity() const {
        return N;
    }
    bool empty() const {
        return m_size == 0;
    }
    bool validate_iterator(const_iterator it) const {
        return begin() <= it && it <= end();
    }

    // the elements from first to last (3.0.1's FixedVector<GfAppend::MOUNT_INFO, 4>::assign in gf_asset_setup)
    void assign(const_iterator first, const_iterator last) {
#line 270 MM_MTL_FIXED_VECTOR_PATH
        MM_ASSERT(first <= last);
        clear();
        if (first != last) {
            unsigned long newSize = last - first;
#line 275 MM_MTL_FIXED_VECTOR_PATH
            MM_ASSERT(newSize <= N);
            // copy_construct_n, not uninitialized_copy_n: ManiManager::changeManipulate's copy of its
            // FixedVector<Item, 512> calls mtl_detail::copy_construct_n<Item> (int_to_type<0>) out of line
            copy_construct_n(first, newSize, begin());
            m_size = newSize;
        }
    }
    void push_back(const T& value) {
#line 227 MM_MTL_FIXED_VECTOR_PATH
        MM_ASSERT(size() < capacity());
        // constructed in place at its offset in the room: the original addresses the new element from the
        // container (GfMenuObjMercenaryRoot::MainListener::reciveEvent), and checks it for null (folded away where
        // the container is not at the start of its object; ptlib's MaterialManager::initSub keeps it)
        T* element =
            Room::element(m_buffer, m_size);
        if (element != nullptr) {
            new (element) T(value);
        }
        ++m_size;
    }
    // drops the last element (fixed_vector.h asserts `m_size > size_type(0U)`)
    void pop_back() {
#line 253 MM_MTL_FIXED_VECTOR_PATH
        MM_ASSERT(m_size > size_type(0U));
        if (m_size > 0) {
            --m_size;
            // destroyed at its offset in the room, checked for null (as push_back constructs it:
            // FixedVector<IntrusivePtr<FootPlacementIKSolver>, 6>::resize in ik_two_chara_ground_solver keeps it)
            T* element =
                Room::element(m_buffer, m_size);
            if (element != nullptr) {
                element->~T();
            }
        }
    }
    // to n elements: copies of value pushed at the end, or the last ones dropped
    // (fw::PlacementGroundSolver::createImpl)
    void resize(size_type n, const T& value = T()) {
        long count = n - m_size;
        if (count >= 0) {
            for (; count > 0; --count) {
                push_back(value);
            }
        } else {
            for (count = -count; count > 0; --count) {
                pop_back();
            }
        }
    }
    // inserts value before it (gf::GfMobSlotManager::addFailedPopDistSq inlines it). The index is taken before the
    // size assert: computed after it, LLVM sinks it into the move block and folds the shift into the count's sub,
    // where the original keeps `sub; asr #2; sub`
    iterator insert(iterator it, const T& value) {
#line 307 MM_MTL_FIXED_VECTOR_PATH
        MM_ASSERT(validate_iterator(it));
        size_type index = it - begin();
        size_type prevSize = m_size;
#line 311 MM_MTL_FIXED_VECTOR_PATH
        MM_ASSERT(prevSize < N);
        if (it != end()) {
            move_n(it, prevSize - index, it + 1);
        }
        *it = value;
        ++m_size;
        return it;
    }
    // as Vector::erase: the end read once, a block copy for types with a trivial copy constructor (the trait
    // Vector::erase and copy_construct_n test), else the ones after it assigned down one by one
    // (GfMenuSequence<., N>::wait_anim's AnimJob: a FixStr's copy, 1.0.0's out-of-line
    // FixedVector<GfComEffectCaster::Param, 256>::erase; ml::DevTouch::itUp's Touch: trivially assignable, but
    // mm::Vec2's user copy constructor, a memcpy of 0x60 per element), then the last slot null-tested before its
    // destructor. Not __is_pod: Delegate<bool()> (not POD) is one memcpy (GfMenuSequence::update in
    // GfMenuObjTitle::update). The block's byte count is its own statement before the copy: the original computes it
    // before the destination (MicroThread::releaseThread, GfComEvtAnim::Mot::easeOut)
    iterator erase(iterator it) {
#line 345 MM_MTL_FIXED_VECTOR_PATH
        MM_ASSERT(validate_iterator(it));
        iterator last = end();
        if (it != last) {
            if (__has_trivial_copy(T)) {
                size_type bytes = (last - (it + 1)) * sizeof(T);
                memcpy(it, it + 1, bytes);
            } else {
                copy_forward(it + 1, last, it);
            }
            --m_size;
            if (T* element = end()) {
                element->~T();
            }
        }
        return it;
    }
    // destroys the elements from the last (GfMenuStrLinker's destructor, for ui::UIStr); for elements with nothing
    // to destroy it compiles to storing 0 when the vector is not empty
#ifdef XC2_SW2
    // Switch 2's destroys them from the first, then zeroes the size (GfMenuStrLinker's destructor, 0x71003E8480;
    // BattleGlobal's destructor stores 0 whether or not its vectors are empty)
    void clear() {
        for (iterator it = begin(); it != end(); ++it) {
            it->~T();
        }
        m_size = 0;
    }
#else
    void clear() {
        while (!empty()) {
            --m_size;
            at(m_size)->~T();
        }
    }
#endif
    T& operator[](unsigned long index) {
#line 170 MM_MTL_FIXED_VECTOR_PATH
        MM_ASSERT(index < size());
        return *at(index);
    }
    // fw::SoundPack::findSource (const) asserts at fixed_vector.h's line 181
    const T& operator[](unsigned long index) const {
#line 181 MM_MTL_FIXED_VECTOR_PATH
        MM_ASSERT(index < size());
        return *at(index);
    }
    // the last element, then its index check (fixed_vector.h lines 165 and 192: GfFieldMapSe::
    // updateSeObjDataForActivate inlines them; the names are not the original's)
    T& back() {
#line 165 MM_MTL_FIXED_VECTOR_PATH
        MM_ASSERT(0 < m_size);
        return element(m_size - 1);
    }
    T& element(unsigned long index) {
#line 192 MM_MTL_FIXED_VECTOR_PATH
        MM_ASSERT(index < size());
        return *at(index);
    }
    // the const first and last elements and the const index check (fixed_vector.h lines 163, 166 and 203:
    // fw::RimBloomCalc::getVal inlines them; the names are not the original's)
    const T& front() const {
#line 163 MM_MTL_FIXED_VECTOR_PATH
        MM_ASSERT(0 < m_size);
        return *at(0);
    }
    const T& back() const {
#line 166 MM_MTL_FIXED_VECTOR_PATH
        MM_ASSERT(0 < m_size);
        return element(m_size - 1);
    }
    const T& element(unsigned long index) const {
#line 203 MM_MTL_FIXED_VECTOR_PATH
        MM_ASSERT(index < size());
        return *at(index);
    }
    // the index-th unit of the room (fw::SoundPack::findSource, findSourceFromID); the name is not the original's
    const T* at(unsigned long index) const {
        return Room::element(m_buffer, index);
    }
    // an element's address from the room (GfMenuStrLinker's destructors and fw::ManagerRegister::finalize
    // add the room's offset to the element's last); the name is not the original's
    T* at(unsigned long index) {
        return Room::element(m_buffer, index);
    }

    typedef FixedVectorRoom<T, N> Room;
    alignas(T) typename Room::type m_buffer;
    unsigned long m_size;  // size()
};

}}  // namespace mm::mtl

#endif
