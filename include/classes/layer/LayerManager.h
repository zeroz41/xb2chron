#ifndef CLASSES_LAYER_LAYERMANAGER_H
#define CLASSES_LAYER_LAYERMANAGER_H

#include "classes/ml/IDrDrawCallback.h"
#include "classes/mm/mtl/PtrSingleton.h"
#include "classes/layer/LayerHandleAllocator.h"
#include "classes/layer/LayerMemHandleAllocator.h"

#include "mtl/AllocHandle.h"

namespace ml { class IDrDrawWorkInfo; }
namespace ml { class Scn; }
namespace layer { class LayerObjManager; }
namespace layer { class LayerFontManager; }
namespace layer { class LayerShdManager; }
namespace layer { class LayerRceManager; }
#include "layer/LayerAccManager.h"

namespace layer {
// table 0x7100B7F890 (the PtrSingleton base's part at +0x70); 0xB0 bytes: fw::LayerSetManager::initialize allocates that.
// The field names are not the original's: each says what the constructor, destructor and frame functions do with it.
class LayerManager : public ::ml::IDrDrawCallback, public ::mm::mtl::PtrSingleton<LayerManager> {
public:
    LayerManager(ml::Scn* scn, mtl::ALLOC_HANDLE handle, unsigned int size);
    virtual ~LayerManager();  // slot 0
    void beginFastSetup();  // the first setup step: reads the shaders, then waits in loadWait
    void loadWait();  // waits for the shaders, then sets up every frame with defSetup
    void defSetup();  // the setup a frame does once loading is done
    void tail();  // the end of a frame
    // Switch 2: only tail's advance of s_nTriIdx (0, 1, 2, 0, ...); fw::LayerSetManager::fn_71001845F0 calls it on
    // frames that skip the layer work
    void fn_710090F960();
    // Switch 2: the job the constructor enters in m_jobGroup (the WorkCpu job signature; manager is the LayerManager)
    static unsigned int fn_710090F650(void* manager, void*);
    float getScreenDivWidth() const;
    float getScreenCalcSclWidth() const;
    float getScreenCalcSclHeight() const;
    float getScreenCalcPosWidth() const;
    float getScreenCalcPosHeight() const;
    // the m_flags / m_params entry objects write this frame, and the one they read back (LayerObj's accessors;
    // the constructor sets 1 and 0)
    static int s_nStkIdx;
    static int s_nDebIdx;
    static int s_nTriIdx;
    // the s_nStkIdx entry of the frame before: tail stores s_nStkIdx here before it moves it on, and
    // LayerObjFont::getBorderWeight falls back to that entry (proposed name, unnamed in the symbols: lbl_71011C5104)
    static int s_nPrevStkIdx;
    // SW2: a second, double-buffered pair beside s_nTriIdx: tail stores this in s_nPrevDblIdx, then flips it
    // between 0 and 1 (the constructor sets 0 and 1); LayerObjTopMemObj with RENDER_FLAG_A writes the buffer it names
    // and renders the s_nPrevDblIdx one (proposed names, unnamed in the symbols: lbl_71011C510C, lbl_7100E8F90C)
    static int s_nDblIdx;
    static int s_nPrevDblIdx;
    enum {
        FLAG_LOADING = 1 << 0,  // set until the shaders are ready: begin..finalRender skip their work
    };
    void (LayerManager::*m_setupFunc)();  // 0x10: what begin calls (beginFastSetup, loadWait, then defSetup)
    mtl::ALLOC_HANDLE m_topHandle;   // 0x20: "LayerTop", from the constructor's handle
    mtl::ALLOC_HANDLE m_dataHandle;  // 0x24: "LayerData", from m_topHandle
    mtl::ALLOC_HANDLE m_workHandle;  // 0x28: "LayerWork", from m_topHandle
    mtl::ALLOC_HANDLE m_gxHandle;    // 0x2C: "LayerGx", from m_topHandle
    LayerHandleAllocator m_workAllocator;  // 0x30: over m_workHandle
    LayerHandleAllocator m_gxAllocator;    // 0x40: over m_gxHandle
    ml::Scn* m_scn;  // 0x50: the constructor's scene (its render system calls this back)
    LayerShdManager* m_shdManager;  // 0x58
    // The names follow LayerAccManager's functions that use them (not the original's).
    LayerObjManager* m_objManager;  // LayerAccManager's create functions
    LayerFontManager* m_fontManager;  // LayerAccManager's font create functions
    LayerRceManager* m_rceManager;  // 0x70
    unsigned int m_flags;  // 0x78: FLAG_
    // A pair of floats the constructor sets with one doubleword store each, copied from a constant pair (the type and
    // its name are not the original's).
    struct FloatPair {
        float x;
        float y;
    };
    FloatPair m_frameRate;  // 0x7C: 30 and 1/30 (the name is not the original's)
    float m_timeScale;  // 0x84: 1, set last by the constructor (the name is not the original's)
    FloatPair m_baseColor[2];  // 0x88: 1, 1, 1, 1, a pair at a time (the name is not the original's)
    float m_pixelScale;  // 0x98: 0.003125 = 1/320 (the name is not the original's)
    LayerCoordinate m_coordinate;  // LayerAccManager::set/getCoordinate
    LayerMemHandleAllocator m_allocator;  // 0xA0: over m_workHandle
    // 0xB0 (SW2): the constructor clears it; the job fn_710090F650 hands it to LayerObjManager::apply (the name is not
    // the original's)
    const ml::IDrDrawWorkInfo* m_jobInfo;
    // 0xB8 (SW2): the job group the constructor takes from WorkCpu::createGroupHandle (and enters fn_710090F650 in
    // with entryJobThread); finalRender syncs it before it draws (the name is not the original's)
    int m_jobGroup;
    virtual void begin();  // slot 2
    virtual void end();  // slot 3
    virtual void apply(ml::IDrDrawWorkInfo const*);  // slot 4
    virtual void opacityRender(ml::IDrDrawWorkInfo const*) {}  // slot 5
    virtual void alphaRender(ml::IDrDrawWorkInfo const*) {}  // slot 6
    virtual void lastRender(ml::IDrDrawWorkInfo const*) {}  // slot 7
    virtual void finalRender(ml::IDrDrawWorkInfo const*);  // slot 9
};
}  // namespace layer

#endif
