#include "grlib/CGLibTextureBuffer.h"
#include "grlib/CGLibUtilPixel.h"
#include "grlib/CGLibAccUtilTexture.h"
#include "grlib/CGLibAcc2DTexture.h"
#include "classes/grlib/CGLibUniformEtcUtility.h"
#include "grlib/CGLibEtcUniformBlock.h"
#include "grlib/CGLibDblUniformBlock.h"
#include "grlib/CGLibOneUniformBlock.h"
#include "grlib/CGLibTriUniformBlock.h"
#include "classes/grlib/CGLibManager.h"
#include "mm/Mat44.h"
#include "mm/Vec3.h"
#include "mm/Vec4.h"
#include "classes/grlib/context/CGLibSystemContext.h"
#include "nvn/nvn_FuncPtrInline.h"
#include <string.h>
#include <new>
#include "nn/os.h"
#include "grlib/CGLibSampler.h"
#include "grlib/CGLibBuffSamplerTbl.h"
#include "grlib/CGLibBuffFixAlloc.h"
#include "grlib/CGLibPixlCounter.h"
#include "grlib/CGLibOcclusionQuery.h"
#include "grlib/CGLibRenderTarget.h"
#include "grlib/CGLibCtl.h"
#include "grlib/CGLibTexture.h"
#include "grlib/CGLibDecShader.h"
#include "grlib/CGLibState.h"
#include "mtl/MemManager.h"
#include "grlib/CGLibMemHandle.h"

namespace grlib {

namespace {

// channels of a surface format (the name is not the original's)
inline unsigned int getChannelNum(GrlSurfaceFormat format) {
    switch (static_cast<int>(format)) {
    case 1: return 1;
    case 2: return 1;
    case 3: return 1;
    case 4: return 1;
    case 5: return 1;
    case 6: return 1;
    case 7: return 1;
    case 8: return 1;
    case 9: return 1;
    case 10: return 1;
    case 11: return 1;
    case 12: return 1;
    case 13: return 2;
    case 14: return 2;
    case 15: return 2;
    case 16: return 2;
    case 17: return 2;
    case 18: return 2;
    case 19: return 2;
    case 20: return 2;
    case 21: return 2;
    case 22: return 2;
    case 23: return 2;
    case 24: return 2;
    case 53: return 2;
    case 54: return 2;
    default: return 4;
    }
}

// bytes of a texel of a surface format (the name is not the original's)
inline unsigned int getTexelSize(GrlSurfaceFormat format) {
    switch (static_cast<int>(format)) {
    case 1: return 1;
    case 2: return 1;
    case 3: return 1;
    case 4: return 1;
    case 5: return 2;
    case 6: return 2;
    case 7: return 2;
    case 8: return 2;
    case 9: return 2;
    case 10: return 4;
    case 11: return 4;
    case 12: return 4;
    case 13: return 2;
    case 14: return 2;
    case 15: return 2;
    case 16: return 2;
    case 17: return 4;
    case 18: return 4;
    case 19: return 4;
    case 20: return 4;
    case 21: return 4;
    case 22: return 8;
    case 23: return 8;
    case 24: return 8;
    case 37: return 4;
    case 38: return 4;
    case 39: return 4;
    case 40: return 4;
    case 41: return 8;
    case 42: return 8;
    case 43: return 8;
    case 44: return 8;
    case 45: return 8;
    case 46: return 16;
    case 47: return 16;
    case 48: return 16;
    case 53: return 4;
    case 54: return 4;
    case 56: return 4;
    case 57: return 2;
    case 59: return 2;
    case 60: return 2;
    case 61: return 4;
    case 62: return 4;
    case 63: return 4;
    case 66: return 1;
    case 67: return 2;
    case 68: return 2;
    case 70: return 1;
    case 71: return 2;
    case 72: return 2;
    case 73: return 1;
    case 74: return 1;
    case 75: return 2;
    case 76: return 2;
    case 77: return 4;
    case 79: return 4;
    case 80: return 4;
    default: return 0;
    }
}

// index into CGLibAccUtilTexture's s_p*Call tables (the name is not the original's)
inline unsigned int getAccessType(GrlSurfaceFormat format) {
    switch (static_cast<int>(format)) {
    case 1: return 0;
    case 2: return 0;
    case 3: return 0;
    case 4: return 0;
    case 5: return 1;
    case 6: return 4;
    case 7: return 4;
    case 8: return 3;
    case 9: return 2;
    case 10: return 5;
    case 11: return 7;
    case 12: return 6;
    case 13: return 0;
    case 14: return 0;
    case 15: return 0;
    case 16: return 0;
    case 17: return 1;
    case 18: return 4;
    case 19: return 4;
    case 20: return 3;
    case 21: return 2;
    case 22: return 5;
    case 23: return 7;
    case 24: return 6;
    case 37: return 0;
    case 38: return 0;
    case 39: return 0;
    case 40: return 0;
    case 41: return 1;
    case 42: return 4;
    case 43: return 4;
    case 44: return 3;
    case 45: return 2;
    case 46: return 5;
    case 47: return 7;
    case 48: return 6;
    case 53: return 1;
    case 54: return 1;
    case 56: return 0;
    default: return 8;
    }
}

// the NVN shader stage of each stage index a program's reflection data lists. Proposed name, not the original's:
// the symbols leave it unnamed (lbl_71009CF1B0)
const NVNshaderStage s_shaderStageTbl[6] = {
    static_cast<NVNshaderStage>(0), static_cast<NVNshaderStage>(1), static_cast<NVNshaderStage>(2),
    static_cast<NVNshaderStage>(3), static_cast<NVNshaderStage>(4), static_cast<NVNshaderStage>(5),
};

}  // namespace

CGLibAcc2DTexture::CGLibAcc2DTexture() {
    m_pUnused[0] = nullptr;
    m_pUnused[1] = nullptr;
    m_isLock = false;
    m_isWrite = false;
    m_unusedFlag = false;
}

CGLibAcc2DTexture::~CGLibAcc2DTexture() {}

bool CGLibAcc2DTexture::lock(CGLibTextureBuffer& buffer) {
    m_pBuffer = &buffer;
    m_isLock = true;
    setup2DTexutreInfo(buffer, 0);
    return true;
}

unsigned int CGLibAccUtilTexture::getCalcType(GrlSurfaceFormat format) const {
    return getAccessType(format);
}

unsigned int CGLibAccUtilTexture::getCalcChanel(GrlSurfaceFormat format) const {
    return getChannelNum(format);
}

// 1.0.0's out-of-line copy (0x710079C9AC) has no 3.0.1 caller left: its only users inline it.
void CGLibAccUtilTexture::setupFormatParam() {
    m_sectorWidth = 16 / m_texelSize;
    m_sectorHeight = 2;
    m_unusedParam = 2;
    m_gobWidth = 32 / m_texelSize;
    m_gobHeight = 8;
    m_blockHeight = 8;
}

void CGLibAccUtilTexture::setup2DTexutreInfo(CGLibTextureBuffer& buffer, unsigned int mipLevel) {
    unsigned int width = buffer.m_width;
    unsigned int height = buffer.m_height;
    if (mipLevel != 0) {
        width >>= mipLevel;
        height >>= mipLevel;
        if (width == 0) width = 1;
        if (height == 0) height = 1;
    }
    m_width = width;
    m_height = height;
    m_depth = 1;
    m_sliceSize = width * height;
    m_channelNum = getChannelNum(buffer.m_format);
    m_channelIdx = m_channelNum - 1 > 2 ? 2 : m_channelNum - 1;
    m_texelSize = getTexelSize(buffer.m_format);
    unsigned int type = getCalcType(buffer.m_format);
    m_pReadF32 = s_pReadF32Call[type];
    m_pReadInt = s_pReadIntCall[type];
    m_pWriteF32 = s_pWriteF32Call[type];
    m_pWriteInt = s_pWriteIntCall[type];
    m_pData = buffer.m_pData;
    m_dataSize = buffer.m_dataSize;
    setupFormatParam();
    m_isLinear = (buffer.m_flags & 0x20) != 0;
}

unsigned short CGLibTextureBuffer::getMipmap() const {
    return m_mipmap;
}

void CGLibAcc2DTexture::unlock() {
    if (m_isWrite) {
        nn::os::FlushDataCache(m_pBuffer->m_pData, m_pBuffer->m_dataSize);
    }
}

void CGLibAccUtilTexture::setInt(const int* value, unsigned int x, unsigned int y) {
    unsigned int pos;
    if (m_isLinear) {
        pos = y * m_width + x;
    } else {
        // block-linear: blocks of 2 x 16 GOBs, a GOB of 2 x 2 sectors
        unsigned int gobsPerRow = m_width / m_gobWidth;
        unsigned int gobX = x / m_gobWidth;
        unsigned int gobY = y / m_gobHeight;
        unsigned int block = (gobY & ~0xF) * gobsPerRow + ((gobX >> 1) << 5 | (gobY & 0xF) << 1 | (gobX & 1));
        unsigned int gobNum = m_gobWidth * m_gobHeight;
        unsigned int inY = y % m_gobHeight;
        unsigned int inX = x % m_gobWidth;
        unsigned int sector = inX / m_sectorWidth + (inY / m_sectorHeight) * m_sectorHeight;
        pos = x % m_sectorWidth + (y % m_sectorHeight) * m_sectorWidth + sector * (m_sectorWidth * m_sectorHeight) + block * gobNum;
    }
    unsigned int ofs = pos * m_texelSize;
    m_pTexel = m_pData + ofs;
    (this->*s_pWriteIntChannel[m_channelIdx])(value);
}

void CGLibAcc2DTexture::setInt(int value, unsigned int x, unsigned int y) {
    int texel[4] = {value, 0, 0, 0};
    CGLibAccUtilTexture::setInt(texel, x, y);
    m_isWrite = true;
}

// 2.0.0 has these three out of line; 3.0.1 inlined them into get1PixelTextureInfo and dropped them.
unsigned int CGLibAccUtilTexture::getOfsPixelPos(unsigned int x, unsigned int y) const {
    if (m_isLinear) {
        return y * m_width + x;
    }
    // block-linear: blocks of 2 x 16 GOBs, a GOB of 2 x 2 sectors
    unsigned int gobsPerRow = m_width / m_gobWidth;
    unsigned int gobX = x / m_gobWidth;
    unsigned int gobY = y / m_gobHeight;
    unsigned int block = (gobY & ~0xF) * gobsPerRow + ((gobX >> 1) << 5 | (gobY & 0xF) << 1 | (gobX & 1));
    unsigned int gobNum = m_gobWidth * m_gobHeight;
    unsigned int inY = y % m_gobHeight;
    unsigned int inX = x % m_gobWidth;
    unsigned int sector = inX / m_sectorWidth + (inY / m_sectorHeight) * m_sectorHeight;
    return x % m_sectorWidth + (y % m_sectorHeight) * m_sectorWidth + sector * (m_sectorWidth * m_sectorHeight) +
           block * gobNum;
}

void CGLibAccUtilTexture::getF32(float* out, unsigned int x, unsigned int y) {
    unsigned int ofs = getOfsPixelPos(x, y) * m_texelSize;
    m_pTexel = m_pData + ofs;
    (this->*s_pReadF32Channel[m_channelIdx])(out);
}

void CGLibAcc2DTexture::getFloat(float& value, unsigned int x, unsigned int y) {
    float texel[4];
    getF32(texel, x, y);
    value = texel[0];
}

void CGLibAccUtilTexture::texaccread_f32_r(float* out) {
    out[0] = (this->*m_pReadF32)(0);
}

void CGLibAccUtilTexture::texaccread_f32_rg(float* out) {
    out[0] = (this->*m_pReadF32)(0);
    out[1] = (this->*m_pReadF32)(1);
}

void CGLibAccUtilTexture::texaccread_f32_rgba(float* out) {
    out[0] = (this->*m_pReadF32)(0);
    out[1] = (this->*m_pReadF32)(1);
    out[2] = (this->*m_pReadF32)(2);
    out[3] = (this->*m_pReadF32)(3);
}

void CGLibAccUtilTexture::texaccwrite_int_r(const int* value) {
    (this->*m_pWriteInt)(value, 0);
}

void CGLibAccUtilTexture::texaccwrite_int_rg(const int* value) {
    (this->*m_pWriteInt)(value, 0);
    (this->*m_pWriteInt)(value, 1);
}

void CGLibAccUtilTexture::texaccwrite_int_rgba(const int* value) {
    (this->*m_pWriteInt)(value, 0);
    (this->*m_pWriteInt)(value, 1);
    (this->*m_pWriteInt)(value, 2);
    (this->*m_pWriteInt)(value, 3);
}

float CGLibAccUtilTexture::texaccread_f32_8(unsigned int channel) {
    return m_pTexel[channel] / 255.0f;
}

float CGLibAccUtilTexture::texaccread_f32_16_float(unsigned int channel) {
    return CGLibUtilPixel::convF16toF32(*(unsigned short*)(m_pTexel + channel * 2));
}

float CGLibAccUtilTexture::texaccread_f32_16_int(unsigned int channel) {
    return *(short*)(m_pTexel + channel * 2);
}

float CGLibAccUtilTexture::texaccread_f32_16_uint(unsigned int channel) {
    return *(unsigned short*)(m_pTexel + channel * 2);
}

float CGLibAccUtilTexture::texaccread_f32_16_unom(unsigned int channel) {
    return *(unsigned short*)(m_pTexel + channel * 2) / 65535.0f;
}

float CGLibAccUtilTexture::texaccread_f32_32_float(unsigned int channel) {
    return *(float*)(m_pTexel + channel * 4);
}

float CGLibAccUtilTexture::texaccread_f32_32_int(unsigned int channel) {
    return *(int*)(m_pTexel + channel * 4);
}

float CGLibAccUtilTexture::texaccread_f32_32_uint(unsigned int channel) {
    return *(unsigned int*)(m_pTexel + channel * 4);
}

float CGLibAccUtilTexture::texaccread_f32_err(unsigned int channel) {
    return 0.0f;
}

int CGLibAccUtilTexture::texaccread_int_8(unsigned int channel) {
    return m_pTexel[channel];
}

int CGLibAccUtilTexture::texaccread_int_16_float(unsigned int channel) {
    return CGLibUtilPixel::convF16toF32(*(unsigned short*)(m_pTexel + channel * 2)) * 255.0f;
}

int CGLibAccUtilTexture::texaccread_int_16_int(unsigned int channel) {
    return *(short*)(m_pTexel + channel * 2);
}

int CGLibAccUtilTexture::texaccread_int_16_uint(unsigned int channel) {
    return *(unsigned short*)(m_pTexel + channel * 2);
}

int CGLibAccUtilTexture::texaccread_int_16_unom(unsigned int channel) {
    return *(unsigned short*)(m_pTexel + channel * 2);
}

int CGLibAccUtilTexture::texaccread_int_32_float(unsigned int channel) {
    return *(float*)(m_pTexel + channel * 4) * 255.0f;
}

int CGLibAccUtilTexture::texaccread_int_32_int(unsigned int channel) {
    return *(int*)(m_pTexel + channel * 4);
}

int CGLibAccUtilTexture::texaccread_int_32_uint(unsigned int channel) {
    return *(unsigned int*)(m_pTexel + channel * 4);
}

int CGLibAccUtilTexture::texaccread_int_err(unsigned int channel) {
    return 0;
}

void CGLibAccUtilTexture::texaccwrite_f32_8(const float* value, unsigned int channel) {
    m_pTexel[channel] = value[channel] * 255.0f;
}

void CGLibAccUtilTexture::texaccwrite_f32_16_float(const float* value, unsigned int channel) {
    *(unsigned short*)(m_pTexel + channel * 2) = CGLibUtilPixel::convF32toF16(value[channel]);
}

void CGLibAccUtilTexture::texaccwrite_f32_16_int(const float* value, unsigned int channel) {
    *(short*)(m_pTexel + channel * 2) = value[channel];
}

void CGLibAccUtilTexture::texaccwrite_f32_16_uint(const float* value, unsigned int channel) {
    *(unsigned short*)(m_pTexel + channel * 2) = value[channel];
}

void CGLibAccUtilTexture::texaccwrite_f32_16_unom(const float* value, unsigned int channel) {
    *(unsigned short*)(m_pTexel + channel * 2) = value[channel] * 65535.0f;
}

void CGLibAccUtilTexture::texaccwrite_f32_32_float(const float* value, unsigned int channel) {
    *(float*)(m_pTexel + channel * 4) = value[channel];
}

void CGLibAccUtilTexture::texaccwrite_f32_32_int(const float* value, unsigned int channel) {
    *(int*)(m_pTexel + channel * 4) = value[channel];
}

void CGLibAccUtilTexture::texaccwrite_f32_32_uint(const float* value, unsigned int channel) {
    *(unsigned int*)(m_pTexel + channel * 4) = (int)value[channel];
}

void CGLibAccUtilTexture::texaccwrite_f32_err(const float* value, unsigned int channel) {}

void CGLibAccUtilTexture::texaccwrite_int_8(const int* value, unsigned int channel) {
    m_pTexel[channel] = value[channel];
}

void CGLibAccUtilTexture::texaccwrite_int_16_float(const int* value, unsigned int channel) {
    *(unsigned short*)(m_pTexel + channel * 2) = CGLibUtilPixel::convF32toF16(value[channel] * (1.0f / 255.0f));
}

void CGLibAccUtilTexture::texaccwrite_int_16_int(const int* value, unsigned int channel) {
    *(short*)(m_pTexel + channel * 2) = value[channel];
}

void CGLibAccUtilTexture::texaccwrite_int_16_uint(const int* value, unsigned int channel) {
    *(unsigned short*)(m_pTexel + channel * 2) = value[channel];
}

void CGLibAccUtilTexture::texaccwrite_int_16_unom(const int* value, unsigned int channel) {
    *(unsigned short*)(m_pTexel + channel * 2) = value[channel];
}

void CGLibAccUtilTexture::texaccwrite_int_32_float(const int* value, unsigned int channel) {
    *(float*)(m_pTexel + channel * 4) = value[channel] * (1.0f / 255.0f);
}

void CGLibAccUtilTexture::texaccwrite_int_32_int(const int* value, unsigned int channel) {
    *(int*)(m_pTexel + channel * 4) = value[channel];
}

void CGLibAccUtilTexture::texaccwrite_int_32_uint(const int* value, unsigned int channel) {
    *(unsigned int*)(m_pTexel + channel * 4) = value[channel];
}

void CGLibAccUtilTexture::texaccwrite_int_err(const int* value, unsigned int channel) {}

CGLibAccUtilTexture::ReadF32Func CGLibAccUtilTexture::s_pReadF32Call[9] = {
    &CGLibAccUtilTexture::texaccread_f32_8,         &CGLibAccUtilTexture::texaccread_f32_16_float,
    &CGLibAccUtilTexture::texaccread_f32_16_int,    &CGLibAccUtilTexture::texaccread_f32_16_uint,
    &CGLibAccUtilTexture::texaccread_f32_16_unom,   &CGLibAccUtilTexture::texaccread_f32_32_float,
    &CGLibAccUtilTexture::texaccread_f32_32_int,    &CGLibAccUtilTexture::texaccread_f32_32_uint,
    &CGLibAccUtilTexture::texaccread_f32_err,
};
CGLibAccUtilTexture::ReadIntFunc CGLibAccUtilTexture::s_pReadIntCall[9] = {
    &CGLibAccUtilTexture::texaccread_int_8,         &CGLibAccUtilTexture::texaccread_int_16_float,
    &CGLibAccUtilTexture::texaccread_int_16_int,    &CGLibAccUtilTexture::texaccread_int_16_uint,
    &CGLibAccUtilTexture::texaccread_int_16_unom,   &CGLibAccUtilTexture::texaccread_int_32_float,
    &CGLibAccUtilTexture::texaccread_int_32_int,    &CGLibAccUtilTexture::texaccread_int_32_uint,
    &CGLibAccUtilTexture::texaccread_int_err,
};
CGLibAccUtilTexture::WriteF32Func CGLibAccUtilTexture::s_pWriteF32Call[9] = {
    &CGLibAccUtilTexture::texaccwrite_f32_8,        &CGLibAccUtilTexture::texaccwrite_f32_16_float,
    &CGLibAccUtilTexture::texaccwrite_f32_16_int,   &CGLibAccUtilTexture::texaccwrite_f32_16_uint,
    &CGLibAccUtilTexture::texaccwrite_f32_16_unom,  &CGLibAccUtilTexture::texaccwrite_f32_32_float,
    &CGLibAccUtilTexture::texaccwrite_f32_32_int,   &CGLibAccUtilTexture::texaccwrite_f32_32_uint,
    &CGLibAccUtilTexture::texaccwrite_f32_err,
};
CGLibAccUtilTexture::WriteIntFunc CGLibAccUtilTexture::s_pWriteIntCall[9] = {
    &CGLibAccUtilTexture::texaccwrite_int_8,        &CGLibAccUtilTexture::texaccwrite_int_16_float,
    &CGLibAccUtilTexture::texaccwrite_int_16_int,   &CGLibAccUtilTexture::texaccwrite_int_16_uint,
    &CGLibAccUtilTexture::texaccwrite_int_16_unom,  &CGLibAccUtilTexture::texaccwrite_int_32_float,
    &CGLibAccUtilTexture::texaccwrite_int_32_int,   &CGLibAccUtilTexture::texaccwrite_int_32_uint,
    &CGLibAccUtilTexture::texaccwrite_int_err,
};
CGLibAccUtilTexture::ReadF32ChannelFunc CGLibAccUtilTexture::s_pReadF32Channel[3] = {
    &CGLibAccUtilTexture::texaccread_f32_r,
    &CGLibAccUtilTexture::texaccread_f32_rg,
    &CGLibAccUtilTexture::texaccread_f32_rgba,
};
CGLibAccUtilTexture::WriteIntChannelFunc CGLibAccUtilTexture::s_pWriteIntChannel[3] = {
    &CGLibAccUtilTexture::texaccwrite_int_r,
    &CGLibAccUtilTexture::texaccwrite_int_rg,
    &CGLibAccUtilTexture::texaccwrite_int_rgba,
};

void ShdInstancePosMatrix3x4Set(float* pDst, const mm::Mat44& mat, float w) {
    ShdMat44TransposeMat34(pDst, mat);
    pDst[12] = w;
}

void ShdF32TransposeMat34(float* pDst, const float* pSrc) {
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 4; j++) {
            pDst[i * 4 + j] = pSrc[j * 4 + i];
        }
    }
}

