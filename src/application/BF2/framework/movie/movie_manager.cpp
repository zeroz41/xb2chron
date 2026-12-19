#include "classes/fw/ModelManager.h"
#include "classes/fw/ModelObject.h"
#include "classes/fw/VisibleObject.h"
#include "classes/fw/MovieManager.h"
#include "classes/ICMovie.h"
#include "classes/CMovieNX/CMovie.h"
#include "classes/CMovie.h"
#include "classes/ml/Scn.h"
#include "classes/ml/ScnObjModel.h"
#include "classes/ml/WorkCpu.h"
#include "ml/ScnObjAccResMdlInfo.h"
#include "ml/ScnObjAccResNode.h"
#include "ml/ScnObjAccGpuCheck.h"
#include "layer/LayerAccManager.h"
#include "layer/LayerAccMemObj.h"
#include "layer/LayerBase.h"
#include "classes/layer/LayerManager.h"
#include "classes/ui/UIObjectAcc.h"
#include "classes/fw/Framework.h"
#include "classes/fw/FrameworkMemory.h"
#include "classes/fw/ReferenceFrame.h"
#include "classes/mm/mtl/IAllocator.h"
#include "classes/ui/UIObject.h"
#include "ml/ScnRenderDrSysParmAcc.h"
#include "mtl/MemManager.h"
#include "ui/UIUtil.h"

