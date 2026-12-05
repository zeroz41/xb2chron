#ifndef NVN_NVN_H
#define NVN_NVN_H

#include <stddef.h>

// NVN's C types as the SDK's nvn.h declares them: API objects are opaque structs of reserved bytes (the sizes are
// the SDK's), enumerations are 32-bit. Only the types the decompiled code uses are listed; no enumerator has a
// name yet.
typedef unsigned char NVNboolean;
typedef unsigned long NVNbufferAddress;
typedef unsigned long NVNtextureHandle;
typedef unsigned long NVNimageHandle;
typedef unsigned long uint64_t;
typedef uint64_t NVNcommandHandle;

typedef enum NVNblendEquation { NVN_BLEND_EQUATION_LARGE = 0x7FFFFFFF } NVNblendEquation;
typedef enum NVNblendFunc { NVN_BLEND_FUNC_LARGE = 0x7FFFFFFF } NVNblendFunc;
typedef enum NVNdepthFunc { NVN_DEPTH_FUNC_LARGE = 0x7FFFFFFF } NVNdepthFunc;
typedef enum NVNface { NVN_FACE_LARGE = 0x7FFFFFFF } NVNface;
typedef enum NVNstencilOp { NVN_STENCIL_OP_LARGE = 0x7FFFFFFF } NVNstencilOp;
typedef enum NVNstencilFunc { NVN_STENCIL_FUNC_LARGE = 0x7FFFFFFF } NVNstencilFunc;
typedef enum NVNdrawPrimitive { NVN_DRAW_PRIMITIVE_LARGE = 0x7FFFFFFF } NVNdrawPrimitive;
typedef enum NVNshaderStage { NVN_SHADER_STAGE_LARGE = 0x7FFFFFFF } NVNshaderStage;
typedef enum NVNlogicOp { NVN_LOGIC_OP_LARGE = 0x7FFFFFFF } NVNlogicOp;
typedef enum NVNsyncWaitResult { NVN_SYNC_WAIT_RESULT_LARGE = 0x7FFFFFFF } NVNsyncWaitResult;
typedef enum NVNtiledCacheAction { NVN_TILED_CACHE_ACTION_LARGE = 0x7FFFFFFF } NVNtiledCacheAction;
typedef enum NVNcounterType { NVN_COUNTER_TYPE_LARGE = 0x7FFFFFFF } NVNcounterType;
typedef enum NVNindexType { NVN_INDEX_TYPE_LARGE = 0x7FFFFFFF } NVNindexType;
typedef enum NVNformat { NVN_FORMAT_LARGE = 0x7FFFFFFF } NVNformat;
typedef enum NVNtextureTarget {
    NVN_TEXTURE_TARGET_2D = 1,
    NVN_TEXTURE_TARGET_3D = 2,
    NVN_TEXTURE_TARGET_2D_ARRAY = 4,
    NVN_TEXTURE_TARGET_CUBEMAP = 8,
    NVN_TEXTURE_TARGET_CUBEMAP_ARRAY = 9,
    NVN_TEXTURE_TARGET_LARGE = 0x7FFFFFFF
} NVNtextureTarget;
typedef int NVNtextureFlags;
typedef enum NVNtextureSwizzle {
    NVN_TEXTURE_SWIZZLE_ZERO = 0,
    NVN_TEXTURE_SWIZZLE_ONE = 1,
    NVN_TEXTURE_SWIZZLE_R = 2,
    NVN_TEXTURE_SWIZZLE_G = 3,
    NVN_TEXTURE_SWIZZLE_B = 4,
    NVN_TEXTURE_SWIZZLE_A = 5,
    NVN_TEXTURE_SWIZZLE_LARGE = 0x7FFFFFFF
} NVNtextureSwizzle;
typedef enum NVNtextureDepthStencilMode {
    NVN_TEXTURE_DEPTH_STENCIL_MODE_DEPTH = 0,
    NVN_TEXTURE_DEPTH_STENCIL_MODE_STENCIL = 1,
    NVN_TEXTURE_DEPTH_STENCIL_MODE_LARGE = 0x7FFFFFFF
} NVNtextureDepthStencilMode;
typedef enum NVNdeviceInfo { NVN_DEVICE_INFO_LARGE = 0x7FFFFFFF } NVNdeviceInfo;
typedef enum NVNdepthMode { NVN_DEPTH_MODE_LARGE = 0x7FFFFFFF } NVNdepthMode;
typedef enum NVNwindowOriginMode { NVN_WINDOW_ORIGIN_MODE_LARGE = 0x7FFFFFFF } NVNwindowOriginMode;
typedef enum NVNwrapMode { NVN_WRAP_MODE_LARGE = 0x7FFFFFFF } NVNwrapMode;
typedef enum NVNminFilter { NVN_MIN_FILTER_LARGE = 0x7FFFFFFF } NVNminFilter;
typedef enum NVNmagFilter { NVN_MAG_FILTER_LARGE = 0x7FFFFFFF } NVNmagFilter;
typedef enum NVNcompareMode { NVN_COMPARE_MODE_LARGE = 0x7FFFFFFF } NVNcompareMode;
typedef enum NVNcompareFunc { NVN_COMPARE_FUNC_LARGE = 0x7FFFFFFF } NVNcompareFunc;
typedef enum NVNcommandBufferMemoryEvent { NVN_COMMAND_BUFFER_MEMORY_EVENT_LARGE = 0x7FFFFFFF } NVNcommandBufferMemoryEvent;

