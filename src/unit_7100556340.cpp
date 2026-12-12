#include "gf/FileStaticVec3.h"  // Switch 2: this unit constructs its two constants
#include "classes/gf/unit_710054C580.h"
#include "classes/gf/BgmBattle.h"
#include "classes/gf/SCOM_BATTLE_BGM.h"
#include "classes/gf/GfAllocator.h"
#include "classes/gf/GfMenuObjBtlTime.h"
#include "classes/gf/GfMenuReference.h"
#include "classes/gf/unit_710054ECC0.h"
#include "classes/gf/unit_710056B020.h"
#include "classes/gf/unit_710056CEA0.h"
#include "classes/gmk/GmkMplus.h"
#include "classes/gf/unit_71005439D0.h"
#include "classes/gf/unit_71005455F0.h"
#include "classes/gf/unit_71005460A0.h"
#include "unit_710056D720.h"
#include "unit_710055FFC0.h"

// Switch 2 only (Mercenaries Plus): GfWaveBattleParty's small members (see its header).

namespace gf {

GfWaveBattleObjective::~GfWaveBattleObjective() {
    for (Condition*& condition : m_conditions) {
        if (condition != nullptr) {
            delete condition;
            condition = nullptr;
        }
    }
    m_conditions.clear();
    if (m_defense != nullptr) {
        delete m_defense;
        m_defense = nullptr;
    }
}

// each member made with the default allocator, in the members' order (the arts scene, the fever and the guide take
// the members made before them)
GfWaveBattleParty::GfWaveBattleParty(GfGameWaveBattle* owner, GfWaveBattleObjWatcher* watcher,
                                     GfWaveBattleObjListener* listener, GfWaveBattleSoundCtrl* soundCtrl,
                                     GfWaveBattleSePlayer* sePlayer, GfWaveBattleMenuContexts* menuContexts)
    : m_owner(owner),
      m_countList(new (getAllocator(ALLOCATOR(0)), GF_NEW_FILE, GF_NEW_LINE, 8)
                      GfWaveBattleCountList(getAllocator(ALLOCATOR(0)))),
      m_hitWorld(new (getAllocator(ALLOCATOR(0)), GF_NEW_FILE, GF_NEW_LINE, 8)
                     GfWaveBattleHitWorld(getAllocator(ALLOCATOR(0)))),
      m_padSlots(new (getAllocator(ALLOCATOR(0)), GF_NEW_FILE, GF_NEW_LINE, 8)
                     GfWaveBattlePadSlotList(getAllocator(ALLOCATOR(0)))),
      m_gameSpeed(new (getAllocator(ALLOCATOR(0)), GF_NEW_FILE, GF_NEW_LINE, 8) GfWaveBattleGameSpeed()),
      m_effectCtrl(new (getAllocator(ALLOCATOR(0)), GF_NEW_FILE, GF_NEW_LINE, 8) GfWaveBattleEffectCtrl()),
      m_artsScene(new (getAllocator(ALLOCATOR(0)), GF_NEW_FILE, GF_NEW_LINE, 8)
                      GfWaveBattleArtsScene(m_gameSpeed, watcher, m_effectCtrl, menuContexts, listener)),
      m_bonus(new (getAllocator(ALLOCATOR(0)), GF_NEW_FILE, GF_NEW_LINE, 8) GfWaveBattleBonus(watcher)),
      m_fever(new (getAllocator(ALLOCATOR(0)), GF_NEW_FILE, GF_NEW_LINE, 8)
                  GfWaveBattleFever(watcher, m_artsScene, soundCtrl, sePlayer, menuContexts)),
      m_attackTable(new (getAllocator(ALLOCATOR(0)), GF_NEW_FILE, GF_NEW_LINE, 8)
                        GfWaveBattleAttackTable(getAllocator(ALLOCATOR(0)))),
      m_effectWorks(new (getAllocator(ALLOCATOR(0)), GF_NEW_FILE, GF_NEW_LINE, 8)
                        GfWaveBattleEffectWorks(getAllocator(ALLOCATOR(0)))),
      m_partyHp(new (getAllocator(ALLOCATOR(0)), GF_NEW_FILE, GF_NEW_LINE, 8) GfWaveBattlePartyHp()),
      m_menuCaller(new (getAllocator(ALLOCATOR(0)), GF_NEW_FILE, GF_NEW_LINE, 8) GfWaveBattleMenuCaller(owner)),
      m_projectiles(new (getAllocator(ALLOCATOR(0)), GF_NEW_FILE, GF_NEW_LINE, 8)
                        GfWaveBattleProjectileList(getAllocator(ALLOCATOR(0)))),
      m_guide(new (getAllocator(ALLOCATOR(0)), GF_NEW_FILE, GF_NEW_LINE, 8)
                  GfWaveBattleGuide(getAllocator(ALLOCATOR(0)), owner, watcher, m_fever, listener, m_menuCaller)),
      m_clock(new (getAllocator(ALLOCATOR(0)), GF_NEW_FILE, GF_NEW_LINE, 8) GfWaveBattleClock(menuContexts)),
      m_objective(nullptr),
      m_menuTarget(new (getAllocator(ALLOCATOR(0)), GF_NEW_FILE, GF_NEW_LINE, 8)
                       GfWaveBattleResult(getAllocator(ALLOCATOR(0)))),
      m_outcome(0), m_time(0.0f), m_bgmId(0), m_bonusReset(false) {}

GfWaveBattleParty::~GfWaveBattleParty() {
    if (m_menuTarget != nullptr) {
        delete m_menuTarget;
        m_menuTarget = nullptr;
    }
    if (m_objective != nullptr) {
        delete m_objective;
        m_objective = nullptr;
    }
    if (m_clock != nullptr) {
        delete m_clock;
        m_clock = nullptr;
    }
    if (m_guide != nullptr) {
        delete m_guide;
        m_guide = nullptr;
    }
    if (m_projectiles != nullptr) {
        delete m_projectiles;
        m_projectiles = nullptr;
    }
    if (m_menuCaller != nullptr) {
        delete m_menuCaller;
        m_menuCaller = nullptr;
    }
    if (m_partyHp != nullptr) {
        delete m_partyHp;
        m_partyHp = nullptr;
    }
    if (m_effectWorks != nullptr) {
        delete m_effectWorks;
        m_effectWorks = nullptr;
    }
    if (m_attackTable != nullptr) {
        delete m_attackTable;
        m_attackTable = nullptr;
    }
    if (m_fever != nullptr) {
        delete m_fever;
        m_fever = nullptr;
    }
    if (m_bonus != nullptr) {
        delete m_bonus;
        m_bonus = nullptr;
    }
    if (m_artsScene != nullptr) {
        delete m_artsScene;
        m_artsScene = nullptr;
    }
    if (m_effectCtrl != nullptr) {
        delete m_effectCtrl;
        m_effectCtrl = nullptr;
    }
    if (m_gameSpeed != nullptr) {
        delete m_gameSpeed;
        m_gameSpeed = nullptr;
    }
    if (m_padSlots != nullptr) {
        delete m_padSlots;
        m_padSlots = nullptr;
    }
    if (m_hitWorld != nullptr) {
        delete m_hitWorld;
        m_hitWorld = nullptr;
    }
    if (m_countList != nullptr) {
        delete m_countList;
        m_countList = nullptr;
    }
}

void GfWaveBattleParty::fn_7100556A50() {
}

void GfWaveBattleParty::fn_7100556A60(unsigned int& waveId) {
    m_objective = new (getAllocator(ALLOCATOR(0)), GF_NEW_FILE, GF_NEW_LINE, 8)
        GfWaveBattleObjective(waveId, getAllocator(ALLOCATOR(0)));
    m_countList->fn_71005408A0(*m_objective);
    GfWaveBattleMoverCtrl::Settings* settings = m_owner->fn_710054D6A0()->fn_710056B7F0();
    m_bonusReset = fn_7100563C40(waveId, settings);
    GfWaveBattleOwnerData* ownerData = m_owner->fn_710054D680();
    ownerData->fn_710055DC40(m_objective->m_mapJump);
    ownerData->fn_710055DC50();
}

void GfWaveBattleParty::fn_7100556B20(unsigned int& waveId) {
    fn_710055FFC0(waveId, m_objective->m_mapJump);
    GfMenuObjBtlTime::reset();
}


void GfWaveBattleParty::fn_7100556B50(unsigned int& waveId) {
    if (m_clock != nullptr) {
        m_clock->fn_710056AEB0(waveId);
    }
}

void GfWaveBattleParty::fn_7100556B70() {
    m_time = 0.0f;
    GfMenuReference::setBattleTime(0.0f);
    GfMenuObjBtlTime::reset();
    m_outcome = 0;
    m_bgmId = 0;
}

void GfWaveBattleParty::fn_7100556BB0() {
    m_outcome = 0;
}

void GfWaveBattleParty::fn_7100556BC0() {
    int outcome;
    if (m_countList->fn_7100540BE0() && m_countList->fn_7100540C00()) {
        outcome = 1;
    } else {
        GfWaveBattleObjWatcher* watcher = m_owner->fn_710054D630();
        if (watcher->fn_7100557E60() && gmk::GmkMplus::sm_battleStatus.m_isStarted) {
            outcome = 2;
        } else if (m_owner->fn_710054D350()) {
            outcome = 4;
        } else if ((m_objective->m_defense != nullptr && watcher->fn_7100557EE0()) || watcher->fn_7100557D20()) {
            outcome = 3;
        } else if (m_clock->fn_710056AE90()) {
            outcome = 4;
        } else {
            return;
        }
    }
    m_outcome = outcome;
}

int GfWaveBattleParty::fn_7100556C80() {
    return m_outcome;
}

void GfWaveBattleParty::fn_7100556C90() {
    m_owner->fn_710054D670()->fn_710055DAE0();
    if (BgmBattle* bgm = BgmBattle::sys()) {
        bgm->stopBGM(0.0f);
    }
    SCOM_BATTLE_BGM::create(0);
}

void GfWaveBattleParty::fn_7100556CD0() {
    m_attackTable->fn_710054F2A0();
    m_projectiles->fn_710056D2C0();
}

}  // namespace gf
