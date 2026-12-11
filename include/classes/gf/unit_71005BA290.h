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
namespace navi { class NvmshAcObj; }
// (the name is not the original's) what fn_71005533C0 (unit_7100551F90) makes for the effect listener (its header:
// unit_71005519A0.h)
namespace gf { class WaveEffectWork; }

namespace gf {
// (the name is not the original's) the interface of what fn_71005533C0 (unit_7100551F90) takes, by its one
// implementation, the property's effect listener (TUnk_E3FDB0, TU-local to the property's unit)
class IWaveEffectListener {
public:
    virtual ~IWaveEffectListener() {}  // slots 0-1
    virtual mm::Vec3* fn_71005BCE90() = 0;  // where the effect goes
    virtual void fn_71005BCEA0() = 0;  // makes the effect
    virtual void fn_71005BCF30() = 0;  // kills the effect
};

// 0x20 bytes, no table: a position and whether it is set (the property's slow timer follows it at 0x150, so the
// pair is one 16-byte-aligned member) (the names are not the original's)
struct WaveMark {
    WaveMark() : m_pos(mm::Vec3::zero), m_set(false) {}

    mm::Vec3 m_pos;
    bool m_set;
};

// 0x30 bytes, no table: one of the property's three m_levels (by m_count); the constructor value-initializes the
// array (zero fill, then these defaults); fn_71005BA6E0 sets the floats and positions (the names are not the
// original's)
struct WaveLevelParam {
    bool m_enabled = true;
    float m_value;
    float m_value2 = 0.0f;
    mm::Vec3 m_pos = mm::Vec3::zero;
    mm::Vec3 m_pos2 = mm::Vec3::zero;
};
}  // namespace gf

