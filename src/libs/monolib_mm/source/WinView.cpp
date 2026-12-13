#define MM_LIB_FROM_MONOLIB_MM
#include "classes/ml/_reslist_base.h"
#include "classes/ml/threadval.h"
#include "classes/ml/WinView.h"
#include "classes/ml/WinViewRoot.h"
#include "classes/ml/WinProc.h"
#include "classes/ml/ProcDesktop.h"
#include "classes/ml/Device.h"
#include "classes/ml/DevFileTh.h"
#include "classes/ml/MicroThread.h"
#include "classes/ml/WorkCpu.h"
#include <algorithm>
#include "classes/ml/DesktopIcon.h"
#include "classes/ml/WinProc.h"
#include "classes/ml/ProcDesktop.h"
#include "classes/ml/WinView.h"
#include "classes/ml/WinProcRoot.h"
#include "classes/ml/WinViewRoot.h"
#include "classes/ml/_dsk/ProcDesktopBackGround.h"
#include "classes/ml/_dsk/ProcDesktopException.h"
#include "classes/ml/ProcDesktop.h"
#include "classes/ml/WinView.h"
#include "classes/ml/ProcDesktop.h"
#include "classes/ml/WinView.h"
#include "mm/mtl/FixStr.h"
#include "ml/CriticalSection.h"
#include "classes/ml/Device.h"
#include "classes/ml/DevGraph.h"
#include "classes/ml/LibMain.h"
#include "classes/ml/WinProcRoot.h"
#include "classes/ml/WinViewRoot.h"
#include "classes/ml/_dsk/ProcDesktopBackGround.h"
#include "classes/ml/_dsk/ProcDesktopException.h"
#include "ml/WorkRoot.h"
#include "ml/WorkRootState.h"
#include "ml/WorkUtil.h"
#include <string.h>
#include "classes/ml/CacheDraw.h"
#include "classes/ml/WorkObjFlowSystemPause.h"
#include "classes/ml/MsgParam.h"
#include "classes/ml/reslist.h"

