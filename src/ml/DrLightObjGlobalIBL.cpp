#include "ml/DrLightObjGlobalIBL.h"
#include "classes/ml/DrMan.h"
#include "ml/DrPixlMan.h"
#include "grlib/CGLibCtl.h"
#include "ml/DrResQueryObj.h"
#include <math.h>

namespace ml {

// Switch 2 builds these in a unit of their own (Switch 1: DrEnvironmentAnim.cpp)
void DrLightObjGlobalIBL::bindVertex(unsigned int index) {
    m_bindIndex = index;
    grlib::CGLibCtlVertex::setVertex(m_meshes[index].m_vertex);
}

void DrLightObjGlobalIBL::drawVertex() {
    m_meshes[m_bindIndex].m_index.drawIndex();
}

unsigned int DrLightObjGlobalIBL::getPriority() const {
    return m_priority;
}

void DrLightObjGlobalIBL::beginOccQuery() {
    DrPixlOccQuery* occ = DrMan::getIns()->m_pixlMan->m_occQuery;
    m_meshes[m_bindIndex].m_query->begin(occ);
}

void DrLightObjGlobalIBL::endOccQuery() {
    m_meshes[m_bindIndex].m_query->end();
}

float DrLightObjGlobalIBL::calcSimilarity(const DrLightObjGlobalIBL& other) const {
    float sum = 0.0f;
    for (int i = 0; i < 4; i++) {
        sum += fabsf(m_similarityVec[i].x - other.m_similarityVec[i].x);
        sum += fabsf(m_similarityVec[i].y - other.m_similarityVec[i].y);
        sum += fabsf(m_similarityVec[i].z - other.m_similarityVec[i].z);
        sum += fabsf(m_similarityVec[i].w - other.m_similarityVec[i].w);
    }
    return sum;
}

}  // namespace ml