namespace gf {
// Switch 2 only (Mercenaries Plus): a property component (0x350 bytes, table lbl_7100E3FD40, m_rtti lbl_71011B2AB0
// naming GfComProperty's as its base) that GfObjFactory's object builder (fn_7100614BE0) makes for a party member of
// the wave battle: it takes a pad slot from the party's GfWaveBattlePadSlotList with its pad listener (TUnk_E3FDE8),
// and keeps the member's bone frames, chara data and effect. Switch 2 keeps no class names (its m_rtti names ""), and
// no symbol or donor names it.
class TUnk_E3FD40 : public ::gf::GfComProperty {
public:
    TUnk_E3FD40();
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
    // the chara data's 0x7C (m_chrData; the wave player behavior looks its CHR_Bl_MP row up by it)
    unsigned int fn_71005BB1B0() const;
    // drops the object's watch entry and menu context (the handle at 0x18 set to none first; the wave player's
    // PlayerStateDead calls it on leave while bit 0 of m_state is set and the pad slot is enabled)
    void fn_71005BBA70();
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
    // runs m_stepTimer for at least duration unless bit 8 of m_state (s0 passes through to fn_71005C0080)
    void fn_71005BBF80(float duration);
    // the m_levels entry in use (m_count): its value and its two positions
    float fn_71005BC350() const;
    const mm::Vec3& fn_71005BC370() const;
    const mm::Vec3& fn_71005BC390() const;
    // remove the two m_subEffects
    void fn_71005BCCF0();
    void fn_71005BCD30();
    // the world transform of the target's object; nullptr without the object
    const fw::Transform* fn_71005BBF10();
    // adds id to m_ids
    void fn_71005BC320(unsigned int id);
    // stops following (unless the pad slot is enabled): the navi object's bit 1 cleared, m_mark unset and
    // m_markOffset cleared
    void fn_71005BC4B0();
    // fn_71005BC4B0, then the action the pad listener's attack / guard / role_arts take (fn_7100751D50,
    // fn_7100751DB0, fn_7100751FA0 call them)
    void fn_71005BC3F0();
    void fn_71005BC450();
    void fn_71005BC6A0();
    // follows to pos: as fn_71005BC4B0, but m_mark set to pos
    void fn_71005BC4F0(const mm::Vec3& pos);
    // the playerData script's requestMoveCommand (fn_7100751F40): with no pad slot enabled, follows the navi
    // object toward the party's goal (fn_710054A650 / fn_710054A660 by m_slot), clearing m_mark
    void fn_71005BC550();
    // the playerData script's searchForNearby (fn_7100752000): the nearest object of kind 1 or 2 from the
    // battle's hash table (fn_7100548680 / fn_7100548780) within radius (any when radius <= 0) becomes m_handle
    bool fn_71005BC860(unsigned char kind, float radius);
    // the playerData script's updateTargetEnemy (fn_7100752160)
    void fn_71005BBBC0();
    // the group table's voice of kind for this property, while bit 0 of m_state
    GAME_VOICE_HANDLE* fn_71005BC810(int kind);
    // the two sound triggers' progress (m_elapsed of m_count) in percent, 0..100
    int fn_71005BC950() const;
    int fn_71005BC990() const;
    // shows or hides the object (GfObjAcc::setDisp, OBJDISP 0x10)
    void fn_71005BCBC0(bool disp);
    // makes the first of m_subEffects (the wave player's guard state's entry; not written)
    void fn_71005BCC10();
    // the chara data's id, element, role and hit cut rate (m_chrData); the role arts state runs the arts of the
    // role's kind (1..3)
    int fn_71005BB1C0() const;
    // whether the member moves: with a pad slot of kind 1, a move input above 1e-6 at 0x2E0; else asks the battle
    // (fn_710054A660 with m_slot) and the navi object (the wave player's idle and move steps take the move state
    // with it; not written)
    bool fn_71005BB610() const;
    unsigned char fn_71005BBFA0() const;
    unsigned char fn_71005BBFB0() const;
    float fn_71005BBFC0() const;
    // the chara data's CHR_Bl_MP "LowHitPointRatio" and "SearchRadius"
    float fn_71005BC3B0() const;
    float fn_71005BC3D0() const;
    // m_moveWork's ether cube drop (kind second) at m_startTransform, for the chara data's role
    void fn_71005BC1D0(bool second);
    // m_effectWork's six sums (WaveEffectWork::fn_71005519A0..fn_7100551B80); the party's shared HP adds up the
    // first one
    int fn_71005BBFD0() const;
    int fn_71005BBFE0() const;
    int fn_71005BBFF0() const;
    int fn_71005BC000() const;
    int fn_71005BC010() const;
    int fn_71005BC020() const;
    // the party's shared HP (GfWaveBattlePartyHp): its HP, its HP in percent of the maximum, its rate, whether
    // there is any left
    static int fn_71005BC030();
    static float fn_71005BC060();
    static float fn_71005BC0B0();
    // not static: the playerData script's isValid (fn_7100751C60) hands it the property it asks (x0 loaded from
    // the slot before the call)
    bool fn_71005BC0F0();
    // sets the party's shared HP, and makes the pad slot available while there is any left
    void fn_71005BC130(int hp);
    static mm::mtl::RTTI m_rtti;

