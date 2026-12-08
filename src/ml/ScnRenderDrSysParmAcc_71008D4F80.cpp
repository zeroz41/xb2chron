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

unsigned int CGLibMemPoolList::cntOffset(unsigned int size, unsigned int alignment) {
    unsigned int offset = m_offset + (alignment - m_offset % alignment) % alignment;
    m_offset = (alignment - size % alignment) % alignment + offset + size;
    return offset;
}

CGLibMemPool::CGLibMemPool() : m_size(0), m_pAlloc(nullptr), m_pBuffer(nullptr) {}

CGLibPartsMemPool::CGLibPartsMemPool() {}

void CGLibMemPool::setupBuffer(void* buffer, unsigned int size, unsigned int flags) {
    release();
    m_size = size;
    m_pBuffer = buffer;
    NVNdevice* pDevice = &CGLibManager::sys()->m_device;
    NVNmemoryPoolBuilder builder;
    nvnMemoryPoolBuilderSetDefaults(&builder);
    nvnMemoryPoolBuilderSetDevice(&builder, pDevice);
    nvnMemoryPoolBuilderSetFlags(&builder, flags);
    nvnMemoryPoolBuilderSetStorage(&builder, buffer, size);
    CGLibBuffMemPoolTbl& tbl = context::CGLibSystemContext::sys()->m_memPoolTbl;
    m_pPool = reinterpret_cast<NVNmemoryPool*>(tbl.getBuffer(tbl.allocID()));
    nvnMemoryPoolInitialize(m_pPool, &builder);
}

void CGLibMemPoolAdder::setup() { release(); }

CGLibMemPool* CGLibMemPoolAdder::getMemPool(const void* p) {
    ml::CS lock(getCriticalSection());
    for (CGLibPartsMemPool* pPool = m_pHead; pPool != nullptr; pPool = pPool->m_pNext) {
        unsigned long top = reinterpret_cast<unsigned long>(pPool->m_pool.m_pBuffer);
        if (top <= reinterpret_cast<unsigned long>(p) && reinterpret_cast<unsigned long>(p) - top < pPool->m_pool.m_size) {
            return &pPool->m_pool;
        }
    }
    return nullptr;
}

void CGLibMemPoolAdder::addAdder(void* buffer, unsigned int size) {
    ml::CS lock(getCriticalSection());
    CGLibPartsMemPool* pPool = new (CGLibMemHandle::s_hMemHandle, nullptr, 0) CGLibPartsMemPool;
    pPool->addAdder(buffer, size);
    if (m_pTail == nullptr) {
        m_pHead = pPool;
        m_pTail = pPool;
        pPool->m_pPrev = nullptr;
    } else {
        m_pTail->m_pNext = pPool;
        pPool->m_pPrev = m_pTail;
        m_pTail = pPool;
    }
    pPool->m_pNext = nullptr;
}

void CGLibMemPoolAdder::addAdder(mtl::ALLOC_HANDLE handle) {
    addAdder(mtl::MemManager::getTopAdr(handle), mtl::MemManager::getTotalSize(handle));
}

