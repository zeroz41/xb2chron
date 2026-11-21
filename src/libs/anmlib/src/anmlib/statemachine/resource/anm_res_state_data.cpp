#include "classes/anm/ResASM.h"

#include "mm/mtl/Vector.h"
#include "string.h"

namespace anm {

ResStateData::ResStateData() : m_pInfo(nullptr) {
    memset(m_attributes, 0, sizeof(m_attributes));
}

void ResStateData::setFrameAnnotation(unsigned int kind, unsigned int clip, float frame,
                                      const AsmAnnotetion& annotation) {
    m_clips[clip].setFrameAnnotation(kind, frame, annotation);
}

void ResStateData::sortAnnotation(unsigned int kind) {
    for (unsigned int i = 0; i < m_clips.size(); i++) {
        if (m_clips[i].m_unsorted) {
            m_clips[i].sortAnnotation(kind);
        }
    }
}

void ResStateData::cleanup() {
    m_pInfo = nullptr;
    for (unsigned int i = 0; i < m_clips.size(); i++) {
        m_clips[i].cleanup();
    }
    for (int kind = 0; kind < 5; kind++) {
        m_enterAnnotations[kind].clear();
        m_leaveAnnotations[kind].clear();
    }
}

}  // namespace anm

// the clip and annotation vectors' growth (their users are not written yet)
template void mm::mtl::Vector<anm::ResClipData>::resize(size_t);
#ifndef XC2_SW2  // the Switch 1 Vector's own member (the Switch 2 Vector is libc++ 19's std::vector)
template void mm::mtl::Vector<anm::AsmKeyframeAnnotation>::assign(const mm::mtl::Vector<anm::AsmKeyframeAnnotation>&);
#endif
