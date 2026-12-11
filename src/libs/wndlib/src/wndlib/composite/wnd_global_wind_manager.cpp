#include "classes/wnd/LocalWind.h"
#include "mm/mtl/Vector.h"
#include "wnd/Array.h"
#include "classes/wnd/GlobalWind.h"
#include "classes/wnd/GlobalWindManager.h"
#include "classes/wnd/ConpoundWind.h"
#include "wnd/ResConpoundWind.h"
#include "wnd/UpdateInfo.h"
#include "mm/MMStdBase.h"
#include "classes/mm/mtl/IAllocator.h"

namespace wnd {

GlobalWindManager::GlobalWindManager() : m_currentIndex(-1), m_debugIndex(-1) {}

void GlobalWindManager::setup(const Array<const ResConpoundWind*>& resWind, mm::mtl::IAllocator* allocator) {
    const ResConpoundWind* const* resWinds = resWind.m_pElements;
    m_resWindNum = resWind.m_size;
    m_ppResWinds = resWinds;
    m_pWinds = new (allocator->allocate(sizeof(mm::mtl::Vector<ConpoundWind>), 8)) mm::mtl::Vector<ConpoundWind>(allocator);
    unsigned int num = resWind.m_size;
    m_pWinds->resize(num);
    for (unsigned int i = 0; i < num; i++) {
        MM_ASSERT(resWind[i]);
        ConpoundWind& wind = (*m_pWinds)[i];
        wind.m_pRes = resWind[i];
    }
}

void GlobalWindManager::fn_7100946680() {
    m_pWinds->clear();
    delete m_pWinds;
}

bool GlobalWindManager::setCurrentWind(int index) {
    if (index > static_cast<int>(m_pWinds->size())) {
        return false;
    }
    if (m_currentIndex != index) {
        if (m_debugIndex == -1) {
            ConpoundWind* pWind = index == -1 ? nullptr : &(*m_pWinds)[index];
            m_globalWind.changeNode(pWind, 1.0f);
            m_globalWind.setWind(pWind);
        }
        m_currentIndex = index;
    }
    return true;
}

}  // namespace wnd

template void mm::mtl::Vector<wnd::LocalWindHitCache>::expand(size_t, size_t);
