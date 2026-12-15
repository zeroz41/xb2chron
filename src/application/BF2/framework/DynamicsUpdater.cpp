#include "classes/fw/DynamicsUpdater.h"
#include "classes/fw/EffectPoint.h"
#include "classes/fw/EffectCasterBase.h"
#include "classes/fw/EffectManager.h"
#include "classes/anm/Pose.h"
#include "classes/skd/CollisionObject.h"
#include "classes/skd/Dynamics.h"
#include "classes/fw/DynamicsColObjUpdater.h"
#include "classes/fw/DynamicsDrawer.h"
#include "classes/fw/DyanmicsManager.h"
#include "mm/mtl/IntrusiveList.h"
#include "mm/mtl/Queue.h"
#include "anm/JobQueue.h"
#include "classes/fw/ManagerObject.h"
#include "classes/fw/AnimationManager.h"
#include "classes/fw/ReferenceFrame.h"
#include "classes/anm/ThreadPool.h"
#include "classes/mm/mtl/IAllocator.h"
#include "classes/mm/mtl/PtrSingleton.h"
#include "fw/Allocator.h"
#include "classes/fw/Framework.h"
#include "fw/UpdateInfo.h"
#include "classes/fw/FrameworkMemory.h"
#include "classes/fw/WindForceCalculator.h"
#include "classes/fw/WindProbe.h"
#include "classes/skd/DynamicsSolver.h"
#include "classes/wnd/LocalWind.h"
#include "classes/wnd/WindProbe.h"
#include "mm/Quat.h"
#include "string.h"