void CGLibMemHandle::setup(const ArgMemInfo& info) {
    release();
    unsigned int defSize = info.m_topSize + info.m_etc128Size + info.m_etc256Size + info.m_etc512Size +
                           info.m_etc768Size + info.m_etc1024Size;
    unsigned int topSize = defSize + info.m_pxlSize + info.m_vtxSize + info.m_uniSize + info.m_memSize +
                           info.m_fetSize + info.m_shdSize + 0x20000;
    s_hTop = mtl::MemManager::create(ml::MlMem::getGraphicMem(), topSize, "GLIBTOP", false, mtl::AllocatorType(1),
                                     0x10000, "no name", 0);
    s_hCntHandle = mtl::MemManager::create(ml::MlMem::getGraphicMem(), info.m_cntSize, "GLIBCNT", true,
                                           mtl::AllocatorType(1), 0x1000, "no name", 0);
    s_hDefHandle = mtl::MemManager::create(s_hTop, defSize, "GLIBDEF", true, mtl::AllocatorType(1), 0x1000, "no name", 0);
    s_hPxlHandle =
        mtl::MemManager::create(s_hTop, info.m_pxlSize, "GLIBPXL", true, mtl::AllocatorType(1), 0x10000, "no name", 0);
    s_hVtxHandle =
        mtl::MemManager::create(s_hTop, info.m_vtxSize, "GLIBVTX", false, mtl::AllocatorType(1), 0x1000, "no name", 0);
    s_hUniHandle =
        mtl::MemManager::create(s_hTop, info.m_uniSize, "GLIBUNI", false, mtl::AllocatorType(1), 0x1000, "no name", 0);
    s_hMemHandle =
        mtl::MemManager::create(s_hTop, info.m_memSize, "GLIBMEM", true, mtl::AllocatorType(1), 0x1000, "no name", 0);
    s_hFchHandle =
        mtl::MemManager::create(s_hTop, info.m_fetSize, "GLIBFET", true, mtl::AllocatorType(1), 0x1000, "no name", 0);
    s_hShdHandle =
        mtl::MemManager::create(s_hTop, info.m_shdSize, "GLIBSHD", true, mtl::AllocatorType(1), 0x1000, "no name", 0);
}

void CGLibMemHandle::release() {
    if (s_hDefHandle.m_handle != 0) {
        mtl::MemManager::erase(s_hDefHandle);
        s_hDefHandle = mtl::ALLOC_HANDLE();
    }
    if (s_hPxlHandle.m_handle != 0) {
        mtl::MemManager::erase(s_hPxlHandle);
        s_hPxlHandle = mtl::ALLOC_HANDLE();
    }
    if (s_hVtxHandle.m_handle != 0) {
        mtl::MemManager::erase(s_hVtxHandle);
        s_hVtxHandle = mtl::ALLOC_HANDLE();
    }
    if (s_hUniHandle.m_handle != 0) {
        mtl::MemManager::erase(s_hUniHandle);
        s_hUniHandle = mtl::ALLOC_HANDLE();
    }
    if (s_hMemHandle.m_handle != 0) {
        mtl::MemManager::erase(s_hMemHandle);
        s_hMemHandle = mtl::ALLOC_HANDLE();
    }
    if (s_hFchHandle.m_handle != 0) {
        mtl::MemManager::erase(s_hFchHandle);
        s_hFchHandle = mtl::ALLOC_HANDLE();
    }
    if (s_hShdHandle.m_handle != 0) {
        mtl::MemManager::erase(s_hShdHandle);
        s_hShdHandle = mtl::ALLOC_HANDLE();
    }
    if (s_hCntHandle.m_handle != 0) {
        mtl::MemManager::erase(s_hCntHandle);
        s_hCntHandle = mtl::ALLOC_HANDLE();
    }
    if (s_hTop.m_handle != 0) {
        mtl::MemManager::erase(s_hTop);
        s_hTop = mtl::ALLOC_HANDLE();
    }
    s_hTop = mtl::ALLOC_HANDLE();
    s_hDefHandle = mtl::ALLOC_HANDLE();
    s_hPxlHandle = mtl::ALLOC_HANDLE();
    s_hVtxHandle = mtl::ALLOC_HANDLE();
    s_hUniHandle = mtl::ALLOC_HANDLE();
    s_hMemHandle = mtl::ALLOC_HANDLE();
    s_hFchHandle = mtl::ALLOC_HANDLE();
    s_hShdHandle = mtl::ALLOC_HANDLE();
}

void CGLibMemHandle::setMemBuff(CGLibMemType& mem, void* buffer) {
    ml::CS lock(getCriticalSection());
    mem.m_pMem = buffer;
    mem.m_type = 5;
}

