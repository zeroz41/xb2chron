#include "mm/mtl/Vector.h"
#include "classes/anm/MirrorMapper.h"
#include "classes/anm/MirrorAnimation.h"
#include "classes/anm/MirrorAnimation.h"
#include "anm/AnimationObject.h"
#include "classes/anm/Animation.h"
#include "classes/anm/Binding.h"
#include "classes/anm/MirrorMapper.h"
#include "classes/anm/ReferenceObject.h"
#include "classes/anm/Skeleton.h"
#include "anm/Array.h"
#include "anm/QsTransform.h"
#include "mm/MMStdBase.h"
#include "mm/mtl/Vector.h"

namespace anm {

MirrorAnimation::~MirrorAnimation() {
    if (m_pMapper != nullptr) {
        m_pMapper->release();
        m_pMapper = nullptr;
    }
    if (m_pOriginal != nullptr) {
        m_pOriginal->release();
        m_pOriginal = nullptr;
    }
}

void MirrorAnimation::sampleTrucks(float time, const anm::Binding& binding, anm::QsTransform* pOut) const {
    mm::mtl::Vector<QsTransform> pose(m_pAllocator);
    unsigned int count = m_pOriginal->m_indexTable.size();
    pose.resize(count);
    const Skeleton* pSkeleton = m_pMapper->m_pSkeleton;
    for (unsigned int i = 0; i < count; i++) {
        if (m_pOriginal->m_indexTable[i] < 0) {
            pose[i] = pSkeleton->m_referencePose[i];
        }
    }
    m_pOriginal->m_pAnimation->sampleTrucks(time, *m_pOriginal, pose.data());
    m_pMapper->mirrorPose(*m_pOriginal, binding, pose.data(), pOut);
}

bool MirrorAnimation::getExtractMotion(float time, anm::QsTransform* pOut) const {
    QsTransform motion;
    if (m_pOriginal->m_pAnimation->getExtractMotion(time, &motion)) {
        m_pMapper->mirrorExtractMotion(motion, pOut);
        return true;
    }
    return false;
}

bool MirrorAnimation::getDeltaExtractMotion(float time, float delta, bool loop, anm::QsTransform* pOut) const {
    QsTransform motion;
    if (m_pOriginal->m_pAnimation->getDeltaExtractMotion(time, delta, loop, &motion)) {
        m_pMapper->mirrorExtractMotion(motion, pOut);
        return true;
    }
    return false;
}

int MirrorAnimation::getImplType() const {
    return m_pOriginal->m_pAnimation->getImplType();
}

Binding* MirrorAnimation::createBinding() {
    unsigned int count = m_pOriginal->m_indexTable.size();
    mm::mtl::IAllocator* pAllocator = m_pAllocator;
    // the index table follows the binding in one allocation
    unsigned int size = sizeof(Binding) + count * sizeof(short);
    Binding* pBinding = new (pAllocator->allocate(size, 8)) Binding(pAllocator);
    pBinding->m_pAnimation = this;
    addRef();
    pBinding->m_indexTable.m_pElements = reinterpret_cast<short*>(pBinding + 1);
    pBinding->m_indexTable.m_size = count;
    for (unsigned short i = 0; i < count; i++) {
        short index = m_pMapper->m_pairs[i];
        if (index < 0) {
            index = m_pOriginal->m_indexTable[i];
        }
        pBinding->m_indexTable[i] = index;
    }
    unsigned int extraCount = m_pOriginal->m_extraBindings.size();
    if (extraCount != 0) {
        pBinding->m_extraBindings.m_pElements = m_pOriginal->m_extraBindings.m_pElements;
        pBinding->m_extraBindings.m_size = extraCount;
    }
    pBinding->addRef();
    return pBinding;
}

}  // namespace anm
