// xbrd's library (ScnObjModelDrSysStandard::apply's matrix copy asserts with xbrd's mcl path)
#define MM_LIB_FROM_XBRD
#include "mm/Mat44.h"
#include "ml/AttrTransform.h"
#include "classes/ml/Scn.h"
#include "classes/ml/ScnPoolObj.h"
#include "classes/ml/ScnObjModel.h"
#include "classes/ml/ScnObjModelDrSys.h"
#include "classes/ml/ScnObjModelDrSysStandard.h"
#include "grlib/CGLibTextureBuffer.h"
#include "grlib/CGLibCtl.h"
#include "classes/ml/DrAPCache.h"
#include "classes/ml/DrAPCacheNx.h"
#include "ml/DrAPGxType.h"
#include "classes/ml/DrAPCache.h"
#include "classes/ml/DrAPCacheNx.h"
#include "classes/ml/DrCalcClipWorkCone.h"
#include "classes/ml/DrCalcClipWorkPlane.h"
#include "classes/ml/DrCalcClipWorkShadowPlane.h"
#include "classes/ml/DrLightObjLocalIBL.h"
#include "classes/ml/DrShdLgtClustered.h"
#include "classes/ml/DrShdLgtHybrid.h"
#include "classes/ml/DrShdLgtTileBasedDr.h"
#include "classes/ml/ScnObjIBLDr.h"
#include "classes/ml/ScnObjLightDrSys.h"
#include "classes/ml/ScnObjModelDrSys.h"
#include "classes/ml/ScnObjModelDrSysStandard.h"
#include "classes/navi/NvmshAcObj.h"
#include "classes/navi/NvmshManager.h"
#include "classes/navi/NvmshResMan.h"
#include "grlib/CGLibCtl.h"
#include "grlib/CGLibRenderTarget.h"
#include "grlib/CGLibSampler.h"
#include "grlib/CGLibState.h"
#include "grlib/CGLibTextureBuffer.h"
#include "grlib/CGLibUniBaseUtility.h"
#include "grlib/CGLibVtxIndex.h"
#include "idcoli/IDColiGrandObj.h"
#include "idcoli/IDColiInput.h"
#include "idcoli/IDColiTreeTop.h"
#include "idcoli/IDColiUtilColi.h"
#include "ml/CriticalSection.h"
#include "ml/DrAPGxType.h"
#include "ml/DrCalcClipMan.h"
#include "ml/DrCalcGpuCost.h"
#include "ml/DrCalcMan.h"
#include "ml/DrCalcViewWork.h"
#include "ml/DrPixlPostObjExpStencil.h"
#include "ml/DrPixlPostObjUnbranchToDepth.h"
#include "ml/DrResFetch.h"
#include "ml/DrResMdoUniformBlock.h"
#include "ml/DrShdCubeCapFilter.h"
#include "ml/DrShdDataList.h"
#include "ml/DrShdDataObj.h"
#include "ml/DrShdLgtMan.h"
#include "navi/NvmshAcMan.h"
#include "classes/ml/DrMan.h"
#include "classes/ml/Scn.h"
#include "classes/ml/ScnPoolObj.h"
#include "ml/AttrTransform.h"
#include "ml/DrCreator.h"
#include "mm/Col4.h"
#include "mtl/MemManager.h"

namespace ml {

// the draw model takes the world matrix with the scale applied to its rows, and the offset
void ScnObjModelDrSysStandard::apply() {
    ScnObjModelDrSys::apply();
    if (m_pMdlObj != nullptr) {
        mm::Mat44 mat(getTrans(false)->m_worldMat);
        const mm::Vec3& scl = static_cast<const ScnObjModel*>(this)->getTrans(false)->m_scl;
        mat.m[0][0] = scl.x * mat.m[0][0];
        mat.m[0][1] = scl.x * mat.m[0][1];
        mat.m[0][2] = scl.x * mat.m[0][2];
        mat.m[1][0] = scl.y * mat.m[1][0];
        mat.m[1][1] = scl.y * mat.m[1][1];
        mat.m[1][2] = scl.y * mat.m[1][2];
        mat.m[2][0] = scl.z * mat.m[2][0];
        mat.m[2][1] = scl.z * mat.m[2][1];
        mat.m[2][2] = scl.z * mat.m[2][2];
        m_pMdlObj->setMatrix(mat);
        m_pMdlObj->setOffsetPos(getOffsetInfo(false));
    }
}

void ScnObjModelDrSysStandard::tail() { ScnObjModel::tail(); }

ScnObjModelDrSysStandard* ScnObjModelDrSysStandard::create(Scn* scn, const void* res, const char* name, int view) {
    if (!scn->m_pool->isValidInsert(1)) {
        return nullptr;
    }
    ScnObjModelDrSysStandard* mdl =
        new (scn->m_allocHandle, nullptr, 0, 4, false) ScnObjModelDrSysStandard(scn, res, name, view);
    scn->m_pool->insert(mdl);
    return mdl;
}

}
