// monolib_mm's own build: mm_lib's headers cite their paths from monolib_mm's build folder
#define MM_LIB_FROM_MONOLIB_MM
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <new>
#include <chrono>
#include "classes/ml/DevBase.h"
#include "classes/ml/DevClock.h"
#include "classes/ml/DevClockNx.h"
#include "classes/ml/DevFileArchiveNx.h"
#include "classes/ml/DevFileNxTh.h"
#include "classes/ml/DevFileTh.h"
#include "ml/DevFileParamTh.h"
#include "classes/ml/FileReadResult.h"
#include "classes/ml/DevFileArchiver.h"
#include "classes/ml/DevFileJob.h"
#include "classes/ml/DevFileJobValidArcNxTh.h"
#include "classes/ml/DevFileJobValidNxTh.h"
#include "classes/ml/DevFileWriterNx.h"
#include "classes/ml/DevGraphNx.h"
#include "grlib/CGLibState.h"
#include "ml/font/WriteStr.h"
#include "classes/ml/DevGraphQue.h"
#include "classes/ml/DevPad.h"
#include "classes/ml/DevPadNx.h"
#include "classes/ml/DevPerf.h"
#include "classes/ml/DevPerfNx.h"
#include "classes/ml/DevSetting.h"
#include "classes/ml/DevSettingNx.h"
#include "classes/ml/DevTouch.h"
#include "classes/ml/DevTouchNx.h"
#include "classes/ml/DeviceNx.h"
#include "classes/ml/TUnk_B777B8.h"
#include "classes/ml/LanguageInfo.h"
#include "classes/ml/MemoryAutoReleaser.h"
#include "classes/ml/WorkControl.h"
#include "classes/ml/WorkCpu.h"
#include "classes/ml/ErrViewer.h"
#include "classes/ml/LibMain.h"
#include "classes/ml/WorkSystem.h"
#include "classes/ml/Thread.h"
#include "nn/hid.h"
#include "nn/oe.h"
#include "nn/settings.h"
#include "nn/os.h"
#include "nn/time.h"
#include "nn/account.h"
#include "nn/diag.h"

#include "classes/ml/CacheDraw/DRLINE.h"
#include "classes/ml/CacheDraw/DRLINE_PNT.h"
#include "classes/ml/CacheDraw/DLINE_WIDTH.h"
#include "classes/ml/CacheDraw/DALPHA_BLEND.h"
#include "classes/ml/CacheDraw/DBEGIN.h"
#include "classes/ml/CacheDraw/DEND.h"
#include "classes/ml/CacheDraw/DADDV3_3.h"
#include "classes/ml/CacheDraw/DADDV3_2.h"
#include "classes/ml/CacheDraw/DADDV3_1.h"
#include "classes/ml/CacheDraw/DCLEAR.h"
#include "classes/ml/CacheDraw/DMAT.h"
#include "classes/ml/CacheDraw/DPERS.h"
#include "classes/ml/CacheDraw/DORTHO.h"
#include "classes/ml/CacheDraw/DCOL.h"
#include "classes/ml/CacheDraw/DTEX.h"
#include "classes/ml/CacheDraw/DDOUBLESIDE.h"
#include "classes/ml/CacheDraw/DZCOMP.h"
#include "classes/ml/CacheDraw/DZWRITE.h"
#include "classes/ml/CacheDraw/DRRECT.h"
#include "classes/ml/CacheDraw/DRRECT_FILL.h"
#include "classes/ml/CacheDraw/DRCUBE.h"
#include "classes/ml/CacheDraw/DRCIRCLE_MAT.h"
#include "classes/ml/CacheDraw/DRAXIS.h"
#include "classes/ml/CacheDraw/DRARROW.h"
#include "classes/ml/CacheDraw/DRARROW_CUBE.h"
#include "classes/ml/CacheDraw/DRSPHERE_REAL.h"
#include "classes/ml/CacheDraw/DRCONE_FILL.h"
#include "classes/ml/CacheDraw/DRCONE.h"
#include "classes/ml/CacheDraw/DRCYLINDER.h"
#include "classes/ml/CacheDraw/DRCAPSULE.h"
#include "classes/ml/CacheDraw/DRSQUARE.h"
#include "classes/ml/CacheDraw.h"
#include "classes/ml/DebDrawCmd.h"
#include "grlib/CGLibVtxVertex.h"
#include "mm/Col4.h"
#include "classes/ml/CacheDraw/DFONT32.h"
#include "classes/ml/CacheDraw/DFONT64.h"
#include "classes/ml/CacheDraw/DFONT128.h"
#include "classes/ml/CacheDraw/DFONT256.h"
#include "classes/ml/CacheDraw/DFONT_COL.h"
#include "classes/ml/CacheDraw/DFONT_SHADOW.h"
#include "classes/ml/CacheDraw/DFONT_FLUSH.h"
#include "classes/ml/CacheDraw/DFONT_SCALE.h"
#include "classes/ml/WinView.h"
#include "classes/ml/WinProcRoot.h"
#include "classes/ml/WinViewRoot.h"
#include "classes/ml/DevFont.h"
#include "classes/ml/DevFontLayer.h"
#include "classes/mm/Sphere.h"
#include "classes/ml/FileResTh.h"
#include "classes/mm/mtl/IAllocator.h"
#include "classes/ml/DevFontNx.h"
#include "classes/ml/DevFileBlackListNxTh.h"
#include "classes/ml/DevFileReaderTh.h"
#include "classes/ml/DevKeyboard.h"
#include "classes/ml/FileHandleTh.h"
#include "classes/ml/detail/FileLoader.h"
#include "nn/fs.h"
#include "zlib/zlib.h"
#include "ml/EventFileTh.h"
#include "ml/PathUtil.h"
#include "ml/MlMem.h"
#include "grlib/CGLibCtl.h"
#include "grlib/CGLibDecShader.h"
#include "grlib/CGLibShader.h"
#include "grlib/CGLibEtcUniformBlock.h"
#include "grlib/CGLibUniBaseUtility.h"
#include "ml/WorkRoot.h"
#include "ml/WorkUtil.h"
#include "classes/grlib/CGLibManager.h"
#include "mtl/MemManager.h"
#include "classes/mm/threading/EventWait.h"
#include "mm/threading/SpinLock.h"
#include "mm/threading/ThreadUtil.h"
#include "classes/ml/ControllerApplet.h"
#include "nn/ec.h"
#include "classes/ml/_reslist_base.h"
#include "classes/ml/reslist.h"