typedef struct NVNblendState { char reserved[8]; } NVNblendState;
typedef struct NVNchannelMaskState { char reserved[4]; } NVNchannelMaskState;
typedef struct NVNcolorState { char reserved[4]; } NVNcolorState;
typedef struct NVNcounterData { uint64_t counter; uint64_t timestamp; } NVNcounterData;
#ifdef XC2_SW2
// 192 bytes in the Switch 2 SDK: grlib::CGLibCmdBuffer::setup (0x71008D91A0) initializes and finalizes it at 0 and
// its CGLibMemPool follows at 0xC0
typedef struct NVNcommandBuffer { char reserved[192]; } NVNcommandBuffer;
#else
typedef struct NVNcommandBuffer { char reserved[160]; } NVNcommandBuffer;
#endif
typedef struct NVNdevice { char reserved[12288]; } NVNdevice;
typedef struct NVNdeviceBuilder { char reserved[64]; } NVNdeviceBuilder;
typedef struct NVNdepthStencilState { char reserved[8]; } NVNdepthStencilState;
typedef struct NVNmemoryPool { char reserved[256]; } NVNmemoryPool;
typedef struct NVNmemoryPoolBuilder { char reserved[64]; } NVNmemoryPoolBuilder;
typedef struct NVNpolygonState { char reserved[4]; } NVNpolygonState;
#ifdef XC2_SW2
// 168 bytes in the Switch 2 SDK: grlib::CGLibShader is 0xC0 there (CGLibDecShader::release and calcWorkSize step 0xC0
// per shader, and its releaseProgram at 0x71008E70A0 finalizes the program at 0x18)
typedef struct NVNprogram { char reserved[168]; } NVNprogram;
#else
typedef struct NVNprogram { char reserved[192]; } NVNprogram;
#endif
typedef struct NVNshaderData { NVNbufferAddress data; const void* control; } NVNshaderData;
#ifdef XC2_SW2
// 12288 bytes in the Switch 2 SDK: grlib::CGLibDeviceObj::init (0x71008D9D40) keeps the queue at 0x3000 and the
// video interface after it at 0x6000
typedef struct NVNqueue { char reserved[12288]; } NVNqueue;
#else
typedef struct NVNqueue { char reserved[8192]; } NVNqueue;
#endif
typedef struct NVNqueueBuilder { char reserved[64]; } NVNqueueBuilder;
#ifdef XC2_SW2
// 64 bytes each in the Switch 2 SDK: grlib::CGLibSamplerParam::releaseParams (0x71008E2120) reads the flag and id
// after the sampler at 0x40/0x44, and setupResource builds the sampler in a 0x40-byte stack slot below its frame record
typedef struct __attribute__((aligned(8))) NVNsampler { char reserved[64]; } NVNsampler;
typedef struct NVNsamplerBuilder { char reserved[64]; } NVNsamplerBuilder;
#else
typedef struct __attribute__((aligned(8))) NVNsampler { char reserved[96]; } NVNsampler;  // 8-aligned as the SDK declares it (releaseParams reads 0x60..0x67 as one word)
typedef struct NVNsamplerBuilder { char reserved[96]; } NVNsamplerBuilder;
#endif
typedef struct NVNsamplerPool { char reserved[32]; } NVNsamplerPool;
typedef struct NVNsync { char reserved[64]; } NVNsync;
typedef struct NVNtexture { char reserved[192]; } NVNtexture;
typedef struct NVNtextureBuilder { char reserved[128]; } NVNtextureBuilder;
typedef struct NVNtexturePool { char reserved[32]; } NVNtexturePool;
typedef struct NVNwindow { char reserved[384]; } NVNwindow;
#ifdef XC2_SW2
// 128 bytes in the Switch 2 SDK: grlib::CGLibDisplay::setup sets it up at 0x1120 and its
// destructor (0x71008ED680) finalizes the window right after it, at 0x11A0
typedef struct NVNwindowBuilder { char reserved[128]; } NVNwindowBuilder;
#else
typedef struct NVNwindowBuilder { char reserved[64]; } NVNwindowBuilder;
#endif
typedef void* NVNnativeWindow;
#ifdef XC2_SW2
// CGLibRenderTarget::setTextureInfo sets up the colour buffer's view at 0x90 and stores its texture at 0xA0
typedef struct NVNtextureView { char reserved[16]; } NVNtextureView;
#else
typedef struct NVNtextureView { char reserved[40]; } NVNtextureView;
#endif
typedef struct NVNvertexAttribState { char reserved[4]; } NVNvertexAttribState;
typedef struct NVNvertexStreamState { char reserved[8]; } NVNvertexStreamState;

// the loader's entry points: nvnBootstrapLoader hands out nvnDeviceGetProcAddress, nvnLoadCProcs (the SDK's
// nvn_FuncPtrImpl.h) fills every pfnc_ pointer through it
typedef void (*PFNNVNGENERICFUNCPTRPROC)(void);
typedef PFNNVNGENERICFUNCPTRPROC (*PFNNVNDEVICEGETPROCADDRESSPROC)(const NVNdevice* device, const char* name);
extern "C" PFNNVNGENERICFUNCPTRPROC nvnBootstrapLoader(const char* name);
extern "C" void nvnLoadCProcs(NVNdevice* device, PFNNVNDEVICEGETPROCADDRESSPROC getProcAddress);

#endif
