#ifndef CLASSES_GF_UNIT_71005AB9F0_H
#define CLASSES_GF_UNIT_71005AB9F0_H

#include "mm/mtl/Vector.h"

namespace mm { namespace mtl { class IAllocator; } }

namespace gf {
// the 0x200-byte description of a projectile hit, constructed by fn_710063BE30 (unit_710063AAD0) for each hit with a
// fourth id, filled by fn_710063B470 (its attack part, a GfWaveBattleAttackParam, at 0x140) and handed to the wave
// projectile's constructor (fn_7100639270; the name is not the original's)
class WaveAttackHitInfo;
// what a hit without a fourth id is filled into (constructed by fn_71006391E0, made an attack by fn_7100638130)
struct GfWaveBattleAttackParam;

// Switch 2 only (Mercenaries Plus): who an attack's hit events report to (the attack state: PlayerStateAttack's and
// PlayerStateSpecialArtsAttack's base at 0x18 hand the hit on to the wave battle's attack functions fn_71006389A0 and
// fn_710063B470). No symbol, RTTI or donor names it; its slots are named after PlayerStateAttack's overrides (the
// name is not the original's).
class IWaveAttackHitListener {
public:
    virtual ~IWaveAttackHitListener() {}  // slots 0/1
    // slot 2: a hit of the event kind without a fourth id (table lbl_7100E3EE70, fn_71005AC370: fills param, then
    // makes the attack from it)
    virtual void fn_71005B1360(float time, unsigned int a, unsigned int b, unsigned int c,
                               GfWaveBattleAttackParam* param) = 0;
    // slot 3: a hit of the event kind with a fourth id (table lbl_7100E3EE28, fn_71005AC100)
    virtual void fn_71005B13A0(float time, unsigned int a, unsigned int b, unsigned int c, unsigned int d,
                               WaveAttackHitInfo* info) = 0;
};

// Switch 2 only (Mercenaries Plus): what an attack's events get each step, the animation time range they are
// checked against (fn_71005ABC00 fills it on the stack; the names are not the original's)
struct WaveAttackTimeRange {
    float m_prev;  // the previous step's time (-1 when the animation was restarted)
    float m_now;
    float m_delta;
    bool m_looped;
};

// Switch 2 only (Mercenaries Plus): one timed event of an attack (the two kinds fn_71005ABCC0 and fn_71005ABE40 make
// have tables lbl_7100E3EE28 and lbl_7100E3EE70: a hit with or without a fourth id, told to the attack's hit
// listener when the time range crosses its start). No symbol, RTTI or donor names it (the name is not the
// original's).
class WaveAttackEvent {
public:
    virtual ~WaveAttackEvent() {}                                // slots 0/1
    virtual void update(const WaveAttackTimeRange& range) = 0;  // slot 2
};

// Switch 2 only (Mercenaries Plus): an attack's timed events (0x30 bytes), stepped with the animation's time. The wave
// player's attack states (PlayerStateAttack at 0x58, PlayerStateSpecialArtsAttack at 0x48) and a wave enemy state
// (unit_71005AD8F0's, at 0x38) embed one. No symbol, RTTI or donor names it (the class, member and field names are
// not the original's).
class WaveAttackTimeline {
public:
    // what the list holds: an owner of one event, allocated on its own (deleted with its 8 bytes)
    struct Entry {
        ~Entry() { delete m_event; }
        WaveAttackEvent* m_event;
    };

    WaveAttackTimeline(mm::mtl::IAllocator* allocator);  // fn_71005AB9F0
    ~WaveAttackTimeline();                                // fn_71005ABAA0
    // deletes every event
    void fn_71005ABB60();
    // steps the events to the attack's time: hands each one the range from m_time to time (m_looped when it went back
    // or stood still) and keeps time in m_time; the first forward step while m_restart is set hands -1..0 instead and
    // keeps 0 (the attack states' steps call it with their m_time)
    void fn_71005ABC00(float time);
    // adds an event over [start, end) that reports a hit with a fourth id (a, b, c, d) to listener (table
    // lbl_7100E3EE28; PlayerStateAttack's entry passes the MP row's "BulletID", the row, its index and m_count, the
    // range from its "ColliderBeginTime" and "ColliderLifeTime")
    void fn_71005ABCC0(float start, float end, unsigned int a, unsigned int b, unsigned int c, unsigned int d,
                       IWaveAttackHitListener* listener);
    // the same without a fourth id (table lbl_7100E3EE70)
    void fn_71005ABE40(float start, float end, unsigned int a, unsigned int b, unsigned int c,
                       IWaveAttackHitListener* listener);

    mm::mtl::IAllocator* m_allocator;  // 0x0: the events' memory
    mm::mtl::Vector<Entry*> m_entries;  // 0x8
    float m_time;                       // 0x28: the last step's animation time
    bool m_restart;                     // 0x2C: set until the first step
};
}  // namespace gf

#endif
