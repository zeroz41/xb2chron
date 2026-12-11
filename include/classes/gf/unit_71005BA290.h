#ifndef CLASSES_GF_UNIT_71005BA290_H
#define CLASSES_GF_UNIT_71005BA290_H

#include "mm/mtl/RTTI.h"
#include "mm/mtl/IntrusivePtr.h"
#include "mm/Vec2.h"
#include "mm/Vec3.h"
#include "mm/Mat44.h"
#include "fw/Transform.h"
#include "classes/gf/GfComProperty.h"
#include "classes/gf/unit_710054C580.h"
#include "classes/gf/unit_71005BF9A0.h"
#include "classes/gf/unit_71005B5DC0.h"
#include "mm/mtl/StlAllocator.h"
#include <unordered_set>
#include "classes/gf/unit_71005455F0.h"
#include "classes/gf/unit_71005460A0.h"
#include "classes/gf/GfComEffectCaster.h"
#include "classes/gf/GfComSlot.h"
#include "classes/gf/GfObj.h"
#include "classes/fw/EffectManager.h"
#include "gf/GfTargetProperty.h"

namespace fw { class ReferenceFrame; }
namespace gf { class GfComTransform; class GfWaveBattlePadSlot; }
namespace gf { class TUnk_E3FD88; class TUnk_E3FDB0; class TUnk_E3FDE8; }

namespace gf {
// Switch 2 only (Mercenaries Plus): a property component (0x350 bytes, table lbl_7100E3FD40, m_rtti lbl_71011B2AB0
// naming GfComProperty's as its base) that GfObjFactory's object builder (fn_7100614BE0) makes for a party member of
// the wave battle: it takes a pad slot from the party's GfWaveBattlePadSlotList with its pad listener (TUnk_E3FDE8),
// and keeps the member's bone frames, chara data and effect. Switch 2 keeps no class names (its m_rtti names ""), and
// no symbol or donor names it.
class TUnk_E3FD40 : public ::gf::GfComProperty {
public:
    // deletes the three listeners (pad, effect, sound)
    virtual ~TUnk_E3FD40();  // slot 1
    virtual const mm::mtl::RTTI* getRTTI() const { return &m_rtti; }  // slot 0
    // whether the effect (m_effect) is made
    bool fn_71005BCD70() const;
    // shows or hides the effect, when there is one
    void fn_71005BCD80(bool disp);
    // the pad slot's pad number and whether it is enabled
    int fn_71005BB7A0() const;
    bool fn_71005BB7B0() const;
    // the z axis of the object's world matrix
    void fn_71005BB2F0(mm::Vec3& out);
    // the object's world matrix
    const mm::Mat44& fn_71005BB340();
    // the bone frame's world transform
    const fw::Transform& fn_71005BB370();
    // the y axis of the neck frame's world matrix
    void fn_71005BB3A0(mm::Vec3& out);
    // counts m_count up to 2 while on, back to 0 when off
    void fn_71005BC1A0(bool on);
    // the pad listener's change_character_l/_r (0/1); not written yet
    void fn_71005BB7C0(bool right);
    static mm::mtl::RTTI m_rtti;