void CGLibMemHandle::allocVertex(CGLibMemType& mem, unsigned int size) {
    ml::CS lock(getCriticalSection());
    if (size <= 128) {
        mem.m_type = 0;
        CGLibBuffMinUniform& buff = context::CGLibSystemContext::sys()->m_etcBuffer[0];
        mem.m_pMem = buff.getBuffer(buff.allocID());
    } else if (size <= 256) {
        mem.m_type = 1;
        CGLibBuffMinUniform& buff = context::CGLibSystemContext::sys()->m_etcBuffer[1];
        mem.m_pMem = buff.getBuffer(buff.allocID());
    } else if (size <= 512) {
        mem.m_type = 2;
        CGLibBuffMinUniform& buff = context::CGLibSystemContext::sys()->m_etcBuffer[2];
        mem.m_pMem = buff.getBuffer(buff.allocID());
    } else if (size <= 768) {
        mem.m_type = 3;
        CGLibBuffMinUniform& buff = context::CGLibSystemContext::sys()->m_etcBuffer[3];
        mem.m_pMem = buff.getBuffer(buff.allocID());
    } else if (size <= 1024) {
        mem.m_type = 4;
        CGLibBuffMinUniform& buff = context::CGLibSystemContext::sys()->m_etcBuffer[4];
        mem.m_pMem = buff.getBuffer(buff.allocID());
    } else {
        mem.m_pMem = mtl::MemManager::allocate(s_hVtxHandle, size, 4, "no name", 0);
        mem.m_type = 6;
    }
}

void CGLibMemHandle::allocUniform(CGLibMemType& mem, unsigned int size) {
    ml::CS lock(getCriticalSection());
    if (size <= 256) {
        mem.m_type = 1;
        CGLibBuffMinUniform& buff = context::CGLibSystemContext::sys()->m_etcBuffer[1];
        mem.m_pMem = buff.getBuffer(buff.allocID());
    } else if (size <= 512) {
        mem.m_type = 2;
        CGLibBuffMinUniform& buff = context::CGLibSystemContext::sys()->m_etcBuffer[2];
        mem.m_pMem = buff.getBuffer(buff.allocID());
    } else if (size <= 768) {
        mem.m_type = 3;
        CGLibBuffMinUniform& buff = context::CGLibSystemContext::sys()->m_etcBuffer[3];
        mem.m_pMem = buff.getBuffer(buff.allocID());
    } else if (size <= 1024) {
        mem.m_type = 4;
        CGLibBuffMinUniform& buff = context::CGLibSystemContext::sys()->m_etcBuffer[4];
        mem.m_pMem = buff.getBuffer(buff.allocID());
    } else {
        mem.m_pMem = mtl::MemManager::allocate(s_hUniHandle, size, 0x100, "no name", 0);
        mem.m_type = 6;
    }
}

void CGLibMemHandle::free(CGLibMemType& mem) {
    ml::CS lock(getCriticalSection());
    if (mem.m_type == 5) {
        mem.m_pMem = nullptr;
        return;
    } else if (mem.m_type == 6) {
        if (mem.m_pMem != nullptr) {
            mtl::MemManager::deallocate(mem.m_pMem, 0, false);
            mem.m_pMem = nullptr;
        }
    } else {
        context::CGLibSystemContext::sys()->m_etcBuffer[mem.m_type].freeBuffer(mem.m_pMem);
        mem.m_pMem = nullptr;
    }
    mem.m_type = 5;
}

void CGLibBuffFixAlloc::setupTbl(mtl::ALLOC_HANDLE hTbl, mtl::ALLOC_HANDLE hBuff, unsigned int num, unsigned int size,
                                 unsigned int alignment) {
    setupTbl(hTbl, num, size);
    unsigned int buffSize = m_elemSize * m_num;
    m_pBuff = static_cast<unsigned char*>(mtl::MemManager::allocate(hBuff, buffSize, alignment, "no name", 0));
}

