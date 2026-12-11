#include "classes/ml/ScnObjModelDrSys.h"
#include "classes/ml/Scn.h"
#include "classes/ml/ScnRenderDrSys.h"
#include "ml/AttrTransform.h"

namespace ml {

ScnObjModelDrSys::ScnObjModelDrSys(Scn* scn, const void* res, const char* name)
    : ScnObjModel(scn, name), m_pMdlObj(nullptr), m_pRes(res), m_unkFlag(false), m_unkValue(0) {
    m_drMan = m_scn->m_renderDrSys->m_drMan;
}

void ScnObjModelDrSys::update() {}

void ScnObjModelDrSys::apply() {
    getTrans(false)->update();
    if (isDisp()) {
        if (m_pMdlObj != nullptr) {
            m_pMdlObj->setDisp(true);
            DrMdlObj* mdl = m_pMdlObj;
            if (isClip()) {
                mdl->m_dispFlags |= 0x2;
            } else {
                mdl->m_dispFlags &= ~0x2;
            }
            float& speed = m_pMdlObj->m_speed;
            // Switch 2 reads the render copy's flags (fn_7100BBD9C0(false))
            speed = static_cast<const ScnObjModel*>(this)->fn_7100BBD9C0(false)->m_unkFlag6 ? m_frameSpd : 0.0f;
        }
    } else if (m_pMdlObj != nullptr) {
        m_pMdlObj->setDisp(false);
    }
}

void ScnObjModelDrSys::setGroups(int groups) { m_pMdlObj->setGroups(groups); }

int ScnObjModelDrSys::getGroups() { return m_pMdlObj->getGroups(); }

void ScnObjModelDrSys::setAlpha(float alpha) { m_pMdlObj->setAlpha(alpha); }

float ScnObjModelDrSys::getAlpha() const { return m_pMdlObj->getAlpha(); }

void ScnObjModelDrSys::setWriteStencil(bool enable) { m_pMdlObj->setWriteStencil(enable); }

void ScnObjModelDrSys::setAlwaysTexStm(bool enable) { m_pMdlObj->setAlwaysTexStm(enable); }

bool ScnObjModelDrSys::isMdlTexStm() const { return m_pMdlObj->isMdlTexStm(); }

bool ScnObjModelDrSys::isMemTexStm() const { return m_pMdlObj->isMemTexStm(); }

const mm::Vec3& ScnObjModelDrSys::getAABBMax() const { return m_pMdlObj->getAABBMax(); }

const mm::Vec3& ScnObjModelDrSys::getAABBMin() const { return m_pMdlObj->getAABBMin(); }

const mm::Vec3& ScnObjModelDrSys::getCenter() const { return m_pMdlObj->getCenter(); }

float ScnObjModelDrSys::getLength() const { return m_pMdlObj->getLength(); }

}  // namespace ml
