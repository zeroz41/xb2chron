#ifndef CLASSES_GRLIB_CONTEXT_CGLIBSYSTEMCONTEXT_H
#define CLASSES_GRLIB_CONTEXT_CGLIBSYSTEMCONTEXT_H

#include "classes/mm/mtl/PtrSingleton.h"
#include "grlib/CGLibMemPoolAdder.h"
#include "grlib/CGLibPipeline.h"
#include "grlib/CGLibRenderTarget.h"
#include "grlib/CGLibDisplay.h"
#include "grlib/CGLibState.h"
#include "grlib/CGLibDecShader.h"
#include "grlib/CGLibVtxFetch.h"
#include "grlib/CGLibSampler.h"
#include "grlib/CGLibBuffSamplerTbl.h"
#include "grlib/CGLibBuffFixAlloc.h"
#include "grlib/CGLibGpuTimeStamp.h"
#include "grlib/CGLibMemPool.h"
#include "grlib/CGLibTexDescriptor.h"
#include "grlib/CGLibSamplerDescriptor.h"
#include "grlib/CGLibBuffReleaseTbl.h"
#include "grlib/CGLibCmdBuffer.h"
#include "grlib/CGLibUtilObj.h"
#include "mm/threading/SpinLock.h"
namespace grlib { struct CGLibMemType; }

namespace grlib { namespace context { class CGLibSystemContext; }}

namespace grlib { namespace context {
// table 0x7100B79E78
// The field names are not the original's.
class CGLibSystemContext : public ::mm::mtl::PtrSingleton< ::grlib::context::CGLibSystemContext> {
public:
    CGLibSystemContext();
    virtual ~CGLibSystemContext();  // slot 0

    void setup();
    // true when everything was released
    bool cleanup();
    void begin();
    void end();
    // SW2 (0x71008EA540, CGLibManager::tail's callee): reads fn_7100B897F0 and fn_7100B89820 (two ml::DevPerf
    // interface values) and, when either differs from m_perfMode/m_perfState, keeps them and resets state tables
    void fn_71008EA540();

    // the etc uniform buffers' sizes (CGLibManager::deviceInit hands them to CGLibMemHandle::setup)
    static const unsigned int ETCBUFFER_128_SIZE;
    static const unsigned int ETCBUFFER_256_SIZE;
    static const unsigned int ETCBUFFER_512_SIZE;
    static const unsigned int ETCBUFFER_768_SIZE;
    static const unsigned int ETCBUFFER_1024_SIZE;

    bool isRelease();
    // the bytes of one counter report (CGLibOcclusionQuery double-buffers its reports)
    static unsigned int s_nvReportCounterSize;
    // the row pitch a linear texture's rows are padded to (CGLibTexture_plf::setupTextureBuff)
    static unsigned int s_nLinerTextureStride;
    // the device's texture and sampler descriptor sizes and the descriptors it reserves at the start of each pool
    // (CGLibTexDescriptor/CGLibSamplerDescriptor::setup and the _plf register calls)
    static unsigned int s_nvTextureSize;
    static unsigned int s_nvSamplerSize;
    static int s_nNnumReservedTextures;
    static int s_nNumReservedSamplers;
    // the GPU address of a block's memory, into address
    void getVertexGpuAddress(unsigned long& address, const CGLibMemType& mem);
    // the GPU address of a uniform block's memory, into address
    void getUniformoGpuAddress(unsigned long& address, const CGLibMemType& mem);
    // SW2's form (SW1's two-argument getGlbUniformParam, just before nextGlbUniformOfs, gains the third): the global
    // uniform buffer's current position, its CPU pointer and its GPU address, and the bytes used so far this frame
    // (m_glbUniformSize - m_glbUniformRest). CGLibEtcUniformBlock's constructor and Rebuilding call it where SW1
    // calls getGlbUniformParam
    void getGlbUniformParam(unsigned char*& buffer, unsigned long& gpuAddress, unsigned int& used);
    // SW2 (0x71008EA810): hands data and size to the object at 0x5E78 (fn_71008EA820) when there is one;
    // DrIniSys::fn_71007CC4E0 passes the ndsr.pck file's data (the parameter names are not the original's)
    void fn_71008EA810(void* data, unsigned long size);
    // advances the global uniform buffer past size bytes (rounded up to 0x100)
    void nextGlbUniformOfs(unsigned int size);
    unsigned int getPixelResAreaOffset(unsigned int offset);
    // frees the block once the GPU is done with it
    void releaseDelayVertex(CGLibMemType& mem);
    // SW2 (0x71008EADD0): under m_memPoolLock, hands the pool to fn_71008D98E0, finalizes it
    // (nvnMemoryPoolFinalize) and gives it back to m_memPoolTbl; CGLibMemPool::release calls it where SW1 did those
    // two steps itself. Inferred name: finalizeMemPool.
    void fn_71008EADD0(NVNmemoryPool* pool);
    // SW2 (0x71008EAF50): nvnTextureFinalize(texture), then m_textureAlloc.freeBuffer(texture) (release_textrue's
    // first step; SW1 inlined it there)
    void fn_71008EAF50(NVNtexture* texture);
    // releases the pool (and frees the buffer, when one is passed) once the GPU is done with it
    void releaseDelayMempool(NVNmemoryPool* pool, void* buffer);
    // finalizes and frees the texture, frees the memory and the descriptor ids once the GPU is done with them
    void releaseDelayTexture(NVNtexture* texture, void* mem, int textureId, int samplerId);
    // drops the sampler object once the GPU is done with it
    void releaseDelaySampler(CGLibBuffResSamObj* sampler);
    // the lock of m_releaseTbl (1.0.0 has it out of line, first in the file; 3.0.1 inlines it everywhere)
    static const ml::CriticalSection& getCriticalSection();