// Not identical yet: 6 words off from the original (0x7100706764; register scheduling). Kept because the 5-argument
// setupTbl and setupFixTbl inline it, and those match only with this body.
void CGLibBuffFixAlloc::setupTbl(mtl::ALLOC_HANDLE hTbl, unsigned int num, unsigned int size) {
    releaseTbl();
    unsigned int bitsNum = num / 64;
    if (num % 64 != 0) {
        bitsNum++;
    }
    m_elemSize = size;
    m_num = num;
    m_bitsNum = bitsNum;
    unsigned int bitsSize = bitsNum * sizeof(unsigned long);
    m_pBits = static_cast<unsigned long*>(mtl::MemManager::allocate(hTbl, bitsSize, 0x10, "no name", 0));
    m_bitsIdx = 0;
    m_useNum = 0;
    m_nextID = 0;
    memset(m_pBits, 0, bitsSize);
}

void CGLibBuffFixAlloc::setupFixTbl(mtl::ALLOC_HANDLE hTbl, mtl::ALLOC_HANDLE hBuff, unsigned int num,
                                    unsigned int size, unsigned int buffSize, unsigned int alignment) {
    setupTbl(hTbl, num, size);
    m_pBuff = static_cast<unsigned char*>(mtl::MemManager::allocate(hBuff, buffSize, alignment, "no name", 0));
}

CGLibBuffSamplerTbl::~CGLibBuffSamplerTbl() { release(); }

void CGLibBuffSamplerTbl::release() {
    for (int i = 0; i < 128; i++) {
        for (CGLibBuffResSamObj* pObj = m_hashList[i].m_pHead; pObj != nullptr; pObj = pObj->m_pNext) {
            new (&pObj->m_params) CGLibWkrSamplerParams;
            pObj->m_param.releaseParams();
            pObj->m_refCount = 0;
            pObj->m_hash = 0;
        }
        m_hashList[i].clear();
    }
    for (CGLibBuffResSamObj* pObj = m_freeList.m_pHead; pObj != nullptr; pObj = pObj->m_pNext) {
        new (&pObj->m_params) CGLibWkrSamplerParams;
        pObj->m_param.releaseParams();
        pObj->m_refCount = 0;
        pObj->m_hash = 0;
    }
    m_freeList.clear();
    for (CGLibBuffResSamObj* pObj = m_releaseList.m_pHead; pObj != nullptr; pObj = pObj->m_pNext) {
        new (&pObj->m_params) CGLibWkrSamplerParams;
        pObj->m_param.releaseParams();
        pObj->m_refCount = 0;
        pObj->m_hash = 0;
    }
    m_releaseList.clear();
    if (m_pBuff != nullptr) {
        mtl::MemManager::deallocate(m_pBuff, 0, false);
        m_pBuff = nullptr;
    }
    m_useNum = 0;
    m_num = 0;
}

void CGLibBuffTexture::createTexture(unsigned int num) {
    release();
    setupTbl(CGLibMemHandle::s_hDefHandle, CGLibMemHandle::s_hDefHandle, num, 0xC0, 0x10);
    createPlf(num, m_pBuff);
}

void CGLibBuffOcclusion::createOcclusion(unsigned int num) {
    release();
    setupTbl(CGLibMemHandle::s_hDefHandle, CGLibMemHandle::s_hCntHandle, num, getBufferSize(), 0x1000);
    createPlf(num, m_pBuff);
}

int CGLibBuffReleaseTbl::setup(unsigned int num) {
    release();
    m_num = num;
    unsigned int size = num * sizeof(CGLibReleaseObj);
    m_pTbl = static_cast<CGLibReleaseObj*>(
        mtl::MemManager::allocate(CGLibMemHandle::s_hDefHandle, size, 0x10, "no name", 0));
    for (int i = 0; i < m_num; i++) {
        new (&m_pTbl[i]) CGLibReleaseObj;
        m_free.push(&m_pTbl[i]);
    }
    return size;
}

CGLibVtlMemPool::CGLibVtlMemPool() {
    m_size = 0;
    m_pMem = nullptr;
    m_isOwner = false;
    m_offset = 0;
}

