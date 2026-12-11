#include "classes/ml/DrGlobalIBLPack.h"
#include "ml/DrLightObjGlobalIBL.h"
#include "classes/ml/DrMan.h"
#include "ml/DrLightMan.h"
#include "ml/DrShdLgtGlobalIBL.h"
#include "ml/DrShdLgtMan.h"

namespace ml {

bool DrGlobalIBLPack::checkFileType(const void* data) {
    const GlobalIBLFileHeader* header = static_cast<const GlobalIBLFileHeader*>(data);
    if (header->m_magic != 0x4C424947) {  // "GIBL"
        return false;
    }
    return header->m_version == 10100 || header->m_version == 20000;
}

DrGlobalIBLPack::DrGlobalIBLPack(const void* data, int viewIdx)
    : m_prev(nullptr), m_next(nullptr), m_viewIdx(viewIdx), m_data(data),
      m_lights(&DrMan::getIns()->m_memAllocator[1]), m_flags(0), m_prevFlags(0), m_captureMode(1) {}

DrGlobalIBLPack::~DrGlobalIBLPack() {
    release();
    for (unsigned int i = 0; i < m_lights.size(); ++i) {
        if (m_lights[i] != nullptr) {
            delete m_lights[i];
            m_lights[i] = nullptr;
        }
    }
    m_lights.clear();
    m_memPool.release();
}

void DrGlobalIBLPack::release() {
    DrMan* man = DrMan::getIns();
    for (unsigned int i = 0; i < m_lights.size(); ++i) {
        man->m_lightMan->m_shdLgtMan->m_pGlobalIBL->removeObj(m_lights[i], m_viewIdx);
    }
}

void DrGlobalIBLPack::update() {
    DrMan* man = DrMan::getIns();
    if ((m_flags ^ m_prevFlags) & FLAG_HIDE) {
        if (m_flags & FLAG_HIDE) {
            for (unsigned int i = 0; i < m_lights.size(); ++i) {
                man->m_lightMan->m_shdLgtMan->m_pGlobalIBL->removeObj(m_lights[i], m_viewIdx);
            }
        } else {
            for (unsigned int i = 0; i < m_lights.size(); ++i) {
                man->m_lightMan->m_shdLgtMan->m_pGlobalIBL->addObj(m_lights[i], m_viewIdx);
            }
        }
    }
    if (!(m_flags & FLAG_HIDE)) {
        for (unsigned int i = 0; i < m_lights.size(); ++i) {
            m_lights[i]->update();
        }
    }
    m_prevFlags = m_flags;
}

}  // namespace ml
