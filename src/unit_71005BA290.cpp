// Switch 2 only (Mercenaries Plus): a wave-battle party member's property component (TUnk_E3FD40) and the three
// listeners it hands out (TUnk_E3FD88, TUnk_E3FDB0, TUnk_E3FDE8); see its header. No symbol, RTTI or donor names the
// classes or this unit.
#include "gf/FileStaticVec3.h"  // Switch 2: this unit constructs its two constants ahead of m_rtti
#include "classes/gf/unit_71005BA290.h"
#include "classes/gf/GfComTransform.h"
#include "classes/fw/EffectManager.h"
#include "classes/fw/ReferenceFrame.h"
#include "classes/fw/NaviManager.h"
#include "classes/gf/GfAllocator.h"
#include "classes/navi/NvmshAcObj.h"
#include "gf/GfObjAcc.h"
#include "gf/GfObjUtil.h"
#include "mm/Math.h"
#include "classes/gf/GfBdatChrBlMP.h"
#include "classes/gf/unit_71005519A0.h"
#include "classes/gf/unit_710056B020.h"
#include "classes/gf/unit_71005B6980.h"
#include <cfloat>
#include "ml/MTRand.h"

namespace gf {

static GF_OBJ_HANDLE* const INVALID_HANDLE = reinterpret_cast<GF_OBJ_HANDLE*>(-1);

void TUnk_E3FD40::fn_71005BBF80(float duration) {
    if (!(m_state & 0x100)) {
        m_stepTimer.fn_71005C0080(duration);
    }
}

void TUnk_E3FD40::fn_71005BBA70() {
    if (GfTargetProperty* target = m_target.get()) {
        target->m_target = INVALID_HANDLE;
    }
    GfGameWaveBattle* battle = GfGameWaveBattle::sys();
    GfWaveBattleObjWatcher* watcher = battle->fn_710054D630();
    GfWaveBattleMenuContexts* menus = battle->fn_710054D6E0();
    watcher->fn_7100558C20(INVALID_HANDLE);
    menus->fn_710055FE00(INVALID_HANDLE);
}

const fw::Transform* TUnk_E3FD40::fn_71005BBF10() {
    GfObj* obj = GfObjUtil::getObj(m_target->m_target);
    if (obj == nullptr) {
        return nullptr;
    }
    return &obj->findComponent<GfComTransform>(GFCOM_SLOT_TRANSFORM)->m_frame->getWorldTransform();
}

bool TUnk_E3FD40::fn_71005BC200(unsigned int id) const { return m_ids.find(id) != m_ids.end(); }

void TUnk_E3FD40::fn_71005BC320(unsigned int id) { m_ids.insert(id); }

float TUnk_E3FD40::fn_71005BC350() const { return m_levels[m_count].m_value; }

const mm::Vec3& TUnk_E3FD40::fn_71005BC370() const { return m_levels[m_count].m_pos; }

const mm::Vec3& TUnk_E3FD40::fn_71005BC390() const { return m_levels[m_count].m_pos2; }

void TUnk_E3FD40::fn_71005BC3F0() {
    if (m_padSlot->m_enabled) {
        return;
    }
    fn_71005BC4B0();
    if (m_padEnable & 0x4) {
        m_padActions |= 0x1;
    }
}

void TUnk_E3FD40::fn_71005BC450() {
    if (m_padSlot->m_enabled) {
        return;
    }
    fn_71005BC4B0();
    if (m_padEnable & 0x8) {
        m_padActions |= 0x20;
    }
}

void TUnk_E3FD40::fn_71005BC4B0() {
    if (m_padSlot->m_enabled) {
        return;
    }
    if (m_navi != nullptr) {
        m_navi->m_flags &= ~2;
    }
    m_markOffset = mm::Vec3::zero;
    m_mark.m_set = false;
}

void TUnk_E3FD40::fn_71005BC4F0(const mm::Vec3& pos) {
    if (m_padSlot->m_enabled) {
        return;
    }
    if (m_navi != nullptr) {
        m_navi->m_flags &= ~2;
    }
    m_markOffset = mm::Vec3::zero;
    m_mark.m_pos = pos;
    m_mark.m_set = true;
}

void TUnk_E3FD40::fn_71005BC6A0() {
    if (m_padSlot->m_enabled) {
        return;
    }
    fn_71005BC4B0();
    if (m_padEnable & 0x40) {
        m_padActions |= 0x80;
    }
}

void TUnk_E3FD40::fn_71005BB7C0(bool right) {
    GfGameWaveBattle* battle = GfGameWaveBattle::sys();
    if (battle->fn_710054D590()->m_artsScene->fn_7100546F00()) {
        return;
    }
    GfWaveBattleObjWatcher* watcher = battle->fn_710054D630();
    std::vector<GfWaveBattleObjWatcher::Slot*, mm::mtl::StlAllocator<GfWaveBattleObjWatcher::Slot*> > slots(
        getAllocator(ALLOCATOR(0)));
    slots.reserve(30);
    watcher->fn_7100557260(slots);
    int index = 0;
    bool found = false;
    if (m_target->m_target != INVALID_HANDLE) {
        if (GfWaveBattleObjWatcher::Slot* current = watcher->fn_7100556EE0(m_target->m_target)) {
            for (size_t i = 0; i < slots.size(); ++i) {
                if (slots[i] == current) {
                    index = i;
                    found = true;
                    break;
                }
            }
        }
    }
    GfWaveBattleObjWatcher::Slot* next = nullptr;
    if (!found) {
        float nearestSq = FLT_MAX;
        for (GfWaveBattleObjWatcher::Slot*& slot : slots) {
            GfComPropertyWaveEnemy* enemy = static_cast<GfComPropertyWaveEnemy*>(slot->m_property);
            if (slot->isUsed() && enemy->fn_71005B8800()) {
                mm::Vec3 offset = enemy->fn_71005B7DE0() - m_startTransform.position;
                float distanceSq = offset.dot(offset);
                if (distanceSq <= nearestSq) {
                    next = slot;
                    nearestSq = distanceSq;
                }
            }
        }
    } else {
        int count = slots.size();
        for (int i = 0; i < count; ++i) {
            if (right) {
                index = index + 1 < slots.size() ? index + 1 : 0;
            } else {
                index = (index != 0 ? index : static_cast<int>(slots.size())) - 1;
            }
            GfWaveBattleObjWatcher::Slot* candidate = slots[index];
            GfComPropertyWaveEnemy* enemy = static_cast<GfComPropertyWaveEnemy*>(candidate->m_property);
            if (candidate->isUsed() && enemy->fn_71005B8800()) {
                next = slots[index];
                break;
            }
        }
    }
    if (next != nullptr) {
        GF_OBJ_HANDLE* handle = next->m_handle;
        if (GfTargetProperty* target = m_target.get()) {
            target->m_target = handle;
        }
        GfGameWaveBattle* battle = GfGameWaveBattle::sys();
        GfWaveBattleObjWatcher* watcher = battle->fn_710054D630();
        GfWaveBattleMenuContexts* menus = battle->fn_710054D6E0();
        watcher->fn_7100558C20(handle);
        menus->fn_710055FE00(handle);
    }
}

void TUnk_E3FD40::fn_71005BBAE0() {
    if (!m_padSlot->m_enabled || m_target->m_target == INVALID_HANDLE) {
        return;
    }
    GfObj* obj = GfObjUtil::getObj(m_target->m_target);
    if (obj == nullptr) {
        return;
    }
    if (!obj->findComponent<GfComPropertyWaveEnemy>(GFCOM_SLOT_PROPERTY)->fn_71005B8800()) {
        fn_71005BBA70();
    }
}

void TUnk_E3FD40::fn_71005BBBC0() {
    if (m_padSlot->m_enabled) {
        return;
    }
    GfWaveBattleObjWatcher* watcher = GfGameWaveBattle::sys()->fn_710054D630();
    GF_OBJ_HANDLE* nearest = INVALID_HANDLE;
    bool keep = false;
    if (m_chrData->m_role != 1) {
        if (GfWaveBattleObjWatcher::Slot* current = watcher->fn_7100558C10()) {
            GfComPropertyWaveEnemy* enemy = static_cast<GfComPropertyWaveEnemy*>(current->m_property);
            if (enemy != nullptr && (enemy->m_flags & 0x1) && enemy->fn_71005B8800() && (enemy->m_flags & 0x4000) &&
                current->m_handle != INVALID_HANDLE) {
                nearest = current->m_handle;
                keep = true;
            } else {
                watcher->fn_7100558C20(INVALID_HANDLE);
            }
        }
    }
    if (!keep) {
        std::vector<GfWaveBattleObjWatcher::Slot*, mm::mtl::StlAllocator<GfWaveBattleObjWatcher::Slot*> > slots(
            getAllocator(ALLOCATOR(0)));
        watcher->fn_7100557260(slots);
        float nearestSq = FLT_MAX;
        for (GfWaveBattleObjWatcher::Slot*& slot : slots) {
            GfComPropertyWaveEnemy* enemy = static_cast<GfComPropertyWaveEnemy*>(slot->m_property);
            if (slot->isUsed() && (enemy->m_flags & 0x1) && enemy->fn_71005B8800() && (enemy->m_flags & 0x4000)) {
                mm::Vec3 offset = enemy->fn_71005B7DE0() - m_startTransform.position;
                float distanceSq = offset.dot(offset);
                if (distanceSq < nearestSq) {
                    nearest = slot->m_handle;
                    nearestSq = distanceSq;
                }
            }
        }
    }
    if (GfTargetProperty* target = m_target.get()) {
        target->m_target = nearest;
    }
}

void TUnk_E3FD40::fn_71005BC550() {
    if (m_padSlot->m_enabled) {
        return;
    }
    if (m_navi != nullptr) {
        GfWaveBattleObjLink* link = GfGameWaveBattle::sys()->fn_710054D650();
        bool following = false;
        if (link->fn_710054A660(m_slot)) {
            const mm::Vec3& goal = link->fn_710054A650(m_slot);
            mm::Vec3 offset = goal - m_startTransform.position;
            float lengthSq = offset.dot(offset);
            if (lengthSq > 0.1f * 0.1f) {
                m_navi->setBeginPos(m_startTransform.position);
                m_navi->setEndPos(goal);
                m_navi->m_flags |= 2;
                m_markOffset = offset * (1.0f / ::sqrtf(lengthSq));
                following = true;
            }
        }
        if (!following) {
            m_navi->m_flags &= ~2;
            m_markOffset = mm::Vec3::zero;
        }
    }
    m_mark.m_set = false;
}

void TUnk_E3FD40::fn_71005BC700() {
    if (!m_padSlot->m_enabled || m_padSlot->m_padNo != 0 || m_countdown.m_running) {
        return;
    }
    std::vector<GfWaveBattleObjWatcher::Slot*, mm::mtl::StlAllocator<GfWaveBattleObjWatcher::Slot*> > slots(
        getAllocator(ALLOCATOR(0)));
    slots.reserve(6);
    GfGameWaveBattle::sys()->fn_710054D630()->fn_7100557120(slots);
    GfWaveBattleObjWatcher::Slot* slot = slots[ml::mtRand(slots.size())];
    if (slot->isUsed()) {
        static_cast<TUnk_E3FD40*>(slot->m_property)->fn_71005BC810(4);
        m_countdown.fn_710055F310(1.0f);
    }
}

bool TUnk_E3FD40::fn_71005BC860(unsigned char kind, float radius) {
    GF_OBJ_HANDLE* handle;
    float distanceSq;
    switch (kind) {
    case 1:
        if (GfGameWaveBattle::sys()->fn_710054D640()->fn_7100548680(m_startTransform.position, handle, distanceSq) &&
            (radius > 0.0f ? distanceSq < radius * radius : true)) {
            m_handle = handle;
            return true;
        }
        break;
    case 2:
        if (GfGameWaveBattle::sys()->fn_710054D640()->fn_7100548780(m_startTransform.position, handle, distanceSq) &&
            (radius > 0.0f ? distanceSq < radius * radius : true)) {
            m_handle = handle;
            return true;
        }
        break;
    }
    return false;
}

GAME_VOICE_HANDLE* TUnk_E3FD40::fn_71005BC810(int kind) {
    if (!(m_state & 0x1)) {
        return nullptr;
    }
    return GfGameWaveBattle::sys()->fn_710054D6D0()->fn_7100573F80(this, kind);
}

int TUnk_E3FD40::fn_71005BC950() const {
    float percent = static_cast<float>(m_soundTriggers[0].m_elapsed) / static_cast<float>(m_soundTriggers[0].m_count) * 100.0f;
    return static_cast<int>(mm::clamp(percent, 0.0f, 100.0f));
}

int TUnk_E3FD40::fn_71005BC990() const {
    float percent = static_cast<float>(m_soundTriggers[1].m_elapsed) / static_cast<float>(m_soundTriggers[1].m_count) * 100.0f;
    return static_cast<int>(mm::clamp(percent, 0.0f, 100.0f));
}

void TUnk_E3FD40::fn_71005BC9D0(float rate) {
    if (!fn_71005BC0F0()) {
        return;
    }
    int amount = static_cast<int>(static_cast<float>(fn_71005BBFD0()) * rate);
    fn_71005BC130(fn_71005BC030() + amount);
    if (!GfGameWaveBattle::sys()->fn_710054D590()->m_artsScene->fn_7100546F00()) {
        fn_71005BCAB0();
    }
}

void TUnk_E3FD40::fn_71005BCBC0(bool disp) {
    GfObjAcc acc(getObj());
    acc.setDisp(OBJDISP(0x10), disp);
}

void TUnk_E3FD40::fn_71005BCC10() {
    if (m_state & 0x20) {
        return;
    }
    m_state |= 0x20;
    fw::EffectManager* effects = fw::EffectManager::sys();
    if (m_subEffects[0] != 0 && effects->isExist(m_subEffects[0])) {
        effects->remove(m_subEffects[0]);
    }
    mm::Mat44 mtx = fn_71005BB340();
    mtx.setTransRow(m_vecs[2]);
    m_subEffects[0] = effects->create("cmn_000_008", nullptr, true);
    effects->setParam(m_subEffects[0], mtx, mm::Vec3::unit, 0);
}

void TUnk_E3FD40::fn_71005BCCF0() {
    if (m_subEffects[0] != 0) {
        fw::EffectManager::sys()->remove(m_subEffects[0]);
        m_subEffects[0] = 0;
    }
}

void TUnk_E3FD40::fn_71005BCD30() {
    if (m_subEffects[1] != 0) {
        fw::EffectManager::sys()->remove(m_subEffects[1]);
        m_subEffects[1] = 0;
    }
}

TUnk_E3FD40::~TUnk_E3FD40() {
    if (m_padListener != nullptr) {
        delete m_padListener;
        m_padListener = nullptr;
    }
    if (m_effectListener != nullptr) {
        delete m_effectListener;
        m_effectListener = nullptr;
    }
    if (m_soundListener != nullptr) {
        delete m_soundListener;
        m_soundListener = nullptr;
    }
}

bool TUnk_E3FD40::fn_71005BCD70() const {
    return m_effect != 0;
}

void TUnk_E3FD40::fn_71005BCD80(bool disp) {
    if (m_effect != 0) {
        fw::EffectManager::sys()->setDisp(m_effect, disp);
    }
}

int TUnk_E3FD40::fn_71005BB7A0() const {
    return m_padSlot->m_padNo;
}

bool TUnk_E3FD40::fn_71005BB7B0() const {
    return m_padSlot->m_enabled;
}

void TUnk_E3FD40::fn_71005BB2F0(mm::Vec3& out) {
    fw::ReferenceFrame* frame = m_transform->m_frame.get();
    frame->syncWorldMatrix();
    out.x = frame->m_worldMatrix.m[2][0];
    out.y = frame->m_worldMatrix.m[2][1];
    out.z = frame->m_worldMatrix.m[2][2];
}

const mm::Mat44& TUnk_E3FD40::fn_71005BB340() {
    fw::ReferenceFrame* frame = m_transform->m_frame.get();
    frame->syncWorldMatrix();
    return frame->m_worldMatrix;
}

const fw::Transform& TUnk_E3FD40::fn_71005BB370() {
    return m_boneFrame->getWorldTransform();
}

void TUnk_E3FD40::fn_71005BB3A0(mm::Vec3& out) {
    fw::ReferenceFrame* frame = m_neckFrame.get();
    frame->syncWorldMatrix();
    out.x = frame->m_worldMatrix.m[1][0];
    out.y = frame->m_worldMatrix.m[1][1];
    out.z = frame->m_worldMatrix.m[1][2];
}

void TUnk_E3FD40::fn_71005BC1A0(bool on) {
    if (on && m_count < 2) {
        m_count++;
    } else {
        m_count = 0;
    }
}

void TUnk_E3FD40::fn_71005BB1D0() {
    m_state &= ~0x1001;
    GfGameWaveBattle* battle = GfGameWaveBattle::sys();
    GfWaveBattleParty* party = battle->fn_710054D590();
    party->m_padSlots->fn_7100545B80(m_padSlot);
    party->m_effectWorks->fn_71005538C0(m_chrData->m_objId);
    party->m_partyHp->fn_710056B140(this);
    battle->fn_710054D6D0()->fn_7100573820(m_params[2]);
    fw::NaviManager::sys()->releaseObject(m_navi);
    m_navi = nullptr;
}

unsigned int TUnk_E3FD40::fn_71005BB1B0() const { return m_chrData->m_chrBlMpId; }

int TUnk_E3FD40::fn_71005BB1C0() const { return m_chrData->m_objId; }

unsigned char TUnk_E3FD40::fn_71005BBFA0() const { return m_chrData->m_element; }

unsigned char TUnk_E3FD40::fn_71005BBFB0() const { return m_chrData->m_role; }

float TUnk_E3FD40::fn_71005BBFC0() const { return m_chrData->m_hitCutRate; }

float TUnk_E3FD40::fn_71005BC3B0() const { return GfBdatChrBlMP::sys()->fn_71001F5000(m_chrData->m_chrBlMpId); }

float TUnk_E3FD40::fn_71005BC3D0() const { return GfBdatChrBlMP::sys()->fn_71001F5010(m_chrData->m_chrBlMpId); }

void TUnk_E3FD40::fn_71005BC1D0(bool second) {
    m_moveWork.fn_71005BFE10(m_startTransform, m_chrData->m_role, second);
}

int TUnk_E3FD40::fn_71005BBFD0() const { return m_effectWork->fn_71005519A0(); }

int TUnk_E3FD40::fn_71005BBFE0() const { return m_effectWork->fn_7100551A00(); }

int TUnk_E3FD40::fn_71005BBFF0() const { return m_effectWork->fn_7100551A60(); }

int TUnk_E3FD40::fn_71005BC000() const { return m_effectWork->fn_7100551AC0(); }

int TUnk_E3FD40::fn_71005BC010() const { return m_effectWork->fn_7100551B20(); }

int TUnk_E3FD40::fn_71005BC020() const { return m_effectWork->fn_7100551B80(); }

int TUnk_E3FD40::fn_71005BC030() { return GfGameWaveBattle::sys()->fn_710054D590()->m_partyHp->m_hp; }

float TUnk_E3FD40::fn_71005BC060() {
    GfWaveBattlePartyHp* partyHp = GfGameWaveBattle::sys()->fn_710054D590()->m_partyHp;
    return static_cast<float>(partyHp->m_hp) / static_cast<float>(partyHp->m_hpMax) * 100.0f;
}

float TUnk_E3FD40::fn_71005BC0B0() {
    GfWaveBattlePartyHp* partyHp = GfGameWaveBattle::sys()->fn_710054D590()->m_partyHp;
    return static_cast<float>(partyHp->m_hp) / static_cast<float>(partyHp->m_hpMax);
}

bool TUnk_E3FD40::fn_71005BC0F0() { return GfGameWaveBattle::sys()->fn_710054D590()->m_partyHp->m_hp > 0; }

void TUnk_E3FD40::fn_71005BC130(int hp) {
    GfGameWaveBattle::sys()->fn_710054D590()->m_partyHp->fn_710056B2E0(hp);
    GfWaveBattlePadSlot* padSlot = m_padSlot;
    padSlot->m_isAvailable = fn_71005BC0F0();
}

bool TUnk_E3FD88::fn_71005BCDE0(unsigned char kind) {
    GfWaveBattleSoundCtrl* sound = GfGameWaveBattle::sys()->fn_710054D6B0();
    switch (kind) {
    case 0:
        if (m_owner->m_padSlot->m_enabled) {
            return sound->fn_710056F260(25);
        }
        break;
    case 1:
        return sound->fn_710056F260(26);
    }
    return false;
}

mm::Vec3* TUnk_E3FDB0::fn_71005BCE90() { return &m_owner->m_effectPos; }

void TUnk_E3FDB0::fn_71005BCEA0() {
    TUnk_E3FD40* owner = m_owner;
    if (owner->m_effect != 0) {
        return;
    }
    owner->m_effect = fw::EffectManager::sys()->create("cmn_000_011", nullptr, true);
    owner->getObj()->findComponent<GfComEffectCaster>(GFCOM_SLOT_EFFECT_CASTER)->setCaster(owner->m_effect);
}

void TUnk_E3FDB0::fn_71005BCF30() {
    TUnk_E3FD40* owner = m_owner;
    if (owner->m_effect != 0) {
        fw::EffectManager::sys()->dead(owner->m_effect);
        owner->m_effect = 0;
    }
}

void TUnk_E3FDE8::onAttack() {
    if (m_owner->m_padEnable & 0x4) {
        m_owner->m_padActions |= 0x1;
    }
}

void TUnk_E3FDE8::onGuard() {
    if (m_owner->m_padEnable & 0x8) {
        m_owner->m_padActions |= 0x20;
    }
}

void TUnk_E3FDE8::onRoleArts() {
    if (m_owner->m_padEnable & 0x40) {
        m_owner->m_padActions |= 0x80;
    }
}

void TUnk_E3FDE8::onSpecialArts() {
    if (m_owner->m_padEnable & 0x80) {
        m_owner->m_padActions |= 0x100;
    }
}

void TUnk_E3FDE8::onFieldGimmick() {
    if (m_owner->m_padEnable & 0x20) {
        m_owner->m_padActions |= 0x10;
    }
}

void TUnk_E3FDE8::onFeverTime() {
    if (m_owner->m_padEnable & 0x10) {
        m_owner->m_padActions |= 0x8;
    }
}

void TUnk_E3FDE8::onPause() {
    if (m_owner->m_padEnable & 0x1) {
        GfWaveBattleMenuCaller* menu = GfGameWaveBattle::sys()->fn_710054D590()->m_menuCaller;
        if (!menu->fn_710056CD00()) {
            menu->fn_710056CD20(2);
        }
    }
}

void TUnk_E3FDE8::onChangeCharacterL() {
    TUnk_E3FD40* owner = m_owner;
    if (owner->m_padEnable & 0x200) {
        GfWaveBattleParty* party = GfGameWaveBattle::sys()->fn_710054D590();
        if (!party->m_artsScene->fn_7100546F00()) {
            party->m_padSlots->fn_7100545A90(owner->m_padSlot, 0);
        }
    }
}

void TUnk_E3FDE8::onChangeCharacterR() {
    TUnk_E3FD40* owner = m_owner;
    if (owner->m_padEnable & 0x200) {
        GfWaveBattleParty* party = GfGameWaveBattle::sys()->fn_710054D590();
        if (!party->m_artsScene->fn_7100546F00()) {
            party->m_padSlots->fn_7100545A90(owner->m_padSlot, 1);
        }
    }
}

void TUnk_E3FDE8::onChangeTargetL() {
    if (m_owner->m_padEnable & 0x400) {
        m_owner->fn_71005BB7C0(false);
    }
}

void TUnk_E3FDE8::onChangeTargetR() {
    if (m_owner->m_padEnable & 0x400) {
        m_owner->fn_71005BB7C0(true);
    }
}

void TUnk_E3FDE8::onResetCamera() {
    if ((m_owner->m_padEnable & 0x800) && m_owner->m_padSlot->m_padNo == 0) {
        static_cast<GfWaveBattleCamera*>(GfGameWaveBattle::sys()->fn_710054D610())->fn_710053F080();
    }
}

void TUnk_E3FDE8::onResetTarget() {
    if (!(m_owner->m_padEnable & 0x1000)) {
        return;
    }
    m_owner->m_padActions |= 0x40;
    if (GfTargetProperty* target = m_owner->m_target.get()) {
        target->m_target = INVALID_HANDLE;
    }
    GfGameWaveBattle* battle = GfGameWaveBattle::sys();
    GfWaveBattleObjWatcher* watcher = battle->fn_710054D630();
    GfWaveBattleMenuContexts* menus = battle->fn_710054D6E0();
    watcher->fn_7100558C20(INVALID_HANDLE);
    menus->fn_710055FE00(INVALID_HANDLE);
}

void TUnk_E3FDE8::onHelp() {
    if (m_owner->m_padEnable & 0x2) {
        GfWaveBattleMenuCaller* menu = GfGameWaveBattle::sys()->fn_710054D590()->m_menuCaller;
        if (!menu->fn_710056CD00()) {
            menu->fn_710056CD20(1);
        }
    }
}

void TUnk_E3FDE8::onMoveFront(float value) {
    if (m_owner->m_padEnable & 0x100) {
        m_owner->m_move.y = value;
    }
}

void TUnk_E3FDE8::onMoveRight(float value) {
    if (m_owner->m_padEnable & 0x100) {
        m_owner->m_move.x = value;
    }
}

void TUnk_E3FDE8::onCameraFront(float value) {
    if ((m_owner->m_padEnable & 0x2000) && m_owner->m_padSlot->m_padNo == 0) {
        static_cast<GfWaveBattleCamera*>(GfGameWaveBattle::sys()->fn_710054D610())->fn_710053F0A0(value);
    }
}

void TUnk_E3FDE8::onCameraRight(float value) {
    if ((m_owner->m_padEnable & 0x2000) && m_owner->m_padSlot->m_padNo == 0) {
        static_cast<GfWaveBattleCamera*>(GfGameWaveBattle::sys()->fn_710054D610())->fn_710053F0C0(value);
    }
}

void TUnk_E3FDE8::onPadEnable() {
    if (!(m_owner->m_state & 0x1)) {
        return;
    }
    GfTargetProperty* target = m_owner->m_target.get();
    GfGameWaveBattle* battle = GfGameWaveBattle::sys();
    GfWaveBattleObjWatcher* watcher = battle->fn_710054D630();
    GfWaveBattleMenuContexts* menus = battle->fn_710054D6E0();
    watcher->fn_7100558C20(target->m_target);
    menus->fn_710055FE00(target->m_target);
    TUnk_E3FD40* owner = m_owner;  // one load, after the watcher calls, serves both the test and the call
    if (owner->m_state & 0x1) {
        GfGameWaveBattle::sys()->fn_710054D6D0()->fn_7100573F80(owner, 8);
    }
}

void TUnk_E3FDE8::onPadDisable() {
    if (m_owner->m_state & 0x1) {
        m_owner->m_slowTimer.fn_71005C0370();
    }
}

mm::mtl::RTTI TUnk_E3FD40::m_rtti("", &GfComProperty::m_rtti, nullptr);

}  // namespace gf