namespace ml {

namespace _dsk {

// the desktop's state, in the original's .bss order (the names are the original's)
// s_flg: 0x1 dispInfo, 0x8 entryTable's flag, 0x40 cleared by the constructor
unsigned int s_flg;
unsigned int s_bitDisable;
const char* s_pszAutorun;
ProcDesktop::DESKTOP_ICON_DEF* s_pIconTable;
ProcDesktop::DESKTOP_ICON_DEF* s_pStaticTable;
void (*s_initializeNotify)();
void (*s_updateNotify)();
void (*s_finalizeNotify)();
mm::mtl::FixStr<128> s_selectAppName;
// the static initializer copies the build's __DATE__ " " __TIME__ into it (written out: that is the original's text)
mm::mtl::FixStr<128> s_revision("Aug 13 2026 12:19:45");
// counts the desktop's logged-in tails up to 30, then enables the library (wkTail; the name is the original's)
int s_nEnableHomeBtn;

}  // namespace _dsk

// The file statics GlobalMerge places in one .bss block (lbl_71011DAD50, 0x30 bytes), in the block's order. Proposed
// names, not the original's: the symbols leave them unnamed. _GLOBAL__sub_I stores the title bar colour at +0 and
// white at +0x20, setInitialBackCol stores +0x10. 1.0.0's ProcException::entry/remove and their list are not in
// Switch 2's file: the block ends the unit's .bss (0x71011DAD80, work_cpu.cpp's s_quePause follows), with no room
// for the list.
static mm::Col4 s_defaultTitleBarColor(0.4f, 0.5f, 0.6f, 1.0f);
static mm::Col4 s_initialBackCol(0.6f, 0.6f, 0.6f, 1.0f);
static mm::Col4 s_defaultFrameColor(mm::Col4::white);

void ProcDesktop::entryTable(DESKTOP_ICON_DEF* table, bool flag) {
    _dsk::s_pIconTable = table;
    if (flag) {
        _dsk::s_flg |= 8;
    } else {
        _dsk::s_flg &= ~8u;
    }
}

void ProcDesktop::autorun(const char* name) {
    _dsk::s_pszAutorun = name;
}

void ProcDesktop::dispInfo(bool disp) {
    if (disp) {
        _dsk::s_flg |= 1;
    } else {
        _dsk::s_flg &= ~1u;
    }
}

bool ProcDesktop::isDispInfo() {
    return _dsk::s_flg & 1;
}

WinView* ProcDesktop::getView() {
    if (get() != nullptr) {
        return get()->m_view;
    }
    return nullptr;
}

bool WinProc::wkStandbyLogin() {
    return WorkObj::wkStandbyLogin();
}

void ProcDesktop::wkStandby() {
    WorkObj::wkStandby();
}

void ProcDesktop::wkTail() {
    MicroThread* thread = mm::mtl::PtrSingleton<MicroThread>::get();
    if (thread != nullptr) {
        thread->tail();
    }
    if (isLoggedIn()) {
        if (_dsk::s_nEnableHomeBtn < 30) {
            _dsk::s_nEnableHomeBtn++;
            if (_dsk::s_nEnableHomeBtn >= 30) {
                WorkCpu::setEnableSystem();
            }
        }
    }
}

void ProcDesktop::wkRender() {}

void ProcDesktop::wkRenderAfter() {
    if (_dsk::s_flg & 0x40) {
        fn_7100BC53D0();
    }
}

WinView* WinProc::pssCreateView(const char* name, WorkObj* parent, short childCapacity) {
    mm::mtl::FixStr<64> viewName("WinView");
    viewName += name;
    // Switch 2 still builds the name but names the view "" (lbl_7100C0A041), like every work
    WinView* view = WorkUtil::createWork<WinView>("", parent, false);
    view->wkReplaceHasChild(childCapacity);
    view->attachRenderWork(this);
    unsigned int wid = view->m_wid;
    m_viewList.push_back(wid);
    m_viewWid = parent->m_wid;
    if (m_parent != nullptr && m_parent != mm::mtl::PtrSingleton<WinProcRoot>::get()) {
        view->updateViewPort(static_cast<WinProc*>(m_parent)->pssMakeClientRect());
        if (view->m_copyRender) {
            memcpy(&view->m_renderInfo.m_render->m_value, &view->m_renderInfo.m_cpu->m_value, sizeof(WinView::RENDER_INFO));
        }
    }
    return view;
}

bool ProcDesktop::wkStandbyLogout() {
    if (m_child.size() != 0 ||
        WorkRootState::getWork(mm::mtl::PtrSingleton<WinProcRoot>::get(), "ProcDesktopBack") != nullptr) {
        return false;
    }
    MicroThread::destroy();
    if (_dsk::s_finalizeNotify != nullptr) {
        _dsk::s_finalizeNotify();
        _dsk::s_finalizeNotify = nullptr;
    }
    for (DesktopIcon** it = m_icons.m_items; it != m_icons.m_items + m_icons.m_count; ++it) {
        if (*it != nullptr) {
            delete *it;
            *it = nullptr;
        }
    }
    DevFileTh::removeCb(this);
    return WinProc::wkStandbyLogout();
}

bool WinProc::pssDetachView() {
    for (reslist<unsigned int>::iterator it = m_viewList.begin(); it != m_viewList.end(); ++it) {
        WinView* view = WinViewRoot::getView(*it);
        if (view != nullptr) {
            view->detachRenderWork(this);
        }
    }
    m_viewList.clear();
    return true;
}

bool WinProc::pssDetachView(unsigned int wid) {
    reslist<unsigned int>::iterator it = std::find(m_viewList.begin(), m_viewList.end(), wid);
    if (it == m_viewList.end()) {
        return false;
    }
    unsigned int viewWid = *it;
    WorkObj* view = WorkRootState::getWork(viewWid);
    if (WorkRootState::getWork(mm::mtl::PtrSingleton<WinViewRoot>::get(), viewWid) == nullptr &&
        !WorkRootState::isEntryWork(viewWid, mm::mtl::PtrSingleton<WinViewRoot>::get())) {
        view = nullptr;
    }
    if (!((view->m_flags & 1) | view->m_updateStop)) {
        view->wkSetEvent(EVT(0));
    }
    static_cast<WinView*>(view)->detachRenderWork(this);
    m_viewList.erase(it);
    return true;
}

mm::Rect<int> WinProc::pssMakeClientRect() const {
    if (m_viewList.size() == 0) {
        return mm::Rect<int>(0, 0, 0, 0);
    }
    const WinView* view = static_cast<const WinView*>(WorkRootState::getWork(*m_viewList.begin()));
    int children = view->wkGetChild()->size();
    const WinView::RENDER_INFO* info = &view->m_renderInfo.m_render->m_value;
    mm::Pnt<int> ofs = info->m_frame.getClientOfs();
    mm::Pnt<int> pos = info->m_frame.m_pos;
    int w;
    int h;
    if (view->m_fullScreen) {
        w = DevGraph::getRootWidth();
        h = DevGraph::getRootHeight();
    } else {
        w = info->m_viewPort.m_size.x;
        h = info->m_viewPort.m_size.y;
    }
    int shift = children * 20;
    int dw = ((int)(w * 0.6f) - w) / 2;
    int dh = ((int)(h * 0.6f) - h) / 2;
    mm::Rect<int> rect;
    rect.w = w + dw * 2;
    rect.h = h + dh * 2;
    rect.x = pos.x + ofs.x + shift - dw;
    rect.y = pos.y + ofs.y + shift - dh;
    return rect;
}

static inline WinView* asWinView(WorkObj* obj) {
    return static_cast<WinView*>(obj);
}

WinView* WinProc::pssGetApplicationView() {
    WinView* view = nullptr;
    if (m_viewList.size() != 0) {
        view = asWinView(WorkRootState::getWork(*m_viewList.begin()));
    }
    ProcDesktop* desktop = ProcDesktop::get();
    WinViewRoot* root = WinViewRoot::get();
    if (desktop != nullptr) {
        while (view != nullptr) {
            if (desktop->m_view == view) {
                return view;
            }
            WorkObj* parent = (root == view->m_parent) ? nullptr : view->m_parent;
            if (parent == desktop->m_view) {
                return view;
            }
            view = asWinView(parent);
        }
        return nullptr;
    }
    while (view != nullptr) {
        WorkObj* parent = view->m_parent;
        if (root == parent || parent == nullptr) {
            return view;
        }
        view = asWinView(parent);
    }
    return nullptr;
}

DesktopIcon::DesktopIcon(const char* name, void (*func)()) : m_name(name), m_func(func), m_select(false) {
    m_rect = mm::Rect<int>(0, 0, DevGraph::fontGetWidth(name, FONT_STYLE(0), 1.0f), 25);
}

void ProcDesktop::debugEntryIcon() {
    DESKTOP_ICON_DEF* def = _dsk::s_pIconTable;
    if (def == nullptr) {
        return;
    }
    for (; def->m_name != nullptr; def++) {
        DesktopIcon* icon = DesktopIcon::create(WorkUtil::getWorkMem(), def->m_name, def->m_func);
        m_icons.m_items[m_icons.m_count++] = icon;
    }
}

ProcDesktop::~ProcDesktop() {}

void ProcDesktop::executeSelectApp() {
    ProcDesktop* desktop = get();
    if (desktop == nullptr) {
        return;
    }
    for (DesktopIcon** it = desktop->m_icons.m_items; it != desktop->m_icons.m_items + desktop->m_icons.m_count;
         ++it) {
        if (strcmp((*it)->m_name.m_str, _dsk::s_selectAppName.m_str) == 0) {
            _dsk::s_selectAppName = (*it)->m_name.m_str;
            if ((*it)->m_func != nullptr) {
                (*it)->m_func();
            }
            return;
        }
    }
}

// empty; CGLibSystemContext::fn_71008EA540 tail-calls it (Switch 2 only, no donor name)
void fn_7100BC5820() {}

void ProcDesktop::setStartNotify(void (*initialize)(), void (*update)(), void (*finalize)()) {
    _dsk::s_initializeNotify = initialize;
    _dsk::s_updateNotify = update;
    _dsk::s_finalizeNotify = finalize;
}

void ProcDesktop::setBuildRevision(const char* revision) {
    if (revision) {
        _dsk::s_revision = revision;
    }
}

__attribute__((used)) static WinView* s_renderView;

WinView* WinView::getView(bool sub) {
    if (s_renderView != nullptr && sub) {
        s_renderView->fontShadow(false);
    }
    return s_renderView;
}

bool WinView::evtFocusOn() {
    return true;
}

WinProc::WinProc(const char* name, WorkObj* parent, short childCapacity)
    : WorkObj(name, parent, childCapacity), m_viewWid(-1), m_focusMode(2) {
    m_viewList.create(16, m_mem);
}

WinProc::~WinProc() {}

bool WinProc::wkStandbyLogout() {
    pssDetachView();
    WinViewRoot::invalidProc(this);
    return WorkObj::wkStandbyLogout();
}

WinProcRoot::WinProcRoot(const char* name, WorkObj* parent) : WorkObj(name, parent, 32) {}

WinProcRoot::~WinProcRoot() {}

bool WinProcRoot::wkStandbyLogin() {
    if ((m_flags & 1) | m_updateStop) {
        return WorkObj::wkStandbyLogin();
    }
    if (!LibMain::isInitialized()) {
        return false;
    }
    WinViewRoot* views = mm::mtl::PtrSingleton<WinViewRoot>::get();
    if (views == nullptr || !views->isLoggedIn()) {
        return false;
    }
    // Switch 2 passes "" (lbl_7100C0A041) where 2.0.0 passed "ProcDesktop"
    ProcDesktop* desktop = new (WorkUtil::getWorkMem(), nullptr, 0) ProcDesktop("", this);
    WorkRootState::entryWork(desktop, this, false);
    return WorkObj::wkStandbyLogin();
}

bool WinProcRoot::wkStandbyLogout() {
    if (m_child.size() != 0) {
        return false;
    }
    return WorkObj::wkStandbyLogout();
}

WinProcRoot* WinProcRoot::create(WorkObj* parent) {
    // Switch 2 passes "" (lbl_7100C0A041) where 2.0.0 passed "WinProcRoot"
    WinProcRoot* root = new (WorkUtil::getWorkMem(), nullptr, 0) WinProcRoot("", parent);
    WorkRootState::entryWork(root, parent, false);
    return root;
}

// Proposed name, not the original's: the symbols leave it unnamed (lbl_7100ECFB98). WinViewRoot::cutOff sets it
// (1.0.0), the constructor clears it and renderView renders nothing while it is set.
static bool s_cutOff;

WinViewRoot::WinViewRoot(const char* name, WorkObj* parent)
    : WorkObj(name, parent, 128), m_current(nullptr), m_currentWork(nullptr), m_currentProc(nullptr), m_prevWid(-1) {
    m_currentList.create(128, m_mem);
    s_cutOff = false;
}

void WinViewRoot::cutOff(bool off) {
    s_cutOff = off;
}

WinViewPort::WinViewPort()
    : m_size(DevGraph::getRootWidth(), DevGraph::getRootHeight()),
      m_workSize(DevGraph::getRootWidth(), DevGraph::getRootHeight()), m_scroll(0, 0) {
    m_viewOfs[0] = 0;
    m_viewOfs[1] = 0;
    m_viewOfs[2] = 0;
    m_viewOfs[3] = 0;
}

void WinViewRoot::renderView() {
    WinViewRoot* root = get();
    if (root == nullptr || s_cutOff || ((root->m_flags & 1) | root->m_updateStop) ||
        mm::mtl::PtrSingleton<ProcDesktop>::get() == nullptr) {
        return;
    }
    for (reslist<WorkObj*>::iterator it = root->wkGetChild()->begin(); it != get()->wkGetChild()->end(); ++it) {
        static_cast<WinView*>(*it)->renderView();
    }
    float rate = WorkObjFlowSystemPause::getRate();
    if (rate != 0.0f) {
        DebDraw* draw = DebDraw::get(0xFFFFFFFF);
        draw->setOrtho();
        draw->setZComp(false);
        draw->setZWrite(false);
        draw->setCol(0.0f, 0.0f, 0.0f, rate);
        draw->renderRectFill(0, 0, DevGraph::getRootWidth(), DevGraph::getRootHeight());
    }
}

WinViewRoot::~WinViewRoot() {}

bool WinViewRoot::wkStandbyLogin() {
    if (Device::isAllReady() && LibMain::isInitialized() &&
        (WorkRoot::isWinDestroy() || DevGraph::isIgnore() || DevGraph::getRootWidth() != 0)) {
        return WorkObj::wkStandbyLogin();
    }
    return false;
}

bool WinViewRoot::wkStandbyLogout() {
    if (m_child.size() == 0 && mm::mtl::PtrSingleton<WinProcRoot>::get() == nullptr) {
        return WorkObj::wkStandbyLogout();
    }
    return false;
}

WinViewRoot* WinViewRoot::create(WorkObj* parent) {
    // Switch 2 passes "" (lbl_7100C0A041) where 2.0.0 passed "WinViewRoot"
    WinViewRoot* root = new (WorkUtil::getWorkMem(), nullptr, 0) WinViewRoot("", parent);
    WorkRootState::entryWork(root, parent, false);
    return root;
}

namespace _dsk {

bool ProcDesktopBackGround::wkStandbyLogout() {
    if (m_child.size() != 0) {
        return false;
    }
    return WinProc::wkStandbyLogout();
}

ProcDesktopException::ProcDesktopException(const char* name, WorkObj* parent) : WinProc(name, parent, 64) {}

ProcDesktopException::~ProcDesktopException() {}

bool ProcDesktopException::wkStandbyLogout() {
    if (m_child.size() != 0) {
        return false;
    }
    return WinProc::wkStandbyLogout();
}
}  // namespace _dsk
}  // namespace ml

