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

mm::Vec3 sgFace2DMapping[6][3] = {
    // +x face
    {mm::Vec3(0.0f, 0.0f, -1.0f), mm::Vec3(0.0f, -1.0f, 0.0f), mm::Vec3(1.0f, 0.0f, 0.0f)},
    // -x face
    {mm::Vec3(0.0f, 0.0f, 1.0f), mm::Vec3(0.0f, -1.0f, 0.0f), mm::Vec3(-1.0f, 0.0f, 0.0f)},
    // +y face
    {mm::Vec3(1.0f, 0.0f, 0.0f), mm::Vec3(0.0f, 0.0f, 1.0f), mm::Vec3(0.0f, 1.0f, 0.0f)},
    // -y face
    {mm::Vec3(1.0f, 0.0f, 0.0f), mm::Vec3(0.0f, 0.0f, -1.0f), mm::Vec3(0.0f, -1.0f, 0.0f)},
    // +z face
    {mm::Vec3(1.0f, 0.0f, 0.0f), mm::Vec3(0.0f, -1.0f, 0.0f), mm::Vec3(0.0f, 0.0f, 1.0f)},
    // -z face
    {mm::Vec3(-1.0f, 0.0f, 0.0f), mm::Vec3(0.0f, -1.0f, 0.0f), mm::Vec3(0.0f, 0.0f, -1.0f)},
};

void CGLibUtilSH::TexelCoordToVect(mm::Vec3& vect, int face, float u, float v, int size) {
    // from [0, size - 1] to [-(1 - 1 / size), 1 - 1 / size], + 0.5 for the texel centre
    float nvcU = 2.0f * (u + 0.5f) / (float)size - 1.0f;
    float nvcV = 2.0f * (v + 0.5f) / (float)size - 1.0f;

    // u contribution
    vect.x = nvcU * sgFace2DMapping[face][0].x;
    vect.y = nvcU * sgFace2DMapping[face][0].y;
    vect.z = nvcU * sgFace2DMapping[face][0].z;
    // v contribution
    mm::Vec3 temp = nvcV * sgFace2DMapping[face][1];
    vect.x = temp.x + vect.x;
    vect.y = temp.y + vect.y;
    vect.z = temp.z + vect.z;
    // the face axis
    vect.x = sgFace2DMapping[face][2].x + vect.x;
    vect.y = sgFace2DMapping[face][2].y + vect.y;
    vect.z = sgFace2DMapping[face][2].z + vect.z;

    float length = vect.length();
    if (length <= 1e-6f) {
        vect = mm::Vec3::zero;
    } else {
        float scale = 1.0f / length;
        vect.x = scale * vect.x;
        vect.y = scale * vect.y;
        vect.z = scale * vect.z;
    }
}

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
    return __builtin_bit_cast(float, bits);
}

unsigned short CGLibUtilPixel::convF32toF16(float value) {
    unsigned int bits = __builtin_bit_cast(unsigned int, value);
    // Switch 2 clamps the exponent into the half's normal range (no NaN, zero or denormal cases)
    unsigned int exponent = (bits >> 23) & 0xFF;
    if (exponent > 0x8E) {
        exponent = 0x8E;
    }
    if (exponent < 0x71) {
        exponent = 0x71;
    }
    unsigned int half = (exponent - 112) << 10;
    return ((bits >> 16) & 0x8000) | ((bits >> 13) & 0x3FF) | half;
}

CGLibGpuTimeStamp::CGLibGpuTimeStamp() {
    m_time = 0;
    for (int i = 0; i < 2; i++) {
        for (int j = 0; j < 2; j++) {
            m_reports[i][j].clear();
        }
    }
}

CGLibGpuTimeStamp::~CGLibGpuTimeStamp() {
    release();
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
