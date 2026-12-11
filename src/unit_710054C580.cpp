// Switch 2 only: GfGameWaveBattle (the Mercenaries Plus wave battle mode), its state machine's states and its work
// object

#include "gf/FileStaticVec3.h"
#include "classes/gf/unit_710054C580.h"
#include "classes/gf/unit_71005455F0.h"
#include "classes/gf/unit_710056B020.h"
#include "classes/gf/unit_710053DA00.h"
#include "classes/gf/GfAllocator.h"
#include "classes/gf/GfManager.h"
#include "classes/gf/GfMenuManager.h"
#include "classes/gf/GfGameFlag.h"
#include "classes/gf/GfDataManager.h"
#include "classes/fw/CameraManager.h"
#include "classes/ml/MicroThread.h"
#include "gf/GfGameUtil.h"
#include "gf/GfReqCommand.h"
#include "gf/SDataGame.h"

namespace gf {

void fn_710054C580(const GfSetupParam& param) {
    new (getAllocator(ALLOCATOR(1)), GF_NEW_FILE, GF_NEW_LINE, 8) GfGameWaveBattle(param);
}

void fn_710054C5D0() {
    if (GfGameWaveBattle* battle = GfGameWaveBattle::get()) {
        delete battle;
    }
}

GfGameWaveBattle::GfGameWaveBattle(const GfSetupParam& param)
    : m_fsm(getAllocator(ALLOCATOR(0))), m_flags(0), m_updateInfo() {
    m_updater = new (getAllocator(ALLOCATOR(1)), GF_NEW_FILE, GF_NEW_LINE, 8) MicroUpdater<GfGameWaveBattle>();
    m_msgObj = new (getAllocator(ALLOCATOR(1)), GF_NEW_FILE, GF_NEW_LINE, 8) GfWaveBattleMsgObj(this);
    m_moverCtrl = new (getAllocator(ALLOCATOR(0)), GF_NEW_FILE, GF_NEW_LINE, 8) GfWaveBattleMoverCtrl(this);
    m_work = nullptr;
    m_waveId = 0;
    m_isActive = false;
    fn_710054C760();
    m_updater->start(this, &fn_710054CA20);
}

void GfGameWaveBattle::fn_710054C760() {
    m_fsm.beginSetup(this, 15);
    m_fsm.registerState<StateWait>(0);
    m_fsm.registerState<StateLeave>(1);
    m_fsm.registerState<StateDestroy>(2);
    m_fsm.registerState<StateRetry>(3);
    m_fsm.registerState<StateSetupBattle>(4);
    m_fsm.registerState<StateWaitFadeIn>(5);
    m_fsm.registerState<StateStartBattle>(6);
    m_fsm.registerState<StateStartWave>(7);
    m_fsm.registerState<StateExecBattle>(8);
    m_fsm.registerState<StateEndWave>(9);
    m_fsm.registerState<StateEndBattle>(10);
    m_fsm.registerState<StateResultLose>(11);
    m_fsm.registerState<StateResultWin>(12);
    m_fsm.registerState<StateResultReward>(13);
    m_fsm.registerState<StateResultRetrySetup>(14);
    m_fsm.endSetup();
    m_fsm.setState(0);
}

void GfGameWaveBattle::fn_710054CA20(GfGameWaveBattle* battle) {
    for (;;) {
        battle->m_fsm.update(&battle->m_updateInfo);
        GfMenuManager::setBattleState(9, (battle->m_flags >> 3) & 1);
        ml::MicroThread::sys()->sleep(0, true);
    }
}

GfGameWaveBattle::~GfGameWaveBattle() {
    m_fsm.cleanup();
    if (m_work != nullptr) {
        delete m_work;
        m_work = nullptr;
    }
    if (m_moverCtrl != nullptr) {
        delete m_moverCtrl;
        m_moverCtrl = nullptr;
    }
    if (m_msgObj != nullptr) {
        delete m_msgObj;
        m_msgObj = nullptr;
    }
    if (m_updater != nullptr) {
        delete m_updater;
        m_updater = nullptr;
    }
}

void GfGameWaveBattle::fn_710054CBB0() {}

void GfGameWaveBattle::fn_710054CBC0(fw::Message& msg) {
    m_msgObj->recieveMessage(m_msgObj, msg);
}

void GfGameWaveBattle::fn_710054CBE0(unsigned int frames) {
    ml::MicroThread::sys()->sleep(frames, true);
}

void GfGameWaveBattle::fn_710054CC00(const fw::UpdateInfo& info) {
    m_updateInfo = info;
    if (GfManager::isDestroyNow()) {
        fn_710054CCC0();
    }
    if (m_work != nullptr && GfGameUtil::fn_710034AD70()) {
        GfReqCommand::fn_7100640A90(false, 0);
    }
    m_updater->update();
}

void GfGameWaveBattle::fn_710054CCC0() {
    if (m_fsm.m_pState->m_stateID == 8) {
        m_flags |= 2;
    }
}

void GfGameWaveBattle::fn_710054CCE0() {
    m_work = new (getAllocator(ALLOCATOR(0)), GF_NEW_FILE, GF_NEW_LINE, 8) GfWaveBattleWork(this);
}

GfWaveBattleWork::GfWaveBattleWork(GfGameWaveBattle* owner)
    : m_aiList(new (getAllocator(ALLOCATOR(0)), GF_NEW_FILE, GF_NEW_LINE, 8) GfWaveBattleAiList()),
      m_values(new (getAllocator(ALLOCATOR(0)), GF_NEW_FILE, GF_NEW_LINE, 8) GfWaveBattleValueTable()),
      m_objWatcher(new (getAllocator(ALLOCATOR(0)), GF_NEW_FILE, GF_NEW_LINE, 8) GfWaveBattleObjWatcher()),
      m_hashTable(new (getAllocator(ALLOCATOR(0)), GF_NEW_FILE, GF_NEW_LINE, 8)
                  GfWaveBattleHashTable(getAllocator(ALLOCATOR(0)))),
      m_objLink(new (getAllocator(ALLOCATOR(0)), GF_NEW_FILE, GF_NEW_LINE, 8)
                  GfWaveBattleObjLink(getAllocator(ALLOCATOR(0)), m_objWatcher, m_hashTable)),
      m_objListener(new (getAllocator(ALLOCATOR(0)), GF_NEW_FILE, GF_NEW_LINE, 8) GfWaveBattleObjListener()),
      m_fsmCtrl(new (getAllocator(ALLOCATOR(0)), GF_NEW_FILE, GF_NEW_LINE, 8) GfWaveBattleFsmCtrl()),
      m_soundCategory(new (getAllocator(ALLOCATOR(0)), GF_NEW_FILE, GF_NEW_LINE, 8) GfWaveBattleSoundCategory()),
      m_ownerData(new (getAllocator(ALLOCATOR(0)), GF_NEW_FILE, GF_NEW_LINE, 8) GfWaveBattleOwnerData(owner)),
      m_storage(new (getAllocator(ALLOCATOR(0)), GF_NEW_FILE, GF_NEW_LINE, 8) GfWaveBattleStorage()),
      m_soundCtrl(new (getAllocator(ALLOCATOR(0)), GF_NEW_FILE, GF_NEW_LINE, 8)
                  GfWaveBattleSoundCtrl(getAllocator(ALLOCATOR(0)), m_objWatcher)),
      m_sePlayer(new (getAllocator(ALLOCATOR(0)), GF_NEW_FILE, GF_NEW_LINE, 8) GfWaveBattleSePlayer(owner)),
      m_groupTable(new (getAllocator(ALLOCATOR(0)), GF_NEW_FILE, GF_NEW_LINE, 8)
                  GfWaveBattleGroupTable(getAllocator(ALLOCATOR(0)))),
      m_menuContexts(new (getAllocator(ALLOCATOR(0)), GF_NEW_FILE, GF_NEW_LINE, 8) GfWaveBattleMenuContexts(owner)),
      m_party(new (getAllocator(ALLOCATOR(0)), GF_NEW_FILE, GF_NEW_LINE, 8)
                  GfWaveBattleParty(owner, m_objWatcher, m_objListener, m_soundCtrl, m_sePlayer, m_menuContexts)),
      m_camera() {
    m_menuContexts->fn_710055F620(m_party->m_menuTarget);
    m_party->m_padSlots->m_switchListener = this;
}

void GfGameWaveBattle::fn_710054D0A0() {
    if (m_work != nullptr) {
        delete m_work;
        m_work = nullptr;
    }
}

void GfGameWaveBattle::fn_710054D0E0() {
    GfWaveBattleWork* work = m_work;
    work->m_party->fn_7100556CD0();
    work->m_soundCtrl->fn_710056F860();
    work->m_groupTable->fn_7100572180();
}

void GfGameWaveBattle::fn_710054D120() {
    GfWaveBattleWork* work = m_work;
    if (work->m_camera) {
        fw::CameraManager::get()->m_layers[0].pop(work->m_camera, 0.0f);
        work->m_camera = nullptr;
    }
}

void GfGameWaveBattle::fn_710054D1A0() {
    m_work->fn_710054D1B0();
}

void GfWaveBattleWork::fn_710054D1B0() {
    m_camera = new (getAllocator(ALLOCATOR(0)), GF_NEW_FILE, GF_NEW_LINE, 8)
        GfWaveBattleCamera(getAllocator(ALLOCATOR(0)), m_values, m_objWatcher);
    fw::CameraManager::get()->m_layers[0].push(m_camera, 0.0f);
}

bool GfGameWaveBattle::fn_710054D270() {
    return GfManager::isDestroyNow();
}

unsigned int GfGameWaveBattle::fn_710054D280() {
    return m_fsm.m_pState->m_stateID;
}

bool GfGameWaveBattle::fn_710054D290() {
    return (m_flags & 2) != 0;
}

void GfGameWaveBattle::fn_710054D2A0() {
    m_flags &= ~2u;
    m_fsm.setState(0);
}

void GfGameWaveBattle::fn_710054D2C0(unsigned int id) {
    m_fsm.setState(id);
}

void GfGameWaveBattle::fn_710054D2D0() {
    m_flags |= 4;
}

bool GfGameWaveBattle::fn_710054D2E0() {
    return (m_flags & 4) != 0;
}

void GfGameWaveBattle::fn_710054D2F0() {
    m_flags &= ~4u;
}

void GfGameWaveBattle::fn_710054D300() {
    m_flags |= 0x10;
}

bool GfGameWaveBattle::fn_710054D310() {
    return (m_flags & 0x10) != 0;
}

void GfGameWaveBattle::fn_710054D320() {
    m_flags &= ~0x10u;
}

void GfGameWaveBattle::fn_710054D330() {
    m_flags &= ~1u;
}

void GfGameWaveBattle::fn_710054D340() {
    m_flags |= 1;
}

unsigned int GfGameWaveBattle::fn_710054D350() {
    return m_flags & 1;
}

bool GfGameWaveBattle::fn_710054D360() {
    return m_fsm.m_pState->m_stateID != 0;
}

bool GfGameWaveBattle::fn_710054D380() {
    unsigned int id = m_fsm.m_pState->m_stateID;
    return id >= 4 && id < 11;
}

bool GfGameWaveBattle::fn_710054D3A0() {
    unsigned int id = m_fsm.m_pState->m_stateID;
    return id >= 4 && id < 14;
}

bool GfGameWaveBattle::fn_710054D3C0() {
    unsigned int id = m_fsm.m_pState->m_stateID;
    return id >= 11 && id < 15;
}

bool GfGameWaveBattle::fn_710054D3E0() {
    return m_fsm.m_pState->m_stateID == 5;
}

bool GfGameWaveBattle::fn_710054D400() {
    return m_fsm.m_pState->m_stateID == 7;
}

bool GfGameWaveBattle::fn_710054D420() {
    return m_fsm.m_pState->m_stateID == 8;
}

bool GfGameWaveBattle::fn_710054D440() {
    return m_fsm.m_pState->m_stateID == 10;
}

bool GfGameWaveBattle::fn_710054D460() {
    return m_fsm.m_pState->m_stateID == 1;
}

void GfGameWaveBattle::fn_710054D480(bool flag) {
    m_flags = (m_flags & ~8u) | (flag ? 8 : 0);
}

bool GfGameWaveBattle::fn_710054D4A0() {
    return GfGameFlag::getLocal(1, 0xE043) == 0;
}

void GfGameWaveBattle::fn_710054D4D0() {
    GfGameFlag::setLocal(1, 0xE043, 1);
}

void GfGameWaveBattle::fn_710054D4E0() {
    unsigned int waveId = m_waveId;
    unsigned char& state = GfDataManager::getDataGame()->m_waveBattleState[waveId];
    if (state == 1) {
        state = 2;
    }
}

void GfGameWaveBattle::fn_710054D520() {
    unsigned int waveId = m_waveId;
    unsigned char& state = GfDataManager::getDataGame()->m_waveBattleState[waveId];
    if (state == 0) {
        state = 1;
    }
}

void GfGameWaveBattle::fn_710054D570() {
    m_work->m_party->fn_7100556A60(m_waveId);
}

GfWaveBattleParty* GfGameWaveBattle::fn_710054D590() {
    return m_work->m_party;
}

void GfGameWaveBattle::fn_710054D5A0() {
    m_work->m_party->fn_7100556B20(m_waveId);
}

void GfGameWaveBattle::fn_710054D5C0() {
    m_work->m_party->fn_7100556B50(m_waveId);
}

bool GfGameWaveBattle::fn_710054D5E0() {
    return m_isActive;
}

void GfGameWaveBattle::fn_710054D5F0(bool flag) {
    m_isActive = flag;
}

GfWaveBattleAiList* GfGameWaveBattle::fn_710054D600() {
    return m_work->m_aiList;
}

::fw::Camera* GfGameWaveBattle::fn_710054D610() {
    return m_work->m_camera.get();
}

GfWaveBattleValueTable* GfGameWaveBattle::fn_710054D620() {
    return m_work->m_values;
}

GfWaveBattleObjWatcher* GfGameWaveBattle::fn_710054D630() {
    return m_work->m_objWatcher;
}

GfWaveBattleHashTable* GfGameWaveBattle::fn_710054D640() {
    return m_work->m_hashTable;
}

GfWaveBattleObjLink* GfGameWaveBattle::fn_710054D650() {
    return m_work->m_objLink;
}

GfWaveBattleFsmCtrl* GfGameWaveBattle::fn_710054D660() {
    return m_work->m_fsmCtrl;
}

GfWaveBattleSoundCategory* GfGameWaveBattle::fn_710054D670() {
    return m_work->m_soundCategory;
}

GfWaveBattleOwnerData* GfGameWaveBattle::fn_710054D680() {
    return m_work->m_ownerData;
}

GfWaveBattleStorage* GfGameWaveBattle::fn_710054D690() {
    return m_work->m_storage;
}

GfWaveBattleMoverCtrl* GfGameWaveBattle::fn_710054D6A0() {
    return m_moverCtrl;
}

GfWaveBattleSoundCtrl* GfGameWaveBattle::fn_710054D6B0() {
    return m_work->m_soundCtrl;
}

GfWaveBattleSePlayer* GfGameWaveBattle::fn_710054D6C0() {
    return m_work->m_sePlayer;
}

GfWaveBattleGroupTable* GfGameWaveBattle::fn_710054D6D0() {
    return m_work->m_groupTable;
}

GfWaveBattleMenuContexts* GfGameWaveBattle::fn_710054D6E0() {
    return m_work->m_menuContexts;
}

GfWaveBattleWork::~GfWaveBattleWork() {
    if (m_camera) {
        fw::CameraManager::get()->m_layers[0].pop(m_camera, 0.0f);
        m_camera = nullptr;
    }
    if (m_aiList != nullptr) {
        delete m_aiList;
        m_aiList = nullptr;
    }
    if (m_values != nullptr) {
        delete m_values;
        m_values = nullptr;
    }
    if (m_objWatcher != nullptr) {
        delete m_objWatcher;
        m_objWatcher = nullptr;
    }
    if (m_hashTable != nullptr) {
        delete m_hashTable;
        m_hashTable = nullptr;
    }
    if (m_objLink != nullptr) {
        delete m_objLink;
        m_objLink = nullptr;
    }
    if (m_objListener != nullptr) {
        delete m_objListener;
        m_objListener = nullptr;
    }
    if (m_fsmCtrl != nullptr) {
        delete m_fsmCtrl;
        m_fsmCtrl = nullptr;
    }
    if (m_soundCategory != nullptr) {
        delete m_soundCategory;
        m_soundCategory = nullptr;
    }
    if (m_ownerData != nullptr) {
        delete m_ownerData;
        m_ownerData = nullptr;
    }
    if (m_storage != nullptr) {
        delete m_storage;
        m_storage = nullptr;
    }
    if (m_soundCtrl != nullptr) {
        delete m_soundCtrl;
        m_soundCtrl = nullptr;
    }
    if (m_sePlayer != nullptr) {
        delete m_sePlayer;
        m_sePlayer = nullptr;
    }
    if (m_groupTable != nullptr) {
        delete m_groupTable;
        m_groupTable = nullptr;
    }
    if (m_menuContexts != nullptr) {
        delete m_menuContexts;
        m_menuContexts = nullptr;
    }
    if (m_party != nullptr) {
        delete m_party;
        m_party = nullptr;
    }
}

void GfWaveBattleWork::fn_710054D9B0(unsigned int index0, unsigned int index1) {
    m_fsmCtrl->fn_710055B980(index0, index1);
    if (GfWaveBattleSePlayer* sePlayer = GfGameWaveBattle::sys()->m_work->m_sePlayer) {
        sePlayer->fn_71005717E0(9);
    }
}

}  // namespace gf