namespace fw {

// Switch 2's leaves m_scn for create to set (its copy stores nothing at 0x28)
ModelObject::ModelObject()
    : m_allocator(nullptr), m_model(nullptr), m_layer(0), m_active(true), m_addOffsetEnabled(false),
      m_addOffsetPos(0.0f, 0.0f, 0.0f), m_scale(1.0f), m_nodeShown(false) {}

ModelObject::~ModelObject() {
    if (m_scn != nullptr) {
        if (m_model != nullptr) {
            m_scn->releaseItem(m_model);
            m_model = nullptr;
        }
        m_scn = nullptr;
    }
    ModelManager::get()->m_groups[m_layer].remove(this);
}

// Switch 2: clears the hierarchy-touched mark (ReferenceFrame::fn_7100179800's) on the frame and every frame under it
static void fn_7100186BE0(ReferenceFrame* frame) {
    if (frame->m_hierarchy.m_touched) {
        frame->m_hierarchy.m_touched = false;
    }
    for (mm::mtl::IntrusiveList<ReferenceFrame>::iterator it = frame->m_children.begin(); it != frame->m_children.end();
         ++it) {
        fn_7100186BE0(&*it);
    }
}

void ModelObject::update() {
    if (m_active) {
        if (m_frame.get() != nullptr && m_model != nullptr) {
            m_model->setMat(m_frame->m_worldMatrix);
            const Transform& world = m_frame->m_worldTransform;
            m_model->setPos(world.position);
            m_model->fn_71007B0B10(world.rotation);
            if (m_frame->m_warpRequest) {
                m_model->fn_7100BBD8E0(true)->m_warp = true;
                m_frame->m_warpRequest = false;
            }
            ReferenceFrame::HierarchyState hierarchy = m_frame->getHierarchyState();
            if (hierarchy.m_touched && hierarchy.m_flag && !m_nodeShown) {
                m_model->fn_7100BBDA00(true);
                ml::ScnObjAccResNode(m_model).fn_71007AF3D0(true);
                m_nodeShown = true;
            } else if (m_nodeShown) {
                m_model->fn_7100BBDA00(false);
                ml::ScnObjAccResNode(m_model).fn_71007AF3D0(false);
                m_nodeShown = false;
                fn_7100186BE0(m_frame.get());
            }
            if (m_addOffsetEnabled) {
                m_model->getOffsetInfo(true) = m_addOffsetPos;
            }
        }
    }
}

ml::ScnObjModel* ModelObject::getInterface() {
    return m_model;
}

void ModelObject::changeLayer(unsigned int layer) {
    if (m_layer != layer) {
        ModelManager::get()->m_groups[m_layer].remove(this);
        m_layer = layer;
        ModelManager::get()->m_groups[m_layer].add(this);
    }
}

bool ModelObject::isRender() const {
    return ml::ScnObjAccResMdlInfo(m_model).isGpuRender();
}

void ModelObject::setScale(float scale) {
    m_scale = scale;
    if (m_model != nullptr) {
        mm::Vec3 scl(scale, scale, scale);
        m_model->setScl(scl);
    }
}

void ModelObject::fn_7100186DD0(bool on) {
    if (m_model != nullptr) {
        ml::ScnObjAccResMdlInfo(m_model).fn_71007AF2F0(on);
        m_model->fn_7100BBDA00(on);
    }
}

VisibleObject* VisibleObject::create(const SetupInfo& info, mm::mtl::IAllocator* allocator) {
    VisibleObject* obj = new (Framework::getMemHandle(), nullptr, 0) VisibleObject();
    obj->addRef();
    obj->m_gpuCheck = ml::ScnObjAccGpuCheck::create(0);
    obj->m_layer = info.layer;
    ModelManager::get()->m_groups[obj->m_layer].add(obj);
    return obj;
}

VisibleObject::VisibleObject() : m_layer(0), m_gpuCheck(nullptr), m_offset(0.0f, 0.5f, 0.0f) {}

VisibleObject::~VisibleObject() {
    ModelManager::get()->m_groups[m_layer].remove(this);
    if (m_gpuCheck != nullptr) {
        m_gpuCheck->release();
        m_gpuCheck = nullptr;
    }
}

void VisibleObject::update() {
    if (m_gpuCheck != nullptr && m_frame.get() != nullptr) {
        mm::Vec3 pos = m_frame->m_worldTransform.position;
        pos += m_offset;
        ml::ScnObjAccGpuCheck check(m_gpuCheck);
        check.setPos(pos, 10.0f);
    }
}

void VisibleObject::changeLayer(unsigned int layer) {
    if (m_layer != layer) {
        ModelManager::get()->m_groups[m_layer].remove(this);
        m_layer = layer;
        ModelManager::get()->m_groups[m_layer].add(this);
    }
}

bool VisibleObject::isRender() const {
    if (m_gpuCheck == nullptr) {
        return false;
    }
    return ml::ScnObjAccGpuCheck(m_gpuCheck).isRender();
}

bool MovieManager::initialize() {
    m_movie = new (FrameworkMemory::getAllocator(5), 16, MM_NEW_FILE, MM_NEW_LINE) CMovie();
    m_tailCount = 0;
    m_idleFrames = 0;
    m_stopped = false;
    m_playing = false;
    m_openMode = 0;
    m_openWidth = 0;
    m_openHeight = 0;
    m_openLayer = 0;
    m_openAllocator = nullptr;
    m_movieWidth = 0;
    m_movieHeight = 0;
    m_hasFile = false;
    m_movieLayerMade = false;
    m_playPending = false;
    return true;
}

bool MovieManager::finalize() {
    close();
    ml::CS lock(m_cs);
    if (m_movie != nullptr) {
        delete m_movie;
        m_movie = nullptr;
    }
    return true;
}

void MovieManager::open(mm::mtl::IAllocator* allocator, const CreateLayerFunc& createLayer) {
    if (m_movie != nullptr && !(m_openMode == 1 && m_openLayer == 0 && m_openAllocator == allocator)) {
        close();
        m_openAllocator = allocator;
        m_openWidth = 0;
        m_openHeight = 0;
        m_openLayer = 0;
        m_openMode = 1;
        m_movie->initialize(FrameworkMemory::getAllocator(9));
        m_layer = 0;
    }
    if (m_hasCreateLayer) {
        m_createLayer = createLayer;
    } else {
        new (&m_createLayer) CreateLayerFunc(createLayer);
        m_hasCreateLayer = true;
    }
}

void MovieManager::open(mm::mtl::IAllocator* allocator, int width, int height, unsigned int layer) {
    if (m_openMode == 2 && m_openWidth == width && m_openHeight == height && m_openLayer == layer &&
        m_openAllocator == allocator) {
        return;
    }
    m_openLayer = layer;
    m_openAllocator = allocator;
    m_openWidth = width;
    m_openHeight = height;
    m_openMode = 2;
    close();
    m_movie->initialize(FrameworkMemory::getAllocator(9));
    layer::LayerAccManager manager;
    m_layer = layer;
    layer::LayerBase* obj;
    if (layer == 0) {
        obj = manager.createMemObj(width, height, (layer::LayerMemType)3, false, false);
        m_pixelSize = 1;
    } else {
        ui::UIObjectAcc acc(layer);
        m_pixelSize = 1;
        obj = ui::UIUtil::getObject(acc.m_handle)->m_layer;
    }
    m_layerObj = obj;
    layer::LayerAccMemObj memObj(obj);
    if (layer == 0) {
        memObj.setRender(false);
    }
    grlib::CGLibTextureBuffer* texture = memObj.getTexture();
    ml::ScnRenderDrSysParmAcc acc(mm::mtl::PtrSingleton<ml::Scn>::get()->m_renderDrSys, 0);
    ml::ScnRenderDrMdlTexture modelTexture = {texture, 0, true};
    acc.setModelTexture(modelTexture);
}

void MovieManager::update() {
    ml::CS lock(m_cs);
    if (mm::mtl::PtrSingleton<layer::LayerManager>::get() != nullptr) {
        if (m_playPending && m_movie->isstandby()) {
            m_movie->play();
            if (m_movie->isplaying()) {
                m_playing = true;
            }
            m_stopped = false;
            m_playPending = false;
        }
        fn_7100187870();
    }
}

void MovieManager::fn_7100187B40() {
    ml::CS lock(m_cs);
    ++m_tailCount;
    if (m_movie != nullptr) {
        m_movie->fn_7100719C80();
    }
}

void MovieManager::close() {
    {
        ml::CS lock(m_cs);
        if (m_movie != nullptr) {
            m_movie->stop();
            m_movie->finalize();
        }
    }
    m_hasFile = false;
    m_movieLayerMade = false;
    m_idleFrames = 0;
    m_playPending = false;
    m_stopped = false;
    m_playing = false;
    m_openMode = 0;
    m_openWidth = 0;
    m_openHeight = 0;
    m_openLayer = 0;
    m_openAllocator = nullptr;
    if (m_layerObj != nullptr) {
        ml::ScnRenderDrSysParmAcc acc(mm::mtl::PtrSingleton<ml::Scn>::get()->m_renderDrSys, 0);
        acc.resetModelTexture(0);
        acc.resetModelTexture(1);
        if (m_layer == 0) {
            if (m_layerObj != nullptr) {
                m_layerObj->release();
            }
            m_layer = 0;
        }
        m_layerObj = nullptr;
    }
    if (m_movieLayerObj != nullptr) {
        m_movieLayerObj->release();
        m_movieLayerObj = nullptr;
    }
    if (m_layer != 0) {
        ui::UIObjectAcc acc(m_layer);
        if (acc.m_object != nullptr) {
            acc.setTerm();
        }
        m_layer = 0;
    }
    if (m_hasCreateLayer) {
        m_createLayer.~CreateLayerFunc();
        m_hasCreateLayer = false;
    }
}

void MovieManager::stop() {
    ml::CS lock(m_cs);
    if (m_movie != nullptr) {
        m_movie->stop();
    }
    m_playPending = false;
    m_stopped = true;
}

bool MovieManager::set_file(const char* file) {
    if (m_movie == nullptr) {
        return false;
    }
    bool result = m_movie->set_file(file) == 0;
    if (!result || m_layer != 0 || !m_hasCreateLayer) {
        return result;
    }
    m_hasFile = true;
    m_movieWidth = m_movie->fn_7100719CD0();
    m_movieHeight = m_movie->fn_7100719CE0();
    m_movieLayerMade = false;
    if (m_movieHeight != 0 || m_movieWidth != 0) {
        m_movieLayerMade = true;
        layer::LayerAccManager manager;
        m_movieLayerObj = manager.createMemObj(m_movieWidth, m_movieHeight, (layer::LayerMemType)3, false, false);
        m_pixelSize = 1;
    }
    return true;
}

float MovieManager::get_length() {
    if (m_movie != nullptr) {
        return m_movie->get_length();
    }
    return 0.0f;
}

void MovieManager::play() {
    ml::CS lock(m_cs);
    if (m_movie != nullptr) {
        if (m_movie->isstandby()) {
            m_movie->play();
            if (m_movie->isplaying()) {
                m_playing = true;
            }
        } else {
            m_playPending = true;
            m_playing = false;
        }
    }
}

void MovieManager::pause() {
    ml::CS lock(m_cs);
    if (m_movie != nullptr) {
        m_movie->pause();
    }
}

bool MovieManager::isstandby() {
    if (m_movie != nullptr) {
        return m_movie->isstandby();
    }
    return false;
}

bool MovieManager::ispause() {
    if (m_movie != nullptr) {
        return m_movie->ispause();
    }
    return false;
}

bool MovieManager::isplaying() {
    if (m_movie != nullptr) {
        return m_movie->isplaying();
    }
    return false;
}

void MovieManager::bkgHomeMenu(bool enter) {
    if (m_movie == nullptr) {
        return;
    }
    if (enter) {
        m_homeMenu = true;
        m_homeMenuPaused = m_movie->ispause();
        m_movie->doHomeMenu(true);
        return;
    }
    if (!m_homeMenu) {
        if (!m_movie->ispause()) {
            m_movie->doHomeMenu(true);
            m_movie->doHomeMenu(false);
        }
    } else {
        m_movie->doHomeMenu(false);
        if (m_homeMenuPaused) {
            m_movie->pause();
        }
    }
    m_homeMenu = false;
}

MovieManager::~MovieManager() {
    if (m_movie != nullptr) {
        close();
    }
    ml::WorkCpu::removeBackgroundListener(this);
    if (m_hasCreateLayer) {
        m_createLayer.~CreateLayerFunc();
    }
}

const char* MovieManager::getName() const {
    return "MovieManager";
}

}  // namespace fw
