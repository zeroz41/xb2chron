// Switch 2: CGLibDlss, the NVN DLSS network (0x71008EDBA0..0x71008EE35C). Its own file: CGLibSystemContext's
// template destructors (PtrSingleton D2/D0 at 0x71008EDB60) close that file before this code starts.
#include "classes/grlib/context/CGLibSystemContext.h"
#include "classes/grlib/CGLibManager.h"
#include "nvn/nvn.h"
#include "nvn/nvn_FuncPtrInline.h"
#include "mtl/MemManager.h"

namespace grlib { namespace context {

CGLibDlss::CGLibDlss() : m_method(0), m_preset(5), m_changed(false), m_pStorage(nullptr), m_isInit(false) {}

CGLibDlss::~CGLibDlss() {
    nvnDlssNetworkFinalize(&m_network);
    if (m_pStorage != nullptr) {
        ::mtl::MemManager::deallocate(m_pStorage, 0, 0);
        m_pStorage = nullptr;
    }
    m_isInit = false;
}

void CGLibDlss::fn_71008EDC10() {
    nvnDlssNetworkFinalize(&m_network);
    if (m_pStorage != nullptr) {
        ::mtl::MemManager::deallocate(m_pStorage, 0, false);
        m_pStorage = nullptr;
    }
    m_isInit = false;
}

void CGLibDlss::fn_71008EDC60() {
    fn_71008EDD10(CGLibSystemContext::DLSS_OUTPUT_WIDTH, CGLibSystemContext::DLSS_OUTPUT_HEIGHT);
}

void CGLibDlss::fn_71008EDD10(int width, int height) {
    nvnQueueFinish(&CGLibManager::sys()->m_queue);
    if (m_isInit) {
        fn_71008EDC10();
    }
    fn_71008EDDC0(width, height);
}

}}  // namespace grlib::context
