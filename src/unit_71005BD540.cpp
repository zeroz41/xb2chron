// Switch 2 only: the wave-battle weapon property (GfComPropertyWaveWeapon) and the wave-battle enemy's combo balls
// (WaveComboBalls, WaveComboBall's step, WaveComboBallEffect); see their headers. No symbol, RTTI or donor names the
// classes or this unit.
#include "classes/gf/unit_71005BD540.h"
#include "classes/gf/WaveComboBalls.h"
#include "classes/gf/unit_71005B6980.h"
#include "classes/gf/unit_710054C580.h"
#include "classes/gf/GfAllocator.h"
#include "classes/fw/EffectManager.h"
#include "fw/UpdateInfo.h"
#include "classes/gf/GfObj.h"
#include "classes/gf/GfComSlot.h"
#include "classes/gf/GfComSound.h"
#include "classes/gf/GfDataBdat.h"
#include "classes/gf/DataParamAcc.h"
#include "gf/GfBdatId.h"
#include "mm/mtl/FixStr.h"
#include "plugin/Bdat.h"

namespace gf {

GfComPropertyWaveWeapon::GfComPropertyWaveWeapon() : m_animSpeed(0.0f), m_fade(this) {}

GfComPropertyWaveWeapon::~GfComPropertyWaveWeapon() {}

// the element that counters each element (0: none)
static const unsigned char s_counterAttr[9] = {0, 2, 1, 6, 5, 4, 3, 8, 7};  // the name is not the original's

WaveComboBalls::WaveComboBalls(GfComPropertyWaveEnemy* owner) : m_owner(owner) {
    m_balls.push_back(new (getAllocator(ALLOCATOR(0)), GF_NEW_FILE, GF_NEW_LINE, 8) WaveComboBall(this, m_owner));
    m_balls.push_back(new (getAllocator(ALLOCATOR(0)), GF_NEW_FILE, GF_NEW_LINE, 8) WaveComboBall(this, m_owner));
    m_balls.push_back(new (getAllocator(ALLOCATOR(0)), GF_NEW_FILE, GF_NEW_LINE, 8) WaveComboBall(this, m_owner));
}

WaveComboBalls::~WaveComboBalls() {
    for (WaveComboBall*& ball : m_balls) {
        if (ball != nullptr) {
            delete ball;
            ball = nullptr;
        }
    }
}

void WaveComboBalls::fn_71005BD7C0(const fw::UpdateInfo& info) {
    for (WaveComboBall* ball : m_balls) {
        ball->fn_71005BD810(info);
    }
}

void WaveComboBall::fn_71005BD810(const fw::UpdateInfo& info) {
    if (!m_effect->isActive()) {
        return;
    }
    m_effect->fn_71005BEBF0(info);
    const WaveComboBallParam& param = m_balls->m_param;
    float t = m_time / param.m_duration;
    if (t >= 1.0f) {
        unsigned char attr = m_effect->m_attr;
        m_effect->destroy();
        m_effect->clearAttr();
        m_owner->fn_71005B8CA0(attr);
        m_owner->fn_71005B92C0();
        m_level = 0;
        m_time = 0.0f;
        return;
    }
    m_time += info.m_deltaTime;
    if (m_time >= param.m_duration) {
        m_time = param.m_duration;
    }
    m_level = static_cast<int>(param.m_level * (1.0f - t) + t * 0.0f);
    if (!m_owner->fn_71005B8800()) {
        m_effect->destroy();
        m_effect->clearAttr();
    }
}

unsigned int WaveComboBalls::fn_71005BD940() {
    unsigned int attrs = 0;
    for (WaveComboBall* ball : m_balls) {
        if (ball->m_effect->isActive()) {
            attrs |= 1 << (ball->m_effect->m_attr - 1);
        }
    }
    return attrs;
}

unsigned char WaveComboBalls::fn_71005BDAA0(unsigned char attr) {
    return s_counterAttr[attr];
}

unsigned char WaveComboBalls::fn_71005BDAC0() {
    WaveComboBall* oldest = nullptr;
    float time = 0.0f;
    for (WaveComboBall* ball : m_balls) {
        if (ball->m_effect->isActive() && time <= ball->m_time) {
            oldest = ball;
            time = ball->m_time;
        }
    }
    if (oldest != nullptr) {
        return oldest->m_effect->m_attr;
    }
    return 0;
}

float WaveComboBalls::fn_71005BDC60() {
    WaveComboBall* oldest = nullptr;
    float time = 0.0f;
    for (WaveComboBall* ball : m_balls) {
        if (ball->m_effect->isActive() && time <= ball->m_time) {
            oldest = ball;
            time = ball->m_time;
        }
    }
    if (oldest != nullptr) {
        return static_cast<float>(oldest->m_level) / static_cast<float>(oldest->m_balls->m_param.m_level);
    }
    return 0.0f;
}

void WaveComboBalls::fn_71005BE0A0(bool show) {
    for (WaveComboBall* ball : m_balls) {
        WaveComboBallEffect* effect = ball->m_effect;
        if (show) {
            if (effect->m_handle == 0 && effect->m_hiddenAttr != 0) {
                effect->fn_71005BE210(effect->m_hiddenAttr);
                effect->m_hiddenAttr = 0;
            }
        } else if (effect->m_handle != 0 && effect->m_hiddenAttr == 0) {
            effect->m_hiddenAttr = effect->m_attr;
            effect->destroy();
        }
    }
}

WaveComboBallEffect::WaveComboBallEffect(GfComPropertyWaveEnemy* owner)
    : m_owner(owner), m_handle(0), m_position(mm::Vec3::zero), m_prevPosition(mm::Vec3::zero), m_tilt(0.0f),
      m_angle(0.0f), m_speed(0.0f), m_radius(0.0f), m_scale(0.0f), m_size(0.0f), m_height(0.0f), m_attr(0),
      m_hiddenAttr(0) {}

inline void WaveComboBallEffect::destroy() {
    if (fw::EffectManager* manager = fw::EffectManager::sys()) {
        manager->destroyComboBall(m_handle);
        m_handle = 0;
    }
}

WaveComboBallEffect::~WaveComboBallEffect() {
    destroy();
}

void WaveComboBallEffect::fn_71005BEAA0() {
    fw::EffectManager* manager = fw::EffectManager::sys();
    if (manager == nullptr) {
        return;
    }
    mm::mtl::FixStr<32> name;
    name.format("cmn_012_%03d", m_attr - 1);
    unsigned int handle = manager->create(name.m_str, nullptr, true);
    if (handle == 0) {
        return;
    }
    manager->setParam(handle, m_position, mm::Vec3::unit);
    GfComSound* sound = m_owner->getObj()->getComponent<GfComSound>(GFCOM_SLOT_SOUND);
    if (sound == nullptr) {
        return;
    }
    if (Bdat::getValCheckU8(GfDataBdat::getFP(BDAT_BTL_SE), "delivered", 1) == 0) {
        return;
    }
    DataParamAcc acc(m_owner->getObj()->m_handle);
    int saved = sound->getAttributeVariable();
    sound->setAttributeVariable(acc.getAttribute(-1, false));
    sound->playSe("btl_sys_031", 1.0f, m_position, false);
    sound->setAttributeVariable(saved);
}

}  // namespace gf
