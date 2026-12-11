#include "nvn/nvn.h"
#include "nn/diag.h"
#include "grlib/CGLibTexDescriptor.h"
#include "grlib/CGLibSamplerDescriptor.h"
#include "grlib/CGLibTextureBuffer.h"
#include "nn/vi.h"
#include "nv/nv_MemoryManagement.h"
#include <stdlib.h>
#include <algorithm>
#include "grlib/CGLibVtlMemPool.h"
#include "grlib/CGLibMemHandle.h"
#include "grlib/CGLibBuffReleaseTbl.h"
#include "nvn/nvn_FuncPtrInline.h"
#include "mtl/MemManager.h"
#include "ml/MlMem.h"
#include "grlib/CGLibDeviceObj.h"
#include "grlib/CGLibBuffFixAlloc.h"
#include "grlib/CGLibMemPoolAdder.h"
#include "grlib/CGLibMemPool.h"
#include "grlib/CGLibCmdBuffer.h"
#include "classes/grlib/context/CGLibSystemContext.h"
#include "classes/ml/DrMdoMat.h"
#include "classes/ml/ScnRender.h"
#include "classes/ml/ScnRenderDrSys.h"
#include "classes/ml/DrMan.h"
#include "classes/ml/Scn.h"
#include "classes/ml/WorkCpu.h"
#include "classes/cloud/CloudMan.h"
#include "ml/DrIniSys.h"
#include "ml/DrPixlPostParm.h"
#include "ml/ScnRenderDrSysParmAcc.h"
#include "ml/ScnRenderDrViewCtrl.h"
#include "classes/ml/ScnObjModelDrSys.h"
#include "ml/MdoWrkMatRes.h"
#include "classes/ml/DrMdlObj.h"
#include "classes/ml/DrMdoCtlNom.h"
#include "ml/DrResEtcParams.h"
#include "ml/DrResEtcPamObj.h"
#include "ml/DrResMdoMeshObj.h"
#include "ml/DrResMdoVtxMeshObj.h"
#include "ml/DrCreator.h"
#include "ml/DrEnvColiMan.h"
#include "ml/DrEnvironmentMan.h"
#include "ml/ScnObjAccResMdlInfo.h"
#include "ml/ScnObjAccResNode.h"
#include "ml/ScnObjAccEtcParams.h"
#include "ml/ScnObjAccResSubMesh.h"
#include "ml/ScnObjAccVolumeFade.h"
#include "ml/ScnObjAccMdlParticle.h"
#include "ml/MdlVtxParticle.h"
#include "ml/ScnObjAccGpuCheck.h"
#include "ml/ScnObjAccStmReadObj.h"
#include "ml/ScnRenderDrEnvColi.h"
#include "ml/ScnObjAccRimBloom.h"
#include "ml/DrStmReadObj.h"
#include "classes/ml/ScnObjModelDrSysStandard.h"
#include "classes/ml/ScnObjLightDrSys.h"
#include "classes/ml/ScnObjClipDySys.h"
#include "classes/ml/ScnObjIBLDr.h"
#include "classes/ml/ScnObjEnvColiDr.h"
#include "ml/ScnObjAccSeamPos.h"
#include "ml/ScnObjAccSeamEtcPos.h"
#include "classes/ml/DrMdoCtlPos.h"
#include "nn/os.h"
#include "classes/grlib/CGLibManager.h"
#include "grlib/CGLibVtxInstans.h"
#include "grlib/CGLibVtxOneInstans.h"
#include "grlib/CGLibVtxVertex.h"
#include "grlib/CGLibVtxStmOut.h"
#include <string.h>
#include <new>

namespace grlib {

void (*CGLibReleaseObj_plf::s_callRelease[4])(wrkRelease& work) = {release_mempool, release_textrue, release_sampler,
                                                                   release_vertex};

}

// The graphics driver's allocator callbacks (CGLibDeviceObj::init hands them over): the C library's heap.
// Placeholder names: static functions, the symbols leave them unnamed.
static void* fn_71008D9F90(size_t size, size_t alignment, void*) { return aligned_alloc(alignment, size); }

static void fn_71008D9FA0(void* addr, void*) { free(addr); }

static void* fn_71008D9FB0(void* addr, size_t newSize, void*) { return realloc(addr, newSize); }

// the same three for the driver's developer tools
static void* fn_71008D9FC0(size_t size, size_t alignment, void*) { return aligned_alloc(alignment, size); }

static void fn_71008D9FD0(void* addr, void*) { free(addr); }

static void* fn_71008D9FE0(void* addr, size_t newSize, void*) { return realloc(addr, newSize); }

namespace grlib {

bool CGLibDeviceObj::init() {
    nv::SetGraphicsAllocator(fn_71008D9F90, fn_71008D9FA0, fn_71008D9FB0, nullptr);
    nv::SetGraphicsDevtoolsAllocator(fn_71008D9FC0, fn_71008D9FD0, fn_71008D9FE0, nullptr);
    nv::InitializeGraphics(malloc(0x800000), 0x800000);
    m_vi.init();
    PFNNVNDEVICEGETPROCADDRESSPROC getProcAddress =
        reinterpret_cast<PFNNVNDEVICEGETPROCADDRESSPROC>(nvnBootstrapLoader("nvnDeviceGetProcAddress"));
    nvnLoadCProcs(nullptr, getProcAddress);
    {
        NVNdeviceBuilder builder;
        nvnDeviceBuilderSetDefaults(&builder);
        nvnDeviceBuilderSetFlags(&builder, 0);
        nvnDeviceInitialize(&m_device, &builder);
    }
    nvnLoadCProcs(&m_device, getProcAddress);
    int majorVersion;
    int minorVersion;
    nvnDeviceGetInteger(&m_device, static_cast<NVNdeviceInfo>(0), &majorVersion);
    nvnDeviceGetInteger(&m_device, static_cast<NVNdeviceInfo>(1), &minorVersion);
    NVNqueueBuilder builder;
    nvnQueueBuilderSetDevice(&builder, &m_device);
    nvnQueueBuilderSetDefaults(&builder);
    majorVersion = 0;
    nvnDeviceGetInteger(&m_device, static_cast<NVNdeviceInfo>(0x51), &majorVersion);
    majorVersion *= 2;
    nvnQueueBuilderSetCommandMemorySize(&builder, majorVersion);
    nvnQueueBuilderSetCommandFlushThreshold(&builder, majorVersion);
    if (!nvnQueueInitialize(&m_queue, &builder)) {
        return false;
    }
    nvnDeviceSetDepthMode(&m_device, static_cast<NVNdepthMode>(0));
    nvnDeviceSetWindowOriginMode(&m_device, static_cast<NVNwindowOriginMode>(1));
    return true;
}

void CGLibDeviceObj::release() {
    nvnQueueFinalize(&m_queue);
    nvnDeviceFinalize(&m_device);
    nn::vi::DestroyLayer(m_vi.m_layer);
    nn::vi::CloseDisplay(m_vi.m_display);
    nn::vi::Finalize();
}

void CGLibDeviceObj::swapChain() { context::CGLibSystemContext::sys()->m_display.swapChain(&m_queue); }

CGLibDeviceVI::~CGLibDeviceVI() {}

}
