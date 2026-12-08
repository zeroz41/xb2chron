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
#include "classes/grlib/unit_71008D98D0.h"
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
    fn_71008D98F0(buffer, size);
    NVNdevice* pDevice = &CGLibManager::sys()->m_device;
    NVNmemoryPoolBuilder builder;
    nvnMemoryPoolBuilderSetDefaults(&builder);
    nvnMemoryPoolBuilderSetDevice(&builder, pDevice);
    nvnMemoryPoolBuilderSetFlags(&builder, flags);
    nvnMemoryPoolBuilderSetStorage(&builder, buffer, size);
    CGLibBuffMemPoolTbl& tbl = context::CGLibSystemContext::sys()->m_memPoolTbl;
    m_pPool = reinterpret_cast<NVNmemoryPool*>(tbl.getBuffer(tbl.allocID()));
    mm::threading::SpinLock& lock = context::CGLibSystemContext::sys()->m_memPoolLock;
    lock.lock(0.0f);
    nvnMemoryPoolInitialize(m_pPool, &builder);
    fn_71008D98D0(m_pPool, buffer, size);
    lock.unlock();
}

void CGLibMemPoolAdder::setup() { release(); }

CGLibMemPool* CGLibMemPoolAdder::getMemPool(const void* p) {
    ml::CS lock(getCriticalSection());
    for (CGLibPartsMemPool* pPool = m_pHead; pPool != nullptr; pPool = pPool->m_pNext) {
        unsigned long top = reinterpret_cast<unsigned long>(pPool->m_pBuffer);
        if (top <= reinterpret_cast<unsigned long>(p) && reinterpret_cast<unsigned long>(p) - top < pPool->m_size) {
            return pPool;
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
    m_count++;
}

void CGLibMemPoolAdder::addAdder(mtl::ALLOC_HANDLE handle) {
    // Switch 2 hands getTopAdr a copy of the handle and adds nothing without memory
    void* top = mtl::MemManager::getTopAdr(mtl::ALLOC_HANDLE(handle));
    unsigned int size = mtl::MemManager::getTotalSize(handle);
    if (top != nullptr) {
        addAdder(top, size);
    }
}

void CGLibMemHandle::setup(const ArgMemInfo& info) {
    release();
    unsigned int defSize = info.m_topSize + info.m_etc128Size + info.m_etc256Size + info.m_etc512Size +
                           info.m_etc768Size + info.m_etc1024Size;
    unsigned int topSize = defSize + info.m_pxlSize + info.m_vtxSize + info.m_uniSize + 0x20000;
    // SW2 passes no allocator names ("GLIBTOP", ... on Switch 1) and takes the "GLIBMEM", "GLIBFET" and "GLIBSHD"
    // sizes as one allocator from the product memory
    s_hTop = mtl::MemManager::create(ml::MlMem::getGraphicMem(), topSize, "", false, mtl::AllocatorType(1), 0x10000,
                                     "no name", 0);
    s_hCntHandle = mtl::MemManager::create(ml::MlMem::getGraphicMem(), info.m_cntSize, "", true, mtl::AllocatorType(1),
                                           0x1000, "no name", 0);
    s_hDefHandle = mtl::MemManager::create(s_hTop, defSize, "", true, mtl::AllocatorType(1), 0x1000, "no name", 0);
    s_hPxlHandle = mtl::MemManager::create(s_hTop, info.m_pxlSize, "", true, mtl::AllocatorType(1), 0x10000, "no name", 0);
    s_hVtxHandle = mtl::MemManager::create(s_hTop, info.m_vtxSize, "", true, mtl::AllocatorType(1), 0x1000, "no name", 0);
    s_hUniHandle = mtl::MemManager::create(s_hTop, info.m_uniSize, "", true, mtl::AllocatorType(1), 0x1000, "no name", 0);
    s_hMemHandle = mtl::MemManager::create(ml::MlMem::getProductMem(), info.m_memSize + info.m_fetSize + info.m_shdSize,
                                           "", true, "no name", 0);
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
    } else if (size >= s_uniBlockLimit) {
        mem.m_pMem = mtl::MemManager::allocate(s_hVtxHandle, size, 4, "no name", 0);
        mem.m_type = 6;
    } else {
        mem.m_pMem = mtl::MemManager::allocate(s_hUniHandle, size, 4, "no name", 0);
        mem.m_type = 7;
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
    } else if (size >= s_uniBlockLimit) {
        mem.m_pMem = mtl::MemManager::allocate(s_hVtxHandle, size, 0x100, "no name", 0);
        mem.m_type = 6;
    } else {
        mem.m_pMem = mtl::MemManager::allocate(s_hUniHandle, size, 0x100, "no name", 0);
        mem.m_type = 7;
    }
}

void CGLibMemHandle::free(CGLibMemType& mem) {
    ml::CS lock(getCriticalSection());
    if (mem.m_type == 5) {
        mem.m_pMem = nullptr;
        return;
    } else if (mem.m_type == 6 || mem.m_type == 7) {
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
    for (int i = 0; i < 512; i++) {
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

unsigned int CGLibBuffSamplerTbl::setup(mtl::ALLOC_HANDLE handle, unsigned int num) {
    unsigned int size = num * sizeof(CGLibBuffResSamObj);
    CGLibBuffResSamObj* pBuff =
        static_cast<CGLibBuffResSamObj*>(mtl::MemManager::allocate(handle, size, 0x10, "no name", 0));
    release();
    CGLibBuffResSamObj* pObj = pBuff;
    for (unsigned int i = 0; i < num; i++, pObj++) {
        new (pObj) CGLibBuffResSamObj;
        m_freeList.push_back(pObj);
    }
    m_useNum = 0;
    m_num = num;
    m_pBuff = pBuff;
    return size;
}

void CGLibBuffSamplerTbl::freeSampler(CGLibBuffResSamObj*& pObj) {
    short refCount = pObj->m_refCount - 1;
    if (refCount < 0) {
        refCount = 0;
    }
    pObj->m_refCount = refCount;
    if (refCount <= 0) {
        m_hashList[pObj->m_hash].remove(pObj);
        context::CGLibSystemContext::sys()->releaseDelaySampler(pObj);
        m_releaseList.push_back(pObj);
        m_useNum--;
    }
    pObj = nullptr;
}

void CGLibBuffTexture::createTexture(unsigned int num) {
    release();
    setupTbl(CGLibMemHandle::s_hDefHandle, CGLibMemHandle::s_hDefHandle, num, 0x80, 0x10);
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
    m_pShareEntry = nullptr;
}

CGLibVtlMemPool::~CGLibVtlMemPool() { release(); }

void CGLibVtlMemPool::setupBuffer(void* buffer, unsigned int size) {
    release();
    m_size = size;
    m_pMem = static_cast<unsigned char*>(buffer);
    m_offset = 0;
    CGLibMemPool* pPool = context::CGLibSystemContext::sys()->m_memPoolAdder.getMemPool(buffer);
    if (pPool == nullptr) {
        context::CGLibSystemContext* pContext = context::CGLibSystemContext::sys();
        CGLibBuffMemPoolTbl& tbl = pContext->m_memPoolTbl;
        CGLibMemPoolShareTbl& share = tbl.m_shareTbl;
        // the shared pools are found by the buffer's address
        union {
            void* m_pBuffer;
            unsigned long m_address;
        } key = {buffer};
        unsigned int bucket = (key.m_address >> 8) & 0x7F;
        share.m_lock.lock(0.0f);
        CGLibMemPoolShareObj* pObj = share.m_hashList[bucket].m_pHead;
        for (; pObj != nullptr; pObj = pObj->m_pNext) {
            if (pObj->m_key == key.m_address) {
                break;
            }
        }
        if (pObj != nullptr) {
            pObj->m_refCount++;
            share.m_lock.unlock();
            m_pShareEntry = pObj;
            m_pPool = reinterpret_cast<NVNmemoryPool*>(tbl.getBuffer(pObj->m_poolID));
        } else {
            pObj = new (share.getBuffer(share.fn_71008D68C0())) CGLibMemPoolShareObj(key.m_address);
            share.m_hashList[bucket].push_back(pObj);
            share.m_lock.unlock();
            m_pShareEntry = pObj;
            fn_71008D98F0(buffer, size);
            m_pShareEntry->m_poolID = tbl.allocID();
            m_pPool = reinterpret_cast<NVNmemoryPool*>(tbl.getBuffer(m_pShareEntry->m_poolID));
            NVNdevice* pDevice = &CGLibManager::sys()->m_device;
            NVNmemoryPoolBuilder builder;
            nvnMemoryPoolBuilderSetDefaults(&builder);
            nvnMemoryPoolBuilderSetDevice(&builder, pDevice);
            nvnMemoryPoolBuilderSetFlags(&builder, 100);
            nvnMemoryPoolBuilderSetStorage(&builder, buffer, size);
            mm::threading::SpinLock& lock = context::CGLibSystemContext::sys()->m_memPoolLock;
            lock.lock(0.0f);
            nvnMemoryPoolInitialize(m_pPool, &builder);
            fn_71008D98D0(m_pPool, buffer, size);
            lock.unlock();
        }
        m_gpuAddress = nvnMemoryPoolGetBufferAddress(m_pPool);
        m_isOwner = true;
    } else {
        // SW2 flushes no cache here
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
        if (context::CGLibSystemContext::sys()->m_memPoolTbl.m_shareTbl.fn_71008D82C0(m_pShareEntry)) {
            context::CGLibSystemContext::sys()->releaseDelayMempool(m_pPool, nullptr);
        }
        m_pPool = nullptr;
    }
    m_size = 0;
    m_pMem = nullptr;
    m_isOwner = false;
    m_offset = 0;
}

void CGLibReleaseObj_plf::release_vertex(wrkRelease& work) { CGLibMemHandle::free(work.m_res.m_mem); }

void (*CGLibReleaseObj_plf::s_callRelease[4])(wrkRelease& work) = {release_mempool, release_textrue, release_sampler,
                                                                   release_vertex};

CGLibCmdBuffer::CGLibCmdBuffer() : m_pCtrlMem(nullptr), m_cmdUsed(0), m_ctrlUsed(0), m_init(false), m_ownsCtrlMem(false) {}

CGLibCmdBuffer::~CGLibCmdBuffer() { release(); }

void CGLibCmdBuffer::release() {
    if (m_init) {
        nvnCommandBufferFinalize(&m_cmdBuf);
        m_memPool.release();
        m_init = false;
    }
    if (m_ownsCtrlMem) {
        if (m_pCtrlMem != nullptr) {
            mtl::MemManager::deallocate(m_pCtrlMem, 0, false);
            m_pCtrlMem = nullptr;
        }
        m_ownsCtrlMem = false;
    }
}

}

// Placeholder name (1.0.0 leaves it unnamed too, fn_71007B29FC). A file static: CGLibCmdBuffer::setup installs it
// as the buffer's memory callback (callback data: the CGLibCmdBuffer). What it does: nothing for the two
// out-of-memory events (0, 1), NN_UNEXPECTED_DEFAULT for any other.
static void fn_71008D9400(NVNcommandBuffer*, NVNcommandBufferMemoryEvent event, size_t, void*) {
    switch (event) {
    case 0:
    case 1:
        break;
    default:
        nn::detail::UnexpectedDefaultImpl();
    }
}

namespace grlib {

void CGLibCmdBuffer::setup(unsigned int offset, unsigned int size, CGLibMemPool& pool) {
    release();
    nvnCommandBufferInitialize(&m_cmdBuf, &CGLibManager::sys()->m_device);
    m_pPool = &pool;
    m_offset = offset;
    m_cmdSize = size;
    nvnCommandBufferSetMemoryCallback(&m_cmdBuf, fn_71008D9400);
    nvnCommandBufferSetMemoryCallbackData(&m_cmdBuf, this);
    m_init = true;
}

void CGLibCmdBuffer::begin() {
    nvnCommandBufferAddCommandMemory(&m_cmdBuf, m_pPool->m_pPool, m_offset, m_cmdSize);
    nvnCommandBufferAddControlMemory(&m_cmdBuf, m_pCtrlMem, m_ctrlSize);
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

namespace grlib {

CGLibMemPoolList::CGLibMemPoolList() : m_offset(0) {}

CGLibMemPoolList::~CGLibMemPoolList() { release(); }

void CGLibMemPoolList::release() {
    m_pool.release();
    m_offset = 0;
}

void CGLibMemPoolList::setupHandle(mtl::ALLOC_HANDLE handle, unsigned int size, unsigned int flags) {
    m_pool.setupHandle(handle, size, flags);
}

void CGLibMemPool::setupHandle(mtl::ALLOC_HANDLE handle, unsigned int size, unsigned int flags) {
    release();
    m_pAlloc = mtl::MemManager::allocate(handle, size, 0x1000, "no name", 0);
    setupBuffer(m_pAlloc, size + (-size & 0xFFF), flags);
}

void CGLibMemPool::release() {
    if (m_size != 0) {
        context::CGLibSystemContext::sys()->fn_71008EADD0(m_pPool);
        m_size = 0;
        if (m_pAlloc != nullptr) {
            mtl::MemManager::deallocate(m_pAlloc, 0, false);
            m_pAlloc = nullptr;
        }
        m_pPool = nullptr;
    }
}

CGLibPartsMemPool::~CGLibPartsMemPool() { release(); }

// out of line on Switch 2 (0x71008D5280, release inlined: every destructor holding a pool calls it)
CGLibMemPool::~CGLibMemPool() { release(); }

void CGLibPartsMemPool::addAdder(void* buffer, unsigned int size) { setupBuffer(buffer, size, 100); }

// Out of line here; Switch 2 inlines it into every caller (its statics are this file's: adrp+add, no GOT) and keeps
// no copy
const ml::CriticalSection& CGLibMemPoolAdder::getCriticalSection() {
    // Proposed name, not the original's: the symbols leave it unnamed (lbl_71015E92E0, its guard lbl_71015E9308)
    static ml::CriticalSection s_cs;
    return s_cs;
}

CGLibMemPoolAdder::CGLibMemPoolAdder() : m_pHead(nullptr), m_pTail(nullptr), m_count(0) {}

CGLibMemPoolAdder::~CGLibMemPoolAdder() { release(); }

void CGLibMemPoolAdder::release() {
    CGLibPartsMemPool* pPool = m_pHead;
    while (pPool != nullptr) {
        CGLibPartsMemPool* pNext = pPool->m_pNext;
        delete pPool;
        pPool = pNext;
    }
    m_pHead = nullptr;
    m_pTail = nullptr;
    m_count = 0;
}

void CGLibMemPoolAdder::releaseAdder(void* buffer) {
    ml::CS lock(getCriticalSection());
    for (CGLibPartsMemPool* pPool = m_pHead; pPool != nullptr; pPool = pPool->m_pNext) {
        if (pPool->m_pBuffer == buffer) {
            CGLibPartsMemPool* pPrev = pPool->m_pPrev;
            CGLibPartsMemPool* pNext = pPool->m_pNext;
            if (pPrev == nullptr) {
                if (pNext == nullptr) {
                    m_pHead = nullptr;
                    m_pTail = nullptr;
                } else {
                    m_pHead = pNext;
                    pNext->m_pPrev = nullptr;
                }
            } else if (pNext == nullptr) {
                m_pTail = pPrev;
                pPrev->m_pNext = nullptr;
            } else {
                pPool->m_pPrev->m_pNext = pPool->m_pNext;
                pPool->m_pNext->m_pPrev = pPool->m_pPrev;
            }
            pPool->m_pPrev = nullptr;
            pPool->m_pNext = nullptr;
            m_count--;
            delete pPool;
            break;
        }
    }
}

void CGLibMemPoolAdder::releaseAdder(mtl::ALLOC_HANDLE handle) {
    void* top = mtl::MemManager::getTopAdr(mtl::ALLOC_HANDLE(handle));
    if (top != nullptr) {
        releaseAdder(top);
    }
}

mtl::ALLOC_HANDLE CGLibMemHandle::s_hTop;
mtl::ALLOC_HANDLE CGLibMemHandle::s_hDefHandle;
mtl::ALLOC_HANDLE CGLibMemHandle::s_hPxlHandle;
mtl::ALLOC_HANDLE CGLibMemHandle::s_hVtxHandle;
mtl::ALLOC_HANDLE CGLibMemHandle::s_hUniHandle;
mtl::ALLOC_HANDLE CGLibMemHandle::s_hMemHandle;
mtl::ALLOC_HANDLE CGLibMemHandle::s_hCntHandle;
unsigned int CGLibMemHandle::s_uniBlockLimit = 0x4000;

// Out of line here; Switch 2 inlines it into every caller (its statics are this file's: adrp+add, no GOT) and keeps
// no copy
const ml::CriticalSection& CGLibMemHandle::getCriticalSection() {
    // Proposed name, not the original's: the symbols leave it unnamed (lbl_71015E9338, its guard lbl_71015E9360)
    static ml::CriticalSection s_cs;
    return s_cs;
}

void CGLibBuffFixAlloc::freeBuffer(void* p) {
    unsigned int id = (reinterpret_cast<unsigned long>(p) - reinterpret_cast<unsigned long>(m_pBuff)) / m_elemSize;
    m_lock.lock(0.0f);
    m_pBits[id >> 6] &= ~(1UL << (static_cast<unsigned long>(id) & 0x3F));
    m_useNum--;
    m_lock.unlock();
}

CGLibBuffFixAlloc::CGLibBuffFixAlloc() {
    m_pBuff = nullptr;
    m_pBits = nullptr;
    m_nextID = 0;
    m_num = 0;
}

CGLibBuffFixAlloc::~CGLibBuffFixAlloc() { releaseTbl(); }

unsigned int CGLibBuffFixAlloc::allocID() {
    m_lock.lock(0.0f);
    unsigned int id = fn_71008D68C0();
    m_lock.unlock();
    return id;
}

void CGLibBuffFixAlloc::releaseTbl() {
    if (m_pBuff != nullptr) {
        mtl::MemManager::deallocate(m_pBuff, 0, false);
        m_pBuff = nullptr;
    }
    if (m_pBits != nullptr) {
        mtl::MemManager::deallocate(m_pBits, 0, false);
        m_pBits = nullptr;
    }
}

int CGLibBuffFixAlloc::createBuff() {
    m_pBits[m_nextID >> 6] |= 1UL << (m_nextID & 0x3F);
    int id = m_nextID;
    m_nextID = id + 1 < m_num ? id + 1 : 0;
    m_useNum++;
    m_bitsIdx = m_nextID >> 6;
    return id;
}

void CGLibBuffFixAlloc::freeID(unsigned int id) {
    m_lock.lock(0.0f);
    m_pBits[id >> 6] &= ~(1UL << (static_cast<unsigned long>(id) & 0x3F));
    m_useNum--;
    m_lock.unlock();
}

CGLibBuffSamplerTbl::CGLibBuffSamplerTbl() {
    m_pBuff = nullptr;
    for (int i = 0; i < 512; i++) {
        m_hashList[i].clear();
    }
    m_freeList.clear();
    m_releaseList.clear();
    m_useNum = 0;
    m_num = 0;
}

CGLibBuffTexture::CGLibBuffTexture() {}

CGLibBuffTexture::~CGLibBuffTexture() { release(); }

void CGLibBuffTexture::release() {
    releasePlf();
    releaseTbl();
}

CGLibBuffOcclusion::CGLibBuffOcclusion() {}

CGLibBuffOcclusion::~CGLibBuffOcclusion() { release(); }

void CGLibBuffOcclusion::release() {
    releasePlf();
    releaseTbl();
}

unsigned int CGLibBuffOcclusion_plf::getBufferSize() { return context::CGLibSystemContext::s_nvReportCounterSize * 2; }

CGLibMemPoolShareObj::CGLibMemPoolShareObj(unsigned long key) : m_pPrev(nullptr), m_pNext(nullptr), m_key(key), m_refCount(1), m_poolID(0) {}

CGLibMemPoolShareObj::~CGLibMemPoolShareObj() {}

bool CGLibMemPoolShareTbl::fn_71008D82C0(CGLibMemPoolShareObj*& pObj) {
    unsigned int bucket = (pObj->m_key >> 8) & 0x7F;
    m_lock.lock(0.0f);
    int refCount = pObj->m_refCount > 0 ? pObj->m_refCount - 1 : 0;
    pObj->m_refCount = refCount;
    if (refCount <= 0) {
        m_hashList[bucket].remove(pObj);
        pObj->~CGLibMemPoolShareObj();
        unsigned int id = (reinterpret_cast<unsigned long>(pObj) - reinterpret_cast<unsigned long>(m_pBuff)) / m_elemSize;
        m_pBits[id >> 6] &= ~(1UL << (static_cast<unsigned long>(id) & 0x3F));
        m_useNum--;
    }
    m_lock.unlock();
    pObj = nullptr;
    return refCount <= 0;
}

CGLibMemPoolShareTbl::CGLibMemPoolShareTbl() {
    for (int i = 0; i < 128; i++) {
        m_hashList[i].clear();
    }
}

CGLibMemPoolShareTbl::~CGLibMemPoolShareTbl() { release(); }

CGLibBuffMemPoolTbl::CGLibBuffMemPoolTbl() {}

CGLibBuffMemPoolTbl::~CGLibBuffMemPoolTbl() { release(); }

void CGLibBuffMemPoolTbl::release() { releaseTbl(); }

void CGLibBuffMemPoolTbl::createMemPoolTbl(unsigned int num, unsigned int shareNum) {
    release();
    setupTbl(CGLibMemHandle::s_hDefHandle, CGLibMemHandle::s_hDefHandle, num, 0x100, 0x100);
    m_shareTbl.create(shareNum);
}

// 1.0.0 still had these three out of line (3.0.1 inlines them everywhere)
CGLibReleaseObj::CGLibReleaseObj() : m_work(), m_pPrev(nullptr), m_pNext(nullptr) {}

CGLibReleaseObj::~CGLibReleaseObj() { release(); }

void CGLibReleaseObj::release() {
    if (m_work.m_use) {
        s_callRelease[m_work.m_type](m_work);
        m_work = wrkRelease();
    }
}

CGLibBuffReleaseTbl::CGLibBuffReleaseTbl() {
    m_num = 0;
    m_stock[0] = List();
    m_stock[1] = List();
    m_pTbl = nullptr;
    m_free = List();
}

CGLibBuffReleaseTbl::~CGLibBuffReleaseTbl() { release(); }

void CGLibBuffReleaseTbl::release() {
    for (int i = 0; i < m_num; i++) {
        m_pTbl[i].release();
    }
    if (m_pTbl != nullptr) {
        mtl::MemManager::deallocate(m_pTbl, 0, false);
        m_pTbl = nullptr;
    }
    m_num = 0;
    m_free = List();
    m_stock[0] = List();
    m_stock[1] = List();
}

CGLibReleaseObj* CGLibBuffReleaseTbl::createObj() {
    m_lock.lock(0.0f);
    CGLibReleaseObj* pObj = m_free.pop();
    // the original indexes with the stack index zero-extended (umaddl)
    m_stock[static_cast<unsigned int>(CGLibManager::s_nDblNowIdx)].push(pObj);
    m_lock.unlock();
    return pObj;
}

void CGLibBuffReleaseTbl::update() {
    List& list = m_stock[(CGLibManager::s_nDblNowIdx + 1) & 1];
    CGLibReleaseObj* pObj = list.m_pHead;
    if (pObj != nullptr) {
        do {
            CGLibReleaseObj* pNext = pObj->m_pNext;
            pObj->release();
            m_free.push(pObj);
            pObj = pNext;
        } while (pObj != nullptr);
        list = List();
    }
}

CGLibBuffMinUniform::CGLibBuffMinUniform() { release(); }

void CGLibBuffMinUniform::release() {
    m_pool.release();
    releaseTbl();
}

CGLibBuffMinUniform::~CGLibBuffMinUniform() {}

void CGLibBuffMinUniform::createUniform(unsigned int size, unsigned int elemSize) {
    release();
    setupFixTbl(CGLibMemHandle::s_hDefHandle, CGLibMemHandle::s_hDefHandle, size / elemSize, elemSize, size, 0x1000);
    m_pool.setupBuffer(m_pBuff, size, 0x24);
}

void CGLibVtlMemPool::release() {
    if (m_isOwner) {
        if (context::CGLibSystemContext::sys()->m_memPoolTbl.m_shareTbl.fn_71008D82C0(m_pShareEntry)) {
            context::CGLibSystemContext::sys()->fn_71008EADD0(m_pPool);
        }
        m_pPool = nullptr;
    }
    m_size = 0;
    m_pMem = nullptr;
    m_isOwner = false;
    m_offset = 0;
}

void CGLibReleaseObj_plf::release_mempool(wrkRelease& work) {
    if (work.m_mempool) {
        context::CGLibSystemContext::sys()->fn_71008EADD0(static_cast<NVNmemoryPool*>(work.m_res.m_obj.m_pObj));
    }
    if (work.m_res.m_obj.m_pBuff != nullptr) {
        mtl::MemManager::deallocate(work.m_res.m_obj.m_pBuff, 0, false);
        work.m_res.m_obj.m_pBuff = nullptr;
    }
}

void CGLibReleaseObj_plf::release_textrue(wrkRelease& work) {
    if (work.m_texture) {
        context::CGLibSystemContext::sys()->fn_71008EAF50(static_cast<NVNtexture*>(work.m_res.m_obj.m_pObj));
    }
    if (work.m_res.m_obj.m_pBuff != nullptr) {
        mtl::MemManager::deallocate(work.m_res.m_obj.m_pBuff, 0, false);
        work.m_res.m_obj.m_pBuff = nullptr;
    }
    if (work.m_textureID != -1) {
        context::CGLibSystemContext::sys()->m_texDescriptor.freeID(work.m_textureID);
    }
    if (work.m_samplerID != -1) {
        context::CGLibSystemContext::sys()->m_texDescriptor.freeID(work.m_samplerID);
    }
}


CGLibTexDescriptor::CGLibTexDescriptor() {}

CGLibTexDescriptor::~CGLibTexDescriptor() { release(); }

void CGLibTexDescriptor::release() {
    nvnTexturePoolFinalize(&m_texPool);
    m_pool.release();
    releaseTbl();
}

CGLibTexDescriptor_plf::~CGLibTexDescriptor_plf() {}

CGLibSamplerDescriptor::CGLibSamplerDescriptor() {}

CGLibSamplerDescriptor::~CGLibSamplerDescriptor() { release(); }

void CGLibSamplerDescriptor::release() {
    nvnSamplerPoolFinalize(&m_samplerPool);
    m_pool.release();
    releaseTbl();
}

CGLibDeviceObj::CGLibDeviceObj() {}

void CGLibDeviceVI::init() {
    nn::vi::Initialize();
    nn::vi::OpenDefaultDisplay(&m_display);
    NN_ASSERT(nn::vi::CreateLayer(&m_layer, m_display).IsSuccess());
    nn::vi::SetLayerScalingMode(m_layer, static_cast<nn::vi::ScalingMode>(2));
    NN_ASSERT(nn::vi::GetNativeWindow(&m_nativeWindow, m_layer).IsSuccess());
}

}  // namespace grlib
