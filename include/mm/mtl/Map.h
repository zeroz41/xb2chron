#ifndef MM_MTL_MAP_H
#define MM_MTL_MAP_H

#include <new>
#include "classes/mm/mtl/IAllocator.h"
#include "mm/MMStdBase.h"

// mm_lib's internal/red_black_tree.h, as the including file's include path named it (see mm/mtl/FixedQueue.h)
#ifdef MM_LIB_FROM_LIBS
#define MM_MTL_RED_BLACK_TREE_PATH "../../../mcl/mm_lib/source\\mm_mtl/internal/red_black_tree.h"
#else
#define MM_MTL_RED_BLACK_TREE_PATH \
    "D:/Monolithsoft/BF2/prog/application/BF2//../../libs/mcl/mm_lib/source\\mm_mtl/internal/red_black_tree.h"
#endif

// mm_lib's map.h, as the including file's include path named it
#ifdef MM_LIB_FROM_LIBS
#define MM_MTL_MAP_PATH "../../../mcl/mm_lib/source\\mm_mtl/map.h"
#else
#define MM_MTL_MAP_PATH "D:/Monolithsoft/BF2/prog/application/BF2//../../libs/mcl/mm_lib/source\\mm_mtl/map.h"
#endif

namespace mm { namespace mtl {

// a key and its value, as a Map keeps them (1.0.0's RedBlackTreeBase<...>::insert takes one)
template <typename K, typename V>
struct MapPair {
    MapPair() {}
    MapPair(const K& key, const V& value) : first(key), second(value) {}
    // from a key and a value of other types, each converted in place (StateMachine::setup builds its state's pair from
    // the state's name and createState's pointer with one reference taken and the name read after the call)
    template <typename K2, typename V2>
    MapPair(const K2& key, const V2& value) : first(key), second(value) {}
    K first;
    V second;
};

}}  // namespace mm::mtl

#include <map>
#include "ml/MlMem.h"
#include "mm/mtl/StlAllocator.h"
#include "mtl/MemManager.h"

namespace mm { namespace mtl {

// Switch 2's mm_lib keeps no red-black tree of its own (none of red_black_tree.h's or map.h's assertion strings are
// left): a Map is libc++'s std::map over an StlAllocator, 0x20 bytes (begin node, end node, allocator, size:
// anm::StateMachine's constructor fn_71007A43C0, gf::GfGameVisible's fn_7100355EE0), its nodes freed through the
// allocator's slot 3 (fn_71003565E0) and its finds libc++'s lower-bound walks (gf::GfGameVisible::isVisible,
// gf::GfBdatUniqueMotion::getCharaInfo)
template <typename K, typename V>
class Map : public std::map<K, V, std::less<K>, StlAllocator<std::pair<const K, V> > > {
    typedef std::map<K, V, std::less<K>, StlAllocator<std::pair<const K, V> > > base;

public:
    typedef typename base::allocator_type allocator_type;

    // an empty map, its nodes from the product memory (the default anm::StateMachine's maps and the map
    // fw's DynamicsUpdater makes, fn_71001681C0, get: MlMem::getProductMem through fn_7100BD9850)
    Map() : base(std::less<K>(), allocator_type(::mtl::MemManager::getAllocator(::ml::MlMem::getProductMem()))) {}
    // an empty map, its nodes from allocator
    explicit Map(IAllocator* allocator) : base(std::less<K>(), allocator_type(allocator)) {}

    using base::insert;
    // value under key, unless key has one already (the mm_lib call the Switch 1 sources make)
    std::pair<typename base::iterator, bool> insert(const MapPair<K, V>& pair) {
        return base::insert(typename base::value_type(pair.first, pair.second));
    }

    IAllocator* getAllocator() const { return base::get_allocator().m_allocator; }
    // a map changing allocator frees its nodes first (as mm::mtl::Vector does on Switch 2)
    void setAllocator(IAllocator* allocator) {
        if (getAllocator() != allocator) {
            base(std::less<K>(), allocator_type(allocator)).swap(*this);
        }
    }
};

}}  // namespace mm::mtl

#endif
