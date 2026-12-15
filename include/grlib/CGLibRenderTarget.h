#ifndef GRLIB_CGLIBRENDERTARGET_H
#define GRLIB_CGLIBRENDERTARGET_H

#include "nvn/nvn.h"

#include "grlib/GrlTypes.h"
#include "grlib/CGLibTextureBuffer.h"

namespace mm { struct Col4; }

namespace grlib {

// a colour buffer: the NVN texture drawing writes and the view CGLibState::setRegisterRenderTarget binds (the field
// names are not the original's; the size is not known, 0x40 is what its users prove)
class CGLibColorBuffer {
public:
    // Switch 2 builds the constructor and destructor out of line (0x71008E19E0, 0x71008E19F0: CGLibUniBaseUtility's
    // unit; the render targets call them). The name of release is not the original's
    CGLibColorBuffer();
    ~CGLibColorBuffer();
    void release() { m_flags &= ~1; }
    // unsigned short: CGLibDepthCtl's clears zero-extend what they return
    unsigned short getWidth() const;
    unsigned short getHeight() const;
    // SW2 (0x71008E1A00, CGLibUniBaseUtility's unit, between the destructor and CGLibDepthBuffer's constructor):
    // whether m_option is set; CGLibState::setRegisterRenderTarget raises the context's m_registerFlag on it
    bool fn_71008E1A00() const;

    GrlSurfaceFormat m_format;  // 0x00: the render targets' setTextureInfo store the texture's format here
    unsigned short m_width;   // 0x04
    unsigned short m_height;  // 0x06
    // SW2: a byte, the next byte holds the texture's m_option (CGLibRenderTarget::setTextureInfo 0x71008DC640
    // strb 0x8/0x9; createArrayCubemapColorTextureBuff 0x71008DA980 clears both)
    unsigned char m_level;    // 0x08: the mip level its view selects (CGLibRenderCubeMapMipMap::setTextureInfo)
    unsigned char m_option;   // 0x09: the texture's m_option (the name is the texture field's)
    unsigned short m_layer;   // 0x0A: the layer (cube face) its view selects
    unsigned int m_flags;     // 0x0C: 1 = set up (cleared by release)
    NVNtextureView m_view;  // 0x10
    const NVNtexture* m_pNvnTexture;  // 0x38
};

// a depth buffer (the field name is not the original's; the size is not known)
class CGLibDepthBuffer {
public:
    void invalidate();
    // unsigned short: CGLibDepthCtl's clears zero-extend what they return
    unsigned short getWidth() const;
    unsigned short getHeight() const;
    GrlDepthFormat getFormat() const;
    // frees the texture and the memory it owns (1.0.0 names it; 3.0.1's callers inline it)
    void release();

    GrlDepthFormat m_format;  // 0x00 (CGLibTexture_plf::setupDepthBuff)
    unsigned short m_width;   // 0x04
    unsigned short m_height;  // 0x06
    // SW2: the flags are a halfword at 0xA (CGLibDepthTarget::releaseWork 0x71008DF490 ldrh/strh 0x1A, the
    // constructor 0x71008E1A10 strh 0xA)
    // 0x08: setupDepthBuff zeroes it with the flags (one word store); CGLibTextureBuffer keeps its depth at the same
    // offset (the name is not the original's)
    unsigned short m_depth;
    unsigned short m_flags;   // 0x0A: 1 = texture initialized, 2 = owns m_pData
    unsigned char pad_C[0x4];
    NVNtexture* m_pNvnTexture;  // 0x10: from CGLibSystemContext::m_textureAlloc
    void* m_pStorage;           // 0x18: the texture's memory (pool memory + offset)
    void* m_pData;              // 0x20
    // the memory as bytes, for the texture views of it (CGLibTexture::createDepthStencilTextureBuff; the name is not the original's)
    unsigned char* getData() const { return static_cast<unsigned char*>(m_pData); }
    unsigned int m_dataSize;    // 0x28

    // CGLibDepthTarget's constructor and destructor inline these (the name delayRelease is not the original's;
    // CGLibTextureBuffer::delayRelease without the ids and the memory pool)
    // SW2 builds the constructor out of line (fn_71008E1A10, CGLibUniBaseUtility's unit)
    CGLibDepthBuffer();
    ~CGLibDepthBuffer() { release(); }
    // defined inline in CGLibUniBaseUtility.cpp, its only user
    void delayRelease();
};

// the render targets' base: DrPixlMan calls its setColorInvalidate on its CGLibRenderTarget objects (that
// CGLibRenderTarget derives from it is inferred from those calls); every render target's constructor starts with
// a texture and a pointer to it (the field names are not the original's)
class CGLibRenderTargetBase {
public:
    CGLibRenderTargetBase() : m_pTexture(&m_texture) {}
    void setColorInvalidate();