void ShdMat44SetMat44(float* pDst, const mm::Mat44& mat) {
    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 4; j++) {
            pDst[i * 4 + j] = mat.m[i][j];
        }
    }
}

void ShdMat44TransposeMat34(float* pDst, const mm::Mat44& mat) {
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 4; j++) {
            pDst[i * 4 + j] = mat.m[j][i];
        }
    }
}

void ShdMat44TransposeMat44(float* pDst, const mm::Mat44& mat) {
    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 4; j++) {
            pDst[i * 4 + j] = mat.m[j][i];
        }
    }
}

void ShdMat44SetMat44Array(float* pDst, const mm::Mat44* pMat, int num) {
    for (int i = 0; i < num; i++) {
        ShdMat44SetMat44(pDst + i * 16, pMat[i]);
    }
}

void ShdMat44TransposeMat44Array(float* pDst, const mm::Mat44* pMat, int num) {
    for (int i = 0; i < num; i++) {
        ShdMat44TransposeMat44(pDst + i * 16, pMat[i]);
    }
}

void ShdF32SetF32Array(float* pDst, const float* pSrc, int num) {
    for (int i = 0; i < num; i++) {
        pDst[i] = pSrc[i];
    }
}

void ShdF32SetVec4(float* pDst, const float* pSrc) {
    pDst[0] = pSrc[0];
    pDst[1] = pSrc[1];
    pDst[2] = pSrc[2];
    pDst[3] = pSrc[3];
}

void ShdVec3SetVec3(float* pDst, const mm::Vec3& v) {
    pDst[0] = v.x;
    pDst[1] = v.y;
    pDst[2] = v.z;
}

void ShdVec4SetVec4(float* pDst, const mm::Vec4& v) {
    pDst[0] = v.x;
    pDst[1] = v.y;
    pDst[2] = v.z;
    pDst[3] = v.w;
}

void ShdS32SetIVec4(int* pDst, const int* pSrc) {
    pDst[0] = pSrc[0];
    pDst[1] = pSrc[1];
    pDst[2] = pSrc[2];
    pDst[3] = pSrc[3];
}

void ShdU32SetUVec4(unsigned int* pDst, const unsigned int* pSrc) {
    pDst[0] = pSrc[0];
    pDst[1] = pSrc[1];
    pDst[2] = pSrc[2];
    pDst[3] = pSrc[3];
}

void CGLibUniBaseUtility::setF32SetMat44(unsigned int ofs, const float* pSrc) {
    if (ofs != 0xFFFFFFFF) {
        ShdF32SetF32Array(reinterpret_cast<float*>(getBuff() + ofs), pSrc, 16);
    }
}

void CGLibUniBaseUtility::setMat44SetMat44(unsigned int ofs, const mm::Mat44& mat) {
    if (ofs != 0xFFFFFFFF) {
        ShdMat44SetMat44(reinterpret_cast<float*>(getBuff() + ofs), mat);
    }
}

void CGLibUniBaseUtility::setMat44SetMat34(unsigned int ofs, const mm::Mat44& mat) {
    if (ofs != 0xFFFFFFFF) {
        ShdF32SetF32Array(reinterpret_cast<float*>(getBuff() + ofs), &mat.m[0][0], 12);
    }
}

void CGLibUniBaseUtility::setF32SetF32Array(unsigned int ofs, const float* pSrc, int num) {
    if (ofs != 0xFFFFFFFF) {
        ShdF32SetF32Array(reinterpret_cast<float*>(getBuff() + ofs), pSrc, num);
    }
}

void CGLibUniBaseUtility::setF32SetVec4(unsigned int ofs, const float* pSrc) {
    if (ofs != 0xFFFFFFFF) {
        ShdF32SetVec4(reinterpret_cast<float*>(getBuff() + ofs), pSrc);
    }
}

void CGLibUniBaseUtility::setVec4SetVec4(unsigned int ofs, const mm::Vec4& v) {
    if (ofs != 0xFFFFFFFF) {
        ShdVec4SetVec4(reinterpret_cast<float*>(getBuff() + ofs), v);
    }
}

void CGLibUniBaseUtility::setS32SetIVec4(unsigned int ofs, int* pSrc) {
    if (ofs != 0xFFFFFFFF) {
        ShdS32SetIVec4(reinterpret_cast<int*>(getBuff() + ofs), pSrc);
    }
}

void CGLibUniBaseUtility::setU32SetUVec4(unsigned int ofs, unsigned int* pSrc) {
    if (ofs != 0xFFFFFFFF) {
        ShdU32SetUVec4(reinterpret_cast<unsigned int*>(getBuff() + ofs), pSrc);
    }
}

void CGLibUniBaseUtility::setUseUniformBlock(const char* name) {
    setUseUniformBlock(m_pDecShader->getCurrentShader().getUniformBlockOfs(name));
}

void CGLibUniBaseUtility::setUseUniformBlock(unsigned int location) {
    m_location = location;
    m_size = m_pDecShader->getCurrentShader().getUniformBlockSize(location);
    m_isSet = false;
    setMoveMem();
}

CGLibUniformEtcUtility::CGLibUniformEtcUtility(const CGLibDecShader* pDecShader)
    : CGLibUniBaseUtility(pDecShader) {}

unsigned char* CGLibUniformEtcUtility::getBuff() {
    return static_cast<unsigned char*>(m_block.getBuff());
}

void* CGLibEtcUniformBlock::getBuff() {
    return m_pBuff;
}

void CGLibUniformEtcUtility::updateData() {}

void CGLibUniformEtcUtility::setUniformBlock() {
    m_block.setUniformBlock(m_location);
}

void CGLibEtcUniformBlock::setUniformBlock(unsigned int location) {
    ::grlib::context::CGLibSystemContext* pSys = ::grlib::context::CGLibSystemContext::sys();
    pSys->m_pipeline.m_pShader->setUniformBlock(location, pSys->m_pipeline.m_pCmdBuf, m_gpuAddress, m_size);
}

// 3.0.1's linker dropped this (no caller left); 1.0.0 has it (0x71007A4AE4)
void CGLibEtcUniformBlock::setStorageBuffer(unsigned int location) {
    ::grlib::context::CGLibSystemContext* pSys = ::grlib::context::CGLibSystemContext::sys();
    pSys->m_pipeline.m_pShader->setStorageBuffer(location, pSys->m_pipeline.m_pCmdBuf, m_gpuAddress, m_size);
}

void CGLibUniformEtcUtility::setStorageBuffer() {
    m_block.setStorageBuffer(m_location);
}

// Switch 2 reads the reflection data from the binary's start (m_pData) only; its field at 0x8 holds the control
// sections (m_pControl)
// (CGLibDecShader::setupDataShader 0x71008E53E0 stores the binary at +0x0 and nothing at +0x8)
void CGLibShader_plf::setUniformBlock(unsigned int location, NVNcommandBuffer* pCmdBuf, unsigned long gpuAddress, unsigned int size) {
    const CGLibShaderResourceTbl& tbl = dataInfo()->m_uniformBlocks;
    if (location < tbl.m_locationNum) {
        unsigned int idx = (m_pData + tbl.m_locationTblOfs)[location];
        if (idx != 0xFF) {
            const CGLibShaderBufferInfo& info = reinterpret_cast<const CGLibShaderBufferInfo*>(m_pData + tbl.m_entryOfs)[idx];
            unsigned int num = info.m_stageNum;
            const unsigned char* pStage = m_pData + info.m_stageOfs;
            for (unsigned int i = 0; i < num; i++, pStage += 2) {
                nvnCommandBufferBindUniformBuffer(pCmdBuf, s_shaderStageTbl[pStage[0]], pStage[1], gpuAddress, static_cast<int>(size));
            }
        }
    }
}

void CGLibShader_plf::setStorageBuffer(unsigned int location, NVNcommandBuffer* pCmdBuf, unsigned long gpuAddress, unsigned int size) {
    const CGLibShaderResourceTbl& tbl = dataInfo()->m_storageBuffers;
    if (location < tbl.m_locationNum) {
        unsigned int idx = (m_pData + tbl.m_locationTblOfs)[location];
        if (idx != 0xFF) {
            const CGLibShaderBufferInfo& info = reinterpret_cast<const CGLibShaderBufferInfo*>(m_pData + tbl.m_entryOfs)[idx];
            unsigned int num = info.m_stageNum;
            const unsigned char* pStage = m_pData + info.m_stageOfs;
            for (unsigned int i = 0; i < num; i++, pStage += 2) {
                nvnCommandBufferBindStorageBuffer(pCmdBuf, s_shaderStageTbl[pStage[0]], pStage[1], gpuAddress, static_cast<int>(size));
            }
        }
    }
}

void CGLibShader_plf::setTextureHandle(unsigned int location, NVNcommandBuffer* pCmdBuf, unsigned long handle) {
    const CGLibShaderResourceTbl& tbl = dataInfo()->m_textures;
    if (location < tbl.m_locationNum) {
        unsigned int idx = (m_pData + tbl.m_locationTblOfs)[location];
        if (idx != 0xFF) {
            const CGLibShaderTextureInfo& info = reinterpret_cast<const CGLibShaderTextureInfo*>(m_pData + tbl.m_entryOfs)[idx];
            unsigned int num = info.m_stageNum;
            const unsigned char* pStage = m_pData + info.m_stageOfs;
            for (unsigned int i = 0; i < num; i++, pStage += 2) {
                nvnCommandBufferBindTexture(pCmdBuf, s_shaderStageTbl[pStage[0]], pStage[1], handle);
            }
        }
    }
}

void CGLibShader_plf::setImageHandle(unsigned int location, NVNcommandBuffer* pCmdBuf, unsigned long handle) {
    const CGLibShaderResourceTbl& tbl = dataInfo()->m_images;
    if (location < tbl.m_locationNum) {
        unsigned int idx = (m_pData + tbl.m_locationTblOfs)[location];
        if (idx != 0xFF) {
            const CGLibShaderTextureInfo& info = reinterpret_cast<const CGLibShaderTextureInfo*>(m_pData + tbl.m_entryOfs)[idx];
            unsigned int num = info.m_stageNum;
            const unsigned char* pStage = m_pData + info.m_stageOfs;
            for (unsigned int i = 0; i < num; i++, pStage += 2) {
                nvnCommandBufferBindImage(pCmdBuf, s_shaderStageTbl[pStage[0]], pStage[1], handle);
            }
        }
    }
}

NVNprogram* CGLibShader::fn_71008E7640() {
    unsigned int flags = m_flags;
    if (flags & 0x2000) {
        const CGLibShaderInfo* pInfo = dataInfo();
        unsigned int num = pInfo->m_stageNum;
        NVNshaderData stageData[6];
        if (num != 0) {
            NVNbufferAddress codeAddress = m_codeAddress;
            const unsigned char* control = m_pControl;
            const CGLibShaderStageInfo* pStage = reinterpret_cast<const CGLibShaderStageInfo*>(m_pData + pInfo->m_stageOfs);
            for (unsigned int i = 0; i < num; i++, pStage++) {
                stageData[i].control = control + pStage->m_controlOfs;
                stageData[i].data = codeAddress + pStage->m_codeOfs;
            }
        }
        if (flags & 1) {
            if (nvnProgramSetShaders(&m_program, num, stageData)) {
                m_flags &= ~0x2000;
            } else {
                nvnProgramFinalize(&m_program);
            }
        }
    }
    return &m_program;
}

CGLibShader::CGLibShader() {
    m_flags = 0;
    m_pData = nullptr;
    m_codeAddress = 0;
}

CGLibShader::~CGLibShader() {
    releaseProgram();
}

unsigned int CGLibShader::getTextureLocation(const char* name) const {
    int num = dataInfo()->m_textures.m_num;
    const CGLibShaderTextureInfo* pInfo =
        reinterpret_cast<const CGLibShaderTextureInfo*>(m_pData + dataInfo()->m_textures.m_entryOfs);
    for (unsigned int i = 0; i < num; i++, pInfo++) {
        if (strcmp(reinterpret_cast<const char*>(m_pData + pInfo->m_nameOfs), name) == 0) {
            return pInfo->m_location;
        }
    }
    return -1;
}

unsigned int CGLibShader::getUniformBlockOfs(const char* name) const {
    int num = dataInfo()->m_uniformBlocks.m_num;
    const CGLibShaderBufferInfo* pInfo =
        reinterpret_cast<const CGLibShaderBufferInfo*>(m_pData + dataInfo()->m_uniformBlocks.m_entryOfs);
    for (unsigned int i = 0; i < num; i++, pInfo++) {
        if (strcmp(reinterpret_cast<const char*>(m_pData + pInfo->m_nameOfs), name) == 0) {
            return pInfo->m_location;
        }
    }
    return -1;
}

