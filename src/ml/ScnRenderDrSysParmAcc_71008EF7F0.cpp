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
#include "grlib/CGLibVtxIndex.h"
#include <string.h>
#include <new>

namespace grlib {

CGLibVtxInstans::CGLibVtxInstans() { m_base = 0; }

CGLibVtxInstans::~CGLibVtxInstans() { CGLibMemHandle::free(m_mem); }

void CGLibVtxInstans::release() { CGLibMemHandle::free(m_mem); }

void CGLibVtxInstans::createInstansBuffer(int size) {
    CGLibMemHandle::free(m_mem);
    m_size = size;
    m_frameSize = m_size / 2;
    CGLibMemHandle::allocVertex(m_mem, size);
    context::CGLibSystemContext::sys()->getVertexGpuAddress(m_gpuAddress, m_mem);
}

void CGLibVtxInstans::beginInstansBuff() {
    m_base = CGLibManager::s_nDblNowIdx * m_frameSize;
    m_offset = 0;
    m_flushed = 0;
}

void* CGLibVtxInstans::getNextInstansBuff() { return static_cast<unsigned char*>(m_mem.m_pMem) + (m_offset + m_base); }

unsigned long CGLibVtxInstans_plf::getGPUAdress() { return m_gpuAddress + CGLibManager::s_nDblNowIdx * m_frameSize; }

CGLibVtxOneInstans::CGLibVtxOneInstans() {}

CGLibVtxOneInstans::~CGLibVtxOneInstans() { CGLibMemHandle::free(m_mem); }

void CGLibVtxOneInstans::createInstansBuffer(int size) {
    CGLibMemHandle::free(m_mem);
    m_size = size;
    CGLibMemHandle::allocVertex(m_mem, size);
    context::CGLibSystemContext::sys()->getVertexGpuAddress(m_gpuAddress, m_mem);
}

void CGLibVtxOneInstans::beginInstansBuff() {
    m_offset = 0;
    m_flushed = 0;
}

void* CGLibVtxOneInstans::getBuff() { return m_mem.m_pMem; }

void CGLibVtxStmOut::createWorkBuff(int size) {
    release();
    size += -size & 0xFF;
    CGLibMemHandle::allocVertex(m_mem, size + (-size & 0xFF) + 0x100);
    m_size = size;
    context::CGLibSystemContext::sys()->getUniformoGpuAddress(m_gpuAddress, m_mem);
    m_gpuEndAddress = m_gpuAddress + m_size;
}

void CGLibVtxStmOut::setStorageBuffer(unsigned int location) {
    if (location != 0xFFFFFFFF) {
        context::CGLibSystemContext* pSys = context::CGLibSystemContext::sys();
        pSys->m_pipeline.m_pShader->setStorageBuffer(location, pSys->m_pipeline.m_pCmdBuf, m_gpuAddress, m_size);
    }
}

void CGLibVtxStmOut::setStorageBuffer(unsigned int location, unsigned int offset, unsigned int size) {
    if (location != 0xFFFFFFFF) {
        context::CGLibSystemContext* pSys = context::CGLibSystemContext::sys();
        pSys->m_pipeline.m_pShader->setStorageBuffer(location, pSys->m_pipeline.m_pCmdBuf, m_gpuAddress + offset, size);
    }
}

unsigned int CGLibVtxStmOut::getSize() { return m_size; }

CGLibVtxVertex::CGLibVtxVertex() : m_size(0), m_stride(0), m_num(0) {}

CGLibVtxVertex::~CGLibVtxVertex() { CGLibMemHandle::free(m_mem); }

void CGLibVtxVertex::release() { CGLibMemHandle::free(m_mem); }

void CGLibVtxVertex::delayRelease() { context::CGLibSystemContext::sys()->releaseDelayVertex(m_mem); }

void CGLibVtxVertex::createVertexBuff(unsigned int size, unsigned int stride) {
    CGLibMemHandle::free(m_mem);
    m_size = size;
    m_stride = stride;
    m_num = size / stride;
    CGLibMemHandle::allocVertex(m_mem, size + (-size & 3));
    context::CGLibSystemContext::sys()->getVertexGpuAddress(m_gpuAddress, m_mem);
}

void CGLibVtxVertex::createMemVertexBuff(CGLibVtlMemPool* pool, unsigned int offset, unsigned int size,
                                         unsigned int stride) {
    CGLibMemHandle::free(m_mem);
    m_size = size;
    m_stride = stride;
    m_num = size / stride;
    CGLibMemHandle::setMemBuff(m_mem, pool->m_pMem + offset);
    m_gpuAddress = pool->m_gpuAddress + offset;
}

void CGLibVtxVertex::createCopyVertexBuff(const void* vertices, unsigned int size, unsigned int stride) {
    CGLibMemHandle::free(m_mem);
    m_num = size / m_stride;
    m_size = size;
    m_stride = stride;
    CGLibMemHandle::allocVertex(m_mem, size + (-size & 3));
    memcpy(m_mem.m_pMem, vertices, size);
    context::CGLibSystemContext::sys()->getVertexGpuAddress(m_gpuAddress, m_mem);
}

void CGLibVtxVertex::resetVertexBuff(CGLibVtlMemPool* pool, unsigned int offset) {
    CGLibMemHandle::setMemBuff(m_mem, pool->m_pMem + offset);
    m_gpuAddress = pool->m_gpuAddress + offset;
}

void CGLibVtxVertex::lock(void** ppBuffer, unsigned int* pSize) {
    *ppBuffer = m_mem.m_pMem;
    *pSize = m_size;
}

void (*CGLibReleaseObj_plf::s_callRelease[4])(wrkRelease& work) = {release_mempool, release_textrue, release_sampler,
                                                                   release_vertex};

// Switch 2 writes no data cache back here (nor in CGLibVtxVertex::unlock): only the bookkeeping is left
void CGLibVtxInstans::updateInstansBuff() {
    if (m_offset != m_flushed) {
        m_flushed = m_offset;
    }
}

void CGLibVtxOneInstans::updateInstansBuff() {
    if (m_offset != m_flushed) {
        m_flushed = m_offset;
    }
}

CGLibVtxStmOut::CGLibVtxStmOut() {
    m_used = 0;
    m_stride = 0;
    m_reserved18 = 0;
}

CGLibVtxStmOut::~CGLibVtxStmOut() { release(); }

void CGLibVtxStmOut::release() {
    m_used = 0;
    m_stride = 0;
    m_reserved18 = 0;
    CGLibMemHandle::free(m_mem);
}

void CGLibVtxStmOut::begin(int stride) {
    m_stride = stride;
    context::CGLibSystemContext* pSys = context::CGLibSystemContext::sys();
    nvnCommandBufferSetRasterizerDiscard(pSys->m_pipeline.m_pCmdBuf, true);
    nvnCommandBufferBindTransformFeedbackBuffer(pSys->m_pipeline.m_pCmdBuf, 0, m_gpuAddress, m_size);
    nvnCommandBufferBeginTransformFeedback(pSys->m_pipeline.m_pCmdBuf, m_gpuAddress + m_size);
}

void CGLibVtxStmOut::end(unsigned int count) {
    m_used = m_stride * count;
    context::CGLibSystemContext* pSys = context::CGLibSystemContext::sys();
    nvnCommandBufferEndTransformFeedback(pSys->m_pipeline.m_pCmdBuf, m_gpuAddress + m_used);
    nvnCommandBufferSetRasterizerDiscard(pSys->m_pipeline.m_pCmdBuf, false);
    nvnCommandBufferBarrier(pSys->m_pipeline.m_pCmdBuf, 0x21);
}

// Switch 2 writes no data cache back in the unlocks
void CGLibVtxIndex::unlock() {}

void CGLibVtxVertex::unlock() {}

void CGLibVtxVertex::unlock(unsigned int, unsigned int) {}

}
