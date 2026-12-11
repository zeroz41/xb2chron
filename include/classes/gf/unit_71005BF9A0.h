#ifndef CLASSES_GF_UNIT_71005BF9A0_H
#define CLASSES_GF_UNIT_71005BF9A0_H

#include <unordered_set>
#include "mm/mtl/StlAllocator.h"

namespace gf {
// Switch 2 only: table lbl_7100E3FF08 (a virtual destructor only; 0x50 bytes), the object unit_71005B9C90's property
// (TUnk_E3FD08) makes for an object bound to a gimmick of kind 0x41. Its constructor (fn_71005BF9A0) makes an empty
// std::unordered_set of ids on the allocator of ALLOCATOR(0) (libc++'s __hash_table: buckets 0x8, their allocator
// 0x18, first node 0x20, node allocator 0x28, size 0x30, max load factor 1.0f 0x38) and zeroes the three counts. No
// symbol, RTTI or donor names it.
class TUnk_E3FF08 {
public:
    TUnk_E3FF08();
    virtual ~TUnk_E3FF08();  // slot 0 fn_71005BFA00, slot 1 (deleting) fn_71005BFA80
    // takes the two counts from the battle's party (GfGameWaveBattle::fn_710054D590's +0x80 object's +0x30 one,
    // its u16s at 0x28 and 0x2A; none without it)
    void fn_71005BFAB0();
    // whether id is in the set (fn_71005A7080 asks)
    bool fn_71005BFB00(unsigned int id) const;
    // adds id to the set (fn_71005A7080)
    void fn_71005BFC20(unsigned int id);

    // the ids fn_71005BFC20 adds (the name is not the original's)
    std::unordered_set<unsigned int, std::hash<unsigned int>, std::equal_to<unsigned int>,
                       mm::mtl::StlAllocator<unsigned int> > m_ids;
    unsigned int pad_40;
    // the count at 0x2A of the party's object (fn_71005BFAB0 sets both; the names are not the original's)
    unsigned int m_restNum;   // 0x44
    unsigned int m_totalNum;  // 0x48
};
}  // namespace gf

#endif