CGLibVtlMemPool::~CGLibVtlMemPool() { release(); }

void CGLibVtlMemPool::setupBuffer(void* buffer, unsigned int size) {
    release();
    m_size = size;
    m_pMem = static_cast<unsigned char*>(buffer);
    m_offset = 0;
    CGLibMemPool* pPool = context::CGLibSystemContext::sys()->m_memPoolAdder.getMemPool(buffer);
    if (pPool == nullptr) {
        NVNdevice* pDevice = &CGLibManager::sys()->m_device;
        NVNmemoryPoolBuilder builder;
        nvnMemoryPoolBuilderSetDefaults(&builder);
        nvnMemoryPoolBuilderSetDevice(&builder, pDevice);
        nvnMemoryPoolBuilderSetFlags(&builder, 100);
        nvnMemoryPoolBuilderSetStorage(&builder, buffer, size);
        CGLibBuffMemPoolTbl& tbl = context::CGLibSystemContext::sys()->m_memPoolTbl;
        m_pPool = reinterpret_cast<NVNmemoryPool*>(tbl.getBuffer(tbl.allocID()));
        nvnMemoryPoolInitialize(m_pPool, &builder);
        m_gpuAddress = nvnMemoryPoolGetBufferAddress(m_pPool);
        m_isOwner = true;
    } else {
        nn::os::FlushDataCache(m_pMem, size);
        m_offset = reinterpret_cast<unsigned long>(buffer) - reinterpret_cast<unsigned long>(pPool->m_pBuffer);
        m_pPool = pPool->m_pPool;
        NVNbufferAddress address = nvnMemoryPoolGetBufferAddress(pPool->m_pPool);
        m_gpuAddress = m_offset + address;
        m_isOwner = false;
    }
}

void CGLibVtlMemPool::fn_71008D8D10(unsigned int, unsigned int) {}

void CGLibVtlMemPool::delayRelease() {
    if (m_isOwner) {
        context::CGLibSystemContext::sys()->releaseDelayMempool(m_pPool, nullptr);
    }
    m_size = 0;
    m_pMem = nullptr;
    m_isOwner = false;
    m_offset = 0;
}

void CGLibReleaseObj_plf::release_vertex(wrkRelease& work) { CGLibMemHandle::free(work.m_res.m_mem); }

void (*CGLibReleaseObj_plf::s_callRelease[4])(wrkRelease& work) = {release_mempool, release_textrue, release_sampler,
                                                                   release_vertex};

CGLibCmdBuffer::CGLibCmdBuffer() : m_cmdUsed(0), m_ctrlUsed(0), m_init(false) {}

CGLibCmdBuffer::~CGLibCmdBuffer() { release(); }

void CGLibCmdBuffer::release() {
    if (m_init) {
        nvnCommandBufferFinalize(&m_cmdBuf);
        m_memPool.release();
    }
}

}

// Placeholder name: 1.0.0 leaves it unnamed too (fn_71007B29FC). A file static: CGLibCmdBuffer::setup installs it
// as the buffer's memory callback (callback data: the CGLibCmdBuffer). What it does: nothing for the two
// out-of-memory events (0, 1), NN_UNEXPECTED_DEFAULT for any other.
static void fn_71007084DC(NVNcommandBuffer*, NVNcommandBufferMemoryEvent event, size_t, void*) {
    switch (event) {
    case 0:
    case 1:
        break;
    default:
        nn::detail::UnexpectedDefaultImpl("", "", 0);
    }
}

