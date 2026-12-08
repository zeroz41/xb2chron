// The gmk script plugin: its entries, its table and pluginGmkRegist. The entries are static and nothing names them:
// they keep placeholder fn_ names (their Switch 1 addresses).
#include "gf/FileStaticVec3.h"   // Switch 2: this unit constructs its two constants
#include "vm/yvm2.h"
#include "plugin/PluginRegist.h"
#include "classes/gf/GfEvent.h"
#include "classes/gf/GfFieldGmkTutorial.h"
#include "classes/gmk/GmkBattleChallengePortal.h"
#include "classes/mm/mtl/PtrSingleton.h"

// The plugin's return-value setter. Inferred: the name is not the original's.
static inline void vmRetIntSet(VMThread* pThread, int value) {
    VMData ret;
    ret.type = VMDATA_INT;
    ret.v.i = value;
    vmRetValSet(pThread, &ret);
}

// gmk.getStartId
static int fn_710066978C(VMThread* pThread) {
    vmRetIntSet(pThread, mm::mtl::PtrSingleton<gf::GfFieldGmkTutorial>::sys()->m_arg);
    return 1;
}

// gmk.openPortal
static int fn_71006697CC(VMThread* pThread) {
    gf::GfEvent::callOpenPortal();
    if (!gmk::GmkBattleChallengePortal::openPortal()) {
        vmWaitModeSet(pThread);
    }
    return 0;
}

// The gmk plugin's table. Proposed name, not the original's: the symbols leave it unnamed (lbl_7100E8BC10).
static VMPluginFunc s_gmkPlugin[] = {
    {"getStartId", fn_710066978C},
    {"openPortal", fn_71006697CC},
    {nullptr, nullptr},
};

void pluginGmkRegist() {
    vmPluginRegist("gmk", s_gmkPlugin);
}