    CGLibTextureBuffer m_texture;    // 0x00
    CGLibTextureBuffer* m_pTexture;  // 0x70: &m_texture
};

// a cube map array's render target: 6 faces x (m_arrayNum + 1) x m_mipNum colour buffers (the field names are
// not the original's)
class CGLibRenderArrayCubeMap : public CGLibRenderTargetBase {
public:
    CGLibRenderArrayCubeMap();
    ~CGLibRenderArrayCubeMap();
    void releaseWork();
    void setMipmapRenderTarget(GrlCubeMapFace face, unsigned int mip, unsigned int index);

    CGLibColorBuffer* m_pColorBuffers;  // 0x78
    bool m_isSetup;                     // 0x80: cleared by releaseWork
    unsigned int m_width;               // 0x84
    unsigned int m_height;              // 0x88
    unsigned int m_mipNum;              // 0x8C
    unsigned int m_arrayNum;            // 0x90
};

// a render target: the colour buffers drawing goes to (the field names are not the original's)
class CGLibRenderTarget : public CGLibRenderTargetBase {
public:
    CGLibRenderTarget();
    ~CGLibRenderTarget();
    // frees the textures once the GPU is done with them; releaseTexture also forgets the size
    void releaseWork();
    void release();
    void releaseTexture();
    // Switch 2 only (0x71008DD180; CGLibSystemContext::fn_71008EA540 calls it on its two render targets): sets the
    // target's and its colour buffer's size without touching the textures (placeholder name)
    void fn_71008DD180(unsigned int width, unsigned int height);
    // the texture's size and format, its pixels at offset in the pool (the parameter names are not the original's)
    void setTextureInfo(float width, float height, GrlSurfaceFormat format, bool flag, unsigned int offset);
    // setTextureInfo's body, with a sample count: setTextureInfo passes 0; nonzero builds a 2D multisample
    // texture (texture builder target 5, its samples set to this count). Switch 2 only (0x71008DB620); the name
    // is a placeholder and the parameter names are not the original's
    void fn_71008DB620(float width, float height, int samples, GrlSurfaceFormat format, bool flag,
                       unsigned int offset);
    // makes texture's memory this target's texture (DrPixlMan::captureMainFrameBuffer's frame copy)
    void setTextureInfo(CGLibTextureBuffer& texture);
    // makes this target current, with up to two more (the other colour buffers)
    void setRenderTarget();
    void setRenderTarget(CGLibRenderTarget& target1);
    void setRenderTarget(CGLibRenderTarget& target1, CGLibRenderTarget& target2);
    // makes this target current with the depth buffer
    void setRenderTarget(CGLibDepthBuffer& depth);
    void setRenderTarget(CGLibDepthBuffer& depth, CGLibRenderTarget& target1);
    void setRenderTarget(CGLibDepthBuffer& depth, CGLibRenderTarget& target1, CGLibRenderTarget& target2);
    // makes this target current with count more targets (MRT 1..count) and an optional depth buffer
    void setRenderTargetImpl(CGLibRenderTarget** targets, unsigned long count, CGLibDepthBuffer* depth);
    // clears the colour buffer's masked channels to color
    void clearTexture(const mm::Col4& color, GrlClaerMask mask);
    // clears the colour buffer's masked channels to the integer values
    void clearIntTexture(const int* values, GrlClaerMask mask);

    CGLibColorBuffer m_colorBuffer;  // 0x78
    bool m_isSetup;                  // 0xB8: cleared by releaseWork
    unsigned int m_width;  // 0xBC
    unsigned int m_height;  // 0xC0
    // one entry of the cache of pool-resident textures setTextureInfo keeps in m_mipTextures (the names are not the
    // original's; the layout is what setTextureInfo compares and stores)
    struct MipWork {
        unsigned short m_width;   // 0x0
        unsigned short m_height;  // 0x2
        short m_age;              // 0x4: setTextureInfo calls since last use, at most 10
        unsigned int m_offset;    // 0x8: the pool offset the texture was made at
        GrlSurfaceFormat m_format;  // 0xC
    };

    // 0xC4: bit i = m_mipWork[i] / m_mipTextures[i] in use (setTextureInfo); cleared by the destructor
    unsigned short m_mipNum;
    unsigned char pad_c6[2];          // 0xC6
    MipWork m_mipWork[6];             // 0xC8: zeroed by the constructor
    CGLibTextureBuffer m_mipTextures[6];  // 0x128 (0x3C8 bytes: CGLibDisplay holds an array of two)
};

// a volume texture's render target: one colour buffer per slice (the field names are not the original's)
class CGLibRenderVolume : public CGLibRenderTargetBase {
public:
    CGLibRenderVolume();
    ~CGLibRenderVolume();
    void releaseWork();
    // a width x height x depth 3D texture with a colour buffer per slice; flag: its pixels are the pixel pool's
    // resident area at offset (the parameter names are not the original's)
    void setTextureInfo(float width, float height, float depth, GrlSurfaceFormat format, bool flag,
                        unsigned int offset);
    // makes the slice current, with the same slice of other as the second colour buffer
    void setRenderTarget(unsigned int slice, CGLibRenderVolume& other);

