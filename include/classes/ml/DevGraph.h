#ifndef CLASSES_ML_DEVGRAPH_H
#define CLASSES_ML_DEVGRAPH_H

#include "classes/ml/DevBase.h"
#include "classes/ml/GraphQue.h"
#include "classes/ml/reslist.h"
#include "classes/mm/mtl/PtrSingleton.h"
#include "mm/Col4.h"
#include "mm/Rect.h"
#include "grlib/CGLibCtl.h"

#include "mtl/AllocHandle.h"

namespace ml { enum RSTAT : int; }
namespace ml { enum FONT_STYLE : int; }
namespace mm { class Mat44; }
namespace ml { class DevGraphQue; }
namespace ml { class DevGraphCB; }

namespace ml {
namespace dg {
// getFrameSyncSec multiplies the frame time by it when it is not 0; setVSync keeps the previous value in s_nVSyncOld
extern int s_nVSync;
extern int s_nVSyncOld;
// isIgnore returns it; DevPad/DevFont log in without their device while it is set
extern bool s_bIgnore;
// Switch 2's frame pacing (no symbol names them; the names are proposed): the frame rate (lbl_7100E95468, 30;
// DevGraph::fn_7100B871B0 sets it), set when the rate changed this frame (lbl_71011D2669), set on the frames whose
// timer ran out (lbl_71011D266B; DevGraph::cb begins the callbacks' frame only then) and the previous frame's value
// (lbl_71011D266A), and the timer that counts the frame time down (lbl_71011D266C; DevGraph::fn_7100B87200)
extern int s_nFrameRate;
extern bool s_bRateChanged;
extern bool s_bFrameTickOld;
extern bool s_bFrameTick;
extern float s_fFrameTimer;
}  // namespace dg

// table 0x7100B75C48; its base at 0x1B0 is its singleton (the destructor stores PtrSingleton<ml::DevGraph>'s table
// there and clears its instance)
// what DevGraph::cb is told (WorkCpu::beginFrame passes 0; enumerators not recovered)
enum RCB : int;
class DevGraph : public ::ml::DevBase, public ::mm::mtl::PtrSingleton<DevGraph> {
public:
    DevGraph(const char* name, WorkObj* parent);
    virtual ~DevGraph();  // slot 0
    // size bytes of the frame's scratch memory, 4-aligned downward (inline: DevFontLayer's queue and its commands;
    // the name is not the original's)
    void* allocWork(unsigned int size) {
        char* p = m_work.m_que->m_end - size;
        if (reinterpret_cast<unsigned long>(p) & 3) {
            p -= reinterpret_cast<unsigned long>(p) & 3;
        }
        m_work.m_que->m_end = p;
        return p;
    }
    static int getRootWidth();
    static int getRootHeight();
    // the frame time its object reports, 0 when there is none (inline: the symbols have no copy; getFrameSyncSec)
    static float getVSyncSec() {
        DevGraph* dev = get();
        if (dev != nullptr) {
            return dev->getVSyncSecSys();
        }
        return 0.0f;
    }
    static float getFrameSyncSec();
    static void setVSync(int vsync);
    // the value setVSync last stored (dg::s_nVSync)
    static int getVSync();
    static bool isIgnore();
    // Switch 2: the instance's m_halfRate and m_halfRateOdd, false with no instance; the minigame skips its update
    // while the first is set and the second is not (an update pause and a step through it?)
    static bool fn_7100B86990();
    static bool fn_7100B869B0();
    // Switch 2: the frame rate global lbl_7100E95468 (30 unless the setter after it, 0x7100B871B0, which nnMain calls,
    // changes it); placed between setVSync and setRenderState. layer::LayerObj keeps two calculation banks at 30
    // and three otherwise
    static int fn_7100B871A0();
    // Switch 2: sets the frame rate global; a change also flags the frame and restarts the timer at 1/30 s
    // (nnMain calls it)
    static void fn_7100B871B0(int rate);
    // Switch 2: counts the frame timer down by the frame time and flags the frames where it runs out
    // (WorkRootState::runSingle calls it)
    static void fn_7100B87200(float frameTime);
    // Switch 2: the frame timer
    static float fn_7100B872D0();
    // Switch 2: whether the timer ran out this frame, or the frame before with previous set (fw::Framework's
    // updates, LayerActBase, DrResFetch: 22 callers)
    static bool fn_7100B86C10(bool previous);
    // Switch 2: the bool global lbl_71011D2669 (between fn_7100B871A0 and the DevGraph statics after it in the
    // unit); threadval's tvSwap copies the calculation copy over all six while it is set
    static bool fn_7100B872E0();
    static int fontGetWidth(const char* text, FONT_STYLE style, float scale);
    // draws text through the object's fontDrawSys over a filled rectangle of backCol the size of the text (when
    // backCol's alpha is above 0; DevFontLayer::renderQue)
    static void fontDraw(short x, short y, float scaleH, float scaleV, const char* text, const mm::Col4* col,
                         const mm::Col4* backCol, bool flag);
    static void grSetClearCol(const mm::Col4& col);
    // named by the symbols: the object's grInitContextSys, then its queue's flushViewport (WinView::renderView)
    static void grInitContext();
    // stores the viewport and the render port given (a null one stays), the render port's size, then sets the
    // device's viewport (the viewport less the render port's origin, the render size) and the scissor (the viewport
    // when none is given) when all of them are not empty (inline in Switch 2; 2.0.0 names it, 0x7100828BD8; the
    // queue's flushViewport/pushRect/popRect and grInitContextSys)
    static void setViewport(const mm::Rect<int>* viewport, const mm::Rect<int>* scissor,
                            const mm::Rect<int>* renderPort) {
        DevGraph* dev = get();
        if (viewport != nullptr) {
            dev->m_viewport = *viewport;
        }
        if (renderPort != nullptr) {
            dev->m_renderPort = *renderPort;
        }
        if (scissor == nullptr) {
            scissor = &dev->m_viewport;
        }
        dev->m_renderRect.w = dev->m_renderPort.w;
        dev->m_renderRect.h = dev->m_renderPort.h;
        if (dev->m_viewport.w > 0 && dev->m_viewport.h > 0 && dev->m_renderRect.w > 0 && dev->m_renderRect.h > 0 &&
            scissor->w > 0 && scissor->h > 0) {
            mm::Rect<int> rect(dev->m_viewport.x - dev->m_renderPort.x, dev->m_viewport.y - dev->m_renderPort.y,
                               dev->m_renderRect.w, dev->m_renderRect.h);
            dev->grSetViewportSys(rect, 0);
            grSetScissor(*scissor);
        }
    }
    // the object's grSetScissorSys, nothing with no object (inline in Switch 2; 2.0.0 names it, 0x7100828D00)
    static void grSetScissor(const mm::Rect<int>& rect) {
        DevGraph* dev = get();
        if (dev != nullptr) {
            dev->grSetScissorSys(rect);
        }
    }
    // culling off for double-sided, else back faces culled (inline in Switch 2; 2.0.0 names it, 0x7100828D70)
    static void grSetDoubleSide(bool doubleSide) {
        if (get() != nullptr) {
            if (doubleSide) {
                grlib::CGLibPolygon::setCullingOff();
            } else {
                grlib::CGLibPolygon::setCullingBack();
            }
        }
    }
    // depth test (and write) on or off (inline in Switch 2; 2.0.0 names it, 0x7100828D90)
    static void grSetZMode(bool compare, bool write) {
        if (get() != nullptr) {
            if (compare) {
                grlib::CGLibDepthCtl::setDepthControl(1, write, GrlCompare(3));
            } else {
                grlib::CGLibDepthCtl::setDepthControl(0, 0, GrlCompare(7));
            }
        }
    }
    // alpha blending on or off (inline in Switch 2; 2.0.0 names it, 0x7100828DC8)
    static void grSetAlphaBlend(bool blend) {
        if (get() != nullptr) {
            if (blend) {
                grlib::CGLibColorCtl::setBlendControl(GrlBlendFunc(5), GrlBlendFunc(6), GrlBlendCombine(1),
                                                      GrlLogicType(3));
            } else {
                grlib::CGLibColorCtl::setBlendOffControl(GrlLogicType(3));
            }
        }
    }
    static void* cmdOpenDisplayList(unsigned int size);
    static bool cmdCloseDisplayList();
    static void cmdExecDisplayList();
    static void cb(RCB rcb);
    static void pushRect(const mm::Rect<int>& a, const mm::Rect<int>& b, const mm::Rect<int>& c, bool flag);
    static void popRect();
    static void getPers(mm::Mat44& mtx, float fovy, float nearZ, float farZ);
    static mm::Rect<int>& getViewport();
    static float getScreenScaleW();
    // opens the frame: the display list, CGLibManager, the debug draw, then the device
    static void renderBegin();
    // named by the symbols: closes the frame: the outer renders, the device, CGLibManager, then the display list
    static void renderEnd();
    static void renderSync();
    // sets a render state (DevGraphNx::renderEndSys passes 1)
    static void setRenderState(RSTAT state);
    static float getCost();
    static void setFrameSpd(float spd);
    // a function drawn outside the scenes' rendering, and its removal (ErrViewer::standby hands it fnRender)
    static void addOuterRender(void (*render)());
    static void removeOuterRender(void (*render)());
    // the memory the graphics memory pools come from (gf::GfMemManager::initializeCore hands it the asset memory,
    // finalizeCore takes it back)
    static void setMemPoolMemHandle(mtl::ALLOC_HANDLE handle);
    static void setMemPoolBuffer(void* buffer, unsigned int size);
    static void releaseMemPoolMemHandle(mtl::ALLOC_HANDLE handle);
    static void releaseMemPoolBuffer(void* buffer);
    virtual void wkStandby();  // slot 8
    virtual void wkUpdate();  // slot 9
    virtual void wkTail();  // slot 12
    virtual bool wkStandbyLogin();  // slot 14
    virtual bool wkStandbyLogout();  // slot 15
    virtual void cmdAddDisplayListFast(void*, unsigned int, unsigned int) {}  // slot 17
    virtual void grSetViewportSys(mm::Rect<int> const&, int) = 0;  // slot 18
    virtual void grSetScissorSys(mm::Rect<int> const&) = 0;  // slot 19
    virtual void grInitContextSys();  // slot 20
    virtual void getPersSys(mm::Mat44&, float, float, float) = 0;  // slot 21
    virtual void getOrthoSys(mm::Mat44&) = 0;  // slot 22
    virtual int getRootWidthSys() = 0;  // slot 23
    virtual int getRootHeightSys() = 0;  // slot 24
    virtual float getScreenScaleWSys() = 0;  // slot 25
    virtual float getVSyncSecSys() const = 0;  // slot 26
    virtual void renderBeginSys() = 0;  // slot 27
    virtual void renderEndSys() = 0;  // slot 28
    virtual void renderSyncSys() = 0;  // slot 29
    virtual void resetSizeSys(short, short) = 0;  // slot 30
    virtual void fontDrawSys(short, short, float, float, char const*, mm::Col4 const*, bool) = 0;  // slot 31
    // the widths and heights are unsigned (DevGraphNx converts its float with fcvtzu)
    virtual unsigned int fontGetWidthSys(char const*, ml::FONT_STYLE, float) = 0;  // slot 32
    virtual unsigned int fontGetHeightSys(ml::FONT_STYLE, float) = 0;  // slot 33
    virtual float getCostSys() const = 0;  // slot 34
    // SW2 adds a slot after getCostSys (DevGraphNx's returns 0.0; the signature is read from that body only).
    // Not pure: DevGraph's table holds its own copy here (0x7100BA0A00, the same 0.0 body)
    virtual float fn_7100B8ED10() { return 0.0f; }
    virtual void cmdExecDisplayListSys() {}  // slot 35
    virtual void cmdAddDisplayListSys(void*, unsigned int, unsigned int) {}  // slot 36
    virtual void cmdSetupDisplayListSys() {}  // slot 37
    virtual void cmdTermDisplayListSys() {}  // slot 38
    virtual void* cmdOpenDisplayListSys(unsigned int, bool, bool) { return nullptr; }  // slot 39
    virtual bool cmdCloseDisplayListSys(bool) { return false; }  // slot 40
    virtual void cmdAddCreatedListSys(void*, unsigned int) {}  // slot 41
    virtual void cmdSuspendDisplayListSys(bool, bool) {}  // slot 42
    virtual void* cmdGetCurrentAdrSys() { return nullptr; }  // slot 43
    virtual unsigned int cmdGetRemainSizeSys() const { return 0; }  // slot 44
    virtual void* cmdAllocSys(unsigned int, unsigned int) { return nullptr; }  // slot 45
    virtual void* cmdAlignSys(unsigned int) { return nullptr; }  // slot 46
    virtual void* cmdAddOfsSys(unsigned int) { return nullptr; }  // slot 47
    virtual bool cmdIsOpenDisplayListSys() const { return false; }  // slot 48

