#include "classes/anm/ResASM.h"
#include "classes/anm/LerpAddBlendTree.h"
#include "classes/anm/LerpBlendTree.h"
#include "classes/anm/AddBlendTree.h"
#include "anm/Array.h"
#include "algorithm"
#include "anm/AsmBlender.h"
#include "anm/AsmListener.h"
#include "anm/AsmVariable.h"
#include "math.h"
#include "mm/MMStdBase.h"
#include "mm/mtl/IntrusivePtr.h"
#include "mm/mtl/Vector.h"
#include <new>

namespace anm {

LerpAddBlendTree::LerpAddBlendTree(const ResStateData* pRes, const ResLerpAddTree* pTree,
                                   mm::mtl::Vector<Variable>& variables, mm::mtl::IAllocator& allocator,
                                   AsmClip* pClips)
    : AsmState(pRes, allocator), m_pTree(pTree), m_pClips(pClips), m_clipCount(pRes->m_clips.size()),
      m_ownsClips(pClips == nullptr) {
    if (pClips == nullptr) {
        m_pClips = static_cast<AsmClip*>(allocator.allocate(sizeof(AsmClip) * m_clipCount, 8));
    }
    for (unsigned int i = 0; i < m_clipCount; i++) {
        AsmClip* pClip = new (&m_pClips[i]) AsmClip();
        pClip->createControl(pRes->m_clips[i], allocator);
    }
    m_pVariable = &variables[m_pTree->m_variableIndex];
    MM_ASSERT(m_pVariable->getVarType() == VAR_FLOAT);
}

LerpAddBlendTree::~LerpAddBlendTree() {
    for (unsigned int i = 0; i < m_clipCount; i++) {
        m_pClips[i].destroyControl();
        m_pClips[i].~AsmClip();
    }
    if (m_ownsClips) {
        m_pAllocator->deallocate(m_pClips);
    }
    m_pClips = nullptr;
    m_clipCount = 0;
}

void LerpAddBlendTree::attach(AsmBlender* blender) {
    for (unsigned int i = 0; i < m_clipCount; i++) {
        blender->addClip(m_pClips[i]);
    }
}

void LerpAddBlendTree::dettach(AsmBlender* blender) {
    for (unsigned int i = 0; i < m_clipCount; i++) {
        blender->removeClip(m_pClips[i]);
    }
}

void LerpAddBlendTree::onEnter(AsmListener* listener) {
    initLoopCount();
    m_speed = 1.0f;
    onSetSpeed();
    notifyEnter(listener);
}

void LerpAddBlendTree::onLeave(AsmListener* listener) {
    notifyLeave(listener);
}

void LerpAddBlendTree::update(float dt, AsmListener* listener) {
    adjustWeight();
    countLoop(m_pClips[0].update(dt, listener));
    for (unsigned int i = 1; i < m_clipCount; i++) {
        m_pClips[i].update(dt, nullptr);
    }
}

void LerpAddBlendTree::adjustWeight() {
    unsigned int baseCount = m_pTree->m_baseCount;
    for (unsigned int i = 0; i < baseCount; i++) {
        m_pClips[i].setWeight(m_weight);
    }
    float key;  // (declared first: the original's frame keeps it above the value)
    float value;
    m_pVariable->getValue(&value);
    key = value;
    const Array<ResLerpAddNode>& nodes = m_pTree->m_nodes;
    ArrayIterartor<const ResLerpAddNode> it = std::lower_bound(nodes.begin(), nodes.end(), key, CompLerpAddNode());
    int index = it - nodes.begin();
    int last = nodes.size() - 1;
    index = index < last ? index : last;
    int prev = index - 1 < 0 ? 0 : index - 1;
    bool positive = !(key < 0.0f);  // (kept as a value: the original selects on `key >= 0`, unordered included)
    index = positive ? index : prev;
    float position = m_pTree->m_nodes[index].m_position;
    float rate;
    if (fabsf(position) > 1.1920929e-07f) {
        rate = value / position;
    } else {
        rate = 0.0f;
    }
    unsigned int count = m_pTree->m_nodes.size();
    for (unsigned int i = 0; i < count; i++) {
        if (i == index) {
            m_pClips[baseCount + i].setWeight(rate * m_weight);
        } else {
            m_pClips[baseCount + i].setWeight(0.0f);
        }
    }
}

void LerpAddBlendTree::setLocalTime(float time) {
    for (unsigned int i = 0; i < m_clipCount; i++) {
        m_pClips[i].setLocalTime(time);
    }
}

float LerpAddBlendTree::getLocalTime() const {
    return m_pClips[0].getLocalTime();
}

void LerpAddBlendTree::onSetSpeed() {
    for (unsigned int i = 0; i < m_clipCount; i++) {
        m_pClips[i].setSpeed(m_speed);
    }
}

void LerpAddBlendTree::onSetWeight() {
    adjustWeight();
}

AsmClip* LerpAddBlendTree::getBaseClip() const {
    return m_pClips;
}

LerpBlendTree::LerpBlendTree(const ResStateData* pRes, const ResLerpTree* pTree, mm::mtl::Vector<Variable>& variables,
                             mm::mtl::IAllocator& allocator, AsmClip* pClips)
    : AsmState(pRes, allocator), m_pTree(pTree), m_pClips(pClips), m_clipCount(pRes->m_clips.size()),
      m_ownsClips(pClips == nullptr) {
    if (pClips == nullptr) {
        m_pClips = static_cast<AsmClip*>(allocator.allocate(sizeof(AsmClip) * m_clipCount, 8));
    }
    for (unsigned int i = 0; i < m_clipCount; i++) {
        AsmClip* pClip = new (&m_pClips[i]) AsmClip();
        pClip->createControl(pRes->m_clips[i], allocator);
    }
    m_pVariable = &variables[m_pTree->m_variableIndex];
    MM_ASSERT(m_pVariable->getVarType() == VAR_FLOAT);
}

LerpBlendTree::~LerpBlendTree() {
    for (unsigned int i = 0; i < m_clipCount; i++) {
        m_pClips[i].destroyControl();
        m_pClips[i].~AsmClip();
    }
    if (m_ownsClips) {
        m_pAllocator->deallocate(m_pClips);
    }
    m_pClips = nullptr;
    m_clipCount = 0;
}

void LerpBlendTree::attach(AsmBlender* blender) {
    for (unsigned int i = 0; i < m_clipCount; i++) {
        blender->addClip(m_pClips[i]);
    }
}

void LerpBlendTree::dettach(AsmBlender* blender) {
    for (unsigned int i = 0; i < m_clipCount; i++) {
        blender->removeClip(m_pClips[i]);
    }
}

void LerpBlendTree::onEnter(AsmListener* listener) {
    initLoopCount();
    m_speed = 1.0f;
    onSetSpeed();
    notifyEnter(listener);
}

void LerpBlendTree::onLeave(AsmListener* listener) {
    notifyLeave(listener);
}

void LerpBlendTree::update(float dt, AsmListener* listener) {
    adjustWeight();
    countLoop(m_pClips[0].update(dt, listener));
    for (unsigned int i = 1; i < m_clipCount; i++) {
        m_pClips[i].update(dt, nullptr);
    }
}

void LerpBlendTree::adjustWeight() {
    float key;  // (declared first: the original's frame keeps it above the value)
    float value;
    m_pVariable->getValue(&value);
    key = value;
    const Array<ResLerpNode>& nodes = m_pTree->m_nodes;
    ArrayIterartor<const ResLerpNode> it = std::upper_bound(nodes.begin(), nodes.end(), key, CompLerpNode());
    unsigned int index;
    if (it == nodes.begin()) {
        index = 0;
    } else {
        index = it - nodes.begin();
        unsigned int last = nodes.size() - 1;
        index = (index < last ? index : last) - 1;
    }
    float from = m_pTree->m_nodes[index].m_position;
    float to = m_pTree->m_nodes[index + 1].m_position;
    float rate = (value - to) / (from - to);
    for (unsigned int i = 0; i < m_clipCount; i++) {
        if (i == index) {
            m_pClips[index].setWeight(rate * m_weight);
        } else if (i == index + 1) {
            m_pClips[i].setWeight((1.0f - rate) * m_weight);
        } else {
            m_pClips[i].setWeight(0.0f);
        }
    }
}

void LerpBlendTree::setLocalTime(float time) {
    for (unsigned int i = 0; i < m_clipCount; i++) {
        m_pClips[i].setLocalTime(time);
    }
}

float LerpBlendTree::getLocalTime() const {
    return m_pClips[0].getLocalTime();
}

void LerpBlendTree::onSetSpeed() {
    for (unsigned int i = 0; i < m_clipCount; i++) {
        m_pClips[i].setSpeed(m_speed);
    }
}

void LerpBlendTree::onSetWeight() {
    adjustWeight();
}

AsmClip* LerpBlendTree::getBaseClip() const {
    return m_pClips;
}

AddBlendTree::AddBlendTree(const ResStateData* pRes, const ResAddTree* pTree, mm::mtl::Vector<Variable>& variables,
                           mm::mtl::IAllocator& allocator, AsmClip* pClips)
    : AsmState(pRes, allocator), m_pTree(pTree), m_pClips(pClips), m_clipCount(pRes->m_clips.size()),
      m_ownsClips(pClips == nullptr) {
    if (pClips == nullptr) {
        m_pClips = static_cast<AsmClip*>(allocator.allocate(sizeof(AsmClip) * m_clipCount, 8));
    }
    for (unsigned int i = 0; i < m_clipCount; i++) {
        AsmClip* pClip = new (&m_pClips[i]) AsmClip();
        pClip->createControl(pRes->m_clips[i], allocator);
    }
    m_pVariables = &variables;
}

AddBlendTree::~AddBlendTree() {
    for (unsigned int i = 0; i < m_clipCount; i++) {
        m_pClips[i].destroyControl();
        m_pClips[i].~AsmClip();
    }
    if (m_ownsClips) {
        m_pAllocator->deallocate(m_pClips);
    }
    m_pClips = nullptr;
    m_clipCount = 0;
}

void AddBlendTree::attach(AsmBlender* blender) {
    for (unsigned int i = 0; i < m_clipCount; i++) {
        blender->addClip(m_pClips[i]);
    }
}

void AddBlendTree::dettach(AsmBlender* blender) {
    for (unsigned int i = 0; i < m_clipCount; i++) {
        blender->removeClip(m_pClips[i]);
    }
}

void AddBlendTree::onEnter(AsmListener* listener) {
    initLoopCount();
    m_speed = 1.0f;
    onSetSpeed();
    notifyEnter(listener);
}

void AddBlendTree::onLeave(AsmListener* listener) {
    notifyLeave(listener);
}

void AddBlendTree::update(float dt, AsmListener* listener) {
    adjustWeight();
    countLoop(m_pClips[0].update(dt, listener));
    for (unsigned int i = 1; i < m_clipCount; i++) {
        m_pClips[i].update(dt, nullptr);
    }
}

// (inline: Switch 2 has no copy of its own, update and onSetWeight carry it)
inline void AddBlendTree::adjustWeight() {
    unsigned int baseCount = m_pTree->m_baseCount;
    for (unsigned int i = 0; i < baseCount; i++) {
        m_pClips[i].setWeight(m_weight);
    }
    for (unsigned int i = 0; i < m_pTree->m_nodes.size(); i++) {
        const ResAddNode& node = m_pTree->m_nodes[i];
        float value;
        (*m_pVariables)[node.m_variableIndex].getValue(&value);
        m_pClips[baseCount + i].setWeight(value * m_weight);
    }
}

void AddBlendTree::setLocalTime(float time) {
    for (unsigned int i = 0; i < m_clipCount; i++) {
        m_pClips[i].setLocalTime(time);
    }
}

float AddBlendTree::getLocalTime() const {
    return m_pClips[0].getLocalTime();
}

void AddBlendTree::onSetSpeed() {
    for (unsigned int i = 0; i < m_clipCount; i++) {
        m_pClips[i].setSpeed(m_speed);
    }
}

void AddBlendTree::onSetWeight() {
    adjustWeight();
}

AsmClip* AddBlendTree::getBaseClip() const {
    return m_pClips;
}

// assigned in the body in this order: the original's stores pair up so
AdditiveInfo::AdditiveInfo() {
    m_mode = MODE_NONE;
    m_weight = 1.0f;
    m_scale = 1.0f;
    m_time = 0.01f;
    m_curve = InterpolateCurve(0);
    m_type = InterpolateType(1);
    m_elapsed = 0.0f;
}

void AdditiveInfo::easeIn(AsmBlender* blender, AsmListener* listener, mm::mtl::IntrusivePtr<AsmState> state,
                          float time, float weight, InterpolateType type, InterpolateCurve curve) {
    if (AsmState* current = m_state.get()) {
        current->onLeave(listener);
        m_state->dettach(blender);
        m_state = nullptr;
    }
    m_state = state;
    m_state->setLocalTime(0.0f);
    m_state->attach(blender);
    m_state->onEnter(listener);
    if (fabsf(time) < 1.1920929e-07f) {
        m_state->setWeight(m_scale * weight);
        m_mode = MODE_NONE;
    } else {
        m_time = time;
        m_curve = curve;
        m_type = type;
        m_state->setWeight(0.0f);
        m_mode = MODE_IN;
    }
    m_weight = weight;
    m_elapsed = 0.0f;
}

void AdditiveInfo::easeOut(AsmBlender* blender, AsmListener* listener, float time, InterpolateType type,
                           InterpolateCurve curve) {
    if (fabsf(time) < 1.1920929e-07f) {
        if (AsmState* current = m_state.get()) {
            current->onLeave(listener);
            m_state->dettach(blender);
            m_state = nullptr;
        }
        m_elapsed = 0.0f;
        m_mode = MODE_NONE;
    } else {
        m_time = time;
        m_curve = curve;
        m_type = type;
        m_elapsed = 0.0f;
        m_mode = MODE_OUT;
    }
}

void AdditiveInfo::updateFrame(float dt, AsmListener* listener) {
    bool easing = m_mode != MODE_NONE && m_type == 0;
    if (m_state.get() != nullptr && !easing) {
        m_state->update(dt, listener);
    }
}

void AdditiveInfo::update(float dt, AsmBlender* blender, AsmListener* listener) {
    AsmState* state = m_state.get();
    if (state == nullptr || m_mode == MODE_NONE) {
        return;
    }
    m_elapsed += dt;
    float t = m_elapsed / m_time;
    if (m_mode == MODE_IN) {
        if (t >= 1.0f) {
            t = 1.0f;
            m_mode = MODE_NONE;
        }
        if (m_curve == 1) {
            t = t * ((1.0f - t) * 3.0f) * t + t * (t * t);
        }
    } else {
        if (t >= 1.0f) {
            m_mode = MODE_NONE;
            state->onLeave(listener);
            m_state->dettach(blender);
            m_state = nullptr;
            return;
        }
        if (m_curve == 1) {
            t = t * ((1.0f - t) * 3.0f) * t + t * (t * t);
        }
        t = 1.0f - t;
    }
    state->setWeight(t * m_weight * m_scale);
}

}  // namespace anm
