// Switch 2 places AsmState's loop count and notify members here, between SimplexState's (Switch 1: AddBlendTree.cpp,
// the first state's unit)
#include "classes/anm/SimplexState.h"
#include "classes/anm/ResASM.h"
#include "anm/AsmBlender.h"
#include "anm/AsmListener.h"
#include "anm/StateMachine.h"
#include "anm/Util.h"

namespace anm {

SimplexState::SimplexState(const ResStateData* pRes, mm::mtl::IAllocator& allocator) : AsmState(pRes, allocator) {
    m_clip.createControl(pRes->m_clips[0], allocator);
}

SimplexState::~SimplexState() {
    m_clip.destroyControl();
}

void SimplexState::attach(AsmBlender* blender) {
    blender->addClip(m_clip);
}

void SimplexState::dettach(AsmBlender* blender) {
    blender->removeClip(m_clip);
}

void SimplexState::onEnter(AsmListener* listener) {
    initLoopCount();
    m_speed = 1.0f;
    onSetSpeed();
    notifyEnter(listener);
}

void AsmState::initLoopCount() {
    const ResState* pInfo = m_pRes->m_pInfo;
    const Binding* pBinding = m_pRes->m_clips[0].m_pBinding;
    m_loop = 0;
    const ResLoopCount* pLoopCount = pInfo->m_pLoopCount;
    if (pLoopCount != nullptr) {
        m_loopCount = pLoopCount->m_min + static_cast<unsigned int>(pLoopCount->m_range * rand());
    } else if (pBinding != nullptr && Util::getPlayMode(*pBinding) == PLAY_MODE_ONCE) {
        m_loopCount = 1;
    } else {
        m_loopCount = 0;
    }
}

void AsmState::notifyEnter(AsmListener* listener) {
    for (int kind = 0; kind < 5; kind++) {
        if (listener != nullptr && m_pRes->m_enterAnnotations[kind].size() != 0) {
            CallBackDetector::execute(*listener, AsmListener::CALLBACK_ENTER, m_pRes->m_enterAnnotations[kind]);
        }
        const Array<ResClipData>& clips = m_pRes->m_clips;
        for (unsigned int i = 0; i < clips.size(); i++) {
            const ResClipData& clip = clips[i];
            if (listener != nullptr && clip.m_frameAnnotations[kind].size() != 0) {
                CallBackDetector::executeStartFrame(*listener, clip.m_start, clip.m_frameAnnotations[kind]);
            }
        }
    }
}

void SimplexState::onLeave(AsmListener* listener) {
    notifyLeave(listener);
}

void AsmState::notifyLeave(AsmListener* listener) {
    if (listener == nullptr) {
        return;
    }
    for (int kind = 0; kind < 5; kind++) {
        if (m_pRes->m_leaveAnnotations[kind].size() != 0) {
            CallBackDetector::execute(*listener, AsmListener::CALLBACK_LEAVE, m_pRes->m_leaveAnnotations[kind]);
        }
    }
}

void SimplexState::update(float dt, AsmListener* listener) {
    countLoop(m_clip.update(dt, listener));
}

void SimplexState::onSetSpeed() {
    m_clip.setSpeed(m_speed);
}

void SimplexState::onSetWeight() {
    m_clip.setWeight(m_weight);
}

void SimplexState::setLocalTime(float time) {
    m_clip.setLocalTime(time);
}

float SimplexState::getLocalTime() const {
    return m_clip.getLocalTime();
}

AsmClip* SimplexState::getBaseClip() const {
    return const_cast<AsmClip*>(&m_clip);
}

}  // namespace anm