// reslist<IWorkEvent*>'s destructors come from its table, which the WinView constructor emits (an explicit
// instantiation would make D1 an alias that ~WinView cannot inline)
// ProcDesktop::wkStandbyLogin makes the background through it (0x7100BC4F00)
template ml::_dsk::ProcDesktopBackGround* ml::WorkUtil::createWork<ml::_dsk::ProcDesktopBackGround>(
    const char* name, ml::WorkObj* parent, bool flag);

namespace ml {
namespace _dsk {

}  // namespace _dsk

// a body with one empty statement (likely a compiled-out debug macro in the original): with `{}` clang treats the
// body as trivial and threadval<RENDER_INFO>'s destructors skip each copy's table store before calling it
WinSplitFrame::~WinSplitFrame() {
    ;
}

// SW2 (0x7100BC6380): the render info's calculation copy is marked copying before it takes the frame's view and
// default colours, then copied into every other copy
WinView::WinView(const char* name, WorkObj* parent)
    : WorkObj(name, parent, 4), m_viewFlags(0), m_frameStyle(0), m_backAlpha(1.0f), m_currentPrio(11),
      m_copyRender(true) {
    m_renderWorks.create(16, m_mem);
    m_workEvents.create(16, m_mem);
    m_backCol = s_initialBackCol;
    m_windowRect = mm::Rect<int>(0, 0, 0, 0);
    m_renderInfo.m_state.m_flags |= 1;
    m_renderInfo.m_cpu->m_value.m_frame.setInfo(this);
    m_renderInfo.m_cpu->m_value.m_frame.m_color = s_defaultFrameColor;
    m_renderInfo.m_cpu->m_value.m_frame.m_titleBarColor = s_defaultTitleBarColor;
    m_renderInfo.copyCpu();
}

WinView::~WinView() {}

void WinView::getViewOfs(mm::Rect<int>& rect, bool) {
    CS lock(m_cs);
    rect.x = 0;
    rect.y = 0;
    rect.w = 0;
    rect.h = 0;
}
}  // namespace ml