unsigned int CGLibShader::getUniformBlockValOfs(unsigned int location, const char* name) const {
    const CGLibShaderResourceTbl& tbl = dataInfo()->m_uniformBlocks;
    if (location <= tbl.m_locationNum) {
        unsigned int idx = (m_pData + tbl.m_locationTblOfs)[location];
        if (idx != 0xFF) {
            const CGLibShaderBufferInfo& info = reinterpret_cast<const CGLibShaderBufferInfo*>(m_pData + tbl.m_entryOfs)[idx];
            unsigned int num = info.m_valNum;
            const CGLibShaderValInfo* pVal =
                reinterpret_cast<const CGLibShaderValInfo*>(m_pData + dataInfo()->m_valTblOfs) + info.m_valIdx;
            for (unsigned int i = 0; i < num; i++, pVal++) {
                if (strcmp(reinterpret_cast<const char*>(m_pData + pVal->m_nameOfs), name) == 0) {
                    return pVal->m_ofs;
                }
            }
        }
        return -1;
    }
    return 0;
}

CGLibDblUniformBlock::CGLibDblUniformBlock() {}

CGLibDblUniformBlock::~CGLibDblUniformBlock() {
    release();
}

void CGLibDblUniformBlock::release() {
    CGLibMemHandle::free(m_mem);
    m_pBuff[0] = nullptr;
    m_pBuff[1] = nullptr;
}

void CGLibDblUniformBlock::setup(int size) {
    release();
    unsigned int alignSize = size + (0x100 - size % 0x100) % 0x100;
    CGLibMemHandle::allocUniform(m_mem, alignSize * 2);
    m_pBuff[0] = static_cast<unsigned char*>(m_mem.m_pMem);
    m_pBuff[1] = m_pBuff[0] + alignSize;
    m_size = size;
    ::grlib::context::CGLibSystemContext::sys()->getUniformoGpuAddress(m_gpuAddress[0], m_mem);
    m_gpuAddress[1] = m_gpuAddress[0] + alignSize;
}

unsigned int CGLibDblUniformBlock::setupArray(int size, CGLibMemType& mem, unsigned int ofs) {
    unsigned int alignSize = size + (0x100 - size % 0x100) % 0x100;
    CGLibMemHandle::setMemBuff(m_mem, static_cast<unsigned char*>(mem.m_pMem) + ofs);
    m_pBuff[0] = static_cast<unsigned char*>(m_mem.m_pMem);
    m_pBuff[1] = m_pBuff[0] + alignSize;
    m_size = size;
    ::grlib::context::CGLibSystemContext::sys()->getUniformoGpuAddress(m_gpuAddress[0], mem);
    m_gpuAddress[0] += ofs;
    m_gpuAddress[1] = m_gpuAddress[0] + alignSize;
    return alignSize * 2;
}

void CGLibDblUniformBlock::updateData() {
    updateData(0, m_size);
}

// Switch 2 flushes nothing here (Switch 1 flushed the current buffer's range)
void CGLibDblUniformBlock::updateData(unsigned int ofs, unsigned int size) {}

unsigned char* CGLibDblUniformBlock::getBuff() {
    return m_pBuff[CGLibManager::s_nDblNowIdx];
}

void CGLibDblUniformBlock::setUniformBlock(unsigned int location) {
    ::grlib::context::CGLibSystemContext* pSys = ::grlib::context::CGLibSystemContext::sys();
    pSys->m_pipeline.m_pShader->setUniformBlock(location, pSys->m_pipeline.m_pCmdBuf, getGPUAdress(), m_size);
}

void CGLibDblUniformBlock::setStorageBuffer(unsigned int location) {
    ::grlib::context::CGLibSystemContext* pSys = ::grlib::context::CGLibSystemContext::sys();
    pSys->m_pipeline.m_pShader->setStorageBuffer(location, pSys->m_pipeline.m_pCmdBuf, getGPUAdress(), m_size);
}

void CGLibDblUniformBlock::setUniformBlock(unsigned int location, unsigned int ofs, unsigned int size) {
    ::grlib::context::CGLibSystemContext* pSys = ::grlib::context::CGLibSystemContext::sys();
    pSys->m_pipeline.m_pShader->setUniformBlock(location, pSys->m_pipeline.m_pCmdBuf, getGPUAdress() + ofs, size);
}

void CGLibDblUniformBlock::setStorageBuffer(unsigned int location, unsigned int ofs, unsigned int size) {
    ::grlib::context::CGLibSystemContext* pSys = ::grlib::context::CGLibSystemContext::sys();
    pSys->m_pipeline.m_pShader->setStorageBuffer(location, pSys->m_pipeline.m_pCmdBuf, getGPUAdress() + ofs, size);
}

unsigned long CGLibDblUniformBlock_plf::getGPUAdress() const {
    return m_gpuAddress[CGLibManager::s_nDblNowIdx];
}

CGLibOneUniformBlock::CGLibOneUniformBlock() : m_pBuff(nullptr), m_gpuAddress(0) {}

CGLibOneUniformBlock::~CGLibOneUniformBlock() {
    release();
}

void CGLibOneUniformBlock::release() {
    CGLibMemHandle::free(m_mem);
    m_pBuff = nullptr;
}

void CGLibOneUniformBlock::setup(int size) {
    release();
    CGLibMemHandle::allocUniform(m_mem, size + (0x100 - size % 0x100) % 0x100);
    m_pBuff = static_cast<unsigned char*>(m_mem.m_pMem);
    m_size = size;
    ::grlib::context::CGLibSystemContext::sys()->getUniformoGpuAddress(m_gpuAddress, m_mem);
}

void CGLibOneUniformBlock::setup(CGLibVtlMemPool* pool, unsigned int size, unsigned int ofs) {
    release();
    CGLibMemHandle::setMemBuff(m_mem, pool->m_pMem + ofs);
    m_pBuff = static_cast<unsigned char*>(m_mem.m_pMem);
    m_size = size;
    m_gpuAddress = pool->m_gpuAddress + ofs;
}

unsigned int CGLibOneUniformBlock::setupArray(int size, CGLibMemType& mem, unsigned int ofs) {
    CGLibMemHandle::setMemBuff(m_mem, static_cast<unsigned char*>(mem.m_pMem) + ofs);
    m_pBuff = static_cast<unsigned char*>(m_mem.m_pMem);
    m_size = size;
    ::grlib::context::CGLibSystemContext::sys()->getUniformoGpuAddress(m_gpuAddress, mem);
    m_gpuAddress += ofs;
    return size + (0x100 - size % 0x100) % 0x100;
}

void CGLibOneUniformBlock::setupArray(CGLibVtlMemPool* pool, unsigned int size, unsigned int ofs) {
    CGLibMemHandle::setMemBuff(m_mem, pool->m_pMem + ofs);
    m_pBuff = static_cast<unsigned char*>(m_mem.m_pMem);
    m_size = size;
    m_gpuAddress = pool->m_gpuAddress + ofs;
}

void CGLibOneUniformBlock::updateData() {
    updateData(0, m_size);
}

// 3.0.1's linker dropped this (no caller); 1.0.0 has it (0x71007A5FA0). Switch 2 flushes nothing here
void CGLibOneUniformBlock::updateData(unsigned int ofs, unsigned int size) {}

void CGLibOneUniformBlock::setUniformBlock(unsigned int location) {
    ::grlib::context::CGLibSystemContext* pSys = ::grlib::context::CGLibSystemContext::sys();
    pSys->m_pipeline.m_pShader->setUniformBlock(location, pSys->m_pipeline.m_pCmdBuf, m_gpuAddress, m_size);
}

void CGLibOneUniformBlock::setStorageBuffer(unsigned int location) {
    ::grlib::context::CGLibSystemContext* pSys = ::grlib::context::CGLibSystemContext::sys();
    pSys->m_pipeline.m_pShader->setStorageBuffer(location, pSys->m_pipeline.m_pCmdBuf, m_gpuAddress, m_size);
}

void CGLibOneUniformBlock::setStorageBuffer(unsigned int location, unsigned int ofs, unsigned int size) {
    ::grlib::context::CGLibSystemContext* pSys = ::grlib::context::CGLibSystemContext::sys();
    pSys->m_pipeline.m_pShader->setStorageBuffer(location, pSys->m_pipeline.m_pCmdBuf, m_gpuAddress + ofs, size);
}

unsigned char* CGLibOneUniformBlock::getMapping() {
    return m_pBuff;
}

CGLibTriUniformBlock::CGLibTriUniformBlock() : m_pBuff(), m_gpuAddress() {}

CGLibTriUniformBlock::~CGLibTriUniformBlock() {
    release();
}

void CGLibTriUniformBlock::release() {
    for (int i = 0; i < 3; i++) {
        m_gpuAddress[i] = 0;
    }
    CGLibMemHandle::free(m_mem);
    for (int i = 0; i < 3; i++) {
        m_pBuff[i] = nullptr;
    }
}

void CGLibTriUniformBlock::setup(int size) {
    release();
    unsigned int alignSize = size + (0x100 - size % 0x100) % 0x100;
    m_size = size;
    CGLibMemHandle::allocUniform(m_mem, alignSize * 3);
    unsigned char* pMem = static_cast<unsigned char*>(m_mem.m_pMem);
    m_pBuff[0] = pMem;
    m_pBuff[1] = pMem + alignSize;
    m_pBuff[2] = pMem + alignSize * 2;
    ::grlib::context::CGLibSystemContext::sys()->getUniformoGpuAddress(m_gpuAddress[0], m_mem);
    m_gpuAddress[1] = m_gpuAddress[0] + alignSize;
    m_gpuAddress[2] = m_gpuAddress[0] + alignSize * 2;
}

unsigned int CGLibTriUniformBlock::setupArray(int size, CGLibMemType& mem, unsigned int ofs) {
    unsigned int alignSize = size + (0x100 - size % 0x100) % 0x100;
    m_size = size;
    CGLibMemHandle::setMemBuff(m_mem, static_cast<unsigned char*>(mem.m_pMem) + ofs);
    unsigned char* pMem = static_cast<unsigned char*>(m_mem.m_pMem);
    m_pBuff[0] = pMem;
    m_pBuff[1] = pMem + alignSize;
    m_pBuff[2] = pMem + alignSize * 2;
    ::grlib::context::CGLibSystemContext::sys()->getUniformoGpuAddress(m_gpuAddress[0], mem);
    m_gpuAddress[0] += ofs;
    m_gpuAddress[1] = m_gpuAddress[0] + alignSize;
    m_gpuAddress[2] = m_gpuAddress[0] + alignSize * 2;
    return alignSize * 3;
}

void CGLibTriUniformBlock::updateData() {
    updateData(0, m_size);
}

// 3.0.1's linker dropped this (no caller); 1.0.0 has it (0x71007A673C). Switch 2 flushes nothing here
void CGLibTriUniformBlock::updateData(unsigned int ofs, unsigned int size) {}

// Switch 2 flushes nothing here (Switch 1 flushed the previous frame's buffer)
void CGLibTriUniformBlock::updateOldData() {}

unsigned char* CGLibTriUniformBlock::getBuff() {
    return m_pBuff[CGLibManager::s_nTriNowIdx];
}

unsigned char* CGLibTriUniformBlock::getOldBuff() {
    int idx = CGLibManager::s_nTriNowIdx;
    return m_pBuff[idx < 1 ? 2 : idx - 1];
}

void CGLibTriUniformBlock::setUniformBlock(unsigned int location) {
    ::grlib::context::CGLibSystemContext* pSys = ::grlib::context::CGLibSystemContext::sys();
    pSys->m_pipeline.m_pShader->setUniformBlock(location, pSys->m_pipeline.m_pCmdBuf, m_gpuAddress[CGLibManager::s_nTriNowIdx], m_size);
}

void CGLibTriUniformBlock::setOldUniformBlock(unsigned int location) {
    int idx = CGLibManager::s_nTriNowIdx;
    int oldIdx = idx < 1 ? 2 : idx - 1;
    ::grlib::context::CGLibSystemContext* pSys = ::grlib::context::CGLibSystemContext::sys();
    pSys->m_pipeline.m_pShader->setUniformBlock(location, pSys->m_pipeline.m_pCmdBuf, m_gpuAddress[oldIdx], m_size);
}

CGLibEtcUniformBlock::CGLibEtcUniformBlock() : m_size(0) {
    ::grlib::context::CGLibSystemContext::sys()->getGlbUniformParam(m_pBuff, m_gpuAddress, m_glbUsed);
}

CGLibEtcUniformBlock::~CGLibEtcUniformBlock() {}

void CGLibEtcUniformBlock::updateData(unsigned int size) {
    m_size = size;
    if (size != 0) {
        ::grlib::context::CGLibSystemContext::sys()->nextGlbUniformOfs(size);
    }
}

void CGLibEtcUniformBlock::Rebuilding() {
    ::grlib::context::CGLibSystemContext::sys()->getGlbUniformParam(m_pBuff, m_gpuAddress, m_glbUsed);
}

void CGLibEtcUniformBlock::setMoveMem(unsigned int size) {
    if (size != 0) {
        m_size = size;
        ::grlib::context::CGLibSystemContext::sys()->nextGlbUniformOfs(size);
    }
}

}  // namespace grlib

