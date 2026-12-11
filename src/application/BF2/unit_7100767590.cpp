// The wait script plugin (its entry, table and pluginWaitRegist) and the thread script class (its constructor
// function, methods, tables and ocThreadRegist). The functions are static and nothing names them: they keep
// placeholder fn_ names (their Switch 1 addresses).
#include "vm/yvm2.h"
#include "plugin/PluginRegist.h"

// The thread methods' return-value setter. Inferred: the name is not the original's.
static inline void vmRetBoolSet(VMThread* pThread, bool value) {
    VMData ret;
    ret.type = value ? VMDATA_TRUE : VMDATA_FALSE;
    vmRetValSet(pThread, &ret);
}

// wait.frame
static int fn_710066AB18(VMThread* pThread) {
    int frame = vmArgIntGet(1, vmArgPtrGet(pThread, 1));
    int idx = vmWkIdxGet(pThread);
    // the frames left, in the VM's 20.12 fixed point
    int* pRest = reinterpret_cast<int*>(vmWkGet(pThread, 0));
    if (idx == 0) {
        *pRest = frame << 12;
        vmWkIdxSet(pThread, 1);
    } else {
        int rest = *pRest;
        *pRest = rest - 0x1000;
        if (rest <= 0x1000) {
            return 0;
        }
    }
    vmWaitModeSet(pThread);
    return 0;
}

// The wait plugin's table. Proposed name, not the original's: the symbols leave it unnamed (lbl_7100E8C140).
static VMPluginFunc s_waitPlugin[] = {
    {"frame", fn_710066AB18},
    {nullptr, nullptr},
};

void pluginWaitRegist() {
    vmPluginRegist("wait", s_waitPlugin);
}

// The thread script class: a script makes a thread of one of its functions (thread(func)) and starts, ends, joins,
// sleeps and wakes it by the thread's id, which is the object's value. The methods are the table's strings.

// thread(func): a thread of the script function func
static int fn_710066ABB0(VMThread* th, void* unused, unsigned long ocId) {
    VMData ret;
    int func = vmArgFunctionGet(1, vmArgPtrGet(th, 1));
    int id;
    if (!vmThreadGetOC(th, func, &id, 0)) {
        vmOCExceptionThrow(th);
        return 0;
    }
    ret.type = VMDATA_OC;
    ret.hi = ocId;
    ret.v.id = static_cast<unsigned int>(id);
    vmRetValSet(th, &ret);
    return 1;
}

// thread.start
static int fn_710066AC34(VMThread* th, int id) {
    vmThreadStart(th, id);
    return 0;
}

// thread.end. Switch 2 takes the id as 64 bits in end, sleep and wakeup (it hands x1 on whole, mov x0, x1, where
// isAlive and join narrow it, mov w0, w1); the type is inferred.
static int fn_710066AC4C(VMThread* th, unsigned long id) {
    vmThreadEnd(id);
    return 0;
}

// thread.isAlive
static int fn_710066AC68(VMThread* th, int id) {
    vmRetBoolSet(th, vmThreadIsAlive(id));
    return 1;
}

// thread.join: waits while the thread runs
static int fn_710066ACB4(VMThread* th, int id) {
    if (vmThreadIsAlive(id)) {
        vmWaitModeSet(th);
    }
    return 0;
}

// thread.sleep
static int fn_710066ACE8(VMThread* th, unsigned long id) {
    vmThreadSleep(id);
    return 0;
}

// thread.wakeup
static int fn_710066AD04(VMThread* th, unsigned long id) {
    vmThreadWakeup(id);
    return 0;
}

// The thread class's methods. Proposed name, not the original's: the symbols leave it unnamed (lbl_7100E8C180).
static VMOCMethod s_threadMethods[] = {
    {"start", reinterpret_cast<VMOCMethodFunc>(&fn_710066AC34), 0},
    {"end", reinterpret_cast<VMOCMethodFunc>(&fn_710066AC4C), 0},
    {"isAlive", reinterpret_cast<VMOCMethodFunc>(&fn_710066AC68), 0},
    {"join", reinterpret_cast<VMOCMethodFunc>(&fn_710066ACB4), 0},
    {"sleep", reinterpret_cast<VMOCMethodFunc>(&fn_710066ACE8), 0},
    {"wakeup", reinterpret_cast<VMOCMethodFunc>(&fn_710066AD04), 0},
    {nullptr, nullptr, 0},
};

// The thread script class. Proposed name, not the original's: the symbols leave it unnamed (lbl_7100E8C160).
static VMOC s_threadOC = {"thread", &fn_710066ABB0, nullptr, s_threadMethods};

void ocThreadRegist() {
    vmOCRegist(&s_threadOC);
}
