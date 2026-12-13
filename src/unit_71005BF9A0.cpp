#include "gf/FileStaticVec3.h"
#include "classes/gf/unit_71005BF9A0.h"
#include "classes/gf/GfAllocatorManager.h"
#include "mm/Math.h"
#include "classes/gf/unit_71005BD540.h"
#include "classes/gf/GfObj.h"
#include "classes/gf/SCOM_OBJ_VFADE.h"
#include "gf/GfObjAcc.h"
#include "gf/GfObjUtil.h"
#include "gf/GfVolumeFade.h"
#include "fw/UpdateInfo.h"

namespace gf {

TUnk_E3FF08::TUnk_E3FF08()
    : m_ids(mm::mtl::StlAllocator<unsigned int>(getAllocator(ALLOCATOR(0)))), m_targetValue(0), m_restNum(0), m_totalNum(0) {}

TUnk_E3FF08::~TUnk_E3FF08() {}

void TUnk_E3FF08::fn_71005BFAB0() {
    GfWaveBattleDefense* defense = GfGameWaveBattle::sys()->fn_710054D590()->m_objective->m_defense;
    if (defense != nullptr) {
        m_targetValue = defense->m_hate;
        m_restNum = m_totalNum = defense->m_objHp;
    }
}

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

WaveWeaponFade::WaveWeaponFade(GfComPropertyWaveWeapon* owner)
    : m_owner(owner), m_alphaFading(false), m_alphaIn(false), m_alphaDuration(0.0f), m_alphaTime(0.0f),
      m_alphaTo(0.0f), m_alphaFrom(0.0f), m_volumeFading(false), m_volumeIn(false), m_volumeDuration(0.0f),
      m_volumeTime(0.0f), m_volumeTo(0.0f), m_volumeFrom(0.0f), m_effectType(VFEFF(0)) {}

WaveWeaponFade::~WaveWeaponFade() {}

void WaveWeaponFade::fn_71005C0430(const fw::UpdateInfo& info) {
    if (m_alphaFading == true) {
        GfObjAcc acc(m_owner->getObj());
        if (acc.m_obj != nullptr) {
            if (m_alphaDuration > 1e-6f && mm::fabs(m_alphaTo - m_alphaFrom) >= 1e-6f) {
                float time = info.m_deltaTime + m_alphaTime;
                m_alphaTime = time > m_alphaDuration ? m_alphaDuration : time;
                float rate = m_alphaTime / m_alphaDuration;
                acc.setAlphaNormal(m_alphaTo * rate + m_alphaFrom * (1.0f - rate));
                if (!(m_alphaTime < m_alphaDuration)) {
                    m_alphaFading = false;
                }
            } else {
                acc.setAlphaNormal(m_alphaTo);
                m_alphaFading = false;
            }
        }
    }
    fn_71005C0510(info);
}

void WaveWeaponFade::fn_71005C0510(const fw::UpdateInfo& info) {
    if (m_volumeFading == true) {
        GF_OBJ_HANDLE* handle = m_owner->getObj()->m_handle;
        if (GfObjUtil::isValid(handle) && GfObjUtil::isUpdate(handle)) {
            GfVolumeFade* fade = GfObjUtil::getVolumeFade(handle);
            if (fade != nullptr) {
                GfObjUtil::setVolumeFadeUserFlag(handle, true);
                fade->setEffectType(m_effectType);
                if (m_volumeDuration > 1e-6f && mm::fabs(m_volumeTo - m_volumeFrom) >= 1e-6f) {
                    float time = info.m_deltaTime + m_volumeTime;
                    m_volumeTime = time > m_volumeDuration ? m_volumeDuration : time;
                    float rate = m_volumeTime / m_volumeDuration;
                    fade->setFadeRatio(VFACC(4), VFPARTS(-1), m_volumeTo * rate + m_volumeFrom * (1.0f - rate));
                    if (!(m_volumeTime < m_volumeDuration)) {
                        GfObjUtil::setVolumeFadeUserFlag(handle, false);
                        m_volumeFading = false;
                    }
                } else {
                    fade->setFadeRatio(VFACC(4), VFPARTS(-1), m_volumeTo);
                    GfObjUtil::setVolumeFadeUserFlag(handle, false);
                    m_volumeFading = false;
                }
            }
        }
    }
}

void WaveWeaponFade::fn_71005C06E0(float duration, bool in, int kind) {
    if (m_volumeFading == true && m_volumeIn == in) {
        return;
    }
    VFEFF effect = fn_7100647F40(VFEFF(kind), m_owner->getObj()->m_handle);
    if (effect == 0) {
        return;
    }
    GfObjAcc acc(m_owner->getObj());
    GfVolumeFade* fade = GfObjUtil::getVolumeFade(m_owner->getObj()->m_handle);
    m_effectType = effect;
    m_volumeIn = in;
    m_volumeDuration = duration;
    m_volumeFading = true;
    m_volumeTime = 0.0f;
    m_volumeTo = in ? 1.0f : 0.0f;
    m_volumeFrom = fade->getFadeRatio(VFACC(4), VFPARTS(-1));
}

}  // namespace gf
