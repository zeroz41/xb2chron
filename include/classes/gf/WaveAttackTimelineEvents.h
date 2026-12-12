#ifndef CLASSES_GF_WAVEATTACKTIMELINEEVENTS_H
#define CLASSES_GF_WAVEATTACKTIMELINEEVENTS_H

#include "classes/gf/unit_71005AB9F0.h"
#include "classes/gf/unit_7100639270.h"
#include "classes/gf/unit_7100638130.h"
#include "classes/gf/GfAllocator.h"

namespace gf {
// The two kinds of event WaveAttackTimeline makes (only unit_71005AB9F0 includes this). They are the timeline's own,
// file-local: their tables are reached directly (the address point folded into the reference), not through the GOT
// as a shared inline class's are, and no symbol names them. Their functions are inline, emitted with their tables
// after the timeline's in the unit.
namespace {

// the event's states (the names are not the original's)
enum {
    WAVE_ATTACK_EVENT_WAIT = 0,  // until the range crosses m_start
    WAVE_ATTACK_EVENT_END = 1,   // the range crossed m_end: the next step ends it
    WAVE_ATTACK_EVENT_DONE = 2,
};

// Switch 2 only (Mercenaries Plus): an attack's hit event with a fourth id (0x38 bytes, table lbl_7100E3EE28): when
// the range crosses m_start it has the listener fill a WaveAttackHitInfo and shoots a projectile with it, kept
// through m_ref until the range crosses m_end. Its functions are inline: they follow the timeline's in the unit,
// emitted with its table (the class and field names are not the original's).
class WaveAttackBulletEvent : public WaveAttackEvent {
public:
    WaveAttackBulletEvent(unsigned int bulletId, unsigned int row, unsigned int index, unsigned int count,
                          float start, float end, IWaveAttackHitListener* listener)
        : m_state(WAVE_ATTACK_EVENT_WAIT), m_bulletId(bulletId), m_row(row), m_index(index), m_count(count),
          m_start(start), m_end(end), m_listener(listener) {}
    // fn_71005ABFC0 (D0: fn_71005AC060)
    virtual ~WaveAttackBulletEvent() {
        if (m_ref) {
            m_ref->fn_710063AAD0(false);
            m_ref = nullptr;
        }
    }
    // fn_71005AC100
    virtual void update(const WaveAttackTimeRange& range) {
        switch (m_state) {
        case WAVE_ATTACK_EVENT_WAIT:
            if (range.m_prev < m_start && m_start <= range.m_now) {
                float time = range.m_now - m_start;
                WaveAttackHitInfo info;
                m_listener->fn_71005B13A0(time, m_bulletId, m_row, m_index, m_count, &info);
                m_ref = new (getAllocator(ALLOCATOR(0)), GF_NEW_FILE, GF_NEW_LINE, 8) GfWaveBattleProjectileRef;
                new (getAllocator(ALLOCATOR(0)), GF_NEW_FILE, GF_NEW_LINE, 8) GfWaveBattleProjectile(info, m_ref);
            }
            if (range.m_prev < m_end && m_end <= range.m_now) {
                m_state = WAVE_ATTACK_EVENT_END;
            }
            break;
        case WAVE_ATTACK_EVENT_END:
            if (m_ref) {
                m_ref->fn_710063AAD0(false);
                m_ref = nullptr;
            }
            m_state = WAVE_ATTACK_EVENT_DONE;
            break;
        }
        if (m_ref) {
            m_ref->fn_710063AAD0(range.m_looped);
        }
    }

    int m_state;                     // 0x8
    // 0xC..0x18: what the listener is told (PlayerStateAttack's entry: the MP row's "BulletID", the row, its index in
    // the arts' rows and its m_count; the names follow that caller)
    unsigned int m_bulletId;  // 0xC
    unsigned int m_row;       // 0x10
    unsigned int m_index;     // 0x14
    unsigned int m_count;     // 0x18
    float m_start;                   // 0x1C
    float m_end;                     // 0x20
    IWaveAttackHitListener* m_listener;  // 0x28
    mm::mtl::IntrusivePtr<GfWaveBattleProjectileRef> m_ref;  // 0x30: the projectile shot
};

// Switch 2 only (Mercenaries Plus): an attack's hit event without a fourth id (0x30 bytes, table lbl_7100E3EE70):
// when the range crosses m_start it has the listener fill a GfWaveBattleAttackParam and makes the attack from it
// (fn_7100638130), stepped each step and deleted the step after the range crosses m_end (the class and field names
// are not the original's).
class WaveAttackHitEvent : public WaveAttackEvent {
public:
    WaveAttackHitEvent(unsigned int row, unsigned int index, unsigned int count, float start, float end,
                       IWaveAttackHitListener* listener)
        : m_state(WAVE_ATTACK_EVENT_WAIT), m_row(row), m_index(index), m_count(count), m_start(start), m_end(end), m_listener(listener),
          m_attack(nullptr) {}
    // fn_71005AC320 (D0: fn_71005AC330)
    virtual ~WaveAttackHitEvent() {
        fn_71006381F0(m_attack);
    }
    // fn_71005AC370
    virtual void update(const WaveAttackTimeRange& range) {
        switch (m_state) {
        case WAVE_ATTACK_EVENT_WAIT:
            if (range.m_prev < m_start && m_start <= range.m_now) {
                float time = range.m_now - m_start;
                GfWaveBattleAttackParam param;
                m_listener->fn_71005B1360(time, m_row, m_index, m_count, &param);
                m_attack = fn_7100638130(param);
            }
            if (range.m_prev < m_end && m_end <= range.m_now) {
                m_state = WAVE_ATTACK_EVENT_END;
            }
            break;
        case WAVE_ATTACK_EVENT_END:
            fn_71006381F0(m_attack);
            m_state = WAVE_ATTACK_EVENT_DONE;
            break;
        }
        if (m_attack != nullptr) {
            m_attack->fn_7100637FF0(range.m_delta);
        }
    }

    int m_state;                         // 0x8
    // 0xC..0x14: what the listener is told (EnemyStateAttackUpdate's entry: the MP_En_Skill row, its index, 0)
    unsigned int m_row;    // 0xC
    unsigned int m_index;  // 0x10
    unsigned int m_count;  // 0x14
    float m_start;                       // 0x18
    float m_end;                         // 0x1C
    IWaveAttackHitListener* m_listener;  // 0x20
    GfWaveBattleAttack* m_attack;        // 0x28
};

}  // namespace
}  // namespace gf

#endif