    // (the names below are not the original's)
    // bits the pad listener sets for the actions it took (attack 0x1, guard 0x20, role_arts 0x80, special_arts
    // 0x100, field_gimmick 0x10, fever_time 0x8, reset_target 0x40)
    unsigned int m_padActions;  // 0x38
    // which pad actions the listener takes (bit per action, in IGfWaveBattlePadListener slot order from attack)
    unsigned int m_padEnable;  // 0x3C
    unsigned int m_state;  // 0x40
    unsigned char pad_44[0x8];
    unsigned int m_effect;  // 0x4C: the "cmn_000_011" effect TUnk_E3FDB0 makes
    unsigned int pad_50;
    int m_count;  // 0x54
    unsigned char pad_58[0x28];
    mm::mtl::IntrusivePtr<fw::ReferenceFrame> m_boneFrame;  // 0x80: the bone the chara data names
    mm::mtl::IntrusivePtr<fw::ReferenceFrame> m_neckFrame;  // 0x88: "JU_neck" (the bone frame without one)
    // (the members below are the constructor's; their roles are read from their callers)
    WaveChrParams m_chrParams;  // 0x90: fn_71005BA6E0 fills it from six GfBdatChrBlMP values (fn_71005BFCA0)
    WaveMoveWork m_moveWork;   // 0xB0: fn_71005BC1D0 hands it the start transform (fn_71005BFE10)
    WaveStepTimer m_stepTimer;  // 0xC8: fn_71005BBF80 steps it (fn_71005C0080) unless bit 8 of m_state
    WaveVecTimer m_vecTimer;   // 0xE0
    unsigned char pad_130[0x20];
    WaveSlowTimer m_slowTimer;  // 0x150: the pad listener's pad disable steps it and resets the game speed
    // 0x168, 0x180: fn_71005BA6E0 sets them up as kinds 0 and 1 with the sound listener (fn_71005B6750)
    WaveSoundTrigger m_soundTriggers[2];
    unsigned char pad_198[0x28];
    GfWaveBattleStateData m_countdown;  // 0x1C0
    unsigned char pad_1d0[0x10];
    TUnk_E3FD88* m_soundListener;   // 0x1E0
    TUnk_E3FDB0* m_effectListener;  // 0x1E8
    unsigned char pad_1f0[0x8];
    GfWaveBattlePadSlot* m_padSlot;  // 0x1F8
    TUnk_E3FDE8* m_padListener;  // 0x200
    GfComTransform* m_transform;  // 0x208
    unsigned char pad_210[0x8];
    // 0x218: the constructor makes it on the allocator of ALLOCATOR(0) (libc++ __hash_table, max load factor 1.0f)
    std::unordered_set<unsigned int, std::hash<unsigned int>, std::equal_to<unsigned int>,
                       mm::mtl::StlAllocator<unsigned int> > m_ids;
    unsigned char pad_250[0x90];
    mm::Vec2 m_move;  // 0x2E0: the pad's move_right (x) and move_front (y) axes
    unsigned char pad_2f0[0x30];
    mm::Vec3 m_effectPos;  // 0x320: what TUnk_E3FDB0's slot 2 hands out, beside its effect slots
    unsigned char pad_330[0x20];  // to 0x350, the size the deleting destructor frees
};
// table lbl_7100E3FD88 (0x10 bytes): what the property hands fn_71005B6750 for its two 0x168/0x180 objects; its slot
// 2 asks the battle's sound control for request 26 (kind 1), or 25 (kind 0, while the pad slot is enabled). No
// symbol or donor names it or the interface its table implements.
class TUnk_E3FD88 {
public:
    explicit TUnk_E3FD88(TUnk_E3FD40* owner) : m_owner(owner) {}
    virtual ~TUnk_E3FD88() {}
    virtual bool fn_71005BCDE0(unsigned char kind) {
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

    TUnk_E3FD40* m_owner;
};

// table lbl_7100E3FDB0 (0x10 bytes): what the property hands fn_71005533C0; slot 2 hands out the owner's m_effectPos,
// slots 3 and 4 make and kill the owner's "cmn_000_011" effect. No symbol or donor names it or the interface its
// table implements.
class TUnk_E3FDB0 {
public:
    explicit TUnk_E3FDB0(TUnk_E3FD40* owner) : m_owner(owner) {}
    virtual ~TUnk_E3FDB0() {}
    virtual mm::Vec3* fn_71005BCE90() { return &m_owner->m_effectPos; }
    virtual void fn_71005BCEA0() {
        TUnk_E3FD40* owner = m_owner;
        if (owner->m_effect != 0) {
            return;
        }
        owner->m_effect = fw::EffectManager::sys()->create("cmn_000_011", nullptr, true);
        owner->getObj()->findComponent<GfComEffectCaster>(GFCOM_SLOT_EFFECT_CASTER)->setCaster(owner->m_effect);
    }
    virtual void fn_71005BCF30() {
        TUnk_E3FD40* owner = m_owner;
        if (owner->m_effect != 0) {
            fw::EffectManager::sys()->dead(owner->m_effect);
            owner->m_effect = 0;
        }
    }

