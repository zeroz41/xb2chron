// Switch 2 only (Mercenaries Plus): GfWaveBattleMsgObj (GfArenaBattle's twin: the message object GfGameWaveBattle
// passes MsgGameWaveBattle to) and GfWaveBattleStorage (the party's and the enemies' chara data). No symbol, RTTI or
// donor names either class or this unit.
#include "gf/FileStaticVec3.h"  // Switch 2: this unit constructs its two constants
#include "classes/gf/unit_710054C580.h"
#include "classes/gf/GfObjManager.h"
#include "classes/gf/GfObjSetup.h"
#include "classes/gf/GfObjSetupBlade.h"
#include "gf/MsgGameWaveBattle.h"

namespace gf {

bool GfWaveBattleMsgObj::recieveMessage(fw::MessageObject* sender, fw::Message& msg) {
    if (msg.m_id == MsgGameWaveBattle::ID) {
        fn_710055DF40(sender, static_cast<MsgGameWaveBattle&>(msg));
        return true;
    }
    return false;
}

void GfWaveBattleMsgObj::fn_710055DF40(fw::MessageObject* sender, MsgGameWaveBattle& msg) {
    switch (msg.m_type) {
    case 1:
        m_owner->fn_710054D680()->fn_710055DEF0();
        break;
    case 2:
        m_owner->fn_710054CCC0();
        break;
    case 3:
        m_owner->fn_710054D2A0();
        break;
    case 4: {
        bool retry = m_owner->fn_710054D310();
        m_owner->setWaveId(msg.m_value);
        if (retry) {
            m_owner->fn_710054D2C0(14);
        } else {
            m_owner->fn_710054CCE0();
            m_owner->fn_710054D570();
            m_owner->fn_710054D2C0(4);
        }
        break;
    }
    }
}

GfWaveBattleMsgObj::GfWaveBattleMsgObj(GfGameWaveBattle* owner) : m_owner(owner) {}

GfWaveBattleMsgObj::~GfWaveBattleMsgObj() {}

GfWaveBattleStorage::~GfWaveBattleStorage() {}

WavePartyChrData* GfWaveBattleStorage::fn_710055EC90(GF_OBJ_HANDLE* handle) {
    if (handle == reinterpret_cast<GF_OBJ_HANDLE*>(-1)) {
        return nullptr;
    }
    GfObjSetupBlade* setup = mm::mtl::rttiCast<GfObjSetupBlade>(GfObjManager::getObjInfo(handle)->m_setup);
    for (WavePartyChrData& data : m_partyChrData) {
        if (data.m_objId == static_cast<int>(setup->m_bdatId)) {
            return &data;
        }
    }
    return nullptr;
}

}  // namespace gf