    // (the names below are not the original's)
    // bits the pad listener sets for the actions it took (attack 0x1, guard 0x20, role_arts 0x80, special_arts
    // 0x100, field_gimmick 0x10, fever_time 0x8, reset_target 0x40)
    unsigned int m_padActions;  // 0x38
    // which pad actions the listener takes (bit per action, in IGfWaveBattlePadListener slot order from attack)
    unsigned int m_padEnable;  // 0x3C
    unsigned int m_state;  // 0x40
    // 0x44, 0x48: effects fn_71005BCC10 and fn_71005BCAB0 make, fn_71005BCCF0 and fn_71005BCD30 remove
    unsigned int m_subEffects[2];
    unsigned int m_effect;  // 0x4C: the "cmn_000_011" effect TUnk_E3FDB0 makes
    int m_slot;  // 0x50: fn_71005BA6E0's first parameter
    int m_count;  // 0x54: 0..2, the m_levels entry in use
    unsigned int m_params[3];  // 0x58: fn_71005BA6E0 reads them from the bdat
    // 0x64: the move state's blend (the wave player's move step keeps it; its leave clears it)
    float m_moveBlend;
    // 0x68 and 0x6C: the constructor clears them; nothing in this unit sets them (the names are not the original's;
    // they rest on their readers: PlayerStateBlowAway::onEnter's knockback lasts m_blowAwayTime and starts upward at
    // m_blowAwayTime * 4.905, PlayerStateBattle::fn_71005B1740 adds m_height to m_startTransform's y)
    float m_blowAwayTime;
    float m_height;
    float m_initValue;  // 0x70: fn_71005BA6E0 sets it
    // 0x74: the constructor clears it; the playerData script's getDestinationType / setDestinationType read and
    // write it (fn_7100751770, fn_71007520E0; the name is not the original's)
    unsigned char m_destinationType;
    GF_OBJ_HANDLE* m_handle;  // 0x78: -1 (none) until fn_71005BC860 sets it
    mm::mtl::IntrusivePtr<fw::ReferenceFrame> m_boneFrame;  // 0x80: the bone the chara data names
    mm::mtl::IntrusivePtr<fw::ReferenceFrame> m_neckFrame;  // 0x88: "JU_neck" (the bone frame without one)
    // (the members below are the constructor's; their roles are read from their callers)
    WaveChrParams m_chrParams;  // 0x90: fn_71005BA6E0 fills it from six GfBdatChrBlMP values (fn_71005BFCA0)
    WaveMoveWork m_moveWork;   // 0xB0: fn_71005BC1D0 hands it the start transform (fn_71005BFE10)
    WaveStepTimer m_stepTimer;  // 0xC8: fn_71005BBF80 steps it (fn_71005C0080) unless bit 8 of m_state
    WaveVecTimer m_vecTimer;   // 0xE0
    WaveMark m_mark;  // 0x130: fn_71005BC4F0 sets it, fn_71005BC4B0 clears it
    WaveSlowTimer m_slowTimer;  // 0x150: the pad listener's pad disable steps it and resets the game speed
    // 0x168, 0x180: fn_71005BA6E0 sets them up as kinds 0 and 1 with the sound listener (fn_71005B6750)
    WaveSoundTrigger m_soundTriggers[2];
    unsigned int m_clearedValue;  // 0x198: the constructor clears it; nothing in this unit reads it
    fw::Transform m_startTransform;  // 0x1A0: fn_71005BA6E0 sets it; fn_71005BC1D0 hands it to m_moveWork
    GfWaveBattleStateData m_countdown;  // 0x1C0
    WaveEffectWork* m_effectWork;  // 0x1D0: fn_71005BB270 sets it (fn_71005533C0 with the effect listener)
    WavePartyChrData* m_chrData;  // 0x1D8: fn_71005BA6E0 sets it (GfWaveBattleStorage::fn_710055EC90)
    IWaveSoundListener* m_soundListener;   // 0x1E0
    IWaveEffectListener* m_effectListener;  // 0x1E8
    navi::NvmshAcObj* m_navi;  // 0x1F0
    GfWaveBattlePadSlot* m_padSlot;  // 0x1F8
    IGfWaveBattlePadListener* m_padListener;  // 0x200
    GfComTransform* m_transform;  // 0x208
    bool m_active;  // 0x210: the constructor clears it; nothing in this unit reads it
    unsigned int m_activeValue;  // 0x214: the constructor clears it; nothing in this unit reads it
    // 0x218: the constructor makes it on the allocator of ALLOCATOR(0) (libc++ __hash_table, max load factor 1.0f)
    std::unordered_set<unsigned int, std::hash<unsigned int>, std::equal_to<unsigned int>,
                       mm::mtl::StlAllocator<unsigned int> > m_ids;
    WaveLevelParam m_levels[3];  // 0x250: indexed by m_count
    mm::Vec2 m_move;  // 0x2E0: the pad's move_right (x) and move_front (y) axes
    mm::Vec3 m_vecs[3];  // 0x2F0
    mm::Vec3 m_effectPos;  // 0x320: what TUnk_E3FDB0's slot 2 hands out, beside its effect slots
    mm::Vec3 m_markOffset;  // 0x330: fn_71005BC4B0 clears it with m_mark
    mm::Vec3 m_lastVec;  // 0x340
};
// The property's three listeners, emitted where its constructor (fn_71005BA290, not written: see the p11 notes)
// installs their tables. The constructor addresses their tables directly (adrp+add), as TU-local classes; they
// stay here until it is written.
// table lbl_7100E3FD88 (0x10 bytes): what the property hands fn_71005B6750 for its two 0x168/0x180 objects; its slot
// 2 asks the battle's sound control for request 26 (kind 1), or 25 (kind 0, while the pad slot is enabled). No
// symbol or donor names it or the interface its table implements.
class TUnk_E3FD88 : public IWaveSoundListener {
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
class TUnk_E3FDB0 : public IWaveEffectListener {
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
