// Switch 2 only (Mercenaries Plus): a wave battle enemy's rising smash state (EnemyStateRisingSmash; see its header)
#include "gf/FileStaticVec3.h"  // Switch 2: this unit constructs its two constants (its only static initializer)
#include <cstring>
#include "classes/gf/unit_71005AFC90.h"
#include "classes/gf/GfComBehaviorWaveEnemy.h"
#include "classes/gf/unit_71005B6980.h"
#include "classes/gf/GfComAsm.h"
#include "classes/gf/GfComModel.h"
#include "classes/gf/GfComSlot.h"
#include "classes/gf/GfObj.h"
#include "classes/gf/GfBdatRsc.h"
#include "classes/gf/GfDataBdat.h"
#include "classes/gf/DataParamAcc.h"
#include "classes/anm/Skeleton.h"
#include "gf/SDataEnemy.h"
#include "gf/GfObjUtil.h"
#include "mm/mtl/FixStr.h"
#include "plugin/Bdat.h"
#include "fw/UpdateInfo.h"

namespace gf {

EnemyStateRisingSmash::EnemyStateRisingSmash()
    : m_asm(nullptr), m_model(nullptr), m_property(nullptr), m_rotateDeg(0), m_rotateBone(0), m_animStep(0),
      m_hopStep(0), m_smashStep(0), m_angle(0.0f), m_minSpeed(0.0f), m_extraTime(0.0f), m_smashSpeed(0.0f),
      m_easeTime(0.0f), m_easeStart(0.0f), m_rotateAxis(mm::Vec3::zero) {}

EnemyStateRisingSmash::~EnemyStateRisingSmash() {}

void EnemyStateRisingSmash::fn_71005AFDA0(GfComBehaviorWaveEnemy* owner, ai::State* prev) {
    m_property = owner->getObj()->getComponent<GfComPropertyWaveEnemy>(GFCOM_SLOT_PROPERTY);
    m_asm = owner->getObj()->getComponent<GfComAsm>(GFCOM_SLOT_ANIM);
    m_model = owner->getObj()->getComponent<GfComModel>(GFCOM_SLOT_MODEL);
    m_property->m_flags &= ~0x200u;
    m_property->m_gaugeA = 1.0f;
    m_property->m_flags &= ~0x80000u;
    if (m_asm->fn_710057C850("C_down_00", static_cast<AnimLayer>(0))) {
        m_asm->execCmd("C_down_00", static_cast<AnimLayer>(0));
    } else if (std::strcmp(m_asm->getStateName(static_cast<AnimLayer>(0)), "S_down_00") != 0) {
        m_asm->setState("S_down_00", static_cast<AnimLayer>(0));
    }
    m_property->fn_71005B94B0();
    GfObjUtil::setEnableBlowRotateIK(owner->getObj()->m_handle, true, 0.0f);
    {
        DataParamAcc acc(owner->getObj()->m_handle);
        unsigned short rsc = acc.getSDataEnemy()->m_rscId;
        GfBdatRsc* bdat = GfBdatRsc::sys();
        m_rotateDeg = bdat->getRscEnRotateDeg(rsc);
        m_rotateAxis.x = bdat->getRscEnRotateX(rsc);
        m_rotateAxis.y = bdat->getRscEnRotateY(rsc);
        m_rotateAxis.z = bdat->getRscEnRotateZ(rsc);
        mm::mtl::FixStr<16> centerBone(bdat->getRscEnCenterBone(rsc));
        mm::mtl::FixStr<16> rotateBone(bdat->getRscEnRotateBone(rsc));
        if (centerBone.m_nLen == 0) {
            centerBone = "JU_spA";
        }
        short bone = rotateBone.m_nLen != 0 ? m_model->m_skeleton->getBoneIndex(rotateBone.m_str) : -1;
        if (bone < 0) {
            bone = 1;
        }
        m_rotateBone = bone;
    }
    unsigned char* common = GfDataBdat::getFP(500);
    m_minSpeed = Bdat::getValCheckU16(common, "Value", 60) * 0.01f * 0.017453292f;
    m_spinTimer.fn_710055F310(Bdat::getValCheckU16(common, "Value", 56));
    m_extraTime = Bdat::getValCheckU16(common, "Value", 57);
    m_smashSpeed = Bdat::getValCheckU16(common, "Value", 62) * 0.01f;
    m_easeTime = Bdat::getValCheckU16(common, "Value", 59);
    m_easeStart = Bdat::getValCheckU16(common, "Value", 58);
    float hopSpeed = Bdat::getValCheckU16(common, "Value", 61) * 0.01f;
    m_property->m_hop.fn_71005B6A30(hopSpeed);
}

void EnemyStateRisingSmash::fn_71005B01C0(GfComBehaviorWaveEnemy* owner, const fw::UpdateInfo& info) {
    if (m_property->m_stepTimer.fn_71005C0010() || (m_property->m_flags & 0x2000)) {
        m_property->m_flags |= 0x20;
        return;
    }
    m_property->m_flags &= ~0x20u;
    m_bounceTimer.fn_710055F370(info.m_deltaTime);
    m_spinTimer.fn_710055F370(info.m_deltaTime);
    m_gaugeTimer.fn_710055F370(info.m_deltaTime);
    if (m_spinTimer.isActive()) {
        float duration = m_spinTimer.m_duration;
        if (m_property->m_flags & 0x10000) {
            duration += m_extraTime;
            m_spinTimer.m_duration = duration;
        }
        m_property->m_gaugeA = 1.0f - mm::clamp(m_spinTimer.m_time / duration, 0.0f, 1.0f);
    }
    if (m_gaugeTimer.isActive()) {
        m_property->m_gaugeB = 1.0f - mm::clamp(m_gaugeTimer.m_time / m_gaugeTimer.m_duration, 0.0f, 1.0f);
    }
    switch (m_smashStep) {
    case 0:
        if (m_property->m_flags & 0x40000) {
            m_smashStep = 1;
        }
        break;
    case 1:
        if (m_hopStep == 1) {
            m_property->m_hop.m_speed = -m_smashSpeed;
            m_property->m_flags &= ~0x40u;
            m_smashStep = 2;
        }
        break;
    }
    fn_71005B0390();
    fn_71005B04B0();
    fn_71005B05F0(info);
    if (m_animStep == 4) {
        if (m_property->m_trunk.m_broken) {
            fn_71005AD930(8);
        } else {
            fn_71005AD930(1);
        }
    }
}

void EnemyStateRisingSmash::fn_71005B0390() {
    switch (m_hopStep) {
    case 0:
        if (m_property->m_hop.m_pastTop) {
            m_property->m_flags |= 0x40;
            m_hopStep = 1;
        }
        break;
    case 1:
        if (m_smashStep == 2) {
            GfObjUtil::setEnableBlowRotateIK(m_property->getObj()->m_handle, false, 0.3f);
            m_property->fn_71005B9500();
            m_property->m_gaugeA = 0.0f;
            m_property->m_gaugeB = 1.0f;
            m_property->m_flags &= ~0x40u;
            m_spinTimer.fn_710055F360();
            m_gaugeTimer.fn_710055F310(1.0f);
            m_hopStep = 2;
        } else if (m_spinTimer.m_finished) {
            GfObjUtil::setEnableBlowRotateIK(m_property->getObj()->m_handle, false, 0.6f);
            m_property->m_gaugeA = 0.0f;
            m_property->m_flags &= ~0x40u;
            m_spinTimer.fn_710055F360();
            m_hopStep = 2;
        }
        break;
    }
}

void EnemyStateRisingSmash::fn_71005B04B0() {
    switch (m_animStep) {
    case 0:
        if (m_property->m_hop.m_landed) {
            m_asm->execCmd("C_down_01", static_cast<AnimLayer>(0));
            m_animStep = 1;
        }
        break;
    case 1:
        if (m_asm->isEnd(static_cast<AnimLayer>(0))) {
            m_asm->execCmd("C_bounce", static_cast<AnimLayer>(0));
            m_bounceTimer.fn_710055F310(1.0f);
            m_animStep = 2;
        }
        break;
    case 2:
        if (m_property->m_hop.m_active) {
            break;
        }
        if ((m_property->m_flags & 0x800) || m_bounceTimer.m_finished) {
            if (m_property->m_trunk.m_broken) {
                m_animStep = 4;
            } else {
                m_asm->execCmd("C_rise", static_cast<AnimLayer>(0));
                m_animStep = 3;
            }
        }
        break;
    case 3:
        if (m_asm->isEnd(static_cast<AnimLayer>(0))) {
            m_animStep = 4;
        }
        break;
    }
}

const char* EnemyStateRisingSmash::getName() const {
    return "EnemyStateRisingSmash";
}

void EnemyStateRisingSmash::onEnter(void* owner, ai::State* prev) {
    fn_71005AFDA0(static_cast<GfComBehaviorWaveEnemy*>(owner), prev);
}

void EnemyStateRisingSmash::onLeave(void* owner, ai::State* next) {
    GfObjUtil::setEnableBlowRotateIK(static_cast<GfComBehaviorWaveEnemy*>(owner)->getObj()->m_handle, false, 0.0f);
    m_animStep = 0;
    m_hopStep = 0;
    m_smashStep = 0;
    m_angle = 0.0f;
    m_property->fn_71005B9500();
    // bit 0x200 back to what bit 0x400 keeps
    m_property->m_flags = (m_property->m_flags & ~0x200u) | (((m_property->m_flags >> 10) & 1) << 9);
    m_property->m_gaugeA = 0.0f;
    m_property->m_gaugeB = 0.0f;
    m_property->m_flags |= 0x80000;
    m_asm = nullptr;
    m_model = nullptr;
    m_property = nullptr;
}

void EnemyStateRisingSmash::onStep(void* owner, const void* arg) {
    fn_71005B01C0(static_cast<GfComBehaviorWaveEnemy*>(owner), *static_cast<const fw::UpdateInfo*>(arg));
}

}  // namespace gf
