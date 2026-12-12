#include "gf/FileStaticVec3.h"
// Switch 2 only (Mercenaries Plus): WaveAttackSeList's step (see classes/gf/unit_71005AC750.h), then a wave battle
// enemy's attack begin state (EnemyStateAttackBegin; see classes/gf/unit_71005ACA80.h).
// Split note: the SE list's step belongs to unit_71005AC750's TU (0x71005ACB50 is the vector length-error helper the
// SE list's add calls), so unit_71005AC750 should run to 0x71005ACB70, where this state's code starts.
#include "classes/gf/unit_71005AC750.h"
#include "classes/gf/unit_71005ACA80.h"
#include "classes/gf/unit_71005AC450.h"
#include "classes/gf/GfComBehaviorWaveEnemy.h"
#include "classes/gf/unit_71005B6980.h"
#include "classes/gf/GfBdatMP.h"
#include "classes/gf/GfComAsm.h"
#include "classes/gf/GfComSlot.h"
#include "classes/gf/GfDataBdat.h"
#include "classes/gf/GfObj.h"
#include "classes/gf/WaveChrData.h"
#include "fw/UpdateInfo.h"
#include "mm/mtl/FixStr.h"
#include "plugin/Bdat.h"

namespace gf {

void WaveAttackSeList::fn_71005ACA80(float time) {
    float delta = time - m_time;
    m_time = time;
    if (m_ses.empty() || delta == 0.0f) {
        return;
    }
    for (WaveAttackSe* se : m_ses) {
        if (se->m_disabled) {
            continue;
        }
        float now = m_time;
        if (se->m_start <= now && se->m_start > now - delta) {
            se->m_player->fn_71005B13E0(se->m_name.m_str, se->m_rate);
            se->m_start += se->m_volume;
        }
        if (se->m_end <= now) {
            se->m_disabled = true;
        }
    }
}

EnemyStateAttackBegin::EnemyStateAttackBegin() : m_asm(nullptr), m_property(nullptr), m_ended(false) {}

EnemyStateAttackBegin::~EnemyStateAttackBegin() {}

void EnemyStateAttackBegin::fn_71005ACC00(GfComBehaviorWaveEnemy* owner, ai::State* prev) {
    m_property = owner->getObj()->findComponent<GfComPropertyWaveEnemy>(GFCOM_SLOT_PROPERTY);
    m_property->m_flags |= 0x8;
    m_property->m_flags &= ~0x4u;
    m_property->m_flags &= ~0x10u;
    m_asm = owner->getObj()->getComponent<GfComAsm>(GFCOM_SLOT_ANIM);
    GfComPropertyWaveEnemy* property = m_property;
    unsigned int first;
    unsigned int last;
    mm::mtl::FixStr<32> anim;
    const char* name = anim.format("C_arts_%02d_00", property->m_actIndex).m_str;
    if (m_asm->fn_710057C850(name, static_cast<AnimLayer>(0))) {
        m_asm->execCmd(name, static_cast<AnimLayer>(0));
    } else {
        name = anim.format("S_arts_%02d_00", property->m_actIndex).m_str;
        m_asm->setState(name, static_cast<AnimLayer>(0));
    }

    m_property->fn_71005B79C0(property->m_actIndex, &first, &last);
    unsigned char* fp = GfDataBdat::getFP(BDAT_MP_Common);
    GfBdatMP* bdat = GfBdatMP::sys();
    for (unsigned int id = first; id <= last; id++) {
        if (bdat->fn_7100238630(id) > 0.0f) {
            m_property->m_reservedA = 3;
            break;
        }
        unsigned short distance = Bdat::getValCheckU16(fp, "Value", 46);
        float knockBack = bdat->fn_7100238610(id);
        float duration = bdat->fn_7100238620(id);
        if (distance * 0.01f <= knockBack && duration > 0.0f) {
            m_property->m_reservedA = 2;
            break;
        }
    }

    unsigned char se = Bdat::getValCheckU8(GfDataBdat::getFP(6), "SeNum", property->m_artsId);
    if (se != 0) {
        WaveChrData* chrData = m_property->m_chrData;
        float volume = Bdat::getValCheckU16(fp, "Value", 30) * 0.01f;
        owner->fn_71005A4D90(se, chrData->m_attr, chrData->m_sePack, volume);
    }
}

void EnemyStateAttackBegin::fn_71005ACEB0(GfComBehaviorWaveEnemy* owner, const fw::UpdateInfo& info) {
    if (m_property->m_stepTimer.fn_71005C0010() || (m_property->m_flags & 0x2000)) {
        return;
    }
    {
        // its own scope: the target's direction shares the turn's stack slot
        mm::Vec3 target;
        if (m_property->fn_71005B85C0(target)) {
            m_property->fn_71005B9A10(target);
        }
    }
    mm::Vec3 facing;
    m_property->fn_71005B7EE0(facing);
    mm::Vec3 goal;
    m_property->fn_71005B8060(goal);
    WaveChrData* chrData = m_property->m_chrData;
    float dot = facing.dot(goal);
    WaveMoveTurn turn;
    turn.m_dir = facing;
    turn.m_target = goal;
    turn.m_blend = m_property->m_turnBlend;
    turn.m_rate = 1.0f - mm::clamp(dot, 0.0f, 1.0f);
    turn.m_blendHigh = chrData->m_turnHigh;
    turn.m_blendLow = chrData->m_turnLow;
    turn.fn_71005AC550(info.m_deltaTime);
    m_property->m_turnBlend = turn.m_blend;
    if (m_asm->isEnd(static_cast<AnimLayer>(0))) {
        m_ended = true;
        fn_71005AD930(4);
    }
}

const char* EnemyStateAttackBegin::getName() const {
    return "EnemyStateAttackBegin";
}

void EnemyStateAttackBegin::onEnter(void* owner, ai::State* prev) {
    fn_71005ACC00(static_cast<GfComBehaviorWaveEnemy*>(owner), prev);
}

void EnemyStateAttackBegin::onLeave(void* owner, ai::State* next) {
    m_property->fn_71005B99F0();
    if (!m_ended) {
        m_property->m_flags &= ~0x8u;
        m_property->m_reservedA = 0;
    }
    mm::Vec3& velocity = m_property->m_linkPositionB;
    velocity.x = mm::Vec3::zero.x;
    velocity.z = mm::Vec3::zero.z;
    m_property->m_turnBlend = 0.0f;
    m_asm = nullptr;
    m_property = nullptr;
    m_ended = false;
}

void EnemyStateAttackBegin::onStep(void* owner, const void* arg) {
    fn_71005ACEB0(static_cast<GfComBehaviorWaveEnemy*>(owner), *static_cast<const fw::UpdateInfo*>(arg));
}

}  // namespace gf