    // the frame callbacks (the destructor clears it; the name is not the original's)
    reslist<DevGraphCB*> m_cbList;  // 0x1B8
    // wkStandbyLogin sets 0x1F8..0x248 to (0, 0, root width, root height)
    mm::Rect<int> pad_1f8;     // 0x1F8
    mm::Rect<int> m_viewport;  // 0x208 getViewport returns it (the name is not the original's)
    // 0x218 (Switch 2: 0x210); 2.0.0's getRenderPort returns it; setViewport stores the render port in it
    mm::Rect<int> m_renderPort;
    // 0x228 (Switch 2: 0x220); setViewport copies the render port's w and h into it, which 2.0.0's getRenderW and
    // getRenderH return; DebDraw::getScreenPos scales x and y by half of them (the name is not the original's)
    mm::Rect<int> m_renderRect;
    // 0x238 (Switch 2: 0x230); 2.0.0's getFrustumPort returns it and setFrustumPort sets it
    mm::Rect<int> m_frustumPort;
    // SW2's is 8 bytes shorter: wkStandbyLogin's rects end 8 lower (WorkObj's change) but the constructor clears the
    // bool at 0x300 and grInitContext reads m_que at 0x320, 0x10 lower
    unsigned char pad_248[0xC0];
    bool pad_310;              // 0x310 the constructor clears it
    // Switch 2 (0x301, 0x302 there): while m_halfRate is set renderSync flips m_halfRateOdd every frame, else clears
    // it; fn_7100B86990/fn_7100B869B0 return them (the names are not the original's)
    bool m_halfRate;
    bool m_halfRateOdd;
    unsigned char pad_313[0x1];
    RSTAT m_renderState;  // 0x314 setRenderState stores it under its lock (the name is not the original's)
    // grSetClearCol copies the colour in and sets 0x328 to 1 (the names are not the original's)
    mm::Col4 m_clearCol;  // 0x318
    float m_clearDepth;   // 0x328
    unsigned char pad_32c[0x4];
    DevGraphQue* m_que;   // 0x330 pushRect/popRect forward to it (the name is not the original's)
    // 0x338: the frame's scratch memory (the queue wkStandbyLogin makes with m_que's createQue; allocWork takes from
    // its end) and 8 bytes the constructor clears; wkStandbyLogout clears both with one 16-byte memset (its base is
    // not the first field's address), so they are one 16-byte member (the names are not the original's)
    struct Work {
        GraphQue* m_que;
        unsigned long pad_8;
    };
    Work m_work;
    float m_frameSpd;     // 0x348 setFrameSpd (the name is not the original's)
    unsigned char pad_34c[0x4];
    // up to four render functions addOuterRender keeps in the first free entry and removeOuterRender clears
    // (ErrViewer's fnRender; the name is not the original's)
    void (*m_outerRender[4])();  // 0x350
};
}  // namespace ml

#endif
