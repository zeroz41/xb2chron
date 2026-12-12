#ifndef CLASSES_GF_UNIT_71005BF9A0_H
#define CLASSES_GF_UNIT_71005BF9A0_H

#include <unordered_set>
#include "mm/mtl/StlAllocator.h"
#include "classes/gf/unit_710054C580.h"

namespace fw { class Transform; class UpdateInfo; }
namespace gf { class GfComPropertyWaveWeapon; enum VFEFF : int; }  // unit_71005BD540.h, gf/GfVolumeFade.h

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
    // 0x40: the count at 0x28 of the party's object (fn_71005BFAB0): the value EnemyStateBattle's target pick
    // (fn_71005ADC20) compares with the party members' (the name is not the original's)
    int m_targetValue;
    // the count at 0x2A of the party's object (fn_71005BFAB0 sets both; the names are not the original's)
    unsigned int m_restNum;   // 0x44
    unsigned int m_totalNum;  // 0x48
};
// Switch 2 only: five tableless members of unit_71005BA290's property (TUnk_E3FD40), each built on a
// GfWaveBattleStateData; their constructors and destructors are this unit's. No symbol, RTTI or donor names them:
// each is named after its member in the property (the names are not the original's).
// at the property's 0x90 (0x20 bytes): a value that falls by m_rate a second between m_min and m_max, with a bonus
// while its countdown runs (fn_71005BA6E0 sets it up from six GfBdatChrBlMP values)
class WaveChrParams {
public:
    WaveChrParams();   // fn_71005BFC50
    ~WaveChrParams();  // fn_71005BFC90
    // sets it up: the value, its bounds, its fall a second, the bonus and the countdown's duration
    void fn_71005BFCA0(float value, float min, float max, float rate, float bonus, float duration);
    // the value falls by the rate over dt (kept within the bounds); the countdown steps and stops once finished
    void fn_71005BFCC0(float dt);
    // adds count to the value (kept within the bounds)
    void fn_71005BFD30(int count);
    // the value, with the bonus while the countdown runs or has finished, kept within the bounds, as an int
    int fn_71005BFD60() const;
    // whether the countdown runs or has finished
    bool fn_71005BFDA0() const;
    // restarts the countdown when it has a duration
    void fn_71005BFDC0();

    GfWaveBattleStateData m_countdown;
    // (the names below are not the original's)
    float m_rate;   // 0xC: 1 from the constructor
    float m_max;    // 0x10: 1 from the constructor
    float m_min;    // 0x14
    float m_bonus;  // 0x18
    float m_value;  // 0x1C
};
// at the property's 0xB0 (0x18 bytes, zeroed by the constructor; the destructor does nothing): fn_71005BFE10 drops
// the battle's ether cubes (GfBdatMP 0x1FC's EtherCube1/2 ID, Min and Max columns) every m_interval[i] calls, at most
// m_dropMax[i] times; i is fn_71005BFE10's bool
class WaveMoveWork {
public:
    WaveMoveWork();   // fn_71005BFDE0
    ~WaveMoveWork();  // fn_71005BFDF0
    // sets the intervals and the limits and clears the counts
    void fn_71005BFE00(int interval, int interval2, int dropMax, int dropMax2);
    // counts a call of kind second; every m_interval[second] calls, while under m_dropMax[second], drops ether cubes
    // at from's position (the EtherCube rows for role and kind); the property's fn_71005BC1D0 calls it
    void fn_71005BFE10(const fw::Transform& from, unsigned char role, bool second);
    // (the names below are not the original's)
    int m_dropCount;    // 0x0: the drops so far
    int m_tick;         // 0x4: the calls since the last drop
    int m_interval[2];  // 0x8
    int m_dropMax[2];   // 0x10
};
// at the property's 0xC8 (0xC bytes: the countdown only)
class WaveStepTimer {
public:
    WaveStepTimer();   // fn_71005BFFF0
    ~WaveStepTimer();  // fn_71005C0000
    // whether the countdown runs or has finished
    bool fn_71005C0010() const;
    // the countdown steps and stops once finished
    void fn_71005C0030(float dt);
    // restarts the countdown for duration when less than that is left (it compares s0, a float argument); the
    // property's fn_71005BBF80 calls it
    void fn_71005C0080(float duration);
    // stops the countdown
    void fn_71005C00A0();
    GfWaveBattleStateData m_countdown;
};
// at the property's 0xE0 (0x50 bytes): a move over the countdown's duration from a start speed, slowing evenly to
// a stop
class WaveVecTimer {
public:
    WaveVecTimer();   // fn_71005C00B0
    ~WaveVecTimer();  // fn_71005C0110
    // whether the countdown runs or has finished
    bool fn_71005C0120() const;
    // moves by dt while the countdown runs or has finished (m_step the move, zero otherwise); stops once finished
    void fn_71005C0140(float dt);
    // starts a move of distance along direction over time (nothing without a time)
    void fn_71005C0220(const mm::Vec3& direction, float distance, float time);
    // clears the step and stops the countdown
    void fn_71005C02A0();