namespace grlib {

// ---- CGLibSampler ----

namespace {

// the border colour of each GrlTexBorderType. Proposed name, not the original's: the symbols leave it unnamed
// (lbl_71009CEE0C). Not const: the original's table is folded into .rodata from its constructors, which a const
// table's dynamic initialisation stops on Switch 2 (it would sit in .bss)
mm::Col4 s_borderColorTbl[3] = {
    mm::Col4(0.0f, 0.0f, 0.0f, 0.0f),
    mm::Col4(0.0f, 0.0f, 0.0f, 1.0f),
    mm::Col4(1.0f, 1.0f, 1.0f, 1.0f),
};

// the NVN values of the CGLibWkrSamplerParams fields (CGLibSamplerParam::setupResource). Proposed names, not the
// original's: the symbols leave s_minFilterTbl (lbl_71009CEE3C) and s_anisoTbl (lbl_71009CEE54) unnamed; the other
// three are kept once for several units (merged constants)
const NVNwrapMode s_wrapModeTbl[8] = {
    static_cast<NVNwrapMode>(1), static_cast<NVNwrapMode>(6), static_cast<NVNwrapMode>(7), static_cast<NVNwrapMode>(3),
    static_cast<NVNwrapMode>(0), static_cast<NVNwrapMode>(2), static_cast<NVNwrapMode>(5), static_cast<NVNwrapMode>(4)};
const NVNminFilter s_minFilterTbl[6] = {
    static_cast<NVNminFilter>(0), static_cast<NVNminFilter>(1), static_cast<NVNminFilter>(2),
    static_cast<NVNminFilter>(3), static_cast<NVNminFilter>(4), static_cast<NVNminFilter>(5)};
const NVNmagFilter s_magFilterTbl[2] = {static_cast<NVNmagFilter>(0), static_cast<NVNmagFilter>(1)};
const float s_anisoTbl[16] = {1.0f, 2.0f, 3.0f, 4.0f, 5.0f, 6.0f, 7.0f, 8.0f,
                              9.0f, 10.0f, 11.0f, 12.0f, 13.0f, 14.0f, 15.0f, 16.0f};
const NVNcompareFunc s_compareFuncTbl[8] = {
    static_cast<NVNcompareFunc>(1), static_cast<NVNcompareFunc>(2), static_cast<NVNcompareFunc>(3),
    static_cast<NVNcompareFunc>(4), static_cast<NVNcompareFunc>(5), static_cast<NVNcompareFunc>(6),
    static_cast<NVNcompareFunc>(7), static_cast<NVNcompareFunc>(8)};

}  // namespace

CGLibSampler::CGLibSampler() : m_params(), m_pSamObj(nullptr) {}

CGLibSampler::~CGLibSampler() {
    release();
}

void CGLibSampler::release() {
    if (m_pSamObj != nullptr) {
        context::CGLibSystemContext::sys()->m_samplerTbl.freeSampler(m_pSamObj);
    }
}

void CGLibSampler::initSampler(GrlTexClamp clamp, GrlTexMagFilterType filter) {
    m_params = CGLibWkrSamplerParams();
    setClamp(clamp, clamp, clamp);
    if (filter == 0) {
        setFilter(filter, static_cast<GrlTexMinFilterType>(0), static_cast<GrlTexTexAnisoRatio>(0));
    } else {
        setFilter(filter, static_cast<GrlTexMinFilterType>(1), static_cast<GrlTexTexAnisoRatio>(0));
    }
}

void CGLibSampler::setClamp(GrlTexClamp s, GrlTexClamp t, GrlTexClamp r) {
    m_params.m_clampS = s;
    m_params.m_clampT = t;
    m_params.m_clampR = r;
    if (s > 5 || t > 5 || r > 5) {
        m_params.m_border = 1;
    } else {
        m_params.m_border = 0;
    }
}

void CGLibSampler::setFilter(GrlTexMagFilterType mag, GrlTexMinFilterType min, GrlTexTexAnisoRatio aniso) {
    m_params.m_magFilter = mag;
    m_params.m_minFilter = min;
    m_params.m_aniso = aniso;
}

void CGLibSampler::setLOD(float lod) {
    m_params.m_lod = lod;
}

void CGLibSampler::setDepthCompare(GrlTexCompare compare) {
    m_params.m_compare = compare;
}

void CGLibSampler::setBorderType(GrlTexBorderType type) {
    setBorderColor(s_borderColorTbl[type]);
}

void CGLibSampler::setBorderColor(const mm::Col4& color) {
    m_params.m_borderColor.r = color.r;
    m_params.m_borderColor.g = color.g;
    m_params.m_borderColor.b = color.b;
    m_params.m_borderColor.a = color.a;
}

void CGLibSampler::updateData() {
    release();
    m_pSamObj = context::CGLibSystemContext::sys()->m_samplerTbl.allocSampler(m_params);
}

// ---- CGLibOcclusionQuery ----

CGLibOcclusionQuery::CGLibOcclusionQuery() : m_pReport(nullptr), m_id(0), m_validMask(0), m_writeIdx(0), m_readIdx(1) {}

void CGLibOcclusionQuery::release() {
    if (m_pReport != nullptr) {
        context::CGLibSystemContext::sys()->m_occlusion.freeID(m_id);
        m_pReport = nullptr;
        m_id = 0;
    }
}

void CGLibOcclusionQuery::beginQuery() {
    nvnCommandBufferResetCounter(context::CGLibSystemContext::sys()->m_pipeline.m_pCmdBuf, static_cast<NVNcounterType>(1));
}

// takes the report slots on first use, then writes the samples passed into the current one and flips to the other
void CGLibOcclusionQuery::endQuery() {
    context::CGLibSystemContext* pSys = context::CGLibSystemContext::sys();
    if (m_pReport == nullptr) {
        m_id = pSys->m_occlusion.allocID();
        m_pReport = pSys->m_occlusion.getBuffer(m_id);
        m_ofs = m_pReport - static_cast<unsigned char*>(pSys->m_reportPool.m_pBuffer);
        m_validMask = 0;
        m_writeIdx = 0;
        m_readIdx = 0;
    }
    unsigned int ofs = m_ofs + context::CGLibSystemContext::s_nvReportCounterSize * m_writeIdx;
    nvnCommandBufferReportCounter(pSys->m_pipeline.m_pCmdBuf, static_cast<NVNcounterType>(1),
                                  nvnMemoryPoolGetBufferAddress(pSys->m_reportPool.m_pPool) + ofs);
    m_validMask |= 1 << m_writeIdx;
    m_writeIdx = m_writeIdx == 0;
    m_readIdx = m_writeIdx;
}

unsigned int CGLibOcclusionQuery::getQueryPixel() {
    if (!(m_validMask & (1 << m_readIdx))) {
        return 0;
    }
    return *reinterpret_cast<const unsigned int*>(m_pReport + context::CGLibSystemContext::s_nvReportCounterSize * m_writeIdx);
}

// ---- CGLibPixlCounter ----

CGLibPixlCounter::CGLibPixlCounter() {
    m_gpuAddress = 0;
    m_mem.m_pMem = nullptr;
    m_counterType = static_cast<NVNcounterType>(1);
    m_mem.m_type = 5;
}

void CGLibPixlCounter::release() {
    CGLibMemHandle::free(m_mem);
    m_gpuAddress = 0;
}

void CGLibPixlCounter::beginCounter(NVNcounterType type) {
    m_counterType = type;
    nvnCommandBufferResetCounter(context::CGLibSystemContext::sys()->m_pipeline.m_pCmdBuf, type);
}

void CGLibPixlCounter::endCounter() {
    context::CGLibSystemContext* pSys = context::CGLibSystemContext::sys();
    if (m_gpuAddress == 0) {
        CGLibMemHandle::allocUniform(m_mem, 0x100);
        context::CGLibSystemContext::sys()->getUniformoGpuAddress(m_gpuAddress, m_mem);
    }
    nvnCommandBufferReportCounter(pSys->m_pipeline.m_pCmdBuf, m_counterType, m_gpuAddress);
    m_counterType = static_cast<NVNcounterType>(1);
}

// ---- CGLibSamplerParam ----

void CGLibSamplerParam::setupResource(const CGLibWkrSamplerParams& params) {
    NVNsamplerBuilder builder;
    nvnSamplerBuilderSetDefaults(&builder);
    nvnSamplerBuilderSetDevice(&builder, &CGLibManager::sys()->m_device);
    nvnSamplerBuilderSetWrapMode(&builder, s_wrapModeTbl[params.m_clampS], s_wrapModeTbl[params.m_clampT],
                                 s_wrapModeTbl[params.m_clampR]);
    nvnSamplerBuilderSetMinMagFilter(&builder, s_minFilterTbl[params.m_minFilter], s_magFilterTbl[params.m_magFilter]);
    nvnSamplerBuilderSetMaxAnisotropy(&builder, s_anisoTbl[params.m_aniso]);
    nvnSamplerBuilderSetLodClamp(&builder, 0.0f, 15.999f);
    nvnSamplerBuilderSetLodBias(&builder, params.m_lod);
    if (params.m_border) {
        nvnSamplerBuilderSetBorderColor(&builder, &params.m_borderColor.r);
    }
    if (params.m_compare != 0) {
        nvnSamplerBuilderSetCompare(&builder, static_cast<NVNcompareMode>(1), s_compareFuncTbl[params.m_compare]);
    } else {
        nvnSamplerBuilderSetCompare(&builder, static_cast<NVNcompareMode>(0), static_cast<NVNcompareFunc>(1));
    }
    nvnSamplerInitialize(&m_sampler, &builder);
    m_init = true;
    if (m_samplerId == -1) {
        context::CGLibSystemContext* pSys = context::CGLibSystemContext::sys();
        m_samplerId = pSys->m_samplerDescriptor.allocID();
        pSys->m_samplerDescriptor.bindSampler(*this, m_samplerId);
    }
}

void CGLibSamplerParam::releaseParams() {
    if (m_init) {
        nvnSamplerFinalize(&m_sampler);
        m_init = false;
    }
    if (m_samplerId != -1) {
        context::CGLibSystemContext::sys()->m_samplerDescriptor.freeID(m_samplerId);
        m_samplerId = -1;
    }
}


void CGLibTexture::createTextureBuff(CGLibTextureBuffer& buffer, unsigned int width, unsigned int height,
                                     GrlSurfaceFormat format) {
    buffer.release();
    unsigned int size;
    unsigned int align;
    getDefPixelSize(size, align, width, height, 0, format);
    buffer.m_pData = static_cast<unsigned char*>(
        mtl::MemManager::allocate(CGLibMemHandle::s_hPxlHandle, size, align, "no name", 0));
    buffer.m_dataSize = size;
    buffer.m_flags |= 2;
    context::CGLibSystemContext* ctx = context::CGLibSystemContext::sys();
    CGLibTexture_plf::setupTextureBuff(buffer, width, height, 0, format, ctx->m_pixelPool,
                                       buffer.m_pData - static_cast<unsigned char*>(ctx->m_pixelPool.m_pBuffer));
}

void CGLibTexture_plf::allocTextureID(CGLibTextureBuffer& buffer, bool image) {
    CGLibTexDescriptor& descriptor = context::CGLibSystemContext::sys()->m_texDescriptor;
    if (buffer.m_textureId != -1) {
        descriptor.freeID(buffer.m_textureId);
    }
    if (buffer.m_samplerId != -1) {
        descriptor.freeID(buffer.m_samplerId);
    }
    buffer.m_textureId = descriptor.allocID();
    buffer.m_samplerId = image ? static_cast<int>(descriptor.allocID()) : -1;
    descriptor.bindTexture(buffer, buffer.m_textureId, buffer.m_samplerId);
}

void CGLibTexture_plf::setupTextureBuff(CGLibTextureBuffer& buffer, unsigned int width, unsigned int height,
                                        unsigned int mip, GrlSurfaceFormat format, CGLibMemPool& pool,
                                        unsigned int offset) {
    buffer.m_type = 0;
    buffer.m_width = width;
    buffer.m_height = height;
    buffer.m_depth = 0;
    buffer.m_arrayNum = 0;
    buffer.m_mipmap = mip;
    buffer.m_format = format;
    buffer.m_flags |= 1;
    NVNtextureBuilder builder;
    nvnTextureBuilderSetDefaults(&builder);
    nvnTextureBuilderSetDevice(&builder, &CGLibManager::sys()->m_device);
    bool isImage;
    if (buffer.m_flags & 8) {
        nvnTextureBuilderSetDepthStencilMode(&builder, NVN_TEXTURE_DEPTH_STENCIL_MODE_DEPTH);
        nvnTextureBuilderSetFlags(&builder, 0xC);
        isImage = false;
    } else if (buffer.m_flags & 0x10) {
        nvnTextureBuilderSetDepthStencilMode(&builder, NVN_TEXTURE_DEPTH_STENCIL_MODE_STENCIL);
        nvnTextureBuilderSetFlags(&builder, 0xC);
        isImage = false;
    } else if (buffer.m_flags & 0x20) {
        nvnTextureBuilderSetFlags(&builder, 0x14);
        unsigned int pitch = getTexelSize(format) * width;
        unsigned int stride = context::CGLibSystemContext::s_nLinerTextureStride;
        nvnTextureBuilderSetStride(&builder, pitch + (stride - pitch % stride) % stride);
        isImage = true;
    } else {
        if (buffer.m_flags & 4) {
            nvnTextureBuilderSetFlags(&builder, 0xD);
        } else {
            nvnTextureBuilderSetFlags(&builder, 0xC);
        }
        isImage = true;
    }
    nvnTextureBuilderSetTarget(&builder, NVN_TEXTURE_TARGET_2D);
    nvnTextureBuilderSetLevels(&builder, mip + 1);
    nvnTextureBuilderSetFormat(&builder, static_cast<NVNformat>(format));
    nvnTextureBuilderSetSize2D(&builder, width, height);
    nvnTextureBuilderSetStorage(&builder, pool.m_pPool, offset);
    context::CGLibSystemContext* ctx = context::CGLibSystemContext::sys();
    unsigned int textureIdx = ctx->m_textureAlloc.allocID();
    buffer.m_pNvnTexture = reinterpret_cast<NVNtexture*>(ctx->m_textureAlloc.m_pTop) + textureIdx;
    buffer.m_pStorage = reinterpret_cast<void*>(nvnMemoryPoolGetBufferAddress(pool.m_pPool) + offset);
    nvnTextureInitialize(buffer.m_pNvnTexture, &builder);
    allocTextureID(buffer, isImage);
}

void CGLibTexture_plf::setupDepthBuff(CGLibDepthBuffer& buffer, unsigned int width, unsigned int height,
                                      GrlDepthFormat format, CGLibMemPool& pool, unsigned int offset) {
    buffer.m_width = width;
    buffer.m_height = height;
    buffer.m_format = format;
    buffer.m_depth = 0;
    buffer.m_flags = 1;
    NVNtextureBuilder builder;
    nvnTextureBuilderSetDefaults(&builder);
    nvnTextureBuilderSetDevice(&builder, &CGLibManager::sys()->m_device);
    nvnTextureBuilderSetTarget(&builder, NVN_TEXTURE_TARGET_2D);
    nvnTextureBuilderSetFormat(&builder, static_cast<NVNformat>(format));
    nvnTextureBuilderSetSize2D(&builder, width, height);
    nvnTextureBuilderSetStorage(&builder, pool.m_pPool, offset);
    nvnTextureBuilderSetFlags(&builder, 8);
    context::CGLibSystemContext* ctx = context::CGLibSystemContext::sys();
    unsigned int textureIdx = ctx->m_textureAlloc.allocID();
    buffer.m_pNvnTexture = reinterpret_cast<NVNtexture*>(ctx->m_textureAlloc.m_pTop) + textureIdx;
    buffer.m_pStorage = reinterpret_cast<void*>(nvnMemoryPoolGetBufferAddress(pool.m_pPool) + offset);
    nvnTextureInitialize(buffer.m_pNvnTexture, &builder);
}

void CGLibTexture::createDepthStencilTextureBuff(CGLibDepthBuffer& depth, CGLibTextureBuffer& texture,
                                                 CGLibTextureBuffer& stencil, unsigned int width, unsigned int height,
                                                 unsigned int samples, GrlDepthFormat format, unsigned int offset) {
    if (samples == 0) {
        createDepthBuff(depth, width, height, format, offset);
    } else {
        fn_71008E2F50(depth, width, height, samples, format, offset);
    }
    context::CGLibSystemContext* ctx = context::CGLibSystemContext::sys();
    texture.release();
    texture.m_flags |= 8;
    texture.m_dataSize = depth.m_dataSize;
    stencil.release();
    stencil.m_flags |= 0x10;
    stencil.m_dataSize = depth.m_dataSize;
    CGLibMemPool& pool = ctx->m_pixelResPool;
    GrlSurfaceFormat textureFormat = static_cast<GrlSurfaceFormat>(format);
    if (samples == 0) {
        CGLibTexture_plf::setupTextureBuff(texture, width, height, 0, textureFormat, pool,
                                           ctx->getPixelResAreaOffset(offset));
        CGLibTexture_plf::setupTextureBuff(stencil, width, height, 0, textureFormat, pool,
                                           ctx->getPixelResAreaOffset(offset));
    } else {
        CGLibTexture_plf::fn_71008E2470(texture, width, height, samples, textureFormat, pool,
                                        ctx->getPixelResAreaOffset(offset));
        CGLibTexture_plf::fn_71008E2470(stencil, width, height, samples, textureFormat, pool,
                                        ctx->getPixelResAreaOffset(offset));
    }
}

void CGLibTexture::createDepthTextureBuff(CGLibDepthBuffer& depth, CGLibTextureBuffer& texture, unsigned int width,
                                          unsigned int height, unsigned int samples, GrlDepthFormat format,
                                          unsigned int offset) {
    if (samples == 0) {
        createDepthBuff(depth, width, height, format, offset);
    } else {
        fn_71008E2F50(depth, width, height, samples, format, offset);
    }
    texture.release();
    texture.m_flags |= 8;
    texture.m_dataSize = depth.m_dataSize;
    context::CGLibSystemContext* ctx = context::CGLibSystemContext::sys();
    CGLibMemPool& pool = ctx->m_pixelResPool;
    unsigned int textureOffset = ctx->getPixelResAreaOffset(offset);
    GrlSurfaceFormat textureFormat = static_cast<GrlSurfaceFormat>(format);
    if (samples == 0) {
        CGLibTexture_plf::setupTextureBuff(texture, width, height, 0, textureFormat, pool, textureOffset);
    } else {
        CGLibTexture_plf::fn_71008E2470(texture, width, height, samples, textureFormat, pool, textureOffset);
    }
}

void CGLibTexture::createDepthStencilTextureBuff(CGLibDepthBuffer& depth, CGLibTextureBuffer& texture,
                                                 CGLibTextureBuffer& stencil, unsigned int width, unsigned int height,
                                                 unsigned int samples, GrlDepthFormat format) {
    if (samples == 0) {
        createDepthBuff(depth, width, height, format);
    } else {
        fn_71008E2C40(depth, width, height, samples, format);
    }
    CGLibMemPool& pool = context::CGLibSystemContext::sys()->m_pixelPool;
    texture.release();
    texture.m_flags |= 8;
    texture.m_pData = depth.getData();
    texture.m_dataSize = depth.m_dataSize;
    stencil.release();
    stencil.m_flags |= 0x10;
    stencil.m_pData = depth.getData();
    stencil.m_dataSize = depth.m_dataSize;
    GrlSurfaceFormat textureFormat = static_cast<GrlSurfaceFormat>(format);
    if (samples == 0) {
        CGLibTexture_plf::setupTextureBuff(texture, width, height, 0, textureFormat, pool, pool.getOffset(depth.m_pData));
        CGLibTexture_plf::setupTextureBuff(stencil, width, height, 0, textureFormat, pool, pool.getOffset(depth.m_pData));
    } else {
        CGLibTexture_plf::fn_71008E2470(texture, width, height, samples, textureFormat, pool,
                                        pool.getOffset(depth.m_pData));
        CGLibTexture_plf::fn_71008E2470(stencil, width, height, samples, textureFormat, pool,
                                        pool.getOffset(depth.m_pData));
    }
}

void CGLibTexture::createDepthTextureBuff(CGLibDepthBuffer& depth, CGLibTextureBuffer& texture, unsigned int width,
                                          unsigned int height, unsigned int samples, GrlDepthFormat format) {
    if (samples == 0) {
        createDepthBuff(depth, width, height, format);
    } else {
        fn_71008E2C40(depth, width, height, samples, format);
    }
    texture.release();
    texture.m_flags |= 8;
    texture.m_pData = static_cast<unsigned char*>(depth.m_pData);
    texture.m_dataSize = depth.m_dataSize;
    texture.m_option = depth.m_depth;
    CGLibMemPool& pool = context::CGLibSystemContext::sys()->m_pixelPool;
    unsigned int offset = texture.m_pData - static_cast<unsigned char*>(pool.m_pBuffer);
    GrlSurfaceFormat textureFormat = static_cast<GrlSurfaceFormat>(format);
    if (samples == 0) {
        CGLibTexture_plf::setupTextureBuff(texture, width, height, 0, textureFormat, pool, offset);
    } else {
        CGLibTexture_plf::fn_71008E2470(texture, width, height, samples, textureFormat, pool, offset);
    }
}

void CGLibDepthBuffer::release() {
    if (m_flags & 2) {
        if (m_pData != nullptr) {
            mtl::MemManager::deallocate(m_pData, 0, false);
            m_pData = nullptr;
        }
    } else {
        m_pData = nullptr;
    }
    m_pStorage = nullptr;
    m_dataSize = 0;
    // Switch 2 finalizes and frees the texture in the context (fn_71008EAF50)
    if (m_flags & 1) {
        ::grlib::context::CGLibSystemContext::sys()->fn_71008EAF50(m_pNvnTexture);
    }
    m_flags &= ~3;
}

void CGLibTexture::createDepthBuff(CGLibDepthBuffer& buffer, unsigned int width, unsigned int height,
                                   GrlDepthFormat format) {
    buffer.release();
    unsigned int size;
    unsigned int align;
    getDepthPixelSize(size, align, width, height, format);
    buffer.m_pData = mtl::MemManager::allocate(CGLibMemHandle::s_hPxlHandle, size, align, "no name", 0);
    buffer.m_dataSize = size;
    context::CGLibSystemContext* ctx = context::CGLibSystemContext::sys();
    CGLibTexture_plf::setupDepthBuff(buffer, width, height, format, ctx->m_pixelPool,
                                     static_cast<unsigned char*>(buffer.m_pData) -
                                         static_cast<unsigned char*>(ctx->m_pixelPool.m_pBuffer));
    buffer.m_flags |= 2;
}

void CGLibTexture::createDepthBuff(CGLibDepthBuffer& buffer, unsigned int width, unsigned int height,
                                   GrlDepthFormat format, unsigned int offset) {
    buffer.release();
    unsigned int size;
    unsigned int align;
    getDepthPixelSize(size, align, width, height, format);
    buffer.m_dataSize = size;
    context::CGLibSystemContext* ctx = context::CGLibSystemContext::sys();
    CGLibTexture_plf::setupDepthBuff(buffer, width, height, format, ctx->m_pixelResPool,
                                     ctx->getPixelResAreaOffset(offset));
}

// Switch 2: the multisampled overloads (no symbols; both makers inline them)
inline void CGLibTexture::getDepthPixelSize(unsigned int& size, unsigned int& align, unsigned int width,
                                            unsigned int height, unsigned int samples, GrlDepthFormat format) {
    NVNtextureBuilder builder;
    nvnTextureBuilderSetDefaults(&builder);
    nvnTextureBuilderSetDevice(&builder, &CGLibManager::sys()->m_device);
    nvnTextureBuilderSetTarget(&builder, NVN_TEXTURE_TARGET_2D_MULTISAMPLE);
    nvnTextureBuilderSetFormat(&builder, static_cast<NVNformat>(format));
    nvnTextureBuilderSetSize2D(&builder, width, height);
    nvnTextureBuilderSetSamples(&builder, samples);
    nvnTextureBuilderSetFlags(&builder, 8);
    size = nvnTextureBuilderGetStorageSize(&builder);
    align = nvnTextureBuilderGetStorageAlignment(&builder);
}

inline void CGLibTexture_plf::setupDepthBuff(CGLibDepthBuffer& buffer, unsigned int width, unsigned int height,
                                             unsigned int samples, GrlDepthFormat format, CGLibMemPool& pool,
                                             unsigned int offset) {
    buffer.m_width = width;
    buffer.m_height = height;
    buffer.m_format = format;
    buffer.m_flags = 1;
    buffer.m_depth = static_cast<unsigned char>(samples);
    NVNtextureBuilder builder;
    nvnTextureBuilderSetDefaults(&builder);
    nvnTextureBuilderSetDevice(&builder, &CGLibManager::sys()->m_device);
    nvnTextureBuilderSetTarget(&builder, NVN_TEXTURE_TARGET_2D_MULTISAMPLE);
    nvnTextureBuilderSetFormat(&builder, static_cast<NVNformat>(format));
    nvnTextureBuilderSetSize2D(&builder, width, height);
    nvnTextureBuilderSetStorage(&builder, pool.m_pPool, offset);
    nvnTextureBuilderSetSamples(&builder, samples);
    nvnTextureBuilderSetFlags(&builder, 8);
    context::CGLibSystemContext* ctx = context::CGLibSystemContext::sys();
    unsigned int textureIdx = ctx->m_textureAlloc.allocID();
    buffer.m_pNvnTexture = reinterpret_cast<NVNtexture*>(ctx->m_textureAlloc.m_pTop) + textureIdx;
    buffer.m_pStorage = reinterpret_cast<void*>(nvnMemoryPoolGetBufferAddress(pool.m_pPool) + offset);
    nvnTextureInitialize(buffer.m_pNvnTexture, &builder);
}

void CGLibTexture::fn_71008E2C40(CGLibDepthBuffer& buffer, unsigned int width, unsigned int height,
                                 unsigned int samples, GrlDepthFormat format) {
    buffer.release();
    unsigned int size;
    unsigned int align;
    getDepthPixelSize(size, align, width, height, samples, format);
    buffer.m_pData = mtl::MemManager::allocate(CGLibMemHandle::s_hPxlHandle, size, align, "no name", 0);
    buffer.m_dataSize = size;
    context::CGLibSystemContext* ctx = context::CGLibSystemContext::sys();
    CGLibTexture_plf::setupDepthBuff(buffer, width, height, samples, format, ctx->m_pixelPool,
                                     static_cast<unsigned char*>(buffer.m_pData) -
                                         static_cast<unsigned char*>(ctx->m_pixelPool.m_pBuffer));
    buffer.m_flags |= 2;
}

void CGLibTexture::fn_71008E2F50(CGLibDepthBuffer& buffer, unsigned int width, unsigned int height,
                                 unsigned int samples, GrlDepthFormat format, unsigned int offset) {
    buffer.release();
    unsigned int size;
    unsigned int align;
    getDepthPixelSize(size, align, width, height, samples, format);
    buffer.m_dataSize = size;
    context::CGLibSystemContext* ctx = context::CGLibSystemContext::sys();
    CGLibTexture_plf::setupDepthBuff(buffer, width, height, samples, format, ctx->m_pixelResPool,
                                     ctx->getPixelResAreaOffset(offset));
}

void CGLibTexture_plf::setupCubemapTextureBuff(CGLibTextureBuffer& buffer, unsigned int width, unsigned int height,
                                               unsigned int mip, GrlSurfaceFormat format, CGLibMemPool& pool,
                                               unsigned int offset) {
    buffer.m_type = 3;
    buffer.m_width = width;
    buffer.m_height = height;
    buffer.m_depth = 0;
    buffer.m_arrayNum = 0;
    buffer.m_mipmap = mip;
    buffer.m_option = 0;  // SW2 clears the byte after the mipmap count
    buffer.m_format = format;
    buffer.m_flags |= 1;
    NVNtextureBuilder builder;
    nvnTextureBuilderSetDefaults(&builder);
    nvnTextureBuilderSetDevice(&builder, &CGLibManager::sys()->m_device);
    nvnTextureBuilderSetTarget(&builder, NVN_TEXTURE_TARGET_CUBEMAP);
    nvnTextureBuilderSetFormat(&builder, static_cast<NVNformat>(format));
    nvnTextureBuilderSetSize2D(&builder, width, height);
    nvnTextureBuilderSetLevels(&builder, mip + 1);
    nvnTextureBuilderSetStorage(&builder, pool.m_pPool, offset);
    nvnTextureBuilderSetFlags(&builder, 0xC);
    context::CGLibSystemContext* ctx = context::CGLibSystemContext::sys();
    unsigned int textureIdx = ctx->m_textureAlloc.allocID();
    buffer.m_pNvnTexture = reinterpret_cast<NVNtexture*>(ctx->m_textureAlloc.m_pTop) + textureIdx;
    buffer.m_pStorage = reinterpret_cast<void*>(nvnMemoryPoolGetBufferAddress(pool.m_pPool) + offset);
    nvnTextureInitialize(buffer.m_pNvnTexture, &builder);
    allocTextureID(buffer, true);
}

void CGLibTexture_plf::setupVolumeTextureBuff(CGLibTextureBuffer& buffer, unsigned int width, unsigned int height,
                                              unsigned int depth, GrlSurfaceFormat format, CGLibMemPool& pool,
                                              unsigned int offset) {
    buffer.m_type = 5;
    buffer.m_width = width;
    buffer.m_height = height;
    buffer.m_depth = depth;
    buffer.m_arrayNum = 0;
    buffer.m_mipmap = 0;
    buffer.m_option = 0;  // SW2 clears the byte after the mipmap count
    buffer.m_format = format;
    buffer.m_flags |= 1;
    NVNtextureBuilder builder;
    nvnTextureBuilderSetDefaults(&builder);
    nvnTextureBuilderSetDevice(&builder, &CGLibManager::sys()->m_device);
    nvnTextureBuilderSetTarget(&builder, NVN_TEXTURE_TARGET_3D);
    nvnTextureBuilderSetFormat(&builder, static_cast<NVNformat>(format));
    nvnTextureBuilderSetSize3D(&builder, width, height, depth);
    nvnTextureBuilderSetStorage(&builder, pool.m_pPool, offset);
    nvnTextureBuilderSetFlags(&builder, 0xC);
    context::CGLibSystemContext* ctx = context::CGLibSystemContext::sys();
    unsigned int textureIdx = ctx->m_textureAlloc.allocID();
    buffer.m_pNvnTexture = reinterpret_cast<NVNtexture*>(ctx->m_textureAlloc.m_pTop) + textureIdx;
    buffer.m_pStorage = reinterpret_cast<void*>(nvnMemoryPoolGetBufferAddress(pool.m_pPool) + offset);
    nvnTextureInitialize(buffer.m_pNvnTexture, &builder);
    allocTextureID(buffer, true);
}

void CGLibTexture_plf::setupCubeMapTextureArrayBuff(CGLibTextureBuffer& buffer, unsigned int width,
                                                    unsigned int height, unsigned int arrayNum, unsigned int mip,
                                                    GrlSurfaceFormat format, CGLibMemPool& pool,
                                                    unsigned int offset) {
    buffer.m_type = 4;
    buffer.m_width = width;
    buffer.m_height = height;
    buffer.m_depth = 0;
    buffer.m_arrayNum = arrayNum;
    buffer.m_mipmap = mip;
    buffer.m_option = 0;  // SW2 clears the byte after the mipmap count
    buffer.m_format = format;
    buffer.m_flags |= 1;
    NVNtextureBuilder builder;
    nvnTextureBuilderSetDefaults(&builder);
    nvnTextureBuilderSetDevice(&builder, &CGLibManager::sys()->m_device);
    nvnTextureBuilderSetTarget(&builder, NVN_TEXTURE_TARGET_CUBEMAP_ARRAY);
    nvnTextureBuilderSetFormat(&builder, static_cast<NVNformat>(format));
    nvnTextureBuilderSetSize2D(&builder, width, height);
    nvnTextureBuilderSetDepth(&builder, arrayNum * 6);
    nvnTextureBuilderSetLevels(&builder, mip + 1);
    nvnTextureBuilderSetStorage(&builder, pool.m_pPool, offset);
    nvnTextureBuilderSetFlags(&builder, 0xC);
    context::CGLibSystemContext* ctx = context::CGLibSystemContext::sys();
    unsigned int textureIdx = ctx->m_textureAlloc.allocID();
    buffer.m_pNvnTexture = reinterpret_cast<NVNtexture*>(ctx->m_textureAlloc.m_pTop) + textureIdx;
    buffer.m_pStorage = reinterpret_cast<void*>(nvnMemoryPoolGetBufferAddress(pool.m_pPool) + offset);
    nvnTextureInitialize(buffer.m_pNvnTexture, &builder);
    allocTextureID(buffer, true);
}

const int CGLibTexture_plf::s_CubeMapFaceTable[6] = {0, 1, 3, 2, 4, 5};

void CGLibTexture::createCubeMapTextureArrayBuff(CGLibTextureBuffer& buffer, unsigned int width, unsigned int height,
                                                 unsigned int arrayNum, unsigned int mip, GrlSurfaceFormat format) {
    buffer.release();
    unsigned int size;
    unsigned int align;
    getArrayCubePixelSize(size, align, width, height, arrayNum, mip, format);
    buffer.m_pData = static_cast<unsigned char*>(
        mtl::MemManager::allocate(CGLibMemHandle::s_hPxlHandle, size, align, "no name", 0));
    buffer.m_dataSize = size;
    buffer.m_flags |= 2;
    context::CGLibSystemContext* ctx = context::CGLibSystemContext::sys();
    CGLibTexture_plf::setupCubeMapTextureArrayBuff(
        buffer, width, height, arrayNum, mip, format, ctx->m_pixelPool,
        buffer.m_pData - static_cast<unsigned char*>(ctx->m_pixelPool.m_pBuffer));
}

void CGLibTexture::createArrayCubemapColorTextureBuff(CGLibColorBuffer* buffers, CGLibTextureBuffer& texture,
                                                      unsigned int width, unsigned int height, unsigned int arrayNum,
                                                      unsigned int mipNum, GrlSurfaceFormat format) {
    unsigned int faceNum = arrayNum + mipNum * arrayNum;
    for (unsigned int face = 0; face < 6; face++) {
        unsigned int top = face * faceNum;
        for (unsigned int i = 0; i < arrayNum; i++) {
            CGLibColorBuffer& buffer = buffers[top + i];
            buffer.m_width = width;
            buffer.m_height = height;
            buffer.m_level = 0;
            buffer.m_option = 0;
            buffer.m_layer = face + i * 6;
            buffer.m_format = format;
            buffer.m_flags = 1;
            buffer.m_pNvnTexture = texture.m_pNvnTexture;
            nvnTextureViewSetDefaults(&buffer.m_view);
            nvnTextureViewSetFormat(&buffer.m_view, static_cast<NVNformat>(format));
            nvnTextureViewSetTarget(&buffer.m_view, NVN_TEXTURE_TARGET_2D);
            nvnTextureViewSetLayers(&buffer.m_view, CGLibTexture_plf::s_CubeMapFaceTable[face] + i * 6, 1);
        }
        unsigned int w = width;
        unsigned int h = height;
        for (unsigned int level = 1; level <= mipNum; level++) {
            w >>= 1;
            h >>= 1;
            if (w == 0) {
                w = 1;
            }
            if (h == 0) {
                h = 1;
            }
            unsigned int index = level * arrayNum + top;
            for (unsigned int i = 0; i < arrayNum; i++, index++) {
                CGLibColorBuffer& buffer = buffers[index];
                buffer.m_width = w;
                buffer.m_height = h;
                buffer.m_level = level;
                buffer.m_option = 0;
                buffer.m_layer = face + i * 6;
                buffer.m_format = format;
                buffer.m_flags = 1;
                buffer.m_pNvnTexture = texture.m_pNvnTexture;
                nvnTextureViewSetDefaults(&buffer.m_view);
                nvnTextureViewSetFormat(&buffer.m_view, static_cast<NVNformat>(format));
                nvnTextureViewSetTarget(&buffer.m_view, NVN_TEXTURE_TARGET_2D);
                nvnTextureViewSetLayers(&buffer.m_view, CGLibTexture_plf::s_CubeMapFaceTable[face] + i * 6, 1);
                nvnTextureViewSetLevels(&buffer.m_view, level, 1);
            }
        }
    }
}

// ---- small accessors ----

void CGLibRenderTargetBase::setColorInvalidate() {}

unsigned short CGLibColorBuffer::getWidth() const {
    return m_width;
}

unsigned short CGLibColorBuffer::getHeight() const {
    return m_height;
}

inline void CGLibTexture::createColorTextureBuff(CGLibColorBuffer* buffer, CGLibTextureBuffer& texture,
                                                unsigned int width, unsigned int height, GrlSurfaceFormat format) {
    buffer->m_width = width;
    buffer->m_height = height;
    buffer->m_level = 0;
    buffer->m_option = texture.m_option;
    buffer->m_layer = 0;
    buffer->m_format = format;
    buffer->m_flags = 1;
    buffer->m_pNvnTexture = texture.m_pNvnTexture;
    nvnTextureViewSetDefaults(&buffer->m_view);
    nvnTextureViewSetFormat(&buffer->m_view, static_cast<NVNformat>(format));
    nvnTextureViewSetTarget(&buffer->m_view, NVN_TEXTURE_TARGET_2D);
}

inline void CGLibTexture::createTextureBuff(CGLibTextureBuffer& buffer, unsigned int width, unsigned int height,
                                            GrlSurfaceFormat format, unsigned int offset) {
    buffer.release();
    unsigned int size;
    unsigned int align;
    getDefPixelSize(size, align, width, height, 0, format);
    buffer.m_dataSize = size;
    context::CGLibSystemContext* ctx = context::CGLibSystemContext::sys();
    CGLibTexture_plf::setupTextureBuff(buffer, width, height, 0, format, ctx->m_pixelPool,
                                       ctx->getPixelResAreaOffset(offset));
}

void CGLibRenderTarget::setTextureInfo(float width, float height, GrlSurfaceFormat format, bool flag,
                                       unsigned int offset) {
    fn_71008DB620(width, height, 0, format, flag, offset);
}

// the single-sample path only: the samples != 0 path (a 2D multisample texture) is not written yet
void CGLibRenderTarget::fn_71008DB620(float width, float height, int samples, GrlSurfaceFormat format, bool flag,
                                      unsigned int offset) {
    releaseWork();
    m_isSetup = flag;
    m_width = width;
    m_height = height;
    if (!flag) {
        for (int i = 0; i < 6; i++) {
            if (m_mipNum & (1 << i)) {
                m_mipTextures[i].delayRelease();
            }
        }
        m_mipNum = 0;
        m_pTexture = &m_texture;
        CGLibTexture::createTextureBuff(m_texture, m_width, m_height, format);
    } else {
        int w = width;
        int h = height;
        m_pTexture = nullptr;
        int found = -1;
        for (int i = 0; i < 6; i++) {
            if ((m_mipNum & (1 << i)) && m_mipWork[i].m_width == w && m_mipWork[i].m_height == h &&
                m_mipWork[i].m_offset == offset && m_mipWork[i].m_format == format) {
                m_pTexture = &m_mipTextures[i];
                found = i;
                break;
            }
        }
        if (m_pTexture == nullptr) {
            int idx;
            for (idx = 0; idx < 6; idx++) {
                if (!(m_mipNum & (1 << idx))) {
                    break;
                }
            }
            if (idx == 6) {
                short oldest = -1;
                idx = 0;
                for (int i = 0; i < 6; i++) {
                    if (oldest < m_mipWork[i].m_age) {
                        oldest = m_mipWork[i].m_age;
                        idx = i;
                    }
                }
                m_mipTextures[idx].delayRelease();
            }
            for (int i = 0; i < 6; i++) {
                if ((m_mipNum & (1 << i)) && ++m_mipWork[i].m_age > 10) {
                    m_mipWork[i].m_age = 10;
                }
            }
            m_mipWork[idx].m_width = w;
            m_mipWork[idx].m_height = h;
            m_mipWork[idx].m_offset = offset;
            m_mipWork[idx].m_format = format;
            m_mipWork[idx].m_age = 0;
            m_pTexture = &m_mipTextures[idx];
            m_mipNum |= 1 << idx;
            CGLibTexture::createTextureBuff(*m_pTexture, m_width, m_height, format, offset);
        } else {
            for (int i = 0; i < 6; i++) {
                if (m_mipNum & (1 << i)) {
                    if (i == found) {
                        m_mipWork[i].m_age = 0;
                    } else if (++m_mipWork[i].m_age > 10) {
                        m_mipWork[i].m_age = 10;
                    }
                }
            }
        }
    }
    CGLibTexture::createColorTextureBuff(&m_colorBuffer, *m_pTexture, m_width, m_height, format);
}

void CGLibRenderTarget::setTextureInfo(CGLibTextureBuffer& texture) {
    releaseWork();
    m_width = texture.m_width;
    m_height = texture.m_height;
    CGLibTextureBuffer* own = m_pTexture;
    own->release();
    own->m_pData = texture.m_pData;
    own->m_dataSize = texture.m_dataSize;
    CGLibMemPool& pool = context::CGLibSystemContext::sys()->m_pixelPool;
    CGLibTexture_plf::setupTextureBuff(*own, texture.m_width, texture.m_height, 0, texture.m_format, pool,
                                       own->m_pData - static_cast<unsigned char*>(pool.m_pBuffer));
    CGLibTexture::createColorTextureBuff(&m_colorBuffer, *m_pTexture, m_width, m_height, texture.m_format);
}

unsigned int CGLibTextureBuffer::getWidth() const {
    return m_width;
}

unsigned int CGLibTextureBuffer::getHeight() const {
    return m_height;
}

GrlSurfaceFormat CGLibTextureBuffer::getFormat() const {
    return m_format;
}

void CGLibRenderTarget::clearTexture(const mm::Col4& color, GrlClaerMask mask) {
    CGLibDepthCtl::clearColorBuffer(m_colorBuffer, color, mask);
}

void CGLibRenderTarget::clearIntTexture(const int* values, GrlClaerMask mask) {
    CGLibDepthCtl::clearIntColorBuffer(m_colorBuffer, values, mask);
}

bool CGLibTextureBuffer::isTexture1D() const {
    return m_type == 1;
}

bool CGLibTextureBuffer::isTexture3D() const {
    return m_type == 5;
}

void CGLibTexture::getArrayCubePixelSize(unsigned int& size, unsigned int& align, unsigned int width,
                                         unsigned int height, unsigned int arrayNum, unsigned int mip,
                                         GrlSurfaceFormat format) {
    NVNtextureBuilder builder;
    nvnTextureBuilderSetDefaults(&builder);
    nvnTextureBuilderSetDevice(&builder, &CGLibManager::sys()->m_device);
    nvnTextureBuilderSetTarget(&builder, NVN_TEXTURE_TARGET_CUBEMAP_ARRAY);
    nvnTextureBuilderSetFormat(&builder, static_cast<NVNformat>(format));
    nvnTextureBuilderSetSize2D(&builder, width, height);
    nvnTextureBuilderSetDepth(&builder, arrayNum * 6);
    nvnTextureBuilderSetLevels(&builder, mip + 1);
    nvnTextureBuilderSetFlags(&builder, 0xC);
    size = nvnTextureBuilderGetStorageSize(&builder);
    align = nvnTextureBuilderGetStorageAlignment(&builder);
}

void CGLibTexture::getDefPixelSize(unsigned int& size, unsigned int& align, unsigned int width, unsigned int height,
                                   unsigned int mip, GrlSurfaceFormat format) {
    NVNtextureBuilder builder;
    nvnTextureBuilderSetDefaults(&builder);
    nvnTextureBuilderSetDevice(&builder, &CGLibManager::sys()->m_device);
    nvnTextureBuilderSetTarget(&builder, NVN_TEXTURE_TARGET_2D);
    nvnTextureBuilderSetFormat(&builder, static_cast<NVNformat>(format));
    nvnTextureBuilderSetSize2D(&builder, width, height);
    nvnTextureBuilderSetDepth(&builder, 1);
    nvnTextureBuilderSetLevels(&builder, mip + 1);
    nvnTextureBuilderSetFlags(&builder, 0xC);
    size = nvnTextureBuilderGetStorageSize(&builder);
    align = nvnTextureBuilderGetStorageAlignment(&builder);
}

bool CGLibTextureBuffer::isInitialized() const {
    return m_flags & 1;
}

void CGLibTexture::get1PixelTextureInfo(float* pValue, CGLibTextureBuffer& buffer) {
    CGLibAcc2DTexture acc;
    acc.lock(buffer);
    acc.getFloat(*pValue, 0, 0);
    acc.unlock();
}

float CGLibTextureBuffer::get1PixelTextureInfo() {
    float value;
    CGLibTexture::get1PixelTextureInfo(&value, *this);
    return value;
}

unsigned short CGLibDepthBuffer::getWidth() const {
    return m_width;
}

unsigned short CGLibDepthBuffer::getHeight() const {
    return m_height;
}

void CGLibTexture::getDepthPixelSize(unsigned int& size, unsigned int& align, unsigned int width, unsigned int height,
                                     GrlDepthFormat format) {
    NVNtextureBuilder builder;
    nvnTextureBuilderSetDefaults(&builder);
    nvnTextureBuilderSetDevice(&builder, &CGLibManager::sys()->m_device);
    nvnTextureBuilderSetTarget(&builder, NVN_TEXTURE_TARGET_2D);
    nvnTextureBuilderSetFormat(&builder, static_cast<NVNformat>(format));
    nvnTextureBuilderSetSize2D(&builder, width, height);
    nvnTextureBuilderSetFlags(&builder, 8);
    size = nvnTextureBuilderGetStorageSize(&builder);
    align = nvnTextureBuilderGetStorageAlignment(&builder);
}

GrlDepthFormat CGLibDepthBuffer::getFormat() const {
    return m_format;
}

void CGLibDepthBuffer::invalidate() {}

void CGLibTexture::fn_71008E3870(CGLibDepthBuffer& buffer, unsigned int width, unsigned int height,
                                 GrlDepthFormat format, void* data) {
    buffer.release();
    unsigned int size;
    unsigned int align;
    getDepthPixelSize(size, align, width, height, format);
    buffer.m_dataSize = size;
    buffer.m_pData = data;
    context::CGLibSystemContext* ctx = context::CGLibSystemContext::sys();
    CGLibTexture_plf::setupDepthBuff(buffer, width, height, format, ctx->m_pixelPool,
                                     static_cast<unsigned char*>(buffer.m_pData) -
                                         static_cast<unsigned char*>(ctx->m_pixelPool.m_pBuffer));
}

int CGLibTexture::createTextureImagePtrs(CGLibTextureBuffer& buffer, const void* image, unsigned int size, bool flag,
                                         const CGLibTexSwizzle* swizzle, bool flag2) {
    buffer.release();
    const unsigned char* imageBytes = static_cast<const unsigned char*>(image);
    const CGLibTexImageFooter* footer = reinterpret_cast<const CGLibTexImageFooter*>(
        imageBytes + size - sizeof(CGLibTexImageFooter));
    if (footer->m_magic != 0x4D49424C || footer->m_version != 10001) {
        return 3;
    }
    context::CGLibSystemContext* ctx = context::CGLibSystemContext::sys();
    CGLibMemPool* pool = ctx->m_memPoolAdder.getMemPool(image);
    unsigned long storageOffset;
    if (pool != nullptr) {
        storageOffset = imageBytes - static_cast<unsigned char*>(pool->m_pBuffer);
    } else {
        buffer.m_memPool.setupBuffer(const_cast<unsigned char*>(imageBytes), footer->m_dataSize);
        storageOffset = 0;
    }
    buffer.m_type = 0;
    buffer.m_width = footer->m_width;
    buffer.m_height = footer->m_height;
    buffer.m_depth = footer->m_depth;
    buffer.m_arrayNum = 0;
    buffer.m_mipmap = footer->m_levels - 1;
    buffer.m_option = 0;
    buffer.m_format = static_cast<GrlSurfaceFormat>(footer->m_format);
    buffer.m_flags |= 1;
    NVNtextureBuilder builder;
    nvnTextureBuilderSetDefaults(&builder);
    nvnTextureBuilderSetTarget(&builder, static_cast<NVNtextureTarget>(footer->m_target));
    if (flag) {
        switch (footer->m_format) {
        case 0x42:
            nvnTextureBuilderSetFormat(&builder, static_cast<NVNformat>(0x46));
            break;
        case 0x44:
            nvnTextureBuilderSetFormat(&builder, static_cast<NVNformat>(0x48));
            break;
        case 0x25:
            nvnTextureBuilderSetFormat(&builder, static_cast<NVNformat>(0x38));
            break;
        default:
            nvnTextureBuilderSetFormat(&builder, static_cast<NVNformat>(footer->m_format));
            break;
        }
    } else {
        nvnTextureBuilderSetFormat(&builder, static_cast<NVNformat>(footer->m_format));
    }
    nvnTextureBuilderSetSize2D(&builder, footer->m_width, footer->m_height);
    nvnTextureBuilderSetDepth(&builder, footer->m_depth);
    nvnTextureBuilderSetLevels(&builder, footer->m_levels);
    nvnTextureBuilderSetDevice(&builder, &CGLibManager::sys()->m_device);
    nvnTextureBuilderSetPackagedTextureData(&builder, image);
    if (pool != nullptr) {
        nvnTextureBuilderSetStorage(&builder, pool->m_pPool, storageOffset);
        buffer.m_pStorage = reinterpret_cast<void*>(nvnMemoryPoolGetBufferAddress(pool->m_pPool) + storageOffset);
    } else {
        nvnTextureBuilderSetStorage(&builder, buffer.m_memPool.m_pPool, storageOffset);
        buffer.m_pStorage = reinterpret_cast<void*>(buffer.m_memPool.m_gpuAddress + storageOffset);
    }
    if (swizzle != nullptr) {
        nvnTextureBuilderSetSwizzle(&builder, static_cast<NVNtextureSwizzle>(swizzle->r),
                                    static_cast<NVNtextureSwizzle>(swizzle->g),
                                    static_cast<NVNtextureSwizzle>(swizzle->b),
                                    static_cast<NVNtextureSwizzle>(swizzle->a));
    } else if (footer->m_format == 0x49 || footer->m_format == 1) {
        nvnTextureBuilderSetSwizzle(&builder, NVN_TEXTURE_SWIZZLE_R, NVN_TEXTURE_SWIZZLE_R, NVN_TEXTURE_SWIZZLE_R,
                                    NVN_TEXTURE_SWIZZLE_ONE);
    }
    unsigned int textureIdx = ctx->m_textureAlloc.allocID();
    buffer.m_pNvnTexture = reinterpret_cast<NVNtexture*>(ctx->m_textureAlloc.m_pTop) + textureIdx;
    nvnTextureInitialize(buffer.m_pNvnTexture, &builder);
    CGLibTexture_plf::allocTextureID(buffer, false);
    return 0;
}

int CGLibTexture::createTextureImagePtrs(CGLibTextureBuffer& buffer, unsigned int size, CGLibVtlMemPool& pool,
                                         unsigned int offset, bool flag, const CGLibTexSwizzle* swizzle,
                                         bool flag2) {
    buffer.release();
    unsigned char* image = pool.m_pMem + offset;
    const CGLibTexImageFooter* footer = reinterpret_cast<const CGLibTexImageFooter*>(
        image + size - sizeof(CGLibTexImageFooter));
    if (footer->m_magic != 0x4D49424C || footer->m_version != 10001) {
        return 3;
    }
    unsigned long storageOffset = pool.m_offset + offset;
    buffer.m_type = 0;
    buffer.m_width = footer->m_width;
    buffer.m_height = footer->m_height;
    buffer.m_depth = footer->m_depth;
    buffer.m_arrayNum = 0;
    buffer.m_mipmap = footer->m_levels - 1;
    buffer.m_option = 0;
    buffer.m_format = static_cast<GrlSurfaceFormat>(footer->m_format);
    buffer.m_flags |= 1;
    NVNtextureBuilder builder;
    nvnTextureBuilderSetDefaults(&builder);
    nvnTextureBuilderSetTarget(&builder, static_cast<NVNtextureTarget>(footer->m_target));
    // flag: the sRGB format of an RGBA8, BC1 or BC3 image (the BC ones are then set back to the image's format)
    if (flag) {
        switch (footer->m_format) {
        case 0x42:
            nvnTextureBuilderSetFormat(&builder, static_cast<NVNformat>(0x46));
            break;
        case 0x44:
            nvnTextureBuilderSetFormat(&builder, static_cast<NVNformat>(0x48));
            break;
        case 0x25:
            nvnTextureBuilderSetFormat(&builder, static_cast<NVNformat>(0x38));
            break;
        default:
            nvnTextureBuilderSetFormat(&builder, static_cast<NVNformat>(footer->m_format));
            break;
        }
    } else {
        nvnTextureBuilderSetFormat(&builder, static_cast<NVNformat>(footer->m_format));
    }
    nvnTextureBuilderSetSize2D(&builder, footer->m_width, footer->m_height);
    nvnTextureBuilderSetDepth(&builder, footer->m_depth);
    nvnTextureBuilderSetLevels(&builder, footer->m_levels);
    nvnTextureBuilderSetDevice(&builder, &CGLibManager::sys()->m_device);
    nvnTextureBuilderSetPackagedTextureData(&builder, image);
    nvnTextureBuilderSetStorage(&builder, pool.m_pPool, storageOffset);
    if (swizzle != nullptr) {
        nvnTextureBuilderSetSwizzle(&builder, static_cast<NVNtextureSwizzle>(swizzle->r),
                                    static_cast<NVNtextureSwizzle>(swizzle->g),
                                    static_cast<NVNtextureSwizzle>(swizzle->b),
                                    static_cast<NVNtextureSwizzle>(swizzle->a));
    } else if (footer->m_format == 0x49 || footer->m_format == 1) {
        nvnTextureBuilderSetSwizzle(&builder, NVN_TEXTURE_SWIZZLE_R, NVN_TEXTURE_SWIZZLE_R, NVN_TEXTURE_SWIZZLE_R,
                                    NVN_TEXTURE_SWIZZLE_ONE);
    }
    context::CGLibSystemContext* ctx = context::CGLibSystemContext::sys();
    unsigned int textureIdx = ctx->m_textureAlloc.allocID();
    buffer.m_pNvnTexture = reinterpret_cast<NVNtexture*>(ctx->m_textureAlloc.m_pTop) + textureIdx;
    buffer.m_pStorage = reinterpret_cast<void*>(pool.m_gpuAddress + storageOffset);
    nvnTextureInitialize(buffer.m_pNvnTexture, &builder);
    CGLibTexture_plf::allocTextureID(buffer, false);
    return 0;
}

// Switch 1's body: the Switch 2 footer check and swizzle path are not written yet
void CGLibTexture::changeTextureImagePtrs(CGLibTextureBuffer& buffer, unsigned int size, CGLibVtlMemPool& pool,
                                          unsigned int offset, const CGLibTexSwizzle* swizzle) {
    unsigned char* image = pool.m_pMem + offset;
    const CGLibTexImageFooter* footer = reinterpret_cast<const CGLibTexImageFooter*>(
        image + size - sizeof(CGLibTexImageFooter));
    unsigned long storageOffset = pool.m_offset + offset;
    buffer.delayRelease();
    buffer.m_flags |= 1;
    NVNtextureBuilder builder;
    nvnTextureBuilderSetDefaults(&builder);
    nvnTextureBuilderSetTarget(&builder, static_cast<NVNtextureTarget>(footer->m_target));
    nvnTextureBuilderSetFormat(&builder, static_cast<NVNformat>(footer->m_format));
    nvnTextureBuilderSetSize2D(&builder, footer->m_width, footer->m_height);
    nvnTextureBuilderSetDepth(&builder, footer->m_depth);
    nvnTextureBuilderSetLevels(&builder, footer->m_levels);
    nvnTextureBuilderSetPackagedTextureData(&builder, image);
    nvnTextureBuilderSetDevice(&builder, &CGLibManager::sys()->m_device);
    nvnTextureBuilderSetStorage(&builder, pool.m_pPool, storageOffset);
    context::CGLibSystemContext* ctx = context::CGLibSystemContext::sys();
    unsigned int textureIdx = ctx->m_textureAlloc.allocID();
    buffer.m_pNvnTexture = reinterpret_cast<NVNtexture*>(ctx->m_textureAlloc.m_pTop) + textureIdx;
    buffer.m_pStorage = reinterpret_cast<void*>(pool.m_gpuAddress + storageOffset);
    nvnTextureInitialize(buffer.m_pNvnTexture, &builder);
    CGLibTexture_plf::allocTextureID(buffer, false);
}

int CGLibTexture::changeTextureImagePtrs(CGLibTextureBuffer& buffer, const void* image, unsigned int size,
                                         const CGLibTexSwizzle* swizzle) {
    const unsigned char* imageBytes = static_cast<const unsigned char*>(image);
    const CGLibTexImageFooter* footer = reinterpret_cast<const CGLibTexImageFooter*>(
        imageBytes + size - sizeof(CGLibTexImageFooter));
    if (footer->m_magic != 0x4D49424C || footer->m_version != 10001) {
        return 3;
    }
    context::CGLibSystemContext* ctx = context::CGLibSystemContext::sys();
    CGLibMemPool* pool = ctx->m_memPoolAdder.getMemPool(image);
    unsigned long storageOffset;
    if (pool != nullptr) {
        storageOffset = imageBytes - static_cast<unsigned char*>(pool->m_pBuffer);
    } else {
        buffer.m_memPool.setupBuffer(const_cast<unsigned char*>(imageBytes), footer->m_dataSize);
        storageOffset = 0;
    }
    buffer.delayRelease();
    buffer.m_flags |= 1;
    NVNtextureBuilder builder;
    nvnTextureBuilderSetDefaults(&builder);
    nvnTextureBuilderSetTarget(&builder, static_cast<NVNtextureTarget>(footer->m_target));
    nvnTextureBuilderSetFormat(&builder, static_cast<NVNformat>(footer->m_format));
    nvnTextureBuilderSetSize2D(&builder, footer->m_width, footer->m_height);
    nvnTextureBuilderSetDepth(&builder, footer->m_depth);
    nvnTextureBuilderSetLevels(&builder, footer->m_levels);
    nvnTextureBuilderSetPackagedTextureData(&builder, image);
    nvnTextureBuilderSetDevice(&builder, &CGLibManager::sys()->m_device);
    if (pool != nullptr) {
        nvnTextureBuilderSetStorage(&builder, pool->m_pPool, storageOffset);
        buffer.m_pStorage = reinterpret_cast<void*>(nvnMemoryPoolGetBufferAddress(pool->m_pPool) + storageOffset);
    } else {
        nvnTextureBuilderSetStorage(&builder, buffer.m_memPool.m_pPool, storageOffset);
        buffer.m_pStorage = reinterpret_cast<void*>(buffer.m_memPool.m_gpuAddress + storageOffset);
    }
    if (swizzle != nullptr) {
        nvnTextureBuilderSetSwizzle(&builder, static_cast<NVNtextureSwizzle>(swizzle->r),
                                    static_cast<NVNtextureSwizzle>(swizzle->g),
                                    static_cast<NVNtextureSwizzle>(swizzle->b),
                                    static_cast<NVNtextureSwizzle>(swizzle->a));
    } else if (footer->m_format == 0x49 || footer->m_format == 1) {
        nvnTextureBuilderSetSwizzle(&builder, NVN_TEXTURE_SWIZZLE_R, NVN_TEXTURE_SWIZZLE_R, NVN_TEXTURE_SWIZZLE_R,
                                    NVN_TEXTURE_SWIZZLE_ONE);
    }
    unsigned int textureIdx = ctx->m_textureAlloc.allocID();
    buffer.m_pNvnTexture = reinterpret_cast<NVNtexture*>(ctx->m_textureAlloc.m_pTop) + textureIdx;
    nvnTextureInitialize(buffer.m_pNvnTexture, &builder);
    CGLibTexture_plf::allocTextureID(buffer, false);
    return 0;
}

void CGLibTexture::changeMixTextureImagePtrs(CGLibTextureBuffer& buffer, const void* image, unsigned int size,
                                             unsigned int size2) {
    unsigned int totalSize = size + size2;
    const unsigned char* imageBytes = static_cast<const unsigned char*>(image);
    const CGLibTexImageFooter* footer = reinterpret_cast<const CGLibTexImageFooter*>(
        imageBytes + totalSize - sizeof(CGLibTexImageFooter));
    context::CGLibSystemContext* ctx = context::CGLibSystemContext::sys();
    CGLibMemPool* pool = ctx->m_memPoolAdder.getMemPool(image);
    unsigned long storageOffset;
    if (pool != nullptr) {
        storageOffset = imageBytes - static_cast<unsigned char*>(pool->m_pBuffer);
    } else {
        buffer.m_memPool.setupBuffer(const_cast<unsigned char*>(imageBytes), totalSize);
        storageOffset = 0;
    }
    buffer.delayRelease();
    buffer.m_flags |= 1;
    NVNtextureBuilder builder;
    nvnTextureBuilderSetDefaults(&builder);
    nvnTextureBuilderSetTarget(&builder, static_cast<NVNtextureTarget>(footer->m_target));
    nvnTextureBuilderSetFormat(&builder, static_cast<NVNformat>(footer->m_format));
    nvnTextureBuilderSetSize2D(&builder, footer->m_width * 2, footer->m_height * 2);
    nvnTextureBuilderSetDepth(&builder, footer->m_depth);
    nvnTextureBuilderSetLevels(&builder, footer->m_levels + 1);
    nvnTextureBuilderSetPackagedTextureData(&builder, image);
    nvnTextureBuilderSetDevice(&builder, &CGLibManager::sys()->m_device);
    if (pool != nullptr) {
        nvnTextureBuilderSetStorage(&builder, pool->m_pPool, storageOffset);
        buffer.m_pStorage = reinterpret_cast<void*>(nvnMemoryPoolGetBufferAddress(pool->m_pPool) + storageOffset);
    } else {
        nvnTextureBuilderSetStorage(&builder, buffer.m_memPool.m_pPool, storageOffset);
        buffer.m_pStorage = reinterpret_cast<void*>(buffer.m_memPool.m_gpuAddress + storageOffset);
    }
    unsigned int textureIdx = ctx->m_textureAlloc.allocID();
    buffer.m_pNvnTexture = reinterpret_cast<NVNtexture*>(ctx->m_textureAlloc.m_pTop) + textureIdx;
    nvnTextureInitialize(buffer.m_pNvnTexture, &builder);
    CGLibTexture_plf::allocTextureID(buffer, false);
}

// ---- CGLibDecShader / CGLibDecShdExtTbl ----

CGLibDecShader::CGLibDecShader() {
    m_pShaders = nullptr;
    m_shaderNum = 0;
    m_pDeclValues = nullptr;
    m_current = 0;
    m_pAllocBuff = nullptr;
    m_pCopyBuff = nullptr;
}

CGLibDecShader::~CGLibDecShader() {
    release();
}

void CGLibDecShader::release() {
    for (int i = 0; i < m_shaderNum; i++) {
        m_pShaders[i].~CGLibShader();
    }
    m_pShaders = nullptr;
    m_shaderNum = 0;
    if (m_pAllocBuff != nullptr) {
        mtl::MemManager::deallocate(m_pAllocBuff, 0, false);
        m_pAllocBuff = nullptr;
    }
    if (m_pCopyBuff != nullptr) {
        mtl::MemManager::deallocate(m_pCopyBuff, 0, false);
        m_pCopyBuff = nullptr;
    }
    m_memPool.release();
}

unsigned int CGLibDecShader::calcWorkSize(const void* data, bool flag) {
    const CGLibDecShaderData* pData = static_cast<const CGLibDecShaderData*>(data);
    if (pData->m_magic != 0x54434C53) {
        return 0;
    }
    if ((pData->m_version >> 1) != 0x801) {
        return 0;
    }
    unsigned int size = pData->m_shaderNum * sizeof(CGLibShader);
    if (flag) {
        size += (pData->m_declNum + 3) & ~3u;
    }
    return size;
}

unsigned int CGLibDecShader::calcTblSize(const void* data) {
    const CGLibDecShaderData* pData = static_cast<const CGLibDecShaderData*>(data);
    if (pData->m_magic != 0x54434C53) {
        return 0;
    }
    if ((pData->m_version >> 1) != 0x801) {
        return 0;
    }
    return pData->m_declNum;
}

unsigned int CGLibDecShader::createCopyShader(mtl::ALLOC_HANDLE handle, const void* data, bool flag) {
    unsigned int size = calcWorkSize(data, flag);
    release();
    void* work = mtl::MemManager::allocate(handle, size, 0x10, "no name", 0);
    m_pCopyBuff = work;
    setupWork(static_cast<const CGLibDecShaderData*>(data), work, flag);
    setupDataShader(true);
    return size;
}

unsigned int CGLibDecShader::fn_71008E5200(bool& ok, void* work, const unsigned char* data,
                                           const unsigned char* programs, CGLibVtlMemPool* pool, bool flag) {
    unsigned int size = calcWorkSize(data, flag);
    release();
    setupWork(reinterpret_cast<const CGLibDecShaderData*>(data), work, flag);
    ok = fn_71008E5A20(programs, pool);
    return size;
}

bool CGLibDecShader::fn_71008E5A20(const unsigned char* programs, CGLibVtlMemPool* pool) {
    const CGLibDecShaderData* pData = m_pData;
    const unsigned char* pControl = programs + pData->m_controlOfs;
    const unsigned int* pInfo = reinterpret_cast<const unsigned int*>(reinterpret_cast<const unsigned char*>(pData) +
                                                                      pData->m_shaderInfoTblOfs);
    const CGLibDecShaderCode* pCode = reinterpret_cast<const CGLibDecShaderCode*>(
        reinterpret_cast<const unsigned char*>(pData) + pData->m_codeTblOfs);
    for (int i = 0; i < m_shaderNum; i++, pInfo += 2, pCode++) {
        if (!m_pShaders[i].setupProgram(reinterpret_cast<const unsigned char*>(m_pData) + *pInfo,
                                        pData->m_codeOfs + pCode->m_codeOfs, pControl + pCode->m_controlOfs, pool)) {
            return false;
        }
    }
    return true;
}

bool CGLibDecShader::setupDataShader(bool flag) {
    const CGLibDecShaderData* pData = m_pData;
    const unsigned int* pInfo = reinterpret_cast<const unsigned int*>(reinterpret_cast<const unsigned char*>(pData) +
                                                                      pData->m_shaderInfoTblOfs);
    if (pData->m_version == 0x1002) {
        // the original builds these with no pool: their code address is read from a null pool
        for (int i = 0; i < m_shaderNum; i++, pInfo += 2) {
            const unsigned char* pShader = reinterpret_cast<const unsigned char*>(m_pData) + *pInfo;
            if (!m_pShaders[i].setupProgram(pShader, 0, pShader, nullptr)) {
                return false;
            }
        }
        return true;
    }
    const unsigned char* pCodeData = reinterpret_cast<const unsigned char*>(pData) + pData->m_codeOfs;
    if (flag) {
        unsigned int size = pData->m_codeSize + 0x800;
        size = size + (0x1000 - size % 0x1000) % 0x1000;
        m_pAllocBuff = mtl::MemManager::allocate(CGLibMemHandle::s_hMemHandle, size, 0x1000, "no name", 0);
        memcpy(m_pAllocBuff, pCodeData, pData->m_codeSize);
        m_memPool.setupBuffer(m_pAllocBuff, size);
    } else {
        unsigned int size = pData->m_codeSize;
        size = size + (0x1000 - size % 0x1000) % 0x1000;
        m_memPool.setupBuffer(const_cast<unsigned char*>(pCodeData), size);
    }
    const unsigned char* pControl = reinterpret_cast<const unsigned char*>(m_pData) + pData->m_controlOfs;
    const CGLibDecShaderCode* pCode = reinterpret_cast<const CGLibDecShaderCode*>(
        reinterpret_cast<const unsigned char*>(m_pData) + pData->m_codeTblOfs);
    for (int i = 0; i < m_shaderNum; i++, pInfo += 2, pCode++) {
        if (!m_pShaders[i].setupProgram(reinterpret_cast<const unsigned char*>(m_pData) + *pInfo, pCode->m_codeOfs,
                                        pControl + pCode->m_controlOfs, &m_memPool)) {
            return false;
        }
    }
    return true;
}

void CGLibShader::createShader(const unsigned char* data, unsigned int codeOfs, const unsigned char* control,
                               CGLibVtlMemPool* pool, CGLibShderType type) {
    releaseProgram();
    setupProgram(data, codeOfs, control, pool);
}

void CGLibDecShader::changeMemPoolSetMem(const unsigned char* data, const unsigned char* programs,
                                         CGLibVtlMemPool* pool) {
    const CGLibDecShaderData* pData = reinterpret_cast<const CGLibDecShaderData*>(data);
    m_pData = pData;
    const unsigned char* pControl = programs + pData->m_controlOfs;
    const unsigned int* pInfo = reinterpret_cast<const unsigned int*>(data + pData->m_shaderInfoTblOfs);
    const CGLibDecShaderCode* pCode = reinterpret_cast<const CGLibDecShaderCode*>(data + pData->m_codeTblOfs);
    for (int i = 0; i < m_shaderNum; i++, pInfo += 2, pCode++) {
        m_pShaders[i].setupProgram(reinterpret_cast<const unsigned char*>(m_pData) + *pInfo,
                                   pData->m_codeOfs + pCode->m_codeOfs, pControl + pCode->m_controlOfs, pool);
    }
}

unsigned int CGLibDecShader::getDeclarationMax() const {
    return m_pData->m_declNum;
}

unsigned int CGLibDecShader::getDeclarationOfs(const char* name) const {
    const CGLibDecShaderData* pData = m_pData;
    int num = pData->m_declNum;
    const CGLibDecShaderDecl* pDecl = reinterpret_cast<const CGLibDecShaderDecl*>(
        reinterpret_cast<const unsigned char*>(pData) + pData->m_declOfs);
    for (int i = 0; i < num; i++, pDecl++) {
        if (strcmp(name, reinterpret_cast<const char*>(pData) + pDecl->m_nameOfs) == 0) {
            return i;
        }
    }
    return -1;
}

CGLibDecShdExtTbl::CGLibDecShdExtTbl() {
    m_current = 0;
    m_pTbl = nullptr;
    m_pDecShader = nullptr;
}

void CGLibDecShdExtTbl::setTbl(unsigned char* pTbl) {
    m_pTbl = pTbl;
}

void CGLibDecShader::setDeclarationIdx(unsigned int ofs, unsigned int idx) {
    if (ofs != static_cast<unsigned int>(-1) && ofs < static_cast<unsigned int>(m_pData->m_declNum)) {
        const CGLibDecShaderDecl& decl = reinterpret_cast<const CGLibDecShaderDecl*>(
            reinterpret_cast<const unsigned char*>(m_pData) + m_pData->m_declOfs)[ofs];
        m_current -= m_pDeclValues[ofs] * decl.m_step;
        if (idx <= 1) {
            m_pDeclValues[ofs] = 0;
        } else if (decl.m_valueNum < idx) {
            m_pDeclValues[ofs] = decl.m_valueNum - 1;
            m_current += m_pDeclValues[ofs] * decl.m_step;
        } else {
            m_pDeclValues[ofs] = idx - 1;
            m_current += m_pDeclValues[ofs] * decl.m_step;
        }
    }
}

void CGLibDecShdExtTbl::setDeclarationIdx(unsigned int ofs, unsigned int idx) {
    if (ofs != static_cast<unsigned int>(-1) && ofs < static_cast<unsigned int>(m_pDecShader->m_pData->m_declNum)) {
        const CGLibDecShaderDecl& decl = reinterpret_cast<const CGLibDecShaderDecl*>(
            reinterpret_cast<const unsigned char*>(m_pDecShader->m_pData) + m_pDecShader->m_pData->m_declOfs)[ofs];
        m_current -= m_pTbl[ofs] * decl.m_step;
        if (idx <= 1) {
            m_pTbl[ofs] = 0;
        } else if (decl.m_valueNum < idx) {
            m_pTbl[ofs] = decl.m_valueNum - 1;
            m_current += m_pTbl[ofs] * decl.m_step;
        } else {
            m_pTbl[ofs] = idx - 1;
            m_current += m_pTbl[ofs] * decl.m_step;
        }
    }
}

void CGLibDecShdExtTbl::setObj(CGLibDecShader* pDecShader) {
    m_pDecShader = pDecShader;
    int num = pDecShader->getDeclarationMax();
    for (int i = 0; i < num; i++) {
        m_pTbl[i] = 0;
    }
    m_current = 0;
}

}  // namespace grlib

