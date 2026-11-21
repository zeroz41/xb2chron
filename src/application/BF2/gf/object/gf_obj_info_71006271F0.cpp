#include "mm/Vec3.h"
#include "mm/mtl/FixedVector.h"
#include "gf/GfAppend.h"
#include "gf/GfObjInfo.h"
#include "classes/fw/ModelObject.h"
#include "classes/gf/GfComModel.h"
#include "classes/gf/GfAllocator.h"
#include "classes/gf/GfObj.h"
#include "classes/gf/GfObjProperty.h"
#include "classes/gf/GfObjSetup.h"
#include "gf/GfVolumeFade.h"
#include "gf/GfObjFactory.h"
#include "gf/GfObjUtil.h"
#include "mm/mtl/IntrusivePtr.h"
#include "arc/CArcData.h"
#include "skd/DynamicsImporter.h"
#include "classes/gf/DataParamAcc.h"
#include "classes/gf/GfAssetManager.h"
#include "classes/gf/GfAssetResource.h"
#include "classes/gf/GfComDynamics.h"
#include "classes/gf/GfComIK.h"
#include "classes/gf/GfComTransform.h"
#include <math.h>

namespace gf {

GFOBJ_INFO::GFOBJ_INFO()
    : m_multiBindUniqId(0), m_view(0), m_layer(4), m_state(0), m_handle(reinterpret_cast<GF_OBJ_HANDLE*>(-1)),
      m_assetHandle(reinterpret_cast<GF_ASSET_HANDLE*>(-1)), m_obj(nullptr), m_updatableIndex(0), m_updatable(nullptr),
      m_setup(nullptr), m_flags(), m_reserved(0), m_dispOff(0), m_subHandle(reinterpret_cast<GF_OBJ_HANDLE*>(-1)),
      m_owner(reinterpret_cast<GF_OBJ_HANDLE*>(-1)), m_property(nullptr), m_modelScale(mm::Vec3::unit),
      m_attachIndex(-1), m_volumeFade(nullptr) {
    {
        GFOBJ_MOUNT mount;
        for (int i = 0; i < 4; i++) {
            m_mounts[i] = mount;
        }
    }
    for (int i = 0; i < 3; i++) {
        m_userData[i] = 0;
    }
    m_transform.position = mm::Vec3::zero;
    m_transform.rotation = mm::Quat::identity;
}

void GFOBJ_INFO::createVolumeFade(GfComModel* model) {
    if (model == nullptr || model->m_model == nullptr || model->m_model->getInterface() == nullptr) {
        return;
    }
    if (m_volumeFade != nullptr) {
        delete m_volumeFade;
        m_volumeFade = nullptr;
    }
#line 91
    m_volumeFade = new (getAllocator(ALLOCATOR(0)), GF_NEW_FILE, GF_NEW_LINE, 8)
        GfVolumeFade(static_cast<GfObj*>(model->m_owner)->m_handle, model->m_model->getInterface());
}

}
