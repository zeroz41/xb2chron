// Switch 2 only (Mercenaries Plus). This unit's first functions (fn_71005AA300..fn_71005AA880, the gimmick
// undulation rows and their callers in unit_71005A3CE0's range) are not written yet; then the wave player's access
// plugin (WavePlayerAccessPlugin, see its header). No symbol, RTTI or donor names this unit.
#include "gf/FileStaticVec3.h"  // this unit constructs its two constants first in its static initializer
#include "classes/gf/unit_71005AA300.h"
#include "classes/gf/unit_71005BA290.h"
#include "classes/gf/GfComBehavior.h"
#include "classes/gf/GfComSlot.h"
#include "classes/gf/GfObj.h"
#include "classes/gf/SCOM_ACCESS_TARGET.h"
#include "classes/gf/SCOM_ACTION_WINDOW_POS.h"
#include "classes/fw/ParamManager.h"

namespace gf {

WavePlayerAccessPlugin::WavePlayerAccessPlugin()
    : m_target(reinterpret_cast<GF_OBJ_HANDLE*>(-1)), m_property(nullptr) {}

WavePlayerAccessPlugin::~WavePlayerAccessPlugin() {
    SCOM_ACTION_WINDOW_POS::create(0);
}

void WavePlayerAccessPlugin::onActivate() {}

void WavePlayerAccessPlugin::onDeactivate() {
    m_target = reinterpret_cast<GF_OBJ_HANDLE*>(-1);
    m_property = nullptr;
}

const mm::mtl::RTTI* WavePlayerAccessPlugin::getRTTI() const {
    return &m_rtti;
}

bool WavePlayerAccessPlugin::onSetup(GfComBehavior& behavior) {
    m_property = behavior.getObj()->getComponent<TUnk_E3FD40>(GFCOM_SLOT_PROPERTY);
    m_paramList = fw::ParamManager::get()->m_paramLists[5];
    SCOM_ACTION_WINDOW_POS::create(-64);
    return true;
}

void WavePlayerAccessPlugin::onCleanup(GfComBehavior&) {
    m_target = reinterpret_cast<GF_OBJ_HANDLE*>(-1);
    SCOM_ACCESS_TARGET::create(m_target);
}

void WavePlayerAccessPlugin::onUpdate(GfComBehavior& behavior, const fw::UpdateInfo& info) {
    fn_71005AAD80(behavior, info);
}

mm::mtl::RTTI WavePlayerAccessPlugin::m_rtti("", &Plugin::m_rtti, nullptr);

}  // namespace gf
