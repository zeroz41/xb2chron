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

namespace grlib {
// Switch 2: the SMAA library linked in as unit_7100927090 (its .rodata names it "SDK
// NMW+Nintendo+SMAA_For_NDSR-2-1_0-Release"). Its context is 0x1AD0 bytes, 8-aligned (fn_7100927090,
// fn_71009270A0), made in memory the caller allocates. The names are not the original's.
class NdsrSmaaContext;
// what NdsrSmaaContext::fn_71009270C0 is made from (CGLibSmaa::fn_71008EA820 fills it on the stack)
struct NdsrSmaaDesc {
    NVNdevice* m_pDevice;
    class NdsrSmaaDescriptorHandler* m_pHandler;
    void* m_pData;  // the ndsr.pck file DrIniSys::fn_71007CC4E0 loads
    unsigned long m_dataSize;
};
// fn_71009278A0's result: a ratio, applied rounding up (CGLibSystemContext::fn_71008EAB90)
struct NdsrSmaaRatio {
    int m_num;
    int m_den;
};
// One pass of the SMAA library (0xB0 bytes): a program and what its description gives it. Named after its init; the
// name is not the original's, nor are the member names.
class TUnk_92897C {
public:
    // The 5 bytes a pass description points to; the first pass of a mode keeps its ratio there (fn_71009278A0)
    struct Params {
        unsigned char pad_0[2];    // 0x0 (roles unproven)
        unsigned char m_ratioNum;  // 0x2
        unsigned char m_ratioDen;  // 0x3
        unsigned char pad_4[1];    // 0x4 (role unproven)
    };
    // What a pass is made from (0x28 bytes; fn_71009270C0 fills an array of them on the stack from the ndsr.pck
    // data, three per mode: CPU addresses from the data's base, GPU addresses from its memory pool's)
    struct Desc {
        const Params* m_pParams;              // 0x00
        NVNbufferAddress m_bufferAddress;     // 0x08: kept by the pass (role inferred: a GPU address)
        unsigned long m_bufferSize;           // 0x10: in 16-byte units, kept by the pass (role inferred)
        const void* m_pShaderControl;         // 0x18: the stage's control section (a CPU address)
        NVNbufferAddress m_shaderData;        // 0x20: the stage's code (a GPU address)
    };
    // The init's argument, made from a Desc by fn_7100928820 (0x28 bytes)
    struct Setup {
        const Params* m_pParams;           // 0x00
        NVNshaderData m_shader;            // 0x08: the program's one stage
        NVNbufferAddress m_bufferAddress;  // 0x18
        unsigned long m_bufferSize;        // 0x20
    };

    // init: sets the program up from setup's shader on device and keeps the rest of setup
    void fn_710092897C(const Setup& setup, NVNdevice* device);
    // term: finalizes the program and clears the rest (it lies at the start of the next split unit,
    // intrusive_list_7100928A60, but is this TU's code)
    void fn_7100928A60();

    NVNprogram m_program;          // 0x00
    NVNbufferAddress m_bufferAddress;  // 0xA0
    unsigned short m_bufferSize;       // 0xA8
    Params m_params;                   // 0xAA: *Setup::m_pParams
    unsigned char pad_AF[0x1];
};

// The SMAA library's passes: three per mode, made by fn_71009270C0 (from 0x488 of the context; fn_7100927AA0 picks
// pass mode * 3 + k). Named after that create function; the name is not the original's, nor are the member names.
class TUnk_9270C0Passes {
public:
    // init: m_modeNum = in_passNum / 3, then each mode's three passes from descs
    void fn_7100928820(NVNdevice* device, const TUnk_92897C::Desc* descs, unsigned long in_passNum);
    // term: the passes' terms, then no modes
    void fn_7100928920();

    TUnk_92897C m_passes[30];  // 0x0000
    unsigned long m_modeNum;   // 0x14A0
};

class NdsrSmaaContext {
public:
    static unsigned int fn_7100927090();  // the context's size (0x1AD0)
    static unsigned int fn_71009270A0();  // its alignment (8)
    // makes the context in mem (size bytes) from desc
    static NdsrSmaaContext* fn_71009270C0(void* mem, unsigned int size, const NdsrSmaaDesc* desc);
    // finalizes the context's NVN objects (memory pool, two samplers, handing their ids back through the
    // handler's slot 5); returns the memory it was made in, for the caller to free
    void* fn_71009277C0();
    int fn_7100927890();  // the number of modes
    NdsrSmaaRatio fn_71009278A0(int mode);

