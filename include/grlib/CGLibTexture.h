#ifndef GRLIB_CGLIBTEXTURE_H
#define GRLIB_CGLIBTEXTURE_H

#include "grlib/GrlTypes.h"

namespace grlib { class CGLibTextureBuffer; }
namespace grlib { class CGLibVtlMemPool; }
namespace grlib { class CGLibMemPool; }
namespace grlib { class CGLibDepthBuffer; }
namespace grlib { class CGLibColorBuffer; }

namespace grlib {

// where a texture's channels come from (the field names are not the original's; ptlib's material manager uses
// 0 and 1 for the constants and 2 to 5 for the image's red to alpha)
struct CGLibTexSwizzle {
    unsigned int r;
    unsigned int g;
    unsigned int b;
    unsigned int a;
};

// the end of an image file, its last 0x38 bytes: the image's size, target, format and levels are its last 0x20
// (the struct and field names are not the original's; the code reaches the fields from the struct's start)
struct CGLibTexImageFooter {
    unsigned char pad_0[0x10];
    unsigned int m_dataSize;  // 0x10: the bytes a memory pool over the image takes (createTextureImagePtrs)
    unsigned char pad_14[0x4];
    unsigned int m_width;     // 0x18
    unsigned int m_height;    // 0x1C
    unsigned int m_depth;     // 0x20
    unsigned int m_target;    // 0x24: NVNtextureTarget
    unsigned int m_format;    // 0x28: NVNformat
    unsigned int m_levels;    // 0x2C
    unsigned int m_version;   // 0x30
    unsigned int m_magic;     // 0x34
};

// the platform part: the NVN texture of a buffer, its storage at offset of pool, and its descriptor ids (the
// parameter names are not the original's)
class CGLibTexture_plf {
public:
    // a 2D texture of mip + 1 levels; flags 8/0x10 of the buffer make it depth/stencil, 0x20 linear, 4 adds the
    // display flag
    static void setupTextureBuff(CGLibTextureBuffer& buffer, unsigned int width, unsigned int height,
                                 unsigned int mip, GrlSurfaceFormat format, CGLibMemPool& pool, unsigned int offset);
    static void setupCubemapTextureBuff(CGLibTextureBuffer& buffer, unsigned int width, unsigned int height,
                                        unsigned int mip, GrlSurfaceFormat format, CGLibMemPool& pool,
                                        unsigned int offset);
    static void setupVolumeTextureBuff(CGLibTextureBuffer& buffer, unsigned int width, unsigned int height,
                                       unsigned int depth, GrlSurfaceFormat format, CGLibMemPool& pool,
                                       unsigned int offset);
    static void setupCubeMapTextureArrayBuff(CGLibTextureBuffer& buffer, unsigned int width, unsigned int height,
                                             unsigned int arrayNum, unsigned int mip, GrlSurfaceFormat format,
                                             CGLibMemPool& pool, unsigned int offset);
    // Switch 2: setupTextureBuff for a multisampled 2D texture (texture target 5) of samples samples, one level
    // (placeholder name; createDepthTextureBuff and fn_71008E0420 call it)
    static void fn_71008E2470(CGLibTextureBuffer& buffer, unsigned int width, unsigned int height,
                              unsigned int samples, GrlSurfaceFormat format, CGLibMemPool& pool, unsigned int offset);
    // a depth texture at offset of pool (1.0.0 names it; 3.0.1's callers inline it)
    static void setupDepthBuff(CGLibDepthBuffer& buffer, unsigned int width, unsigned int height,
                               GrlDepthFormat format, CGLibMemPool& pool, unsigned int offset);
    // Switch 2: setupDepthBuff for a multisampled depth texture (target 5) of samples samples; fn_71008E2C40 and
    // fn_71008E2F50 inline it (no symbol: the overload is inferred, the name follows setupDepthBuff)
    static void setupDepthBuff(CGLibDepthBuffer& buffer, unsigned int width, unsigned int height,
                               unsigned int samples, GrlDepthFormat format, CGLibMemPool& pool, unsigned int offset);
    // frees the buffer's descriptor ids, takes a texture id (and an image id when image is set) and binds the
    // texture to them (1.0.0 names it; 3.0.1's callers inline it)
    static void allocTextureID(CGLibTextureBuffer& buffer, bool image);
    // the cube map layer of each of the six faces (symbol name; holds 0, 1, 3, 2, 4, 5)
    static const int s_CubeMapFaceTable[6];
};

class CGLibTexture {
public:
    // buffer made from an image file's size bytes
    static int createTextureImagePtrs(CGLibTextureBuffer& buffer, const void* image, unsigned int size, bool flag,
                                      const CGLibTexSwizzle* swizzle, bool flag2);
    // buffer made from an image of two parts (DrResMdoSeamTexture::createHeightTexture; the parameter names are not
    // the original's)
    static void createMixTextureImagePtrs(CGLibTextureBuffer& buffer, const void* image, unsigned int size,
                                          unsigned int size2, bool flag, const CGLibTexSwizzle* swizzle, bool flag2);
    // buffer made from the size bytes at offset of pool's memory (DrResMdoTexList; the parameter names are not the
    // original's)
    static int createTextureImagePtrs(CGLibTextureBuffer& buffer, unsigned int size, CGLibVtlMemPool& pool,
                                      unsigned int offset, bool flag, const CGLibTexSwizzle* swizzle, bool flag2);
    // the buffer's image moved to offset of pool's memory (DrResMdoTexList). Switch 2 adds swizzle (x4: when
    // non-null its four u32 go to nvnTextureBuilderSetSwizzle, as in the overload below) and returns an int (3 when
    // the image footer's magic or version is wrong); DrResMdoTexList::changeMemTexList passes null
    static void changeTextureImagePtrs(CGLibTextureBuffer& buffer, unsigned int size, CGLibVtlMemPool& pool,
                                       unsigned int offset, const CGLibTexSwizzle* swizzle);
    // the buffer's image moved to new memory holding the same size bytes (DrResMdoSeamTexture::changeMemTexture).
    // Switch 2 adds swizzle (x3, read as four u32 when non-null); all five Switch 2 callers pass null
    static int changeTextureImagePtrs(CGLibTextureBuffer& buffer, const void* image, unsigned int size,
                                      const CGLibTexSwizzle* swizzle);
    // as changeTextureImagePtrs for an image of two parts (the parameter names are not the original's)
    static void changeMixTextureImagePtrs(CGLibTextureBuffer& buffer, const void* image, unsigned int size,
                                          unsigned int size2);
    // buffer made empty, width by height texels of the format
    static void createTextureBuff(CGLibTextureBuffer& buffer, unsigned int width, unsigned int height,
                                  GrlSurfaceFormat format);
    // the same in the pixel pool's resident area at offset (CGLibRenderTarget::setTextureInfo inlines it; the
    // overload follows createDepthBuff's pair, it has no symbol)
    static void createTextureBuff(CGLibTextureBuffer& buffer, unsigned int width, unsigned int height,
                                  GrlSurfaceFormat format, unsigned int offset);
    // the mip levels down to a 4x4 block for a width by height texture (0 below 2, at most 17)
    static unsigned int getMipMapCnt(unsigned int width, unsigned int height);
    // the texture's first texel, into pValue (the return type is not known)
    static void get1PixelTextureInfo(float* pValue, CGLibTextureBuffer& buffer);
    // the bytes and the alignment a width by height texture of the format takes (the parameter names are not the
    // original's)
    static void getDefPixelSize(unsigned int& size, unsigned int& align, unsigned int width, unsigned int height,
                                unsigned int mip, GrlSurfaceFormat format);
    // the same for a cube map array of arrayNum cubes (the parameter names are not the original's)
    static void getArrayCubePixelSize(unsigned int& size, unsigned int& align, unsigned int width, unsigned int height,
                                      unsigned int arrayNum, unsigned int mip, GrlSurfaceFormat format);
    // the same for a depth texture without mips (the parameter names are not the original's)
    static void getDepthPixelSize(unsigned int& size, unsigned int& align, unsigned int width, unsigned int height,
                                  GrlDepthFormat format);
    // Switch 2: the same for a multisampled depth texture of samples samples (no symbol: inlined in fn_71008E2C40 and
    // fn_71008E2F50; the overload is inferred)
    static void getDepthPixelSize(unsigned int& size, unsigned int& align, unsigned int width, unsigned int height,
                                  unsigned int samples, GrlDepthFormat format);
    // depth buffers of width by height texels: pixel memory of their own / the pixel pool's resident area at offset
    // (the parameter names are not the original's)
    static void createDepthBuff(CGLibDepthBuffer& buffer, unsigned int width, unsigned int height,
                                GrlDepthFormat format);
    static void createDepthBuff(CGLibDepthBuffer& buffer, unsigned int width, unsigned int height,
                                GrlDepthFormat format, unsigned int offset);
    // Switch 2: createDepthBuff for a multisampled depth buffer of samples samples (texture target 5; placeholder
    // name, createDepthTextureBuff calls it)
    static void fn_71008E2C40(CGLibDepthBuffer& buffer, unsigned int width, unsigned int height, unsigned int samples,
                              GrlDepthFormat format);
    // Switch 2: createDepthBuff on memory the caller owns (data, in the pixel pool; the buffer does not free it, no
    // flag 2). Placeholder name; fn_71008E0420 calls it
    static void fn_71008E3870(CGLibDepthBuffer& buffer, unsigned int width, unsigned int height, GrlDepthFormat format,
                              void* data);
    // Switch 2: createDepthBuff's resident overload for a multisampled buffer (placeholder name;
    // createDepthTextureBuff and createDepthStencilTextureBuff call it)
    static void fn_71008E2F50(CGLibDepthBuffer& buffer, unsigned int width, unsigned int height, unsigned int samples,
                              GrlDepthFormat format, unsigned int offset);
    // depth (multisampled when samples is not 0; Switch 2 added samples) and texture views of its memory: texture
    // flagged depth (0x8), stencil flagged stencil (0x10). The pixel pool's resident area at offset, or depth's own
    // pixel memory in the pixel pool. Names and order from 2.0.0 (0x71008B0B34..0x71008B0DE4);
    // CGLibDepthTarget::fn_71008DF5E0 calls them
    static void createDepthStencilTextureBuff(CGLibDepthBuffer& depth, CGLibTextureBuffer& texture,
                                              CGLibTextureBuffer& stencil, unsigned int width, unsigned int height,
                                              unsigned int samples, GrlDepthFormat format, unsigned int offset);
    static void createDepthTextureBuff(CGLibDepthBuffer& depth, CGLibTextureBuffer& texture, unsigned int width,
                                       unsigned int height, unsigned int samples, GrlDepthFormat format,
                                       unsigned int offset);
    static void createDepthStencilTextureBuff(CGLibDepthBuffer& depth, CGLibTextureBuffer& texture,
                                              CGLibTextureBuffer& stencil, unsigned int width, unsigned int height,
                                              unsigned int samples, GrlDepthFormat format);
    static void createDepthTextureBuff(CGLibDepthBuffer& depth, CGLibTextureBuffer& texture, unsigned int width,
                                       unsigned int height, unsigned int samples, GrlDepthFormat format);
    // a colour buffer over the texture's first level, a 2D view of width by height texels (the render targets'
    // setTextureInfo inline it; the name is not the original's, it follows createArrayCubemapColorTextureBuff)
    static void createColorTextureBuff(CGLibColorBuffer* buffer, CGLibTextureBuffer& texture, unsigned int width,
                                       unsigned int height, GrlSurfaceFormat format);
    // a 3D texture's bytes and alignment, the texture made from own pixel memory / the pixel pool's resident area
    // at offset, and one colour buffer per slice (CGLibRenderVolume::setTextureInfo inlines the first three; Switch 2
    // builds createVolumeColorTextureBuff out of line, 0x71008DEF40; names from 2.0.0, 0x71008AF454..0x71008AF740)
    static void getVolumePixelSize(unsigned int& size, unsigned int& align, unsigned int width, unsigned int height,
                                   unsigned int depth, GrlSurfaceFormat format);
    static void createVolumeTextureBuff(CGLibTextureBuffer& buffer, unsigned int width, unsigned int height,
                                        unsigned int depth, GrlSurfaceFormat format);
    static void createVolumeTextureBuff(CGLibTextureBuffer& buffer, unsigned int width, unsigned int height,
                                        unsigned int depth, GrlSurfaceFormat format, unsigned int offset);
    static void createVolumeColorTextureBuff(CGLibColorBuffer* buffers, CGLibTextureBuffer& texture,
                                             unsigned int width, unsigned int height, unsigned int depth,
                                             GrlSurfaceFormat format);
    // the colour buffers of a cube map array: per face, arrayNum cubes at level 0, then the same for levels 1 to mipNum
    // (the parameter names are not the original's)
    static void createArrayCubemapColorTextureBuff(CGLibColorBuffer* buffers, CGLibTextureBuffer& texture,
                                                   unsigned int width, unsigned int height, unsigned int arrayNum,
                                                   unsigned int mipNum, GrlSurfaceFormat format);
    static void createCubeMapTextureArrayBuff(CGLibTextureBuffer& buffer, unsigned int width, unsigned int height,
                                              unsigned int arrayNum, unsigned int mip, GrlSurfaceFormat format);
};

}  // namespace grlib

#endif
