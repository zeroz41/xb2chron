// Switch 2 only (Mercenaries Plus): the wave battle player's attack state (PlayerStateAttack; see its header)
#include "gf/FileStaticVec3.h"  // Switch 2: this unit constructs its two constants (its only static initializer)
#include "classes/gf/unit_71005B0B00.h"
#include "classes/gf/unit_71005A7230.h"
#include "classes/gf/unit_71005BA290.h"
#include "classes/gf/GfAllocator.h"
#include "classes/gf/GfComSound.h"
#include "classes/gf/GfComAsm.h"
#include "classes/gf/GfComEffectCaster.h"
#include "classes/gf/GfObj.h"
#include "classes/gf/unit_7100638130.h"
#include "classes/gf/unit_710063AAD0.h"
#include "gf/MsgFxForceCancel.h"
#include "gf/MsgFxAttackStart.h"
#include "classes/gf/GfBdatMP.h"
#include "classes/gf/GfComSlot.h"
#include "classes/gf/unit_710054C580.h"
#include "fw/UpdateInfo.h"
#include "mm/Vec3.h"

namespace gf {

PlayerStateAttack::PlayerStateAttack()
    : m_asm(nullptr), m_sound(nullptr), m_property(nullptr), m_effectCaster(nullptr), m_nextAnim(nullptr),
      m_anim(nullptr), m_timeline(getAllocator(ALLOCATOR(0))), m_ses(getAllocator(ALLOCATOR(0))), m_time(0.0f),
      m_hitEnd(0.0f), m_animTime(0.0f), m_playbackTime(0.0f), m_animOffset(0.0f), m_combo(false) {}

PlayerStateAttack::~PlayerStateAttack() {}

// the combo's three attack animations (lbl_7100E3F3A0; a combo attack plays the one of the property's m_count)
static const char* const s_comboAnims[3] = {"C_attack_00_10", "C_attack_01_00", "C_attack_02_00"};
// the property's voice kind for each combo step (lbl_7100C32550)
static const unsigned char s_comboVoices[3] = {0, 1, 2};

void PlayerStateAttack::fn_71005B0CC0(GfComBehaviorWavePlayer* owner, ai::State* prev) {
    m_property = owner->getObj()->findComponent<TUnk_E3FD40>(GFCOM_SLOT_PROPERTY);
    m_effectCaster = m_property->getObj()->findComponent<GfComEffectCaster>(GFCOM_SLOT_EFFECT_CASTER);
    MsgFxAttackStart msg;
    m_effectCaster->recieveMessage(m_property->getObj(), msg);
    m_property->m_state |= 0x4;
    m_property->m_state |= 0x2;
    m_asm = owner->getObj()->getComponent<GfComAsm>(GFCOM_SLOT_ANIM);
    m_sound = owner->getObj()->getComponent<GfComSound>(GFCOM_SLOT_SOUND);
    int count = m_property->m_count;
    m_property->fn_71005BC810(s_comboVoices[count]);
    if (m_property->m_levels[count].m_enabled) {
        m_property->m_state |= 0x1000;
    } else {
        m_property->m_state &= ~0x1000u;
    }
    m_asm->execCmd(prev->m_stateID == 6 ? s_comboAnims[count] : "C_attack_00_00", static_cast<AnimLayer>(0));
    m_anim = m_asm->getStateName(static_cast<AnimLayer>(0));
    m_animTime = m_asm->getLocalTime(static_cast<AnimLayer>(0));
    m_asm->getPlaybackTime(m_asm->getStateName(static_cast<AnimLayer>(0)), &m_playbackTime);
    m_asm->fn_710057C5F0(m_asm->getStateName(static_cast<AnimLayer>(0)), &m_animOffset);
    int next = count + 1;
    m_nextAnim = next >= 0 ? s_comboAnims[next % 3] : nullptr;

    WavePartyChrData* chrData = m_property->m_chrData;
    mm::mtl::FixedVector<unsigned int, 16>* ids;
    switch (count) {
    case 2:
        ids = &chrData->m_mpIds3;
        break;
    case 1:
        ids = &chrData->m_mpIds2;
        break;
    default:
        ids = &chrData->m_mpIds;
        break;
    }
    GfBdatMP* bdat = GfBdatMP::sys();
    unsigned int index = 0;
    for (const unsigned int& id : *ids) {
        float start = bdat->fn_7100238080(id);
        float end = start + bdat->fn_7100238090(id);
        unsigned int bullet = bdat->fn_7100238110(id);
        if (bullet != 0) {
            m_timeline.fn_71005ABCC0(start, end, bullet, id, index, count, this);
        } else {
            m_timeline.fn_71005ABE40(start, end, id, index, count, this);
        }
        if (m_hitEnd < start) {
            m_hitEnd = start;
        }
        m_ses.fn_71005AC950(id, index, this);
        index++;
    }
}

void PlayerStateAttack::fn_71005B1360(float time, unsigned int a, unsigned int b, unsigned int c,
                                      GfWaveBattleAttackParam* param) {
    fn_71006389A0(time, a, b, c, false, m_property, param);
}

void PlayerStateAttack::fn_71005B13A0(float time, unsigned int a, unsigned int b, unsigned int c, unsigned int d,
                                      WaveAttackHitInfo* info) {
    fn_710063B470(time, a, b, c, d, m_property, info);
}

void PlayerStateAttack::fn_71005B13E0(const char* name, float volume) {
    int attribute = m_sound->getAttributeVariable();
    m_sound->setAttributeVariable(m_property->fn_71005BBFA0());
    m_sound->playSe(name, volume, mm::Vec3::zero, true);
    m_sound->setAttributeVariable(attribute);
}

const char* PlayerStateAttack::getName() const {
    return "PlayerStateAttack";
}

void PlayerStateAttack::onEnter(void* owner, ai::State* prev) {
    fn_71005B0CC0(static_cast<GfComBehaviorWavePlayer*>(owner), prev);
}

void PlayerStateAttack::onLeave(void* owner, ai::State* next) {
    m_timeline.fn_71005ABB60();
    m_ses.fn_71005AC8C0();
    m_property->fn_71005BC1A0(m_combo);
    m_property->m_state &= ~0x4u;
    m_property->m_state &= ~0x2u;
    m_property->m_state |= 0x1000;
    m_nextAnim = nullptr;
    m_anim = nullptr;
    m_property = nullptr;
    m_effectCaster = nullptr;
    m_asm = nullptr;
    m_sound = nullptr;
    m_time = 0.0f;
    m_hitEnd = 0.0f;
    m_animTime = 0.0f;
    m_playbackTime = 0.0f;
    m_animOffset = 0.0f;
    m_combo = false;
}

void PlayerStateAttack::onStep(void* owner, const void* arg) {
    fn_71005B1060(static_cast<GfComBehaviorWavePlayer*>(owner), *static_cast<const fw::UpdateInfo*>(arg));
}

void PlayerStateAttack::fn_71005B16B0(unsigned int id) {
    if (!m_asm->isEnd(static_cast<AnimLayer>(0))) {
        if (id == 8 || id == 12) {
            m_effectCaster->fn_71005885C0();
        } else {
            MsgFxForceCancel msg;
            m_effectCaster->recieveMessage(m_property->getObj(), msg);
        }
    }
    PlayerStateBase::fn_71005B16B0(id);
}

}  // namespace gf
