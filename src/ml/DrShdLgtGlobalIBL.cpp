#include <list>
#include "classes/ml/DrMan.h"
#include "ml/DrLightObjGlobalIBL.h"
#include "ml/DrPixlMan.h"
#include "ml/DrPixlPostMan.h"
#include "ml/DrPixlPostObjCubeMapMultiIBL.h"
#include "ml/DrPixlPostParm.h"
#include "ml/DrShdLgtGlobalIBL.h"
#include "algorithm"
#include "grlib/CGLibCtl.h"
#include "grlib/CGLibDblUniformBlock.h"
#include "grlib/CGLibUniBaseUtility.h"
#include "mm/Vec4.h"
#include <string.h>

namespace ml {
namespace _dr_shd_lgt_glb_ibl {
bool CompareByPriority(const DrLightObjGlobalIBL* a, const DrLightObjGlobalIBL* b) {
    return a->getPriority() > b->getPriority();
}
}  // namespace _dr_shd_lgt_glb_ibl

DrShdLgtGlobalIBL::~DrShdLgtGlobalIBL() {
    for (ViewInfo& view : m_view) {
        if (view.m_uniformBlock != nullptr) {
            delete view.m_uniformBlock;
            view.m_uniformBlock = nullptr;
        }
        view.m_objList.clear();
    }
}

void DrShdLgtGlobalIBL::update(int viewIdx) {
    DrMan* drMan = m_drMan;
    if (viewIdx != 0) {
        if (viewIdx < 1) return;
        if (!drMan->m_viewInfo[viewIdx].m_enable) return;
    }
    updateView(viewIdx);
}

void DrShdLgtGlobalIBL::addObj(DrLightObjGlobalIBL* obj, int viewIdx) {
    m_view[viewIdx].m_objList.push_back(obj);
}

void DrShdLgtGlobalIBL::render(DrShdLgtMan* lgtMan) {
    if (!m_drMan->m_postParm[m_drMan->m_postParmIdx]->m_multiIBL) return;
    renderIndexTable();
    renderLinkList(lgtMan);
    for (const Slot& slot : m_view[m_drMan->m_postParmIdx].m_slot) {
        if (slot.m_obj == nullptr || slot.m_state[(slot.m_frame + 2) % 3] == 3) continue;
        bool loading = false;
        for (int k = 0; k < 3; k++) {
            loading |= slot.m_state[k] == 2;
        }
        if (loading) {
            grlib::CGLibCtlShader::setMemoryBarrierBit(0x12);
            renderByLinkList(lgtMan);
            return;
        }
    }
}

bool DrShdLgtGlobalIBL::isEnable() const {
    int idx = m_drMan->m_postParmIdx;
    return m_view[idx].m_objList.size() > 0;
}

void DrShdLgtGlobalIBL::delViewInfo(int viewIdx) {}

void DrShdLgtGlobalIBL::resetColorBuff(int viewIdx) {
    if (m_drMan->m_postParm[viewIdx]->m_iblColorMode == 3) {
        m_view[viewIdx].m_resetColorBuff = true;
    }
}

void DrShdLgtGlobalIBL::updateUniformBlock(int viewIdx) {
    updateUniformBlockImpl(viewIdx);
}
}  // namespace ml

// removeObj's list removal (removeObj is not written yet: it reaches the view's DrPixlPostMan through Switch 2's
// wkPixlManRes, which DrPixlMan.h does not lay out yet)
template std::list<ml::DrLightObjGlobalIBL*, mm::mtl::StlAllocator<ml::DrLightObjGlobalIBL*> >::__remove_return_type
std::list<ml::DrLightObjGlobalIBL*, mm::mtl::StlAllocator<ml::DrLightObjGlobalIBL*> >::remove(
    ml::DrLightObjGlobalIBL* const&);