// MsgParam<10>'s destructors (0x7100BC6A10, the deleting one 0x7100BCBAE0) come from its table, which the WinView
// constructor emits: no explicit instantiation (it would make D1 an alias the deleting destructor cannot inline)

namespace ml {

void WinView::destroyCtrlMemory() {
    for (reslist<WorkObj*>::iterator it = wkGetChild()->begin(); it != wkGetChild()->end(); ++it) {
        static_cast<WinView*>(*it)->destroyCtrlMemory();
    }
}

bool WinView::evtFocusOff() {
    m_renderInfo.m_cpu->m_value.m_frame.m_focusState = 8;
    return true;
}

mm::Pnt<int> WinView::getClientSize(bool cpu) const {
    if (m_fullScreen) {
        return mm::Pnt<int>(DevGraph::getRootWidth(), DevGraph::getRootHeight());
    }
    const RENDER_INFO* info = &(cpu ? m_renderInfo.m_cpu : m_renderInfo.m_render)->m_value;
    return mm::Pnt<int>(info->m_viewPort.m_size.x - info->m_viewPort.m_viewOfs[0] - info->m_viewPort.m_viewOfs[2],
                        info->m_viewPort.m_size.y - info->m_viewPort.m_viewOfs[1] - info->m_viewPort.m_viewOfs[3]);
}

bool WinView::detachRenderWork(const WorkObj* work) {
    unsigned int wid = work->m_wid;
    reslist<unsigned int>::iterator end = m_renderWorks.end();
    for (reslist<unsigned int>::iterator it = m_renderWorks.begin(); it != end;) {
        reslist<unsigned int>::iterator cur = it++;
        if (*cur == wid) {
            m_renderWorks.erase(cur);
        }
    }
    if (WinViewRoot::get() != nullptr) {
        if (WinViewRoot::getView(m_renderInfo.m_cpu->m_value.m_splitFrame.m_viewWid[0]) != nullptr) {
            WinViewRoot::getView(m_renderInfo.m_cpu->m_value.m_splitFrame.m_viewWid[0])->detachRenderWork(work);
        }
        if (WinViewRoot::getView(m_renderInfo.m_cpu->m_value.m_splitFrame.m_viewWid[1]) != nullptr) {
            WinViewRoot::getView(m_renderInfo.m_cpu->m_value.m_splitFrame.m_viewWid[1])->detachRenderWork(work);
        }
    }
    detachWorkEvent(work);
    return true;
}

bool WinView::detachWorkEvent(const IWorkEvent* event) {
    CS lock(m_cs2);
    reslist<IWorkEvent*>::iterator end = m_workEvents.end();
    for (reslist<IWorkEvent*>::iterator it = m_workEvents.begin(); it != end;) {
        reslist<IWorkEvent*>::iterator cur = it++;
        if (*cur == event) {
            m_workEvents.erase(cur);
        }
    }
    if (WinViewRoot::get() != nullptr) {
        if (WinViewRoot::getView(m_renderInfo.m_cpu->m_value.m_splitFrame.m_viewWid[0]) != nullptr) {
            WinViewRoot::getView(m_renderInfo.m_cpu->m_value.m_splitFrame.m_viewWid[0])->detachWorkEvent(event);
        }
        if (WinViewRoot::getView(m_renderInfo.m_cpu->m_value.m_splitFrame.m_viewWid[1]) != nullptr) {
            WinViewRoot::getView(m_renderInfo.m_cpu->m_value.m_splitFrame.m_viewWid[1])->detachWorkEvent(event);
        }
    }
    return true;
}

// the client area within the parent view, from the render bank: the frame's corner plus the client offset (written
// out here), the root's size while full screen, else the view's (inline: initializeClientScreen fills it; the name is
// not the original's)
static inline mm::Rect<int> getClientRect(const WinView* view) {
    const WinView::RENDER_INFO* info = &view->m_renderInfo.m_render->m_value;
    const WinView* framed = info->m_frame.m_view;
    int ofsY = 0;
    int ofsX = 0;
    if (framed->m_framed && !framed->m_fullScreen && !framed->m_frameOff) {
        ofsX = info->m_frame.m_frameWidth;
        if (framed->m_titleBar) {
            ofsY = ofsX * 2 + 22;
        } else {
            ofsY = ofsX;
        }
    }
    mm::Pnt<int> ofs(ofsX, ofsY);
    int y = info->m_frame.m_pos.y + ofs.y;
    int x = info->m_frame.m_pos.x + ofs.x;
    int w;
    int h;
    if (view->m_fullScreen) {
        w = DevGraph::getRootWidth();
        h = DevGraph::getRootHeight();
    } else {
        mm::Pnt<int> size = info->m_viewPort.m_size;
        w = size.x;
        h = size.y;
    }
    return mm::Rect<int>(x, y, w, h);
}

void WinView::initializeClientScreen(bool skip) {
    if (skip) {
        return;
    }
    DebDraw* draw = DebDraw::get(0xFFFFFFFF);
    draw->setZComp(false);
    draw->setZWrite(true);
    draw->pad_14c = 1.0f;
    draw->setDoubleSide(true);
    draw->setCol(mm::Col4(m_backCol.r, m_backCol.g, m_backCol.b, m_backCol.a * m_backAlpha));
    draw->begin(9, 1);
    draw->add(getClientRect(this));
    draw->end();
}

// Switch 2: none while the view is full screen, and the view's own client offset added at the end (each offset
// written out, as getClientRect does)
mm::Pnt<int> WinView::getFrameAbsPos(bool cpu) const {
    if (m_fullScreen) {
        return mm::Pnt<int>(0, 0);
    }
    const RENDER_INFO* info = &(cpu ? m_renderInfo.m_cpu : m_renderInfo.m_render)->m_value;
    mm::Pnt<int> pos = info->m_frame.m_pos;
    WinViewRoot* root = WinViewRoot::get();
    const WorkObj* parent = m_parent;
    while (root != parent && parent != nullptr) {
        const WinView* view = static_cast<const WinView*>(parent);
        int y = 0;
        int x = 0;
        if (!view->m_fullScreen) {
            const RENDER_INFO* parentInfo =
                &(cpu ? view->m_renderInfo.m_cpu : view->m_renderInfo.m_render)->m_value;
            const WinView* framed = parentInfo->m_frame.m_view;
            int ofsY = 0;
            int ofsX = 0;
            if (framed->m_framed && !framed->m_fullScreen && !framed->m_frameOff) {
                ofsX = parentInfo->m_frame.m_frameWidth;
                if (framed->m_titleBar) {
                    ofsY = ofsX * 2 + 22;
                } else {
                    ofsY = ofsX;
                }
            }
            x = parentInfo->m_frame.m_pos.x + ofsX;
            y = parentInfo->m_frame.m_pos.y + ofsY;
        }
        pos.x += x;
        pos.y += y;
        parent = view->m_parent;
    }
    const WinView* framed = info->m_frame.m_view;
    int ofsY = 0;
    int ofsX = 0;
    if (framed->m_framed && !framed->m_fullScreen && !framed->m_frameOff) {
        ofsX = info->m_frame.m_frameWidth;
        if (framed->m_titleBar) {
            ofsY = ofsX * 2 + 22;
        } else {
            ofsY = ofsX;
        }
    }
    return mm::Pnt<int>(pos.x + ofsX, pos.y + ofsY);
}

void WinView::wkTail() {
    applyRect();
    updateMsg();
    if (m_child.size() == 0 && m_renderWorks.size() == 0 && !isSplit(true)) {
        wkSetEvent(EVT(0));
    }
    applyPrio();
}

WinView* WinViewRoot::getFullScreenView() {
    if (get() == nullptr) {
        return nullptr;
    }
    WinView* desktop = ProcDesktop::getView();
    if (desktop == nullptr) {
        return nullptr;
    }
    for (reslist<WorkObj*>::iterator it = desktop->wkGetChild()->begin(); it != desktop->wkGetChild()->end(); ++it) {
        WinView* view = static_cast<WinView*>(*it);
        if ((view->m_flags & 1) | view->m_updateStop) {
            continue;
        }
        if (view->m_fullScreen) {
            return view;
        }
        mm::Rect<int> rect = getClientRect(view);
        if (rect.x == 0 && rect.y == 0 && !view->m_noFullScreen && rect.w == DevGraph::getRootWidth() &&
            rect.h == DevGraph::getRootHeight()) {
            return view;
        }
    }
    return desktop;
}

WorkObj* WinProc::pssGetParentView() {
    WorkObj* view = WorkRootState::getWork(m_viewWid);
    if (view == nullptr) {
        view = mm::mtl::PtrSingleton<WinViewRoot>::get();
    }
    return view;
}

WinView* WinViewRoot::getView(unsigned int wid) {
    if (get() != nullptr) {
        WorkObj* work = WorkRootState::getWork(wid);
        if (work != nullptr) {
            if (WorkRootState::getWork(get(), wid) != nullptr) {
                return static_cast<WinView*>(work);
            }
            if (WorkRootState::isEntryWork(wid, get())) {
                return static_cast<WinView*>(work);
            }
            return nullptr;
        }
        return static_cast<WinView*>(work);
    }
    return nullptr;
}

bool WinView::wkStandbyLogin() {
    if (LibMain::isInitialized() && WinViewRoot::get() != nullptr && WinViewRoot::get()->isLoggedIn()) {
        m_copyRender = false;
        if (!m_noLoginMsg && !m_noLoginMsg2) {
            m_msg.m_queue.push_back(MsgParam<10>::Msg(9));
            m_msg.m_last = static_cast<int>(m_msg.m_queue.size()) - 1;
        }
        return WorkObj::wkStandbyLogin();
    }
    return false;
}

bool WinView::wkStandbyLogout() {
    wkCheckTimeout(30000, m_child.size() == 0 && m_renderWorks.size() == 0 && !isSplit(true),
                   nullptr);  // SW2 builds the message out (LibMain::wkStandbyLogout passes none either)
    if (m_child.size() == 0 && (m_renderWorks.size() == 0 || m_forceLogout)) {
        for (reslist<unsigned int>::iterator it = m_renderWorks.begin(); it != m_renderWorks.end();
             it = m_renderWorks.begin()) {
            unsigned int wid = *it;
            m_renderWorks.erase(it);
            WorkObj* proc = WorkRootState::getWork(mm::mtl::PtrSingleton<WinProcRoot>::get(), wid);
            if (proc != nullptr) {
                static_cast<WinProc*>(proc)->pssDetachView(m_wid);
            }
        }
        WinViewRoot::invalidCurrent(this);
        return WorkObj::wkStandbyLogout();
    }
    return false;
}

void WinView::setInitialBackCol(const mm::Col4& col) {
    s_initialBackCol = col;
}

bool WinViewRoot::isCurrentChild(const WinView* parent, const WinView* view) {
    if (view == nullptr || get() == nullptr) {
        return false;
    }
    for (reslist<WorkObj*>::iterator it = parent->wkGetChild()->begin(); it != parent->wkGetChild()->end(); ++it) {
        if (*it == view || isCurrentChild(static_cast<const WinView*>(*it), view)) {
            return true;
        }
    }
    return false;
}

bool WinView::isSplit(bool cpu) const {
    const RENDER_INFO* info = &(cpu ? m_renderInfo.m_cpu : m_renderInfo.m_render)->m_value;
    return WinViewRoot::getView(info->m_splitFrame.m_viewWid[0]) != nullptr &&
           WinViewRoot::getView(info->m_splitFrame.m_viewWid[1]) != nullptr;
}

void ProcDesktop::OnPauseTrigger(bool pause, const char*) {
    if (pause) {
        _dsk::s_flg |= 0x20;
    } else {
        _dsk::s_flg &= ~0x20;
    }
    float spd = m_frameSpd;
    m_frameSpd = 0.0f;
    ProcDesktop* desktop = get();
    if (desktop != nullptr) {
        desktop->m_lastFrameSpd = spd;
        if (desktop->m_frameSpd != spd) {
            desktop->m_frameSpd = spd;
            DevGraph::setFrameSpd(spd * ((_dsk::s_flg & 0x20) ? 0.0f : 1.0f));
        }
    }
}

mm::Rect<int> WinView::getClientScissorRect(bool cpu) const {
    WinViewRoot* root = WinViewRoot::get();
    const WinView* parent = static_cast<const WinView*>(m_parent);
    if (root != m_parent && parent != nullptr && parent->isSplit(true)) {
        const RENDER_INFO* info = &(cpu ? parent->m_renderInfo.m_cpu : parent->m_renderInfo.m_render)->m_value;
        if (WinViewRoot::getView(parent->m_renderInfo.m_cpu->m_value.m_splitFrame.m_viewWid[0]) == this) {
            return info->m_splitFrame.getScissorRect1();
        }
        return info->m_splitFrame.getScissorRect2();
    }
    const RENDER_INFO* info = &(cpu ? m_renderInfo.m_cpu : m_renderInfo.m_render)->m_value;
    int x;
    int y;
    int w;
    int h;
    if (!m_fullScreen) {
        mm::Pnt<int> ofs = info->m_frame.getClientOfs();
        x = info->m_frame.m_pos.x + ofs.x + info->m_viewPort.m_viewOfs[0];
        y = info->m_frame.m_pos.y + ofs.y + info->m_viewPort.m_viewOfs[1];
        w = info->m_viewPort.m_size.x - info->m_viewPort.m_viewOfs[0] - info->m_viewPort.m_viewOfs[2];
        h = info->m_viewPort.m_size.y - info->m_viewPort.m_viewOfs[1] - info->m_viewPort.m_viewOfs[3];
    } else {
        x = info->m_viewPort.m_viewOfs[0];
        y = info->m_viewPort.m_viewOfs[1];
        w = DevGraph::getRootWidth();
        h = DevGraph::getRootHeight();
    }
    return mm::Rect<int>(x, y, w, h);
}

mm::Rect<int> WinView::getClientScissorAbsRect(bool cpu) const {
    mm::Rect<int> abs = getClientAbsRect(cpu);
    mm::Rect<int> scissor = getClientScissorRect(cpu);
    mm::Rect<int> rect;
    rect.x = abs.x;
    rect.y = abs.y;
    rect.w = scissor.w;
    rect.h = scissor.h;
    if (rect.x + rect.w >= DevGraph::getRootWidth()) {
        rect.w = DevGraph::getRootWidth() - rect.x;
    }
    if (rect.w < 0) {
        rect.w = 0;
    }
    if (rect.y + rect.h >= DevGraph::getRootHeight()) {
        rect.h = DevGraph::getRootHeight() - rect.y;
    }
    if (rect.h < 0) {
        rect.h = 0;
    }
    return rect;
}

// the view the work id wid names, if the root holds it or has it entered, with no check of the root (written out as in
// WinProc::pssDetachView; the name is not the original's)
static inline WinView* getRootView(unsigned int wid) {
    WorkObj* view = WorkRootState::getWork(wid);
    if (WorkRootState::getWork(mm::mtl::PtrSingleton<WinViewRoot>::get(), wid) == nullptr &&
        !WorkRootState::isEntryWork(wid, mm::mtl::PtrSingleton<WinViewRoot>::get())) {
        view = nullptr;
    }
    return static_cast<WinView*>(view);
}

void WinViewRoot::invalidCurrent(WinView* view) {
    WinViewRoot* root = get();
    if (root == nullptr) {
        return;
    }
    reslist<unsigned int>::iterator it = std::find(root->m_currentList.begin(), root->m_currentList.end(), view->m_wid);
    if (it != root->m_currentList.end()) {
        root->m_currentList.erase(it);
    }
    if (root->m_currentList.size() > 0) {
        reslist<unsigned int>::iterator found = root->m_currentList.begin();
        for (reslist<unsigned int>::iterator cur = root->m_currentList.begin(); cur != root->m_currentList.end();
             ++cur) {
            if (getRootView(*cur)->m_currentPrio <= getRootView(*found)->m_currentPrio) {
                found = cur;
            }
            if (getRootView(*cur)->m_wid == root->m_prevWid) {
                found = cur;
                break;
            }
        }
        if (root->m_current == view) {
            root->m_current = getView(*found);
        }
    } else {
        root->m_current = nullptr;
    }
}

void WinView::setFullScreen() {
    if (m_fullScreen) {
        m_fullScreen = 0;
        updateViewPort(m_windowRect);
        if (m_copyRender) {
            memcpy(&m_renderInfo.m_render->m_value, &m_renderInfo.m_cpu->m_value, sizeof(RENDER_INFO));
        }
    } else {
        const RENDER_INFO* info = &m_renderInfo.m_render->m_value;
        mm::Pnt<int> ofs = info->m_frame.getClientOfs();
        mm::Pnt<int> pos = info->m_frame.m_pos;
        mm::Pnt<int> size = info->m_viewPort.m_size;
        m_windowRect.x = pos.x + ofs.x;
        m_windowRect.y = pos.y + ofs.y;
        m_windowRect.w = size.x;
        m_windowRect.h = size.y;
        m_fullScreen = 1;
        updateViewPort(mm::Rect<int>(0, 0, DevGraph::getRootWidth(), DevGraph::getRootHeight()));
        if (m_copyRender) {
            memcpy(&m_renderInfo.m_render->m_value, &m_renderInfo.m_cpu->m_value, sizeof(RENDER_INFO));
        }
    }
}

void WinView::applyRect() {
    mm::Rect<int> rect;
    getViewOfs(rect, true);
    m_renderInfo.m_cpu->m_value.m_viewPort.m_viewOfs[1] = rect.x;
    m_renderInfo.m_cpu->m_value.m_viewPort.m_viewOfs[3] = rect.y;
    m_renderInfo.m_cpu->m_value.m_viewPort.m_viewOfs[0] = rect.w;
    m_renderInfo.m_cpu->m_value.m_viewPort.m_viewOfs[2] = rect.h;
    m_renderInfo.m_cpu->m_value.m_splitFrame.apply();
}

}  // namespace ml
