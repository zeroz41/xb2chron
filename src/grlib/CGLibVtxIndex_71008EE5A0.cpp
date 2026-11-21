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

float CGLibUtilPixel::convF16toF32(unsigned short value) {
    unsigned int exponent = (value >> 10) & 0x1F;
    unsigned int bits;
    if (exponent == 0x1F) {
        bits = 0x7F800000;
    } else if (exponent == 0) {
        bits = 0;
    } else {
        bits = (exponent + 112) << 23;
    }
    bits = ((value & 0x8000) << 16) | ((value & 0x3FF) << 13) | bits;
    return *reinterpret_cast<float*>(&bits);
}

void CGLibGpuTimeStamp::release() {
    CGLibSystemContext* ctx = CGLibSystemContext::get();
    for (int i = 0; i < 2; i++) {
        for (int j = 0; j < 2; j++) {
            if (m_reports[j][i].m_pBuff != nullptr) {
                ctx->m_occlusion.freeID(m_reports[j][i].m_id);
            }
        }
    }
    for (int i = 0; i < 2; i++) {
        for (int j = 0; j < 2; j++) {
            m_reports[i][j].clear();
        }
    }
}

void CGLibGpuTimeStamp::reset() {
    CGLibSystemContext* ctx = CGLibSystemContext::get();
    for (int i = 1; i < 16; i++) {
        nvnCommandBufferResetCounter(ctx->m_pipeline.m_pCmdBuf, (NVNcounterType)i);
    }
}

void CGLibGpuTimeStamp::begin() {
    CGLibSystemContext* ctx = CGLibSystemContext::get();
    Report& report = m_reports[0][CGLibManager::s_nDblNowIdx];
    if (report.m_pBuff == nullptr) {
        report.m_id = ctx->m_occlusion.allocID();
        report.m_pBuff = ctx->m_occlusion.getBuffer(report.m_id);
        report.m_offset = report.m_pBuff - static_cast<unsigned char*>(ctx->m_reportPool.m_pBuffer);
    }
    nvnCommandBufferReportCounter(ctx->m_pipeline.m_pCmdBuf, (NVNcounterType)0,
                                  nvnMemoryPoolGetBufferAddress(ctx->m_reportPool.m_pPool) + report.m_offset);
}

void CGLibGpuTimeStamp::end() {
    CGLibSystemContext* ctx = CGLibSystemContext::get();
    Report& report = m_reports[1][CGLibManager::s_nDblNowIdx];
    if (report.m_pBuff == nullptr) {
        report.m_id = ctx->m_occlusion.allocID();
        report.m_pBuff = ctx->m_occlusion.getBuffer(report.m_id);
        report.m_offset = report.m_pBuff - static_cast<unsigned char*>(ctx->m_reportPool.m_pBuffer);
    }
    nvnCommandBufferReportCounter(ctx->m_pipeline.m_pCmdBuf, (NVNcounterType)0,
                                  nvnMemoryPoolGetBufferAddress(ctx->m_reportPool.m_pPool) + report.m_offset);
    int now = CGLibManager::s_nDblNowIdx;
    if (report.m_isReported && m_reports[0][now].m_pBuff != nullptr && m_reports[1][now].m_pBuff != nullptr) {
        unsigned long beginTime = nvnDeviceGetTimestampInNanoseconds(
            &CGLibManager::get()->m_device, reinterpret_cast<const NVNcounterData*>(m_reports[0][now].m_pBuff));
        unsigned long endTime = nvnDeviceGetTimestampInNanoseconds(
            &CGLibManager::get()->m_device, reinterpret_cast<const NVNcounterData*>(m_reports[1][now].m_pBuff));
        m_time = endTime - beginTime;
    } else {
        m_time = 0;
    }
    report.m_isReported = true;
}

}
