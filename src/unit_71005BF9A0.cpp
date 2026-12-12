#include "gf/FileStaticVec3.h"
#include "classes/gf/unit_71005BF9A0.h"
#include "classes/gf/GfAllocatorManager.h"
#include "mm/Math.h"

namespace gf {

TUnk_E3FF08::TUnk_E3FF08()
    : m_ids(mm::mtl::StlAllocator<unsigned int>(getAllocator(ALLOCATOR(0)))), m_targetValue(0), m_restNum(0), m_totalNum(0) {}

TUnk_E3FF08::~TUnk_E3FF08() {}

bool TUnk_E3FF08::fn_71005BFB00(unsigned int id) const {
    return m_ids.find(id) != m_ids.end();
}

void TUnk_E3FF08::fn_71005BFC20(unsigned int id) {
    m_ids.insert(id);
}

WaveChrParams::WaveChrParams() : m_rate(1.0f), m_max(1.0f), m_min(0.0f), m_bonus(0.0f), m_value(0.0f) {}

WaveChrParams::~WaveChrParams() {}

void WaveChrParams::fn_71005BFCA0(float value, float min, float max, float rate, float bonus, float duration) {
    m_value = value;
    m_min = min;
    m_max = max;
    m_rate = rate;
    m_bonus = bonus;
    m_countdown.m_duration = duration;
}

void WaveChrParams::fn_71005BFCC0(float dt) {
    m_value = mm::clamp(m_value - m_rate * dt, m_min, m_max);
    m_countdown.fn_710055F370(dt);
    if (m_countdown.m_finished == true) {
        m_countdown.fn_710055F360();
    }
}

void WaveChrParams::fn_71005BFD30(int count) {
    m_value = mm::clamp(m_value + count, m_min, m_max);
}

int WaveChrParams::fn_71005BFD60() const {
    float value = m_value;
    if (fn_71005BFDA0()) {
        value += m_bonus;
    }
    return mm::clamp(value, m_min, m_max);
}

bool WaveChrParams::fn_71005BFDA0() const { return m_countdown.m_finished || m_countdown.m_running; }

void WaveChrParams::fn_71005BFDC0() {
    if (m_countdown.m_duration > 0.0f) {
        m_countdown.fn_710055F2F0();
    }
}

WaveMoveWork::WaveMoveWork() : m_dropCount(0), m_tick(0), m_interval(), m_dropMax() {}

WaveMoveWork::~WaveMoveWork() {}

void WaveMoveWork::fn_71005BFE00(int interval, int interval2, int dropMax, int dropMax2) {
    m_dropCount = 0;
    m_tick = 0;
    m_interval[0] = interval;
    m_interval[1] = interval2;
    m_dropMax[0] = dropMax;
    m_dropMax[1] = dropMax2;
}

WaveStepTimer::WaveStepTimer() {}

WaveStepTimer::~WaveStepTimer() {}

bool WaveStepTimer::fn_71005C0010() const { return m_countdown.m_finished || m_countdown.m_running; }

void WaveStepTimer::fn_71005C0030(float dt) {
    m_countdown.fn_710055F370(dt);
    if (m_countdown.m_finished == true) {
        m_countdown.fn_710055F360();
    }
}

void WaveStepTimer::fn_71005C0080(float duration) {
    if (duration > 0.0f && m_countdown.m_duration - m_countdown.m_time < duration) {
        m_countdown.fn_710055F310(duration);
    }
}

void WaveStepTimer::fn_71005C00A0() { m_countdown.fn_710055F360(); }

WaveVecTimer::WaveVecTimer()
    : m_step(mm::Vec3::zero), m_position(mm::Vec3::zero), m_velocity(mm::Vec3::zero),
      m_acceleration(mm::Vec3::zero) {}

WaveVecTimer::~WaveVecTimer() {}

bool WaveVecTimer::fn_71005C0120() const { return m_countdown.m_finished || m_countdown.m_running; }

void WaveVecTimer::fn_71005C02A0() {
    m_step = mm::Vec3::zero;
    m_countdown.fn_710055F360();
}

WaveSlowTimer::WaveSlowTimer() : m_speed(0.0f), m_duration(0.0f) {}

WaveSlowTimer::~WaveSlowTimer() {}

void WaveSlowTimer::fn_71005C0300(float speed, float duration) {
    m_speed = speed;
    m_duration = duration;
}

void WaveSlowTimer::fn_71005C0310(float dt) {
    m_countdown.fn_710055F370(dt);
    if (m_countdown.m_finished == true) {
        m_countdown.fn_710055F360();
        GfGameWaveBattle::sys()->fn_710054D590()->m_gameSpeed->fn_710055F250(1);
    }
}

void WaveSlowTimer::fn_71005C0370() {
    m_countdown.fn_710055F360();
    GfGameWaveBattle::sys()->fn_710054D590()->m_gameSpeed->fn_710055F250(1);
}

void WaveSlowTimer::fn_71005C03B0() {
    GfGameWaveBattle::sys()->fn_710054D590()->m_gameSpeed->fn_710055F290(m_speed, 1);
    m_countdown.fn_710055F310(m_duration);
}

}  // namespace gf