namespace grlib {

void CGLibCmdBuffer::setup(unsigned int offset, unsigned int size, CGLibMemPool& pool, unsigned int ctrlSize) {
    release();
    nvnCommandBufferInitialize(&m_cmdBuf, &CGLibManager::sys()->m_device);
    m_pPool = &pool;
    m_offset = offset;
    m_cmdSize = size - ctrlSize;
    m_ctrlSize = ctrlSize;
    nvnCommandBufferSetMemoryCallback(&m_cmdBuf, fn_71007084DC);
    nvnCommandBufferSetMemoryCallbackData(&m_cmdBuf, this);
    m_init = true;
}

void CGLibCmdBuffer::begin() {
    nvnCommandBufferAddCommandMemory(&m_cmdBuf, m_pPool->m_pPool, m_offset + m_ctrlSize, m_cmdSize);
    nvnCommandBufferAddControlMemory(&m_cmdBuf, static_cast<unsigned char*>(m_pPool->m_pBuffer) + m_offset, m_ctrlSize);
    nvnCommandBufferBeginRecording(&m_cmdBuf);
    m_cmdUsed = 0;
    m_ctrlUsed = 0;
}

void CGLibCmdBuffer::end() {
    m_handle = nvnCommandBufferEndRecording(&m_cmdBuf);
    m_cmdUsed = nvnCommandBufferGetCommandMemoryUsed(&m_cmdBuf);
    m_ctrlUsed = nvnCommandBufferGetControlMemoryUsed(&m_cmdBuf);
}

void CGLibCmdBuffer::call() {
    if ((m_cmdUsed | m_ctrlUsed) != 0) {
        nvnCommandBufferCallCommands(context::CGLibSystemContext::sys()->m_pCmdBuf, 1, &m_handle);
    }
}

unsigned int CGLibTexDescriptor::setup(CGLibMemPool& pool, unsigned int offset, unsigned int num) {
    unsigned int size = context::CGLibSystemContext::s_nvTextureSize * num;
    nvnTexturePoolInitialize(&m_texPool, pool.m_pPool, offset, num);
    return size;
}

void CGLibTexDescriptor::bind() {
    nvnCommandBufferSetTexturePool(context::CGLibSystemContext::sys()->m_pipeline.m_pCmdBuf, &m_texPool);
}

void CGLibTexDescriptor_plf::bindTexture(const CGLibTextureBuffer& texture, int textureId, int imageId) {
    nvnTexturePoolRegisterTexture(&m_texPool, context::CGLibSystemContext::s_nNnumReservedTextures + textureId,
                                  texture.m_pNvnTexture, nullptr);
    if (imageId != -1) {
        nvnTexturePoolRegisterImage(&m_texPool, context::CGLibSystemContext::s_nNnumReservedTextures + imageId,
                                    texture.m_pNvnTexture, nullptr);
    }
}

int CGLibTexDescriptor_plf::setTexture(const CGLibTextureBuffer& texture) {
    return texture.m_textureId + context::CGLibSystemContext::s_nNnumReservedTextures;
}

int CGLibTexDescriptor_plf::setImage(const CGLibTextureBuffer& texture) {
    return texture.m_samplerId + context::CGLibSystemContext::s_nNnumReservedTextures;
}

unsigned int CGLibSamplerDescriptor::setup(CGLibMemPool& pool, unsigned int offset, unsigned int num) {
    unsigned int size = context::CGLibSystemContext::s_nvSamplerSize * num;
    nvnSamplerPoolInitialize(&m_samplerPool, pool.m_pPool, offset, num);
    return size;
}

void CGLibSamplerDescriptor::bind() {
    nvnCommandBufferSetSamplerPool(context::CGLibSystemContext::sys()->m_pipeline.m_pCmdBuf, &m_samplerPool);
}

void CGLibSamplerDescriptor_plf::bindSampler(const CGLibSamplerParam& param, int samplerId) {
    nvnSamplerPoolRegisterSampler(&m_samplerPool, context::CGLibSystemContext::s_nNumReservedSamplers + samplerId,
                                  &param.m_sampler);
}

int CGLibSamplerDescriptor_plf::setSampler(const CGLibSampler& sampler) {
    return context::CGLibSystemContext::s_nNumReservedSamplers + sampler.m_pSamObj->m_param.m_samplerId;
}

}
