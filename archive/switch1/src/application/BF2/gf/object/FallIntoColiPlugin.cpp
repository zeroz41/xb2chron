#include "gf/GfSearchParam.h"
#include "classes/fw/ReferenceFrame.h"
#include "classes/gf/GfComTransform.h"
#include "classes/gf/pc/FallIntoColiPlugin.h"
#include "classes/fw/ComponentObject.h"
#include "classes/fw/UpdatableObject.h"
#include "classes/gf/GfGameSearchObj.h"
#include "fw/UpdateInfo.h"
#include "gf/MsgObjectNotifyDead.h"
#include "gf/pc/StateUtil.h"
#include "mm/Math.h"
#include "classes/gf/GfComSlot.h"

namespace gf { namespace pc {

FallIntoColiPlugin::FallIntoColiPlugin() : m_activeTime(0.0f), m_stillTime(0.0f) {}

FallIntoColiPlugin::~FallIntoColiPlugin() {}

// searches below the PC for a collision it may have fallen into (update looks at what it finds)
bool FallIntoColiPlugin::setup(gf::GfComBehaviorPc& behavior) {
    gf::GfSearchParam param;
    param.m_radius = 1.0f;
    param.m_checks = gf::GfSearchParam::CHECK_RADIUS | gf::GfSearchParam::CHECK_HEIGHT;
    param.m_heightUp = 0.0f;
    param.m_heightDown = 30.0f;
    param.m_baseObj = reinterpret_cast<gf::GF_OBJ_HANDLE*>(-1);
    GfComTransform* transform = behavior.m_owner->getComponent<GfComTransform>(gf::GFCOM_SLOT_TRANSFORM);
    mm::mtl::IntrusivePtr<fw::ReferenceFrame> frame = transform->getFrame();
    param.m_frame = frame;
    m_searchObj = gf::GfGameSearchObj::createObj(param);
    gf::GfGameSearchObj::setEnable(m_searchObj, false);
    return true;
}

void FallIntoColiPlugin::cleanup(gf::GfComBehaviorPc&) {
    if (m_searchObj != reinterpret_cast<gf::GF_SEARCH_OBJ*>(-1)) {
        gf::GfGameSearchObj::destroyObj(m_searchObj);
        m_searchObj = reinterpret_cast<gf::GF_SEARCH_OBJ*>(-1);
    }
}

void FallIntoColiPlugin::onActivate() {
    m_activeTime = 0.0f;
    m_stillTime = 0.0f;
}

void FallIntoColiPlugin::onDeactivate() {
    gf::GfGameSearchObj::setEnable(m_searchObj, false);
}

void FallIntoColiPlugin::update(gf::GfComBehaviorPc& behavior, const fw::UpdateInfo& info) {
    m_activeTime = info.m_deltaTime + m_activeTime;
    if (m_activeTime >= 10.0f) {
        if (!gf::GfGameSearchObj::isEnable(m_searchObj)) {
            gf::GfGameSearchObj::setEnable(m_searchObj, true);
            m_height = getHeight(behavior);
        }
        if (mm::fabs(getHeight(behavior) - m_height) <= 1.0f) {
            // stuck in place with something found around the PC for 5 seconds: a death by a fall into a collision
            m_stillTime = info.m_deltaTime + m_stillTime;
            if (m_stillTime >= 5.0f && gf::GfGameSearchObj::getObj(m_searchObj)->m_num_nodes != 0) {
                MsgObjectNotifyDead msg;
                msg.m_deadType = 7;
                StateUtil::notifyDead(behavior, msg, true);
            }
        } else {
            m_height = getHeight(behavior);
            m_stillTime = 0.0f;
        }
    }
}

float FallIntoColiPlugin::getHeight(gf::GfComBehaviorPc& behavior) const {
    GfComTransform* transform = behavior.m_owner->getComponent<GfComTransform>(gf::GFCOM_SLOT_TRANSFORM);
    mm::mtl::IntrusivePtr<fw::ReferenceFrame> frame = transform->getFrame();
    return frame->getWorldTransform().position.y;
}

mm::mtl::RTTI FallIntoColiPlugin::m_rtti("FallIntoColiPlugin", &Plugin::m_rtti, nullptr);

}}  // namespace gf::pc