namespace fw {

DynamicsUpdater::DynamicsUpdater()
    : m_pDynamics(nullptr), m_enable(true), m_enableMovement(true), m_resetRequest(false), m_timeScale(1.0f),
      m_transform(), m_prevTransform(), m_pDrawer(nullptr) {
    m_transform.position = mm::Vec3::zero;
    m_transform.rotation = mm::Quat::identity;
    m_prevTransform.position = mm::Vec3::zero;
    m_prevTransform.rotation = mm::Quat::identity;
}

DynamicsUpdater::~DynamicsUpdater() {
    unbind();
}

void DynamicsUpdater::unbind() {
    if (m_pDynamics != nullptr) {
        m_pDynamics->release();
        m_pDynamics = nullptr;
    }
    m_frame = nullptr;
}

inline void DynamicsUpdater::copyFrameTransform() {
    if (m_frame.get() != nullptr) {
        m_transform = m_frame.get()->getWorldTransform();
    }
}

void DynamicsUpdater::bind(skd::Dynamics* dynamics, mm::mtl::IntrusivePtr<ReferenceFrame> frame) {
    unbind();
    m_pDynamics = dynamics;
    dynamics->addRef();
    m_frame = frame;
    copyFrameTransform();
}

void DynamicsUpdater::setEnableMovement(bool enable) {
    if (enable != m_enableMovement) {
        m_enableMovement = enable;
        if (enable) {
            copyFrameTransform();
        }
    }
}

void DynamicsUpdater::update(const UpdateInfo& info) {
    if (m_enable) {
        if (m_callback.isValid()) {
            m_callback();
        }
        if (m_resetRequest) {
            m_pDynamics->resetDynamics();
            m_resetRequest = false;
        } else if (m_enableMovement) {
            const Transform& transform = m_frame->getWorldTransform();
            m_pDynamics->notifyMovement(transform.position, transform.rotation,
                                        m_transform.position + m_prevTransform.position,
                                        m_transform.rotation * m_prevTransform.rotation);
            m_transform = transform;
        }
        m_pDynamics->update(info.m_deltaTime * m_timeScale);
        anm::Pose* pose = m_pDynamics->m_packet.m_pBindPose;
        pose->syncLocalSpace();
        pose->syncModelSpace();
    }
}

void DynamicsUpdater::drawDebug() {
    if (m_pDrawer != nullptr) {
        ReferenceFrame* frame = m_frame.get();
        frame->syncWorldMatrix();
        mm::Mat44 mtx = frame->m_worldMatrix;
        m_pDrawer->draw(mtx, *m_pDynamics);
    }
}

DynamicsColObjUpdater::DynamicsColObjUpdater() : m_pColObj(nullptr) {}

DynamicsColObjUpdater::~DynamicsColObjUpdater() {
    unbind();
}

void DynamicsColObjUpdater::unbind() {
    if (m_pColObj != nullptr) {
        m_pColObj->release();
        m_pColObj = nullptr;
    }
}

void DynamicsColObjUpdater::bind(skd::CollisionObject* colObj) {
    unbind();
    m_pColObj = colObj;
    colObj->addRef();
}

void DynamicsColObjUpdater::update() {
    m_pColObj->update();
}

// Switch 2 builds the jobs and WindForceCalculator in this file (Switch 1 had them in wind_force_calculator.cpp):
// their code sits between DynamicsColObjUpdater's and EffectCasterBase's, WindForceCalculator::m_rtti in its .data
const char* DynamicsColUpdateJob::_TYPE_NAME = "DynamicsColUpdateJob";
const char* DynamicsUpdateJob::_TYPE_NAME = "DynamicsUpdateJob";

DynamicsColUpdateJob::DynamicsColUpdateJob(unsigned int count)
    : anm::Job(_TYPE_NAME, sizeof(DynamicsColUpdateJob), 0), m_count(count) {}

void DynamicsColUpdateJob::exec(anm::Job& job) {
    DynamicsColUpdateJob& colJob = static_cast<DynamicsColUpdateJob&>(job);
    // the updaters walked by pointer next to the count (an indexed loop compares the count in 64 bits)
    DynamicsColObjUpdaterInterface** updaters = colJob.m_updaters;
    for (unsigned int i = 0; i < colJob.m_count; ++updaters, ++i) {
        (*updaters)->update();
    }
}

DynamicsUpdateJob::DynamicsUpdateJob(unsigned int count)
    : anm::Job(_TYPE_NAME, sizeof(DynamicsUpdateJob), 1), m_count(count), m_info(nullptr) {}

void DynamicsUpdateJob::exec(anm::Job& job) {
    DynamicsUpdateJob& updateJob = static_cast<DynamicsUpdateJob&>(job);
    // the updaters walked by pointer next to the count (an indexed loop compares the count in 64 bits)
    DynamicsUpdaterInterface** updaters = updateJob.m_updaters;
    for (unsigned int i = 0; i < updateJob.m_count; ++updaters, ++i) {
        (*updaters)->update(*updateJob.m_info);
    }
}

mm::mtl::IntrusivePtr<WindForceCalculator> WindForceCalculator::create() {
    return new (FrameworkMemory::getAllocator(5), 16, MM_NEW_FILE, MM_NEW_LINE) WindForceCalculator();
}

WindForceCalculator::WindForceCalculator() : m_probe(nullptr), m_scale(1.0f) {}

WindForceCalculator::~WindForceCalculator() {
    unbindProbe();
}

void WindForceCalculator::unbindProbe() {
    if (m_probe != nullptr) {
        m_probe->release();
        m_probe = nullptr;
    }
}

void WindForceCalculator::bindProbe(WindProbe& probe) {
    unbindProbe();
    m_probe = &probe;
    probe.addRef();
}

void WindForceCalculator::calcForce(float, const skd::DynamicsSolver& solver, mm::mtl::Vector<mm::Vec3>* pForces) {
    if (m_probe == nullptr) {
        return;
    }
    const wnd::WindProbe* probe = m_probe->m_pProbe;
    if (probe == nullptr || probe->m_pGlobalWind == nullptr) {
        return;
    }
    const mm::Vec3& globalWind = probe->m_blender.m_winds[(probe->m_windIndex + solver.m_index) % 12];
    mm::Quat rotation = probe->m_transform.rotation;
    mm::Quat inverse = mm::Quat::inverse(rotation);
    mm::Vec3 wind = inverse.rotate(globalWind);
    for (unsigned int i = 0; i < pForces->size(); i++) {
        const skd::ResNode& resNode = (*solver.m_nodes.m_pResNodes)[i];
        (*pForces)[i] = wind * resNode.m_windRate * m_scale;
    }
    if (probe->m_hitCaches.size() == 0) {
        return;
    }
    for (unsigned int i = 0; i < pForces->size(); i++) {
        const skd::ResNode& resNode = (*solver.m_nodes.m_pResNodes)[i];
        mm::Vec3 position;
        probe->m_transform.rotation.rotate(position, solver.m_nodes.m_nodes[i].m_pos);
        for (const wnd::LocalWindHitCache& hitCache : probe->m_hitCaches) {
            mm::Vec3 localWind;
            hitCache.pWind->calcEffectiveWind(position, &localWind);
            mm::Vec3 force = inverse.rotate(localWind);
            (*pForces)[i] += force * resNode.m_windRate * m_scale;
        }
    }
}

// WindForceCalculator::m_rtti is not defined here: Switch 2 keeps it as initialized data in this unit's .data
// (0x7100E1E0B0: "", ForceCalculator's, none) and this unit's initializer only builds s_casterList, while
// mm::mtl::RTTI's constructor makes it a dynamic initialization (stores in _GLOBAL__sub_I_DynamicsUpdater.cpp)

mm::mtl::FixedVector<EffectCasterBase*, 256> EffectCasterBase::s_casterList;

void EffectCasterBase::tail() {
    mm::mtl::FixedVector<EffectCasterBase*, 256> list;
    for (unsigned int i = 0; i < s_casterList.size(); i++) {
        if (s_casterList[i]->m_isDead) {
            list.push_back(s_casterList[i]);
        }
    }
    for (unsigned int i = 0; i < list.size(); i++) {
        if (list[i] != nullptr) {
            delete list[i];
            list[i] = nullptr;
        }
    }
}

EffectCasterBase::EffectCasterBase(const EffectPoint* point, unsigned int layer)
    : m_pModel(nullptr), pad_20(nullptr), pad_28(0), m_isDead(false) {
    if (this != nullptr && mm::mtl::PtrSingleton<EffectManager>::sys() != nullptr) {
        m_pointCount = 1;
        m_pPoint = nullptr;
        if (point != nullptr) {
            m_pPoint = const_cast<EffectPoint*>(point);
            m_pointCount += point->getPointCount();
            m_pPoint->addRef();
        }
        pad_8 = nullptr;
        m_layer = layer;
        m_pAllocator = Framework::getAllocator();
        mm::mtl::PtrSingleton<EffectManager>::sys()->addCaster(this);
    }
    s_casterList.push_back(this);
}

EffectCasterBase::~EffectCasterBase() {
    if (m_pPoint != nullptr) {
        m_pPoint->release();
        m_pPoint = nullptr;
    }
    mm::mtl::PtrSingleton<EffectManager>::sys()->remove(this);
    mm::mtl::PtrSingleton<EffectManager>::sys()->removeCaster(this, true);
    for (EffectCasterBase** it = s_casterList.begin(); it != s_casterList.end();) {
        if (*it == this) {
            it = s_casterList.erase(it);
        } else {
            ++it;
        }
    }
}

void EffectCasterBase::setScl(float scl) {
    mm::mtl::PtrSingleton<EffectManager>::get()->sendCaster(this, scl);
}

void EffectCasterBase::setMotionFrame(float frame) {
    mm::mtl::PtrSingleton<EffectManager>::get()->sendCasterFrame(this, frame);
}

void EffectCasterBase::setStateName(const char* name) {
    mm::mtl::PtrSingleton<EffectManager>::get()->sendCasterStateName(this, name);
}

void EffectCasterBase::setEfpMat(mm::Mat44& mtx, const char* name, int index) {
    mm::mtl::PtrSingleton<EffectManager>::get()->sendCaster(this, mtx, name, index);
}

void EffectCasterBase::changeLayer(unsigned int index, unsigned int layer) {
    if (m_layer != layer && m_pPoint != nullptr) {
        m_layer = layer;
        mm::mtl::PtrSingleton<EffectManager>::get()->changeLayerCaster(this, index, layer);
        m_pPoint->m_layer = layer;
    }
}

}  // namespace fw
