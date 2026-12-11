#ifndef CLASSES_GF_UNIT_71005BF9A0_H
#define CLASSES_GF_UNIT_71005BF9A0_H

#include <unordered_set>
#include "mm/mtl/StlAllocator.h"
#include "classes/gf/unit_710054C580.h"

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
// Switch 2 only: five tableless members of unit_71005BA290's property (TUnk_E3FD40), each built on a
// GfWaveBattleStateData; their constructors and destructors are this unit's. No symbol, RTTI or donor names them:
// each is named after its member in the property (the names are not the original's).
// at the property's 0x90 (0x20 bytes): the constructor sets 1.0f at 0xC and 0x10 and zeroes 0x14-0x1F
class WaveChrParams {
public:
    WaveChrParams();   // fn_71005BFC50
    ~WaveChrParams();  // fn_71005BFC90
    GfWaveBattleStateData m_countdown;
    unsigned char pad_10[0x10];
};
// at the property's 0xB0 (0x18 bytes, zeroed by the constructor; the destructor does nothing)
class WaveMoveWork {
public:
    WaveMoveWork();   // fn_71005BFDE0
    ~WaveMoveWork();  // fn_71005BFDF0
    unsigned char pad_0[0x18];
};
// at the property's 0xC8 (0x18 bytes)
class WaveStepTimer {
public:
    WaveStepTimer();   // fn_71005BFFF0
    ~WaveStepTimer();  // fn_71005C0000
    // steps it (in its range, unit_71005BF9A0); the property's fn_71005BBF80 calls it
    void fn_71005C0080();
    GfWaveBattleStateData m_countdown;
    unsigned char pad_10[0x8];
};
// at the property's 0xE0 (0x50 bytes): the constructor sets four Vec3::zero at 0x10-0x4C
class WaveVecTimer {
public:
    WaveVecTimer();   // fn_71005C00B0
    ~WaveVecTimer();  // fn_71005C0110
    GfWaveBattleStateData m_countdown;
    unsigned char pad_10[0x40];
};
// at the property's 0x150 (0x18 bytes): the constructor zeroes 0xC-0x13
class WaveSlowTimer {
public:
    WaveSlowTimer();   // fn_71005C02C0
    ~WaveSlowTimer();  // fn_71005C02F0
    // steps its countdown (GfWaveBattleStateData::fn_710055F360), then sets the party's game speed to 1
    // (GfWaveBattleGameSpeed::fn_710055F250); the property's pad listener calls it on pad disable
    void fn_71005C0370();
    GfWaveBattleStateData m_countdown;
    unsigned char pad_10[0x8];
};
}  // namespace gf

#endif