    // 0x8: the command buffer being recorded (CGLibCmdBuffer::call calls its commands into it; the name is not the
    // original's)
    NVNcommandBuffer* m_pCmdBuf;
    // 0x10, 0x38, 0x60: three pool lists, separate members (the destructor reaches the first through its own base
    // register, not an array's); the names are not the original's
    CGLibMemPoolList m_memPoolList0;
    CGLibMemPoolList m_memPoolList1;
    CGLibMemPoolList m_memPoolList2;
    // SW2 (0x5E88 bytes, constructor 0x71008E8850): a fourth pool list at 0x88, so the command buffers start at 0xB0;
    // the members' own SW2 sizes put m_samplerTbl at 0x708 (CGLibSampler::updateData), m_pipeline at 0x4620 and
    // m_display at 0x46D8
    CGLibMemPoolList pad_88;
    // 0x88 and 0x268: two pairs of command buffers and one more at 0x448 (the destructor destroys each pair down to
    // its own first element, kept in a register, after the single one); the names are not the original's
    CGLibCmdBuffer m_cmdBuffers[2];
    CGLibCmdBuffer m_subCmdBuffers[2];
    CGLibCmdBuffer m_extraCmdBuffer;
    CGLibTexDescriptor m_texDescriptor;  // 0x538: texture and sampler descriptor ids (CGLibTextureBuffer::release)
    // 0x5A0: the sampler descriptor ids and pool (CGLibSamplerParam::setupResource/releaseParams; the name is not the
    // original's)
    CGLibSamplerDescriptor m_samplerDescriptor;
    CGLibBuffSamplerTbl m_samplerTbl;  // 0x608: CGLibSampler::updateData
    CGLibBuffOcclusion m_occlusion;  // 0xE38: CGLibOcclusionQuery's report slots
    CGLibBuffTexture m_textureAlloc;  // 0xE60: the NVNtexture objects (CGLibTextureBuffer::release)
    CGLibBuffMemPoolTbl m_memPoolTbl;  // 0xE90: CGLibMemPool takes its NVNmemoryPool objects from it (the name is not the original's)
    CGLibBuffReleaseTbl m_releaseTbl;  // 0xEB8: the releaseDelay* entries (the name is not the original's)
    CGLibMemPoolAdder m_memPoolAdder;  // 0xEF8: CGLibGPUCache's pools
    // the five etc buffers (ArgMemInfo m_etc128Size..m_etc1024Size); CGLibMemHandle::free indexes them by
    // CGLibMemType::m_type (the name is not the original's)
    CGLibBuffMinUniform m_etcBuffer[5];  // 0xF08
    CGLibPipeline m_pipeline;  // 0x1070
    CGLibDisplay m_display;  // 0x1110
    CGLibUtilObj m_utilObj;  // 0x2320 (the name is not the original's)
    unsigned long pad_2448;  // cleared as made
    unsigned long pad_2450;  // cleared as made
    // SW2: a word cleared as made at 0x5C38, then the pools from 0x5C48
    unsigned int pad_5C38;
    unsigned char pad_5C3C[0xC];
    // 0x2458: the pool the occlusion reports are written to (its m_pPool, its memory at m_pBuffer)
    CGLibMemPool m_reportPool;
    CGLibMemPool m_pixelPool;  // 0x2478: the pool pixel memory comes from
    CGLibMemPool m_extraPool0;  // 0x2498 (the name is not the original's)
    CGLibMemPool m_extraPool1;  // 0x24B8 (the name is not the original's)
    // SW2 0x5CC8: a fifth pool, the one setPixelResidentArea (0x71008EB4B0) sets up over the area it allocates; the
    // createDepthBuff overload with a resident-area offset (0x71008E29A0) builds its texture in it (the name is not
    // the original's)
    CGLibMemPool m_pixelResPool;
    CGLibGpuTimeStamp m_gpuTimeStamp;  // 0x24D8: end() ends it, CGLibManager::getGpuTimeStamp reads it
    bool m_isSetup;  // 0x2540: cleared as made; cleanup releases everything only while it holds, then clears it (the name is not the original's)
    // SW2: CGLibState::setRegisterRenderTarget (0x71008EB2C0) sets m_registerFlag when the buffer's byte 9 is set,
    // beginRegisterRenderTarget clears it, endRegisterRenderTarget (0x71008EB3A0) applies it to the pipeline's SW2
    // state when it differs from m_registerFlagPrev and keeps it there (the names are not the original's)
    bool m_registerFlag;      // 0x5D51
    bool m_registerFlagPrev;  // 0x5D52
    unsigned char pad_2543[0x1];
    int m_clearFrames;  // 0x5D54: end() 0x71008EA470 clears the shown display target while it is positive and counts it down (the name is not the original's)
    unsigned long m_glbUniformGpuAddress;  // 0x2548
    unsigned char* m_pGlbUniformBuffer;  // 0x2550
    unsigned char pad_2558[0x10];
    unsigned long m_glbUniformOffset;  // 0x2568
    // 0x2570: the global uniform buffer's bytes per frame (setup sets 0x700000; begin copies it to m_glbUniformRest;
    // the name is not the original's)
    unsigned int m_glbUniformSize;
    unsigned int m_glbUniformRest;  // 0x2574: the bytes left
    // SW2 0x5D88/0x5D8C: the two ml::DevPerf values fn_71008EA540 last saw (fn_7100B897F0's, default 2, and
    // fn_7100B89820's, default 0); CGLibManager::fn_71008D9CD0/fn_71008D9CE0 return them (the names are not the original's)
    int m_perfMode;
    int m_perfState;
    // SW2: 0x10 more bytes, m_pPixelResArea is at 0x5DA0 (setPixelResidentArea 0x71008EB4B0)
    unsigned char pad_5D90[0x10];
    void* m_pPixelResArea;  // 0x2580: CGLibState::setPixelResidentArea's
    void* m_pPixelResAreaPrev[2];  // 0x2588: the area each CGLibManager::s_nStkNowIdx half had before
    unsigned int m_pixelResAreaSize;  // 0x2598
    unsigned long m_pixelResAreaGpuAddress;  // 0x25A0
    unsigned int m_pixelResAreaOffset;  // 0x25A8
    int m_renderTargetNum;  // 0x25AC
    const NVNtextureView* m_renderTargetViews[8];  // 0x25B0
    const NVNtexture* m_renderTargets[8];  // 0x25F0
    LibMainStateViewPort m_viewport;  // 0x2630
    const NVNtexture* m_pDepthTarget;  // 0x2648 (SW2 0x5E68: setRegisterDepthTarget 0x71008EB380)
    // SW2: a lock and two pointers cleared as made end it. The lock guards the pool table: fn_71008EADD0 holds it
    // while it finalizes and frees a pool (the name is not the original's)
    mm::threading::SpinLock m_memPoolLock;
    unsigned long pad_5E78;
    unsigned long pad_5E80;
};
}}  // namespace grlib::context

#endif