    TUnk_E3FD40* m_owner;
};

// table lbl_7100E3FDE8 (0x10 bytes): the property's pad listener. Each action is taken only while its bit of the
// owner's m_padEnable is set. No symbol or donor names it.
class TUnk_E3FDE8 : public ::gf::IGfWaveBattlePadListener {
public:
    explicit TUnk_E3FDE8(TUnk_E3FD40* owner) : m_owner(owner) {}
    virtual ~TUnk_E3FDE8() {}
    virtual void onAttack() {
        if (m_owner->m_padEnable & 0x4) {
            m_owner->m_padActions |= 0x1;
        }
    }
    virtual void onGuard() {
        if (m_owner->m_padEnable & 0x8) {
            m_owner->m_padActions |= 0x20;
        }
    }
    virtual void onRoleArts() {
        if (m_owner->m_padEnable & 0x40) {
            m_owner->m_padActions |= 0x80;
        }
    }
    virtual void onSpecialArts() {
        if (m_owner->m_padEnable & 0x80) {
            m_owner->m_padActions |= 0x100;
        }
    }
    virtual void onFieldGimmick() {
        if (m_owner->m_padEnable & 0x20) {
            m_owner->m_padActions |= 0x10;
        }
    }
    virtual void onFeverTime() {
        if (m_owner->m_padEnable & 0x10) {
            m_owner->m_padActions |= 0x8;
        }
    }
    virtual void onPause() {
        if (m_owner->m_padEnable & 0x1) {
            GfWaveBattleMenuCaller* menu = GfGameWaveBattle::sys()->fn_710054D590()->m_menuCaller;
            if (!menu->fn_710056CD00()) {
                menu->fn_710056CD20(2);
            }
        }
    }
    virtual void onChangeCharacterL() {
        TUnk_E3FD40* owner = m_owner;
        if (owner->m_padEnable & 0x200) {
            GfWaveBattleParty* party = GfGameWaveBattle::sys()->fn_710054D590();
            if (!party->m_artsScene->fn_7100546F00()) {
                party->m_padSlots->fn_7100545A90(owner->m_padSlot, 0);
            }
        }
    }
    virtual void onChangeCharacterR() {
        TUnk_E3FD40* owner = m_owner;
        if (owner->m_padEnable & 0x200) {
            GfWaveBattleParty* party = GfGameWaveBattle::sys()->fn_710054D590();
            if (!party->m_artsScene->fn_7100546F00()) {
                party->m_padSlots->fn_7100545A90(owner->m_padSlot, 1);
            }
        }
    }
    virtual void onChangeTargetL() {
        if (m_owner->m_padEnable & 0x400) {
            m_owner->fn_71005BB7C0(false);
        }
    }
    virtual void onChangeTargetR() {
        if (m_owner->m_padEnable & 0x400) {
            m_owner->fn_71005BB7C0(true);
        }
    }
    virtual void onResetCamera() {
        if ((m_owner->m_padEnable & 0x800) && m_owner->m_padSlot->m_padNo == 0) {
            static_cast<GfWaveBattleCamera*>(GfGameWaveBattle::sys()->fn_710054D610())->fn_710053F080();
        }
    }
    virtual void onResetTarget() {
        if (!(m_owner->m_padEnable & 0x1000)) {
            return;
        }
        m_owner->m_padActions |= 0x40;
        if (GfTargetProperty* target = m_owner->m_target.get()) {
            target->m_target = reinterpret_cast<GF_OBJ_HANDLE*>(-1);
        }
        GfGameWaveBattle* battle = GfGameWaveBattle::sys();
        GfWaveBattleObjWatcher* watcher = battle->fn_710054D630();
        GfWaveBattleMenuContexts* menus = battle->fn_710054D6E0();
        watcher->fn_7100558C20(reinterpret_cast<GF_OBJ_HANDLE*>(-1));
        menus->fn_710055FE00(reinterpret_cast<GF_OBJ_HANDLE*>(-1));
    }
    virtual void onHelp() {
        if (m_owner->m_padEnable & 0x2) {
            GfWaveBattleMenuCaller* menu = GfGameWaveBattle::sys()->fn_710054D590()->m_menuCaller;
            if (!menu->fn_710056CD00()) {
                menu->fn_710056CD20(1);
            }
        }
    }
    virtual void onMoveFront(float value) {
        if (m_owner->m_padEnable & 0x100) {
            m_owner->m_move.y = value;
        }
    }
    virtual void onMoveRight(float value) {
        if (m_owner->m_padEnable & 0x100) {
            m_owner->m_move.x = value;
        }
    }
    virtual void onCameraFront(float value) {
        if ((m_owner->m_padEnable & 0x2000) && m_owner->m_padSlot->m_padNo == 0) {
            static_cast<GfWaveBattleCamera*>(GfGameWaveBattle::sys()->fn_710054D610())->fn_710053F0A0(value);
        }
    }
    virtual void onCameraRight(float value) {
        if ((m_owner->m_padEnable & 0x2000) && m_owner->m_padSlot->m_padNo == 0) {
            static_cast<GfWaveBattleCamera*>(GfGameWaveBattle::sys()->fn_710054D610())->fn_710053F0C0(value);
        }
    }
    virtual void onPadEnable() {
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
    virtual void onPadDisable() {
        if (m_owner->m_state & 0x1) {
            m_owner->m_slowTimer.fn_71005C0370();
        }
    }

    TUnk_E3FD40* m_owner;
};

}  // namespace gf

#endif