namespace grlib {

void CGLibRenderTarget::setRenderTarget() {
    float width = m_width;
    float height = m_height;
    LibMainStateViewPort viewport = {0.0f, 0.0f, width, height, 0.0f, 1.0f};
    CGLibState::setViewport(viewport);
    CGLibState::beginRegisterRenderTarget();
    CGLibState::setRegisterRenderTarget(m_colorBuffer, (GrlMrtType)0);
    CGLibState::endRegisterRenderTarget();
}

void CGLibRenderTarget::setRenderTarget(CGLibRenderTarget& target1) {
    float width = m_width;
    float height = m_height;
    LibMainStateViewPort viewport = {0.0f, 0.0f, width, height, 0.0f, 1.0f};
    CGLibState::setViewport(viewport);
    CGLibState::beginRegisterRenderTarget();
    CGLibState::setRegisterRenderTarget(m_colorBuffer, (GrlMrtType)0);
    CGLibState::setRegisterRenderTarget(target1, (GrlMrtType)1);
    CGLibState::endRegisterRenderTarget();
}

void CGLibRenderTarget::setRenderTarget(CGLibRenderTarget& target1, CGLibRenderTarget& target2) {
    float width = m_width;
    float height = m_height;
    LibMainStateViewPort viewport = {0.0f, 0.0f, width, height, 0.0f, 1.0f};
    CGLibState::setViewport(viewport);
    CGLibState::beginRegisterRenderTarget();
    CGLibState::setRegisterRenderTarget(m_colorBuffer, (GrlMrtType)0);
    CGLibState::setRegisterRenderTarget(target1, (GrlMrtType)1);
    CGLibState::setRegisterRenderTarget(target2, (GrlMrtType)2);
    CGLibState::endRegisterRenderTarget();
}

void CGLibRenderTarget::setRenderTarget(CGLibDepthBuffer& depth) {
    float width = m_width;
    float height = m_height;
    LibMainStateViewPort viewport = {0.0f, 0.0f, width, height, 0.0f, 1.0f};
    CGLibState::setViewport(viewport);
    CGLibState::beginRegisterRenderTarget();
    CGLibState::setRegisterRenderTarget(m_colorBuffer, (GrlMrtType)0);
    CGLibState::setRegisterDepthTarget(depth);
    CGLibState::endRegisterRenderTarget();
}

void CGLibRenderTarget::setRenderTarget(CGLibDepthBuffer& depth, CGLibRenderTarget& target1) {
    float width = m_width;
    float height = m_height;
    LibMainStateViewPort viewport = {0.0f, 0.0f, width, height, 0.0f, 1.0f};
    CGLibState::setViewport(viewport);
    CGLibState::beginRegisterRenderTarget();
    CGLibState::setRegisterRenderTarget(m_colorBuffer, (GrlMrtType)0);
    CGLibState::setRegisterRenderTarget(target1, (GrlMrtType)1);
    CGLibState::setRegisterDepthTarget(depth);
    CGLibState::endRegisterRenderTarget();
}

void CGLibRenderTarget::setRenderTarget(CGLibDepthBuffer& depth, CGLibRenderTarget& target1, CGLibRenderTarget& target2) {
    float width = m_width;
    float height = m_height;
    LibMainStateViewPort viewport = {0.0f, 0.0f, width, height, 0.0f, 1.0f};
    CGLibState::setViewport(viewport);
    CGLibState::beginRegisterRenderTarget();
    CGLibState::setRegisterRenderTarget(m_colorBuffer, (GrlMrtType)0);
    CGLibState::setRegisterRenderTarget(target1, (GrlMrtType)1);
    CGLibState::setRegisterRenderTarget(target2, (GrlMrtType)2);
    CGLibState::setRegisterDepthTarget(depth);
    CGLibState::endRegisterRenderTarget();
}

void CGLibRenderTarget::setRenderTargetImpl(CGLibRenderTarget** targets, unsigned long count, CGLibDepthBuffer* depth) {
    float width = m_width;
    float height = m_height;
    LibMainStateViewPort viewport = {0.0f, 0.0f, width, height, 0.0f, 1.0f};
    CGLibState::setViewport(viewport);
    CGLibState::beginRegisterRenderTarget();
    CGLibState::setRegisterRenderTarget(m_colorBuffer, (GrlMrtType)0);
    for (unsigned long i = 0; i < count; i++) {
        CGLibState::setRegisterRenderTarget(*targets[i], (GrlMrtType)(i + 1));
    }
    if (depth != nullptr) {
        CGLibState::setRegisterDepthTarget(*depth);
    }
    CGLibState::endRegisterRenderTarget();
}

CGLibRenderArrayCubeMap::CGLibRenderArrayCubeMap() {
    m_pColorBuffers = nullptr;
    m_isSetup = false;
    m_width = 0;
    m_height = 0;
    m_mipNum = 0;
    m_arrayNum = 0;
}

CGLibRenderArrayCubeMap::~CGLibRenderArrayCubeMap() {
    releaseWork();
}

void CGLibRenderArrayCubeMap::releaseWork() {
    unsigned int num = (m_mipNum * m_arrayNum + m_mipNum) * 6;
    for (unsigned int i = 0; i < num; i++) {
        m_pColorBuffers[i].~CGLibColorBuffer();
    }
    if (m_pColorBuffers != nullptr) {
        mtl::MemManager::deallocate(m_pColorBuffers, 0, false);
        m_pColorBuffers = nullptr;
    }
    m_texture.delayRelease();
    m_isSetup = false;
    m_width = 0;
    m_height = 0;
    m_mipNum = 0;
    m_arrayNum = 0;
}

void CGLibRenderArrayCubeMap::setMipmapRenderTarget(GrlCubeMapFace face, unsigned int mip, unsigned int index) {
    CGLibColorBuffer& buffer = m_pColorBuffers[face * (m_mipNum * m_arrayNum + m_mipNum) + index * m_mipNum + mip];
    float width = buffer.m_width;
    float height = buffer.m_height;
    LibMainStateViewPort viewport = {0.0f, 0.0f, width, height, 0.0f, 1.0f};
    CGLibState::setViewport(viewport);
    CGLibState::beginRegisterRenderTarget();
    CGLibState::setRegisterRenderTarget(buffer, (GrlMrtType)0);
    CGLibState::endRegisterRenderTarget();
}


CGLibRenderTarget::CGLibRenderTarget() {
    m_width = 0;
    m_height = 0;
    m_isSetup = false;
    // Switch 2 stores the base's texture pointer again here (0x71008DB160 +0x5C)
    m_pTexture = &m_texture;
    m_mipNum = 0;
    memset(m_mipWork, 0, sizeof(m_mipWork));
}

CGLibRenderTarget::~CGLibRenderTarget() {
    releaseWork();
    for (int i = 0; i < 6; i++) {
        m_mipTextures[i].delayRelease();
    }
    m_mipNum = 0;
}

void CGLibRenderTarget::releaseWork() {
    m_colorBuffer.release();
    m_texture.delayRelease();
    m_isSetup = false;
}

void CGLibRenderTarget::release() {
    releaseWork();
}

void CGLibRenderTarget::releaseTexture() {
    releaseWork();
    m_width = 0;
    m_height = 0;
}

void CGLibRenderTarget::fn_71008DD180(unsigned int width, unsigned int height) {
    m_width = width;
    m_height = height;
    m_colorBuffer.m_width = width;
    m_colorBuffer.m_height = height;
}

CGLibColorBuffer::CGLibColorBuffer() : m_flags(0) {}

CGLibColorBuffer::~CGLibColorBuffer() {
    release();
}

bool CGLibColorBuffer::fn_71008E1A00() const {
    return m_option != 0;
}

CGLibDepthBuffer::CGLibDepthBuffer() {
    m_flags = 0;
    m_dataSize = 0;
    m_pStorage = nullptr;
    m_pData = nullptr;
}

inline void CGLibDepthBuffer::delayRelease() {
    unsigned int flags = m_flags;
    if ((flags & 3) == 0) {
        return;
    }
    void* mem = (flags & 2) ? m_pData : nullptr;
    m_pData = nullptr;
    m_dataSize = 0;
    NVNtexture* texture = (flags & 1) ? m_pNvnTexture : nullptr;
    m_flags = flags & ~3;
    ::grlib::context::CGLibSystemContext::sys()->releaseDelayTexture(texture, mem, -1, -1);
}

CGLibDepthTarget::CGLibDepthTarget() {
    m_isSetup = false;
    m_width = 0;
    m_height = 0;
    m_pDepthBuffer = &m_depthBuffer;
    m_pSubTexture = &m_subTexture;
    m_pTexture = &m_texture;
    m_mipNum = 0;
    memset(m_mipWork, 0, sizeof(m_mipWork));
}

CGLibDepthTarget::~CGLibDepthTarget() {
    releaseWork();
    for (int i = 0; i < 6; i++) {
        m_mipDepthBuffers[i].delayRelease();
        m_mipSubTextures[i].delayRelease();
        m_mipTextures[i].delayRelease();
    }
    m_mipNum = 0;
}

void CGLibDepthTarget::releaseWork() {
    m_depthBuffer.delayRelease();
    m_subTexture.delayRelease();
    m_texture.delayRelease();
    m_isSetup = false;
}

void CGLibDepthTarget::release() {
    releaseWork();
}

void CGLibDepthTarget::setTextureInfo(float width, float height, GrlDepthFormat format, bool flag, unsigned int offset) {
    fn_71008DF5E0(width, height, 0, format, flag, offset);
}

void CGLibDepthTarget::releaseTexture() {
    releaseWork();
    m_width = 0;
    m_height = 0;
}

void CGLibDepthTarget::clearDepth(bool flag) {
    CGLibDepthCtl::clearDepthBuffer(*m_pDepthBuffer, flag);
}

void CGLibDepthTarget::setRenderTarget() {
    float width = m_width;
    float height = m_height;
    LibMainStateViewPort viewport = {0.0f, 0.0f, width, height, 0.0f, 1.0f};
    CGLibState::setViewport(viewport);
    CGLibState::beginRegisterRenderTarget();
    CGLibState::setRegisterDepthTarget(*m_pDepthBuffer);
    CGLibState::endRegisterRenderTarget();
}

void CGLibDepthTarget::fn_71008E07D0(unsigned int width, unsigned int height) {
    m_width = width;
    m_height = height;
    m_depthBuffer.m_width = width;
    m_depthBuffer.m_height = height;
}

CGLibRenderCubeMapMipMap::CGLibRenderCubeMapMipMap() {
    m_width = 0.0f;
    m_height = 0.0f;
    m_mipNum = 0;
    m_isSetup = false;
}

void CGLibRenderCubeMapMipMap::setRenderTarget(GrlCubeMapFace face, unsigned int mip) {
    CGLibColorBuffer& buffer = m_colorBuffers[face][mip];
    float width = buffer.m_width;
    float height = buffer.m_height;
    LibMainStateViewPort viewport = {0.0f, 0.0f, width, height, 0.0f, 1.0f};
    CGLibState::setViewport(viewport);
    CGLibState::beginRegisterRenderTarget();
    CGLibState::setRegisterRenderTarget(buffer, (GrlMrtType)0);
    CGLibState::endRegisterRenderTarget();
}


CGLibRenderVolume::CGLibRenderVolume() {
    m_width = 0;
    m_height = 0;
    m_depth = 0;
    // Switch 2 stores the base's texture pointer again here (0x71008DEA90 +0x20)
    m_pTexture = &m_texture;
    m_pColorBuffers = nullptr;
    m_isSetup = false;
}

CGLibRenderVolume::~CGLibRenderVolume() {
    releaseWork();
}

void CGLibRenderVolume::setRenderTarget(unsigned int slice, CGLibRenderVolume& other) {
    float width = m_width;
    float height = m_height;
    LibMainStateViewPort viewport = {0.0f, 0.0f, width, height, 0.0f, 1.0f};
    CGLibState::setViewport(viewport);
    CGLibState::beginRegisterRenderTarget();
    CGLibState::setRegisterRenderTarget(m_pColorBuffers[slice], (GrlMrtType)0);
    CGLibState::setRegisterRenderTarget(other.m_pColorBuffers[slice], (GrlMrtType)1);
    CGLibState::endRegisterRenderTarget();
}

void CGLibRenderVolume::releaseWork() {
    for (unsigned int i = 0; i < m_depth; i++) {
        m_pColorBuffers[i].~CGLibColorBuffer();
    }
    if (m_pColorBuffers != nullptr) {
        mtl::MemManager::deallocate(m_pColorBuffers, 0, false);
        m_pColorBuffers = nullptr;
    }
    m_texture.delayRelease();
    m_isSetup = false;
    m_width = 0;
    m_height = 0;
    m_depth = 0;
}

inline void CGLibTexture::getVolumePixelSize(unsigned int& size, unsigned int& align, unsigned int width,
                                            unsigned int height, unsigned int depth, GrlSurfaceFormat format) {
    NVNtextureBuilder builder;
    nvnTextureBuilderSetDefaults(&builder);
    nvnTextureBuilderSetDevice(&builder, &CGLibManager::sys()->m_device);
    nvnTextureBuilderSetTarget(&builder, NVN_TEXTURE_TARGET_3D);
    nvnTextureBuilderSetFormat(&builder, static_cast<NVNformat>(format));
    nvnTextureBuilderSetSize3D(&builder, width, height, depth);
    nvnTextureBuilderSetFlags(&builder, 0xC);
    size = nvnTextureBuilderGetStorageSize(&builder);
    align = nvnTextureBuilderGetStorageAlignment(&builder);
}

inline void CGLibTexture::createVolumeTextureBuff(CGLibTextureBuffer& buffer, unsigned int width, unsigned int height,
                                                 unsigned int depth, GrlSurfaceFormat format) {
    buffer.release();
    unsigned int size;
    unsigned int align;
    getVolumePixelSize(size, align, width, height, depth, format);
    buffer.m_pData = static_cast<unsigned char*>(
        mtl::MemManager::allocate(CGLibMemHandle::s_hPxlHandle, size, align, "no name", 0));
    buffer.m_dataSize = size;
    buffer.m_flags |= 2;
    context::CGLibSystemContext* ctx = context::CGLibSystemContext::sys();
    CGLibTexture_plf::setupVolumeTextureBuff(buffer, width, height, depth, format, ctx->m_pixelPool,
                                             buffer.m_pData - static_cast<unsigned char*>(ctx->m_pixelPool.m_pBuffer));
}

inline void CGLibTexture::createVolumeTextureBuff(CGLibTextureBuffer& buffer, unsigned int width, unsigned int height,
                                                 unsigned int depth, GrlSurfaceFormat format, unsigned int offset) {
    buffer.release();
    unsigned int size;
    unsigned int align;
    getVolumePixelSize(size, align, width, height, depth, format);
    buffer.m_dataSize = size;
    context::CGLibSystemContext* ctx = context::CGLibSystemContext::sys();
    CGLibTexture_plf::setupVolumeTextureBuff(buffer, width, height, depth, format, ctx->m_pixelResPool,
                                             ctx->getPixelResAreaOffset(offset));
}

void CGLibRenderVolume::setTextureInfo(float width, float height, float depth, GrlSurfaceFormat format, bool flag,
                                       unsigned int offset) {
    releaseWork();
    m_isSetup = flag;
    m_width = width;
    m_height = height;
    m_depth = depth;
    m_pColorBuffers = static_cast<CGLibColorBuffer*>(mtl::MemManager::allocate(
        CGLibMemHandle::s_hMemHandle, m_depth * sizeof(CGLibColorBuffer), 0x10, "no name", 0));
    for (unsigned int i = 0; i < m_depth; i++) {
        new (&m_pColorBuffers[i]) CGLibColorBuffer();
    }
    if (flag) {
        CGLibTexture::createVolumeTextureBuff(m_texture, m_width, m_height, m_depth, format, offset);
    } else {
        CGLibTexture::createVolumeTextureBuff(m_texture, m_width, m_height, m_depth, format);
    }
    CGLibTexture::createVolumeColorTextureBuff(m_pColorBuffers, m_texture, m_width, m_height, m_depth, format);
}

// out of line on Switch 2 (0x71008DEF40, after its caller)
void CGLibTexture::createVolumeColorTextureBuff(CGLibColorBuffer* buffers, CGLibTextureBuffer& texture,
                                                unsigned int width, unsigned int height, unsigned int depth,
                                                GrlSurfaceFormat format) {
    // the first view takes a layer count of 0 (the original passes 0 for slice 0, 1 for the others)
    unsigned int layerNum = 0;
    for (unsigned int i = 0; i < depth; i++) {
        CGLibColorBuffer& buffer = buffers[i];
        buffer.release();
        buffer.m_pNvnTexture = texture.m_pNvnTexture;
        nvnTextureViewSetDefaults(&buffer.m_view);
        nvnTextureViewSetFormat(&buffer.m_view, static_cast<NVNformat>(format));
        nvnTextureViewSetTarget(&buffer.m_view, NVN_TEXTURE_TARGET_3D);
        nvnTextureViewSetLayers(&buffer.m_view, i, layerNum);
        layerNum = 1;
        buffer.m_width = width;
        buffer.m_height = height;
        buffer.m_level = 0;
        buffer.m_option = 0;
        buffer.m_layer = i;
        buffer.m_format = format;
        buffer.m_flags = 1;
    }
}

CGLibRenderCubeMapMipMap::~CGLibRenderCubeMapMipMap() {
    releaseWork();
}

void CGLibRenderCubeMapMipMap::releaseWork() {
    for (int face = 0; face < 6; face++) {
        for (int mip = 0; mip < 16; mip++) {
            m_colorBuffers[face][mip].release();
        }
    }
    m_mipNum = 0;
    m_texture.delayRelease();
    m_isSetup = false;
}

void CGLibTextureBuffer::delayRelease() {
    unsigned int flags = m_flags;
    if ((flags & 3) == 0) {
        return;
    }
    void* mem = (flags & 2) ? m_pData : nullptr;
    m_pData = nullptr;
    m_dataSize = 0;
    NVNtexture* texture = (flags & 1) ? m_pNvnTexture : nullptr;
    m_flags = flags & ~3;
    ::grlib::context::CGLibSystemContext::sys()->releaseDelayTexture(texture, mem, m_textureId, m_samplerId);
    m_textureId = -1;
    m_samplerId = -1;
    m_memPool.delayRelease();
}

CGLibTextureBuffer::CGLibTextureBuffer() {
    m_flags = 0;
    m_pData = nullptr;
    m_dataSize = 0;
    m_textureId = -1;
    m_samplerId = -1;
    m_pStorage = nullptr;
    m_pNvnTexture = nullptr;
}

CGLibTextureBuffer::~CGLibTextureBuffer() {
    release();
}

void CGLibTextureBuffer::release() {
    if (m_flags & 2) {
        if (m_pData != nullptr) {
            mtl::MemManager::deallocate(m_pData, 0, false);
            m_pData = nullptr;
        }
    } else {
        m_pData = nullptr;
    }
    m_dataSize = 0;
    m_pStorage = nullptr;
    if (m_flags & 1) {
        ::grlib::context::CGLibSystemContext::sys()->fn_71008EAF50(m_pNvnTexture);
    }
    m_memPool.release();
    if (m_flags & 3) {
        if (m_textureId != -1) {
            ::grlib::context::CGLibSystemContext::sys()->m_texDescriptor.freeID(m_textureId);
            m_textureId = -1;
        }
        if (m_samplerId != -1) {
            ::grlib::context::CGLibSystemContext::sys()->m_texDescriptor.freeID(m_samplerId);
            m_samplerId = -1;
        }
    } else {
        m_textureId = -1;
        m_samplerId = -1;
    }
    m_flags &= ~3;
}


}  // namespace grlib
