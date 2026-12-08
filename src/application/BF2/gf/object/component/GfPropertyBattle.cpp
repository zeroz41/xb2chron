#include "gf/FileStaticVec3.h"
#include "classes/gf/pc/GfPropertyBattle.h"
#include "classes/gf/GfComPropertyPc.h"
#include "classes/gf/GfObj.h"
#include "classes/btl/CharacterManager.h"
#include "gf/MsgPcBattleStart.h"

namespace gf { namespace pc {

// 2 words from the original: it stores m_isRegistered before forming the table address (store scheduling)
GfPropertyBattle::GfPropertyBattle()
    : m_registerId(-1), m_actionParam(0), pad_10(1.0f), m_startValue(0), pad_17(0), pad_18(0), m_isRegistered(false) {}

void GfPropertyBattle::setup(const GfComPropertyPc& property) {
    GF_OBJ_HANDLE* handle = static_cast<GfObj*>(property.m_owner)->m_handle;
    m_registerId = btl::CharacterManager::sys()->Register(handle, false);
    m_isRegistered = true;
}

void GfPropertyBattle::cleanup(const GfComPropertyPc& property) {
    if (m_isRegistered) {
        if (m_registerId >= 0) {
            btl::CharacterManager::sys()->Release(m_registerId, static_cast<GfObj*>(property.m_owner)->m_handle);
            m_registerId = -1;
        }
        m_isRegistered = false;
    }
}

void GfPropertyBattle::flush(const gf::GfComPropertyPc&) {}

void GfPropertyBattle::SetStartCondition(MsgPcBattleStart& msg) {
    m_startValue = msg.m_value;
    m_startParam0 = msg.m_param0;
    m_startParam1 = msg.m_param1;
}

}}  // namespace gf::pc
