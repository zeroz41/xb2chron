#include "math.h"
#include "nvn/nvn.h"
#include "nvn/nvn_FuncPtrInline.h"
#include "grlib/CGLibUtilSH.h"
#include "grlib/CGLibUtilPixel.h"
#include "grlib/CGLibGpuTimeStamp.h"
#include "grlib/CGLibVtxFetch.h"
#include "grlib/CGLibVtxIndex.h"
#include "grlib/CGLibVtlMemPool.h"
#include "classes/grlib/context/CGLibSystemContext.h"
#include "classes/grlib/CGLibManager.h"
#include "mtl/MemManager.h"
#include "nn/os.h"
#include <string.h>

namespace grlib {

using context::CGLibSystemContext;


void CGLibVtxFetch::release() {
    if (m_isAlloc != 0) {
        if (m_pAttribs != nullptr) {
            mtl::MemManager::deallocate(m_pAttribs, 0, false);
            m_pAttribs = nullptr;
        }
    } else {
        m_pAttribs = nullptr;
    }
    m_isAlloc = 0;
}

CGLibVtxFetch::CGLibVtxFetch() {
    m_pAttribs = nullptr;
    m_isAlloc = 0;
}

CGLibVtxFetch::~CGLibVtxFetch() {
    release();
}

void CGLibVtxFetch::createFetchObj(CGLibVtxAttr* attributes, int count) {
    int size = count * sizeof(NVNvertexAttribState);
    release();
    m_pAttribs = static_cast<NVNvertexAttribState*>(
        // SW2 takes them from the general handle (0x71008EF160 +0x50 loads s_hMemHandle; SW2 has no s_hFchHandle user)
        mtl::MemManager::allocate(CGLibMemHandle::s_hMemHandle, size, 4, "no name", 0));
    m_isAlloc = 1;
    m_attribNum = count;
    for (int i = 0; i < count; i++) {
        int location = attributes[i].location;
        nvnVertexAttribStateSetDefaults(&m_pAttribs[location]);
        nvnVertexAttribStateSetFormat(&m_pAttribs[location], (NVNformat)attributes[i].format, attributes[i].offset);
        nvnVertexAttribStateSetStreamIndex(&m_pAttribs[location], attributes[i].stream);
    }
}

int CGLibVtxFetch::createMemFetchObj(void* memory, CGLibVtxAttr* attributes, int count) {
    release();
    m_pAttribs = static_cast<NVNvertexAttribState*>(memory);
    m_isAlloc = 0;
    m_attribNum = count;
    for (int i = 0; i < count; i++) {
        int location = attributes[i].location;
        nvnVertexAttribStateSetDefaults(&m_pAttribs[location]);
        nvnVertexAttribStateSetFormat(&m_pAttribs[location], (NVNformat)attributes[i].format, attributes[i].offset);
        nvnVertexAttribStateSetStreamIndex(&m_pAttribs[location], attributes[i].stream);
    }
    return count * sizeof(NVNvertexAttribState);
}

CGLibVtxIndex::CGLibVtxIndex() {
    m_count = 0;
}

CGLibVtxIndex::~CGLibVtxIndex() {
    CGLibMemHandle::free(m_mem);
}

void CGLibVtxIndex::release() {
    CGLibMemHandle::free(m_mem);
}

void CGLibVtxIndex::createIndexBuff(unsigned int count, GrlPrimitiveType type, GrlIndexFormat format) {
    release();
    m_type = type;
    m_format = format;
    m_count = count;
    int size = getIndexSize();
    CGLibMemHandle::allocVertex(m_mem, size + (4 - size % 4) % 4);
    CGLibSystemContext::get()->getVertexGpuAddress(m_gpuAddress, m_mem);
}

void CGLibVtxIndex::createMemIndexBuff(CGLibVtlMemPool* pool, unsigned int offset, unsigned int count,
                                       GrlPrimitiveType type, GrlIndexFormat format) {
    release();
    m_type = type;
    m_format = format;
    m_count = count;
    resetIndexBuff(pool, offset);
}

void CGLibVtxIndex::createCopyIndexBuff(const void* indices, unsigned int count, GrlPrimitiveType type,
                                        GrlIndexFormat format) {
    release();
    m_type = type;
    m_format = format;
    m_count = count;
    int size = getIndexSize();
    CGLibMemHandle::allocVertex(m_mem, size + (4 - size % 4) % 4);
    memcpy(m_mem.m_pMem, indices, size);
    CGLibSystemContext::get()->getVertexGpuAddress(m_gpuAddress, m_mem);
}

void CGLibVtxIndex::resetIndexBuff(CGLibVtlMemPool* pool, unsigned int offset) {
    CGLibMemHandle::setMemBuff(m_mem, pool->m_pMem + offset);
    m_gpuAddress = pool->m_gpuAddress + offset;
}

void CGLibVtxIndex::drawIndex() {
    CGLibSystemContext* ctx = CGLibSystemContext::get();
    ctx->m_pipeline.updateVertex();
    nvnCommandBufferDrawElements(ctx->m_pipeline.m_pCmdBuf, (NVNdrawPrimitive)m_type, (NVNindexType)m_format, m_count,
                                 m_gpuAddress);
}

void CGLibVtxIndex::drawIndex(unsigned int count, unsigned int offset, GrlPrimitiveType type) {
    CGLibSystemContext* ctx = CGLibSystemContext::get();
    ctx->m_pipeline.updateVertex();
    nvnCommandBufferDrawElements(ctx->m_pipeline.m_pCmdBuf, (NVNdrawPrimitive)(type == 13 ? m_type : type),
                                 (NVNindexType)m_format, count, m_gpuAddress + offset);
}

void CGLibVtxIndex::drawInsIndex(int instances) {
    CGLibSystemContext* ctx = CGLibSystemContext::get();
    ctx->m_pipeline.updateVertex();
    nvnCommandBufferDrawElementsInstanced(ctx->m_pipeline.m_pCmdBuf, (NVNdrawPrimitive)m_type, (NVNindexType)m_format,
                                          m_count, m_gpuAddress, 0, 0, instances);
}

void CGLibVtxIndex::drawInsIndex(int instances, unsigned int count, unsigned int offset) {
    CGLibSystemContext* ctx = CGLibSystemContext::get();
    ctx->m_pipeline.updateVertex();
    nvnCommandBufferDrawElementsInstanced(ctx->m_pipeline.m_pCmdBuf, (NVNdrawPrimitive)m_type, (NVNindexType)m_format,
                                          count, m_gpuAddress + offset, 0, 0, instances);
}

void CGLibVtxIndex::lock(void** buffer, unsigned int* size) {
    *buffer = m_mem.m_pMem;
    *size = getIndexSize();
}

}  // namespace grlib
