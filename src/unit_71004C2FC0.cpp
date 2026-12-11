#include "classes/gf/unit_71004C2FC0.h"
#include "classes/gf/GfMenuCallContext.h"
#include "classes/gf/GfMenuObject.h"
#include "gf/GfMenuSequence.h"

namespace gf {

GfMenuObjMnu311Result::GfMenuObjMnu311Result(unsigned int handle)
    : GfMenuObject(handle), m_itemList(nullptr), m_seq(this), m_listenerFlag(false), m_resultKind(0), m_mission(0),
      m_resultValues(), m_points(), m_amiiboBonus(false), m_callContext(nullptr), m_pointAdapters(),
      m_bonusAdapters() {}

GfMenuObjMnu311Result::~GfMenuObjMnu311Result() {
    if (m_callContext != nullptr) {
        m_callContext->release();
        m_callContext = nullptr;
    }
}

void GfMenuObjMnu311Result::finalize() {
    GfMenuObject::finalize();
}

void GfMenuObjMnu311Result::update(const fw::UpdateInfo& info) {
    m_seq.update(info);
    GfMenuObject::update(info);
}

bool GfMenuObjMnu311Result::fn_71004C4590(float deltaTime) {
    if (m_callContext != nullptr && m_callContext->isActive()) {
        return false;
    }
    if (m_callContext != nullptr) {
        m_callContext->release();
        m_callContext = nullptr;
    }
    m_seq.addJob(&GfMenuObjMnu311Result::fn_71004C46F0);
    return true;
}

bool GfMenuObjMnu311Result::fn_71004C46F0(float deltaTime) {
    m_seq.addJob(&GfMenuObjMnu311Result::fn_71004C4630);
    return true;
}

}  // namespace gf
