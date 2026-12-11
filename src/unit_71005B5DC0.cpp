// Switch 2 only (Mercenaries Plus): the wave battle's hit components, its sound triggers and the wave enemy's
// trunk gauge and hop
#include "classes/gf/unit_71005B5DC0.h"
#include "classes/gf/unit_710054C580.h"
#include "classes/gf/unit_71005B6980.h"
#include "classes/gf/GfDataBdat.h"
#include "fw/Transform.h"
#include "fw/UpdateInfo.h"
#include "gf/GfBdatId.h"
#include "plugin/Bdat.h"

namespace gf {

GfComWaveHitBox::GfComWaveHitBox() : m_shape(nullptr) {
    m_param.m_position = mm::Vec3::zero;
    m_param.m_rotation = mm::Quat::identity;
    m_param.m_size = mm::Vec3::unit;
}

GfComWaveHitBox::~GfComWaveHitBox() {
    fn_71005B5C50(false);
}

void GfComWaveHitBox::fn_71005B5EB0(const mm::Vec3& size) {
    m_param.m_size = size;
    if (m_shape != nullptr) {
        m_shape->fn_7100541300(m_param);
    }
}

void GfComWaveHitBox::fn_71005B5EF0(const fw::Transform& transform) {
    m_param.m_position = transform.position;
    m_param.m_rotation = transform.rotation;
    if (m_shape != nullptr) {
        m_shape->fn_7100541300(m_param);
    }
}

void GfComWaveHitBox::fn_71005B5DA0(int owner) {
    m_shapeOwner = owner;
    if (m_shape != nullptr) {
        m_shape->m_owner = owner;
    }
}

void GfComWaveHitBox::fn_71005B5DB0(void* user) {
    m_user = user;
    if (m_shape != nullptr) {
        m_shape->m_user = user;
    }
}

void GfComWaveHitBox::fn_71005B5F80() {
    m_shape = mm::mtl::PtrSingleton<GfGameWaveBattle>::sys()->fn_710054D590()->m_hitWorld->fn_7100543E70();
    if (m_shape != nullptr) {
        m_shape->m_owner = m_shapeOwner;
        GfWaveBattleHitShape* shape = m_shape;
        shape->m_user = m_user;
        m_shape->fn_7100541300(m_param);
    }
}

void GfComWaveHitBox::fn_71005B5FF0() {
    mm::mtl::PtrSingleton<GfGameWaveBattle>::sys()->fn_710054D590()->m_hitWorld->fn_7100544110(m_shape);
}

void GfComWaveHitBox::fn_71005B6030() {
    m_shape = mm::mtl::PtrSingleton<GfGameWaveBattle>::sys()->fn_710054D590()->m_hitWorld->fn_7100543FC0();
    if (m_shape != nullptr) {
        m_shape->m_owner = m_shapeOwner;
        GfWaveBattleHitShape* shape = m_shape;
        shape->m_user = m_user;
        m_shape->fn_7100541300(m_param);
    }
}

void GfComWaveHitBox::fn_71005B60A0() {
    mm::mtl::PtrSingleton<GfGameWaveBattle>::sys()->fn_710054D590()->m_hitWorld->fn_7100544200(m_shape);
}

const mm::mtl::RTTI* GfComWaveHitBox::getRTTI() const {
    return &m_rtti;
}

GfComWaveHitCapsule::GfComWaveHitCapsule() : m_shape(nullptr) {
    m_param.m_position = mm::Vec3::zero;
    m_param.m_rotation = mm::Quat::identity;
    m_param.m_length = 2.0f;
    m_param.m_radius = 0.5f;
}

GfComWaveHitCapsule::~GfComWaveHitCapsule() {
    fn_71005B5C50(false);
}

void GfComWaveHitCapsule::fn_71005B61D0(float length) {
    m_param.m_length = length;
    if (m_shape != nullptr) {
        m_shape->fn_71005412C0(m_param);
    }
}

void GfComWaveHitCapsule::fn_71005B6200(float radius) {
    m_param.m_radius = radius;
    if (m_shape != nullptr) {
        m_shape->fn_71005412C0(m_param);
    }
}

void GfComWaveHitCapsule::fn_71005B5EF0(const fw::Transform& transform) {
    m_param.m_position = transform.position;
    m_param.m_rotation = transform.rotation;
    if (m_shape != nullptr) {
        m_shape->fn_71005412C0(m_param);
    }
}

void GfComWaveHitCapsule::fn_71005B5DA0(int owner) {
    m_shapeOwner = owner;
    if (m_shape != nullptr) {
        m_shape->m_owner = owner;
    }
}

void GfComWaveHitCapsule::fn_71005B5DB0(void* user) {
    m_user = user;
    if (m_shape != nullptr) {
        m_shape->m_user = user;
    }
}

void GfComWaveHitCapsule::fn_71005B5F80() {
    m_shape = mm::mtl::PtrSingleton<GfGameWaveBattle>::sys()->fn_710054D590()->m_hitWorld->fn_7100543EE0();
    if (m_shape != nullptr) {
        m_shape->m_owner = m_shapeOwner;
        GfWaveBattleHitShape* shape = m_shape;
        shape->m_user = m_user;
        m_shape->fn_71005412C0(m_param);
    }
}

void GfComWaveHitCapsule::fn_71005B5FF0() {
    mm::mtl::PtrSingleton<GfGameWaveBattle>::sys()->fn_710054D590()->m_hitWorld->fn_7100544160(m_shape);
}

void GfComWaveHitCapsule::fn_71005B6030() {
    m_shape = mm::mtl::PtrSingleton<GfGameWaveBattle>::sys()->fn_710054D590()->m_hitWorld->fn_7100544030();
    if (m_shape != nullptr) {
        m_shape->m_owner = m_shapeOwner;
        GfWaveBattleHitShape* shape = m_shape;
        shape->m_user = m_user;
        m_shape->fn_71005412C0(m_param);
    }
}

void GfComWaveHitCapsule::fn_71005B60A0() {
    mm::mtl::PtrSingleton<GfGameWaveBattle>::sys()->fn_710054D590()->m_hitWorld->fn_7100544250(m_shape);
}

const mm::mtl::RTTI* GfComWaveHitCapsule::getRTTI() const {
    return &m_rtti;
}

GfComWaveHitSphere::GfComWaveHitSphere() : m_shape(nullptr) {
    m_param.m_center = mm::Vec3::zero;
    m_param.m_radius = 0.5f;
}

GfComWaveHitSphere::~GfComWaveHitSphere() {
    fn_71005B5C50(false);
}

void GfComWaveHitSphere::fn_71005B6500(float radius) {
    m_param.m_radius = radius;
    if (m_shape != nullptr) {
        m_shape->fn_71005412D0(m_param);
    }
}

void GfComWaveHitSphere::fn_71005B5EF0(const fw::Transform& transform) {
    m_param.m_center = transform.position;
    if (m_shape != nullptr) {
        m_shape->fn_71005412D0(m_param);
    }
}

void GfComWaveHitSphere::fn_71005B5DA0(int owner) {
    m_shapeOwner = owner;
    if (m_shape != nullptr) {
        m_shape->m_owner = owner;
    }
}

void GfComWaveHitSphere::fn_71005B5DB0(void* user) {
    m_user = user;
    if (m_shape != nullptr) {
        m_shape->m_user = user;
    }
}

void GfComWaveHitSphere::fn_71005B5F80() {
    m_shape = mm::mtl::PtrSingleton<GfGameWaveBattle>::sys()->fn_710054D590()->m_hitWorld->fn_7100543F50();
    if (m_shape != nullptr) {
        m_shape->m_owner = m_shapeOwner;
        GfWaveBattleHitShape* shape = m_shape;
        shape->m_user = m_user;
        m_shape->fn_71005412D0(m_param);
    }
}

void GfComWaveHitSphere::fn_71005B5FF0() {
    mm::mtl::PtrSingleton<GfGameWaveBattle>::sys()->fn_710054D590()->m_hitWorld->fn_71005441B0(m_shape);
}

void GfComWaveHitSphere::fn_71005B6030() {
    m_shape = mm::mtl::PtrSingleton<GfGameWaveBattle>::sys()->fn_710054D590()->m_hitWorld->fn_71005440A0();
    if (m_shape != nullptr) {
        m_shape->m_owner = m_shapeOwner;
        GfWaveBattleHitShape* shape = m_shape;
        shape->m_user = m_user;
        m_shape->fn_71005412D0(m_param);
    }
}

void GfComWaveHitSphere::fn_71005B60A0() {
    mm::mtl::PtrSingleton<GfGameWaveBattle>::sys()->fn_710054D590()->m_hitWorld->fn_71005442A0(m_shape);
}

const mm::mtl::RTTI* GfComWaveHitSphere::getRTTI() const {
    return &m_rtti;
}

WaveSoundTrigger::WaveSoundTrigger() : m_listener(nullptr), m_kind(0), m_counting(false), m_ready(false), m_elapsed(0), m_count(1) {}

WaveSoundTrigger::~WaveSoundTrigger() {}

void WaveSoundTrigger::fn_71005B6750(unsigned char kind, int count, IWaveSoundListener* listener) {
    m_listener = listener;
    m_kind = kind;
    bool counting = count > 0;
    m_ready = !counting;
    m_counting = counting;
    m_elapsed = 0;
    m_count = count;
}

void WaveSoundTrigger::fn_71005B6780() {
    m_counting = false;
    m_ready = false;
    m_elapsed = 0;
}

void WaveSoundTrigger::fn_71005B6790() {
    m_counting = true;
}

void WaveSoundTrigger::fn_71005B67A0(int elapsed) {
    if (m_counting == true) {
        m_elapsed += elapsed;
        if (m_count <= m_elapsed) {
            m_listener->fn_71005BCDE0(m_kind);
            m_elapsed = m_count;
            m_counting = false;
            m_ready = true;
        }
    }
}

WaveTrunkGauge::WaveTrunkGauge() : m_max(0), m_last(0), m_value(0.0f), m_rate(0.0f), m_broken(false) {}

WaveTrunkGauge::~WaveTrunkGauge() {}

void WaveTrunkGauge::fn_71005B6830(unsigned short enemy) {
    m_last = m_max;
    m_value = 0.0f;
    m_broken = false;
    m_rate = static_cast<unsigned short>(Bdat::getValCheck(GfDataBdat::getFP(BDAT_MP_Common), "Value", 20, 2));
    unsigned int trunk =
        static_cast<unsigned short>(Bdat::getValCheck(GfDataBdat::getFP(BDAT_CHR_En_MP), "BodyTrunk", enemy, 2));
    m_max = trunk;
    m_last = trunk;
}

void WaveTrunkGauge::fn_71005B68B0(const fw::UpdateInfo& info) {
    if (m_broken == true) {
        if (m_value / m_rate >= 1.0f) {
            m_last = m_max;
            m_value = 0.0f;
            m_broken = false;
        } else {
            m_value += info.m_deltaTime;
            if (m_value >= m_rate) {
                m_value = m_rate;
            }
        }
    }
}

void WaveTrunkGauge::fn_71005B6900(int damage) {
    if (!m_broken) {
        m_last -= damage;
        if (m_last <= 0) {
            m_last = 0;
            m_broken = true;
        }
    }
}

WaveHop::WaveHop()
    : m_offset(mm::Vec3::zero), m_height(0.0f), m_speed(0.0f), m_time(0.0f), m_topTime(0.0f), m_ground(0.0f),
      m_pastTop(false), m_landed(false), m_paused(false), m_active(false) {
    m_gravity = -9.81f;
}

mm::mtl::RTTI GfComWaveHitBox::m_rtti("", &GfComWaveHit::m_rtti, nullptr);
mm::mtl::RTTI GfComWaveHitCapsule::m_rtti("", &GfComWaveHit::m_rtti, nullptr);
mm::mtl::RTTI GfComWaveHitSphere::m_rtti("", &GfComWaveHit::m_rtti, nullptr);

}  // namespace gf
