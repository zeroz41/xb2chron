// Switch 2 only (Mercenaries Plus): the wave player's target IK plugin (WavePlayerTargetIKPlugin, see its header).
// No symbol, RTTI or donor names this unit; its code follows Switch 1's TargetIKPlugin.cpp.
#include "gf/FileStaticVec3.h"  // this unit constructs its two constants first in its static initializer
#include "classes/gf/unit_71005AB250.h"
#include "classes/gf/unit_71005A7230.h"
#include "classes/gf/unit_71005BA290.h"
#include "classes/fw/ParamList.h"
#include "classes/fw/ParamManager.h"
#include "classes/gf/GfBdatChrBlMP.h"
#include "classes/gf/GfComIK.h"
#include "classes/gf/GfComSlot.h"

namespace gf {

WavePlayerTargetIKPlugin::WavePlayerTargetIKPlugin()
    : m_target(reinterpret_cast<GF_OBJ_HANDLE*>(-1)), m_upRatio(1.0f), m_downRatio(1.0f), m_invalid(false) {}

WavePlayerTargetIKPlugin::~WavePlayerTargetIKPlugin() {}

void WavePlayerTargetIKPlugin::onActivate() {}

void WavePlayerTargetIKPlugin::onDeactivate() {
    m_target = reinterpret_cast<GF_OBJ_HANDLE*>(-1);
    resetLook();
}

bool WavePlayerTargetIKPlugin::setup(GfComBehaviorWavePlayer& behavior) {
    GfComIK* ik = behavior.getObj()->findComponent<GfComIK>(GFCOM_SLOT_IK);
    m_solver = ik->getSolver<fw::LookIkSolver>(3);
    m_param = fw::ParamManager::get()->m_paramLists[5]->getAdapter(4);
    m_invalid = GfBdatChrBlMP::sys()->fn_71001F4E00(
                    behavior.getObj()->findComponent<TUnk_E3FD40>(GFCOM_SLOT_PROPERTY)->fn_71005BB1B0()) != 0;
    return true;
}

// update (fn_71005AB500) and its file-static isActiveRange (fn_71005AB820) are not written: near-misses kept in
// the lane notes (an fadd operand order and a 4-instruction schedule)

mm::mtl::RTTI WavePlayerTargetIKPlugin::m_rtti("", &Plugin::m_rtti, nullptr);

}  // namespace gf
