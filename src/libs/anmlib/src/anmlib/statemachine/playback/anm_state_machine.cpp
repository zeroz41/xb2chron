#include "anm/StateMachine.h"
#include "anm/AsmBlender.h"
#include "anm/AsmVariable.h"
#include "classes/anm/ReferenceObject.h"
#include "classes/anm/ResASM.h"
#include "classes/anm/SimplexState.h"
#include "classes/anm/FrozenState.h"
#include "classes/anm/LerpBlendTree.h"
#include "classes/anm/SpeedLerpBlendTree.h"
#include "classes/anm/AddBlendTree.h"
#include "classes/anm/LerpAddBlendTree.h"
#include "anm/Array.h"
#include "anm/Util.h"
#include <algorithm>
#include <new>
#include <float.h>
#include "mm/MMStdBase.h"
#include "mm/mtl/IntrusivePtr.h"
#include "mm/mtl/Map.h"
#include "mm/mtl/MTRand.h"
#include "nn/os.h"

#define ANM_STATE_MACHINE_PATH "D:/Monolithsoft/BF2/prog/libs/anmlib/src/anmlib/statemachine/playback/anm_state_machine.cpp"

namespace anm {

StateMachine::StateMachine() : m_interpolate(nullptr), m_elapsed(0.0f), m_pListener(nullptr), m_pBlender(nullptr), m_pVariables(nullptr),
      m_pAllocator(nullptr), m_block(nullptr), m_blockSize(0) {}

StateMachine::~StateMachine() {}

void StateMachine::setup(const ResASM& res, unsigned int layer, mm::mtl::IAllocator& allocator) {
    m_pAllocator = &allocator;
    m_states.setAllocator(m_pAllocator);
    m_additives.setAllocator(m_pAllocator);
    for (unsigned int i = 0; i < res.m_states.size(); i++) {
        const ResStateData& state = res.m_states[i];
        if (state.m_pInfo->m_layer == layer) {
            m_states.insert(StateMap::value_type(state.m_pInfo->m_name, createState(state)));
        }
    }
}

AsmState* StateMachine::createState(const ResStateData& res) {
    switch (res.m_pInfo->m_type) {
    case 0:
        return new (m_pAllocator->allocate(sizeof(SimplexState), 8)) SimplexState(&res, *m_pAllocator);
    case 1:
        return new (m_pAllocator->allocate(sizeof(FrozenState), 8)) FrozenState(&res, *m_pAllocator);
    case 2: {
        const ResBlendTree* pTree = res.m_pInfo->m_pTree;
        switch (pTree->m_type) {
        case 0:
            return new (m_pAllocator->allocate(sizeof(LerpBlendTree), 8)) LerpBlendTree(
                &res, static_cast<const ResLerpTree*>(pTree), *m_pVariables, *m_pAllocator);
        case 2:
            return new (m_pAllocator->allocate(sizeof(SpeedLerpBlendTree), 8)) SpeedLerpBlendTree(
                &res, static_cast<const ResSpeedLerpTree*>(pTree), *m_pVariables, *m_pAllocator);
        case 3:
            return new (m_pAllocator->allocate(sizeof(AddBlendTree), 8)) AddBlendTree(
                &res, static_cast<const ResAddTree*>(pTree), *m_pVariables, *m_pAllocator);
        case 4:
            return new (m_pAllocator->allocate(sizeof(LerpAddBlendTree), 8)) LerpAddBlendTree(
                &res, static_cast<const ResLerpAddTree*>(pTree), *m_pVariables, *m_pAllocator);
        default:
#line 754 ANM_STATE_MACHINE_PATH
            MM_ASSERT(0);
            return nullptr;
        }
    }
    default:
#line 760 ANM_STATE_MACHINE_PATH
        MM_ASSERT(0);
        return nullptr;
    }
}

void StateMachine::cleanup(bool detach) {
    // Switch 2: the detaching is optional, the states are let go either way; m_stateList is cleared too and setup's
    // block goes back to m_pAllocator
    if (detach) {
        if (m_pState) {
            m_pState->dettach(m_pBlender);
        }
        if (m_pPrevState) {
            m_pPrevState->dettach(m_pBlender);
        }
        for (AdditiveMap::iterator n = m_additives.begin(); n != m_additives.end(); ++n) {
            n->second.m_state->dettach(m_pBlender);
        }
    }
    m_pState = nullptr;
    m_pPrevState = nullptr;
    m_additives.clear();
    m_stateList.clear();
    m_states.clear();
    if (m_block != nullptr) {
        if (m_pAllocator != nullptr) {
            m_pAllocator->deallocate(m_block);
        }
        m_blockAllocator.m_parent = nullptr;
        m_blockAllocator.m_begin = 0;
        m_blockAllocator.m_end = 0;
        m_blockAllocator.m_cur = 0;
        m_blockAllocator.m_start = 0;
        m_block = nullptr;
        m_blockSize = 0;
    }
}

TUnk_E4FB18::TUnk_E4FB18() : m_parent(nullptr), m_begin(0), m_end(0), m_cur(0), m_start(0) {}

void* TUnk_E4FB18::allocate(unsigned long size, unsigned long alignment) {
    if (size == 0) {
        return nullptr;
    }
    if (m_cur != 0 && m_end != 0) {
        unsigned long memory = (m_cur + alignment - 1) & -alignment;
        if (memory + size <= m_end) {
            m_cur = memory + size;
            return reinterpret_cast<void*>(memory);
        }
    }
    return m_parent->allocate(size, alignment);
}

void TUnk_E4FB18::deallocate(void* memory) {
    if (memory == nullptr) {
        return;
    }
    // (m_end > memory, not memory < m_end: clang then keeps the m_end test)
    // the block is held as integers (allocate rounds them); the test is made on pointers
    const unsigned char* address = static_cast<const unsigned char*>(memory);
    if (m_begin != 0 && m_end != 0 && reinterpret_cast<const unsigned char*>(m_begin) <= address &&
        reinterpret_cast<const unsigned char*>(m_end) > address) {
        return;
    }
    if (m_parent != nullptr) {
        m_parent->deallocate(memory);
    }
}

void StateMachine::update(float dt) {
    if (m_pState && m_interpolate) {
        m_elapsed += dt;
        float t = m_elapsed / m_interpolate->m_time;
        if (t >= 1.0f) {
            m_pPrevState->dettach(m_pBlender);
            fn_71007A53E0(m_pPrevState);
            m_pState->setWeight(1.0f);
            m_interpolate = nullptr;
            m_elapsed = 0.0f;
        } else {
            if (m_interpolate->m_curve == 1) {
                t = t * ((1.0f - t) * 3.0f) * t + t * (t * t);
            }
            m_pState->setWeight(t);
            m_pPrevState->setWeight(1.0f - t);
        }
    }
    if (!m_additives.empty()) {
        // the additive states that ended, taken out after the walk
        StringPtr ended[16];
        unsigned int count = 0;
        for (AdditiveMap::iterator n = m_additives.begin(); n != m_additives.end(); ++n) {
            n->second.update(dt, m_pBlender, m_pListener);
            if (!n->second.m_state) {
                ended[count++] = n->first;
            }
        }
        for (unsigned int i = 0; i < count; i++) {
            m_additives.erase(ended[i]);
        }
    }
}

void StateMachine::fn_71007A53E0(mm::mtl::IntrusivePtr<AsmState>& state) {
    if (AsmState* p = state.get()) {
        StateMap::iterator n = m_states.find(p->m_pRes->m_pInfo->m_name);
        if (n != m_states.end() && n->second == state) {
            state = nullptr;
        } else {
            m_stateList.push_back(state);
            state = nullptr;
        }
    }
}

void StateMachine::updateFrame(float dt) {
    float rest = 0.0f;
    if (m_pState) {
        float before = m_pState->getLocalTime();
        rest = m_pState->m_speed * dt;
        m_pState->update(dt, m_pListener);
        rest -= m_pState->getLocalTime() - before;
    }
    if (m_pPrevState && m_interpolate->m_type == 1) {
        m_pPrevState->update(dt, m_pListener);
    }
    if (isEnd()) {
        if (const ResLoopCount* pNext = m_pState->m_pRes->m_pInfo->m_pLoopCount) {
            doTrans(pNext->m_pNextState, pNext->m_trans, pNext->m_interpolate, 0.0f, rest);
        }
    }
    if (!m_additives.empty()) {
        for (AdditiveMap::iterator n = m_additives.begin(); n != m_additives.end(); ++n) {
            n->second.updateFrame(dt, m_pListener);
        }
    }
}

bool StateMachine::doTrans(const char* state, const TransInfo& trans, const InterpolateInfo& interpolate, float time,
                           float frame) {
    StateMap::iterator n = m_states.find(state);
    if (n == m_states.end()) {
        return false;
    }
    if (!m_pPrevState) {
        m_pState->onLeave(m_pListener);
        m_pPrevState = m_pState;
    } else if (m_pPrevState->m_weight > 0.5f) {
        m_pState->onLeave(m_pListener);
        m_pState->dettach(m_pBlender);
    } else {
        m_pPrevState->dettach(m_pBlender);
        m_pState->onLeave(m_pListener);
        m_pPrevState = m_pState;
    }
    AsmState* pState = n->second.get();
    if (pState->getRefCount() > 1) {
        pState = createState(*pState->m_pRes);
    }
    m_pState = pState;
    float start;
    switch (trans.m_type) {
    case 0:
        start = trans.m_frame + frame;
        break;
    case 1:
        start = m_pPrevState->getLocalTime();
        break;
    case 2:
        start = trans.m_frame + trans.m_range * rand();
        break;
    case 3:
        start = m_pPrevState->getLocalTime() - time;
        break;
    default:
        start = 0.0f;
        break;
    }
    m_pState->setLocalTime(start);
    if (interpolate.m_time <= FLT_EPSILON) {
        m_pPrevState->dettach(m_pBlender);
        m_pPrevState = nullptr;
        m_pState->setWeight(1.0f);
        m_interpolate = nullptr;
    } else {
        m_pState->setWeight(0.0f);
        m_pPrevState->setWeight(1.0f);
        m_interpolate = &interpolate;
    }
    m_elapsed = 0.0f;
    m_pState->attach(m_pBlender);
    m_pState->onEnter(m_pListener);
    return true;
}

// inline: its static is reached through the GOT, and it sits after clearState, its first user's callee
inline float rand() {
    static mm::mtl::MTRand sRand(nn::os::GetSystemTick().GetInt64Value());
    if (--sRand.m_left <= 0) {
        sRand.nextMt();
    }
    unsigned int y = *sRand.m_next++;
    y ^= y >> 11;
    y ^= (y << 7) & 0x9d2c5680;
    y ^= (y << 15) & 0xefc60000;
    y ^= y >> 18;
    return y * (1.0 / 4294967296.0);
}

bool StateMachine::setState(const char* state, StartFrameType type) {
    StateMap::iterator n = m_states.find(state);
    if (n == m_states.end()) {
        return false;
    }
    clearState();
    AsmState* pState = n->second.get();
#line 358 ANM_STATE_MACHINE_PATH
    MM_ASSERT(pState->getRefCount() == 1);
    m_pState = pState;
    float frame = 0.0f;
    if (AsmClip* clip = m_pState->getBaseClip()) {
        const ResClipData* res = clip->m_pRes;
        if (type == 0) {
            frame = res->m_start;
        } else if (type == 1) {
            frame = res->m_start + res->m_end * rand();
        }
    }
    m_pState->setLocalTime(frame);
    m_pState->setWeight(1.0f);
    m_pState->attach(m_pBlender);
    m_pState->onEnter(m_pListener);
    return true;
}

void StateMachine::clearState() {
    if (m_pPrevState) {
        m_pPrevState->onLeave(m_pListener);
        m_pPrevState->dettach(m_pBlender);
        m_pPrevState = nullptr;
    }
    if (m_pState) {
        m_pState->onLeave(m_pListener);
        m_pState->dettach(m_pBlender);
        m_pState = nullptr;
    }
    m_interpolate = nullptr;
    m_elapsed = 0.0f;
}

const char* StateMachine::getStateName() const {
    if (m_pState) {
        return m_pState->m_pRes->m_pInfo->m_name;
    }
    return nullptr;
}

unsigned long StateMachine::getAttribute(unsigned int category) const {
    if (!m_pState) {
        return 0;
    }
    const ResStateData* res = m_pState->m_pRes;
    if (category == 0) {
        return res->m_pInfo->m_attribute;
    }
    return res->m_attributes[category - 1];
}

bool StateMachine::isEnd() const {
    if (m_pState) {
        int loopCount = m_pState->m_loopCount;
        bool done = m_pState->m_loop >= loopCount;
        return loopCount != 0 && done;
    }
    return false;
}

bool StateMachine::isLoop() const {
    if (m_pState) {
        return m_pState->m_loopCount == 0;
    }
    return false;
}

void StateMachine::setLocalTime(float time) {
    if (m_pState) {
        m_pState->setLocalTime(time);
    }
}

float StateMachine::getLocalTime() const {
    if (m_pState) {
        return m_pState->getLocalTime();
    }
    return 0.0f;
}

void StateMachine::setSpeed(float speed) {
    if (AsmState* pState = m_pState.get()) {
        pState->m_speed = speed;
        pState->onSetSpeed();
    }
    if (AsmState* pState = m_pPrevState.get()) {
        pState->m_speed = speed;
        pState->onSetSpeed();
    }
}

float StateMachine::getSpeed() const {
    if (m_pState) {
        return m_pState->m_speed;
    }
    return 0.0f;
}

bool StateMachine::doEaseInAdditive(const char* state, float time, float weight, InterpolateType type,
                                    InterpolateCurve curve) {
    StateMap::iterator n = m_states.find(state);
    if (n == m_states.end()) {
        return false;
    }
    AsmState* pState = n->second.get();
    if (pState->getRefCount() != 1) {
        pState = createState(*pState->m_pRes);
    }
    AdditiveInfo info;
    m_additives.insert(AdditiveMap::value_type(n->first, info));
    AdditiveMap::iterator a = m_additives.find(n->first);
    if (a != m_additives.end()) {
        a->second.easeIn(m_pBlender, m_pListener, pState, time, weight, type, curve);
    }
    return true;
}

bool StateMachine::doEaseOutAdditive(const char* state, float time, InterpolateType type, InterpolateCurve curve) {
    AdditiveMap::iterator n = m_additives.find(state);
    if (n == m_additives.end()) {
        return false;
    }
    n->second.easeOut(m_pBlender, m_pListener, time, type, curve);
    return true;
}

bool StateMachine::setAdditiveStateWeight(const char* state, float weight) {
    AdditiveMap::iterator n = m_additives.find(state);
    if (n == m_additives.end()) {
        return false;
    }
    AdditiveInfo& info = n->second;
    info.m_scale = weight;
    if (AsmState* pState = info.m_state.get()) {
        float t = 1.0f;
        if (info.m_mode != AdditiveInfo::MODE_NONE) {
            if (info.m_mode == AdditiveInfo::MODE_IN) {
                t = info.m_elapsed / info.m_time;
            } else if (info.m_mode == AdditiveInfo::MODE_OUT) {
                t = 1.0f - info.m_elapsed / info.m_time;
            }
            t = clamp(t, 0.0f, 1.0f);
            if (info.m_curve == 1) {
                t = t * ((1.0f - t) * 3.0f) * t + t * (t * t);
            }
        }
        pState->setWeight(info.m_weight * info.m_scale * t);
    }
    return true;
}

bool StateMachine::setAdditiveStateSpeed(const char* state, float speed) {
    AdditiveMap::iterator n = m_additives.find(state);
    if (n == m_additives.end()) {
        return false;
    }
    if (AsmState* pState = n->second.m_state.get()) {
        pState->m_speed = speed;
        pState->onSetSpeed();
    }
    return true;
}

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

// executeCmd's command and select node lookups (executeCmd itself is not written yet)