    CGLibColorBuffer* m_pColorBuffers;  // 0x78
    bool m_isSetup;                     // 0x80
    unsigned int m_width;               // 0x84
    unsigned int m_height;              // 0x88
    unsigned int m_depth;               // 0x8C
};

// a cube map's render target with mip levels: a colour buffer per face and level (the field names are not the
// original's)
class CGLibRenderCubeMapMipMap : public CGLibRenderTargetBase {
public:
    CGLibRenderCubeMapMipMap();
    ~CGLibRenderCubeMapMipMap();
    // the faces' size and format, the pixels at offset in the pool (the parameter names are not the original's)
    void setTextureInfo(float width, float height, GrlSurfaceFormat format, bool flag, unsigned int offset);
    void releaseWork();
    void setRenderTarget(GrlCubeMapFace face, unsigned int mip);

    CGLibColorBuffer m_colorBuffers[6][16];  // 0x78
    bool m_isSetup;                          // 0x1878
    unsigned int m_mipNum;                   // 0x187C
    float m_width;                           // 0x1880: setTextureInfo's width
    float m_height;                          // 0x1884: setTextureInfo's height
};

// a depth render target (the field names are not the original's; the layout is the constructor's and the
// destructor's)
class CGLibDepthTarget {
public:
    // out of line (CGLibUniBaseUtility's unit); CGLibDisplay's constructor and destructor call them
    CGLibDepthTarget();
    ~CGLibDepthTarget();
    void releaseWork();
    void release();
    // releaseWork and forgets the size (2.0.0 names it; CGLibDisplay's destructor and CGLibSystemContext::cleanup
    // call it)
    void releaseTexture();
    // Switch 2 only (0x71008E07D0; CGLibSystemContext::fn_71008EA540 calls it on its depth target): sets the
    // target's and its depth buffer's size without touching the textures (placeholder name)
    void fn_71008E07D0(unsigned int width, unsigned int height);
    // the depth buffer's size and format; flag: kept in the pool-resident cache at offset (the parameter names are
    // not the original's)
    void setTextureInfo(float width, float height, GrlDepthFormat format, bool flag, unsigned int offset);
    // new in Switch 2: setTextureInfo's body with a word before the format (setTextureInfo passes 0); what the word
    // selects is not known
    void fn_71008DF5E0(float width, float height, unsigned int, GrlDepthFormat format, bool flag, unsigned int offset);
    // clears the depth buffer (CGLibDepthCtl::clearDepthBuffer)
    void clearDepth(bool);
    // makes the depth buffer current, with no colour buffer
    void setRenderTarget();

    unsigned int m_width;   // 0x00
    unsigned int m_height;  // 0x04
    bool m_isSetup;         // 0x08: cleared by releaseWork
    CGLibDepthBuffer m_depthBuffer;      // 0x10
    CGLibTextureBuffer m_subTexture;     // 0x40
    CGLibTextureBuffer m_texture;        // 0xB0
    CGLibDepthBuffer* m_pDepthBuffer;    // 0x120: &m_depthBuffer
    CGLibTextureBuffer* m_pSubTexture;   // 0x128: &m_subTexture
    // 0x130: &m_texture, the texture DrMdoSetup::varStTex_StencilTex binds (DrPixlMan::getDepthObj's)
    CGLibTextureBuffer* m_pTexture;
    // one entry of the cache of pool-resident depth buffers setTextureInfo keeps in the m_mip arrays (the names are
    // not the original's; the layout is what setTextureInfo compares and stores)
    struct MipWork {
        unsigned short m_width;   // 0x0
        unsigned short m_height;  // 0x2
        short m_age;              // 0x4: setTextureInfo calls since last use, at most 10
        unsigned int m_offset;    // 0x8: the pool offset the buffer was made at
        GrlDepthFormat m_format;  // 0xC
    };

    // 0x138: bit i = m_mipWork[i] and the m_mip arrays' entry i in use (setTextureInfo); cleared by the destructor
    unsigned short m_mipNum;
    unsigned char pad_13a[2];            // 0x13A
    MipWork m_mipWork[6];                // 0x13C: zeroed by the constructor
    CGLibDepthBuffer m_mipDepthBuffers[6];     // 0x1A0
    // two arrays, not one [2][6]: the destructor destroys them from two base registers
    CGLibTextureBuffer m_mipSubTextures[6];    // 0x2C0
    CGLibTextureBuffer m_mipTextures[6];       // 0x560 (0x800 bytes: CGLibDisplay's memory pool follows at 0x800)
};

}  // namespace grlib

#endif