    GfWaveBattleStateData m_countdown;
    // (the names below are not the original's)
    mm::Vec3 m_step;          // 0x10: the move of the last fn_71005C0140
    mm::Vec3 m_position;      // 0x20
    mm::Vec3 m_velocity;      // 0x30
    mm::Vec3 m_acceleration;  // 0x40
};
// at the property's 0x150 (0x14 bytes): a slowdown of the party's game speed for a while
class WaveSlowTimer {
public:
    WaveSlowTimer();   // fn_71005C02C0
    ~WaveSlowTimer();  // fn_71005C02F0
    // sets the speed and the duration
    void fn_71005C0300(float speed, float duration);
    // the countdown steps; once finished it stops and the party's game speed goes back to 1
    void fn_71005C0310(float dt);
    // steps its countdown (GfWaveBattleStateData::fn_710055F360), then sets the party's game speed to 1
    // (GfWaveBattleGameSpeed::fn_710055F250); the property's pad listener calls it on pad disable
    void fn_71005C0370();
    // sets the party's game speed to m_speed (GfWaveBattleGameSpeed::fn_710055F290) and starts the countdown
    void fn_71005C03B0();
    GfWaveBattleStateData m_countdown;
    // (the names below are not the original's)
    float m_speed;     // 0xC
    float m_duration;  // 0x10
};
// Switch 2 only: a tableless 0x38-byte member of the wave-battle weapon property (GfComPropertyWaveWeapon, at 0x40):
// fades of the object's alpha (GfObjAcc::setAlphaNormal) and of its volume fade (GfVolumeFade::setFadeRatio) in or
// out over a duration. Its constructor (fn_71005C0400) zeroes it; the destructor (fn_71005C0420) does nothing;
// GfComBehaviorWavePlayer::procAnimCallback starts the fades. No symbol, RTTI or donor names it or its members (the
// names are not the original's).
class WaveWeaponFade {
public:
    explicit WaveWeaponFade(GfComPropertyWaveWeapon* owner);  // fn_71005C0400
    ~WaveWeaponFade();                                         // fn_71005C0420
    // one step of the alpha fade (cleared when done), then fn_71005C0510
    void fn_71005C0430(const fw::UpdateInfo& info);
    // one step of the volume fade (the object's volume fade user flag is set while it runs)
    void fn_71005C0510(const fw::UpdateInfo& info);
    // starts an alpha fade to 1 (in) or 0 over duration from the object's alpha, unless one to the same end runs
    // (kind is not read; GfComBehaviorWavePlayer::procAnimCallback passes it as to fn_71005C06E0)
    void fn_71005C0640(float duration, bool in, int kind);
    // starts a volume fade to 1 (in) or 0 over duration with the effect type fn_7100647F40 picks for kind, unless one
    // to the same end runs
    void fn_71005C06E0(float duration, bool in, int kind);

    GfComPropertyWaveWeapon* m_owner;  // 0x0
    bool m_alphaFading;      // 0x8
    bool m_alphaIn;          // 0x9
    float m_alphaDuration;   // 0xC
    float m_alphaTime;       // 0x10
    float m_alphaTo;         // 0x14
    float m_alphaFrom;       // 0x18
    bool m_volumeFading;     // 0x1C
    bool m_volumeIn;         // 0x1D
    float m_volumeDuration;  // 0x20
    float m_volumeTime;      // 0x24
    float m_volumeTo;        // 0x28
    float m_volumeFrom;      // 0x2C
    VFEFF m_effectType;      // 0x30
};
}  // namespace gf

#endif