namespace mm {
namespace threading {

// SW2: the original holds this right after mm_thread_nx's code (ThreadNx's inline virtuals end that unit),
// ahead of EventWait, not at the end of mm_thread_util as on Switch 1
void ThreadUtil::resumeThread(MMTHREAD* thread) {
    nn::os::StartThread(thread);
}

EventWait::EventWait(bool manualClear, bool signaled) {
    CS lock(m_section);
    nn::os::InitializeEvent(&m_event, signaled,
                            manualClear ? nn::os::EventClearMode_ManualClear : nn::os::EventClearMode_AutoClear);
    m_initialized = true;
}

EventWait::~EventWait() {
    finalize();
}

void EventWait::finalize() {
    if (m_initialized) {
        nn::os::FinalizeEvent(&m_event);
        m_initialized = false;
    }
}

void EventWait::setSignal(bool signal) {
    if (signal) {
        nn::os::SignalEvent(&m_event);
    } else {
        CS lock(m_section);
        nn::os::ClearEvent(&m_event);
    }
}

bool EventWait::waitSignal(unsigned int milliseconds) {
    if (milliseconds != 0) {
        nn::TimeSpan timeout = nn::TimeSpan::FromMilliSeconds(milliseconds);
        return nn::os::TimedWaitEvent(&m_event, timeout);
    }
    nn::os::WaitEvent(&m_event);
    return true;
}

bool EventWait::isSignal() const {
    return nn::os::TimedWaitEvent(const_cast<nn::os::EventType*>(&m_event), nn::TimeSpan::FromMilliSeconds(0));
}

SpinLock::SpinLock() : m_lock(0) {}

void SpinLock::lock(float wait) {
    std::chrono::steady_clock::time_point start = std::chrono::steady_clock::now();
    while (__atomic_exchange_n(&m_lock, 1, __ATOMIC_ACQUIRE) == 1) {
        std::chrono::steady_clock::time_point now = std::chrono::steady_clock::now();
        float sec = (now - start).count() / 1000.0f / 1000000.0f;
        if (wait > 0.0f) {
            if (sec > wait) {
                return;
            }
        } else if (sec > 0.1f) {
            start = now;
            nn::os::SleepThread(nn::TimeSpan::FromMilliSeconds(1));
        }
    }
}

}}

#include "mm/Mat44.h"
#include "mm/Obb.h"

namespace mm {

void Obb::setMat(const Mat44& mat, const Vec3& size) {
    m_mat = mat;
    m_size = size;
}

}  // namespace mm