    unsigned char pad_0[0x488];
    TUnk_9270C0Passes m_passes;     // 0x488
    unsigned char pad_1930[0x190];  // two samplers and their ids, the memory pool
    NdsrSmaaDescriptorHandler* m_pHandler;  // 0x1AC0: gives the sampler ids back (fn_71009277C0)
    NVNdevice* m_pDevice;                   // 0x1AC8: the texture and image handles' device
};
// The descriptor handler the SMAA library calls back (table 0x7100E528D0): it registers its textures, images and
// samplers in grlib's pools and gives the ids back (the names are not the original's)
class NdsrSmaaDescriptorHandler {
public:
    virtual ~NdsrSmaaDescriptorHandler() {}  // 0x71008EDB40 (0x71008EDB50 deletes, 8 bytes)
    // takes a texture id from CGLibSystemContext::m_texDescriptor and registers the image there; the id
    virtual int fn_71008ED990(const NVNtexture* texture, const NVNtextureView* view);
    // gives the texture id back
    virtual void fn_71008EDA10(const NVNtexture* texture, const NVNtextureView* view, int id);
    // takes a sampler id from CGLibSystemContext::m_samplerDescriptor and registers the sampler there; the id
    virtual int fn_71008EDA40(const NVNsampler* sampler);
    // gives the sampler id back
    virtual void fn_71008EDAB0(const NVNsampler* sampler, int id);
};

namespace context {
// Switch 2 (0x18 bytes, CGLibSystemContext::m_pSmaa): the SMAA context and the handler it calls back (the names
// are not the original's)
class CGLibSmaa {
public:
    CGLibSmaa();   // 0x71008EDAE0
    ~CGLibSmaa();  // 0x71008EDB00: finalizes the context and frees its memory
    // makes the context from the ndsr.pck data (CGLibSystemContext::fn_71008EA810)
    void fn_71008EA820(void* data, unsigned long size);
    NdsrSmaaContext* m_pContext;
    NdsrSmaaDescriptorHandler m_handler;  // 0x08
    int m_modeNum;  // 0x10: fn_7100927890's count
};

// Switch 2 (0x948 bytes, CGLibSystemContext::m_pDlss): an NVN DLSS network, its storage and settings (the names
// are not the original's)
class CGLibDlss {
public:
    CGLibDlss();   // 0x71008EDBA0
    ~CGLibDlss();  // 0x71008EDBC0
    void fn_71008EDC10();  // finalizes the network and frees its storage
    // waits for the queue, drops the network made before and makes it again for the default output size
    // (lbl_7100C346B4 x lbl_7100C346B8)
    void fn_71008EDC60();
    // the same for width x height (CGLibSystemContext::fn_71008EA6C0)
    void fn_71008EDD10(int width, int height);
    // builds the network for an output of width x height and keeps its optimal settings
    void fn_71008EDDC0(int width, int height);
    void fn_71008EE320(unsigned int index);  // sets m_method from a table, marks the settings changed
    void fn_71008EE340(unsigned int index);  // sets m_preset from a table, marks the settings changed
    int m_maxWidth;   // 0x00: nvnDlssNetworkBuilderGetOptimalSettings' first pair
    int m_maxHeight;
    int m_width;      // 0x08: its third pair
    int m_height;
    int m_minWidth;   // 0x10: its second pair
    int m_minHeight;
    int m_outWidth;   // 0x18
    int m_outHeight;
    int m_method;     // 0x20: nvnDlssNetworkBuilderSetMethod's
    int m_preset;     // 0x24: nvnDlssNetworkBuilderSetPreset's (5 as made)
    bool m_changed;   // 0x28
    NVNdlssNetwork m_network;  // 0x30
    int m_textureIdBase;  // 0x930: the first of the texture ids setup reserves for it
    int m_textureIdNum;   // 0x934
    void* m_pStorage;     // 0x938
    bool m_isInit;        // 0x940
};
}  // namespace context
}  // namespace grlib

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
    // SW2: the DLSS output sizes, 2560x1440 (lbl_7100C346B4/B8: CGLibDlss::fn_71008EDC60's default) and 3840x2160
    // (lbl_7100C346BC/C0: setup turns them into floats). Proposed names, not the original's
    static const unsigned int DLSS_OUTPUT_WIDTH;
    static const unsigned int DLSS_OUTPUT_HEIGHT;
    static const unsigned int DLSS_MAX_OUTPUT_WIDTH;
    static const unsigned int DLSS_MAX_OUTPUT_HEIGHT;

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
    // SW2 (0x71008EA6C0): remakes the DLSS network for width x height (fn_71008EDD10) when there is one
    void fn_71008EA6C0(int width, int height);
    // SW2 (0x71008EAB90): when there is an SMAA context, out = (w, h) scaled up by mode's ratio (fn_71009278A0),
    // rounding up
    void fn_71008EAB90(int* out, int mode, int width, int height);
    // SW2 (0x71008EAC00/0x71008EAC10): hand index to the DLSS network's fn_71008EE320/fn_71008EE340 when there is one
    void fn_71008EAC00(unsigned int index);
    void fn_71008EAC10(unsigned int index);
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
    unsigned char pad_5C3C[0x4];
    // 0x5C40: the command buffers' memory (setup allocates 0x8E0400 bytes and hands parts of it to fn_71008D92D0;
    // cleanup frees it; the name is not the original's)
    void* m_pCmdMemory;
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
    // 0x5E78: the SMAA context (setup makes it, cleanup finalizes it; the name is not the original's)
    CGLibSmaa* m_pSmaa;
    // 0x5E80: the DLSS network (setup makes it; the name is not the original's)
    CGLibDlss* m_pDlss;
};
}}  // namespace grlib::context

#endif
