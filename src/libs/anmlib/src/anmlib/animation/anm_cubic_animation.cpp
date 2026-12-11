#include "anm/AnimationObject.h"
#include "classes/anm/Animation.h"
#include "anm/CubicCurve.h"
#include "classes/anm/Binding.h"
#include "classes/anm/CubicAnimation.h"
#include "anm/Array.h"
#include "algorithm"
#include "new"
#include "anm/ExtraBinding.h"
#include "anm/Locomotion.h"
#include "anm/QsTransform.h"
#include "anm/SerialiseArg.h"
#include "math.h"
#include "mm/MMStdBase.h"
#include "mm/Quat.h"

namespace anm {

Binding::Binding(mm::mtl::IAllocator* pAllocator) : ReferenceObject(pAllocator), m_pAnimation(nullptr) {
    m_indexTable.m_pElements = nullptr;
    m_indexTable.m_size = 0;
    m_extraBindings.m_pElements = nullptr;
    m_extraBindings.m_size = 0;
}

Binding::Binding(const SerialiseArg& arg) {
    ExtraBinding* pExtraBindings = m_extraBindings.m_pElements;
    for (unsigned int i = 0; i < m_extraBindings.size(); i++) {
        new (&pExtraBindings[i]) ExtraBinding(arg);
    }
}

Binding::~Binding() {
    if (m_pAnimation != nullptr) {
        m_pAnimation->release();
        m_pAnimation = nullptr;
    }
}

}  // namespace anm
