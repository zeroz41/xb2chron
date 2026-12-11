#ifndef VM_YVM2_H
#define VM_YVM2_H

// monolib's script virtual machine (libs/monolib_mm/source/vm/yvm2, C): fw::ScriptInfo hands it the script it read.
// The parameter names are not the original's; the return values are what its callers test.
#ifdef __cplusplus
extern "C" {
#endif

// One script value (12 bytes, byte-packed: a string pointer sits at +4). Plugin functions build one on the stack
// to hand vmRetValSet their result. Packed to 1, not 2: playerData's methods zero it with stur xzr,[sp,#5] (an
// object at sp+4, only 1-aligned), which a 2-aligned layout cannot give.
#pragma pack(push, 1)
typedef struct VMData {
    unsigned char type;
    unsigned char pad_1;
    unsigned short hi;  // VMDATA_OC: the id the object's constructor was handed
    union {
        int i;
        float f;
        const char* str;
        unsigned short lo;
        void* obj;  // VMDATA_OC: the object
        unsigned long id;  // VMDATA_OC: an object that is a number (a thread object holds its thread's id); the name is not the original's
    } v;
} VMData;
#pragma pack(pop)

enum {
    VMDATA_NIL = 0,
    VMDATA_TRUE = 1,
    VMDATA_FALSE = 2,
    VMDATA_INT = 3,
    VMDATA_FIXED = 4,
    VMDATA_STRING = 5,
    VMDATA_ARRAY = 6,
    VMDATA_FUNCTION = 7,
    // a plugin function (the VM's type names: nil, int, fixed, string, array, function, plugin)
    VMDATA_PLUGIN = 8,
    // an object of a class (VMOC) a plugin registers; the name is not the original's
    VMDATA_OC = 9,
};

// The script thread a plugin function runs on (yvm2.c defines it).
typedef struct VMThread VMThread;

// One entry of a plugin's table (what a script calls as "<plugin>.<name>"), which ends with a null entry. A plugin
// function returns 1 when it set a return value, else 0. The name is not the original's.
typedef struct VMPluginFunc {
    const char* name;
    int (*func)(VMThread* pThread);
} VMPluginFunc;

// 1 when the plugin is registered (or already was), 0 when every slot is taken
int vmPluginRegist(const char* name, VMPluginFunc* pPlugin);

// A script-class method: (thread, the object a VMDATA_OC value holds), returns 1 when it set a return value. Each
// class's methods take their own object type, so its table casts them to this. The name is not the original's.
typedef int (*VMOCMethodFunc)(VMThread* pThread, void* pObj);

// A method of a script class: the VM looks it up by name (vmOCRegist fills nameLen).
typedef struct VMOCMethod {
    const char* name;
    VMOCMethodFunc func;
    int nameLen;
    unsigned char pad_14[4];
} VMOCMethod;

// A property of a script class (vmOCRegist fills nameLen); the layout past the name is unknown.
typedef struct VMOCProperty {
    const char* name;
    unsigned char pad_8[0x10];
    int nameLen;
    unsigned char pad_1C[4];
} VMOCProperty;

// A script class a plugin registers with vmOCRegist (ocAiDataRegist: "aiData").
typedef struct VMOC {
    const char* name;
    // makes the object a script asks for: (thread, ?, id), returns 1 after pushing a VMDATA_OC value
    int (*ctor)(VMThread* pThread, void* unused, unsigned long ocId);
    VMOCProperty* properties;
    VMOCMethod* methods;
} VMOC;

int vmOCRegist(VMOC* pOC);
// registers the class every object's methods fall back on (ocBuiltinRegist: "builtin")
void vmBuiltinOCRegist(VMOC* pOC);
// the index of the class's property / method (selector) of that name, negative when it has none (the builtin
// class's isExistProperty / isExistSelector test the sign)
int vmPropertySearch(VMOC* pOC, const char* name);
int vmSelectorSearch(VMOC* pOC, const char* name);

// argument no (from 1) of the running call; nonzero from vmArgOmitChk when the call left it out
VMData* vmArgPtrGet(VMThread* pThread, int no);
int vmArgOmitChk(VMThread* pThread, int no);
// the value of an argument; no (the argument's number, which every caller passes) is not read
int vmArgBoolGet(int no, VMData* pData);
int vmArgIntGet(int no, VMData* pData);
float vmArgFixedGet(int no, VMData* pData);
const char* vmArgStringGet(int no, VMData* pData);
int vmArgFunctionGet(int no, VMData* pData);
void vmRetValSet(VMThread* pThread, VMData* pData);
void vmWaitModeSet(VMThread* pThread);
// the running call's work state (yvm2.c): an index kept across waits, and three 8-byte work slots
int vmWkIdxGet(VMThread* pThread);
void vmWkIdxSet(VMThread* pThread, short idx);
void** vmWkGet(VMThread* pThread, int idx);
void splitFixed(float value, int* pSign, int* pInt, int* pFrac);

int vmLink(void* program);
int vmUnlink(void* program);
void vmStart(void* program);
// runs the started threads one step (fw::ScriptManager::update calls it each frame)
void vmExec(void);
int vmThreadIsFinish(void* program);
// Script threads by id (the thread script class's methods): vmThreadGetOC makes a thread of the script function
// func (from vmArgFunctionGet) and stores its id, nonzero on success; vmThreadStart starts the thread of that id
// with the running call's arguments (its return value is not known: its caller ignores it). Switch 2 adds reserved,
// handed to the new thread (thread(func) passes 0; the name is not the original's).
int vmThreadGetOC(VMThread* pThread, int func, int* pId, int reserved);
void vmThreadStart(VMThread* pThread, int id);
int vmThreadEnd(int id);
int vmThreadIsAlive(int id);
int vmThreadSleep(int id);
int vmThreadWakeup(int id);
// Raises a script exception on the thread (an OC constructor that could not make its object).
void vmOCExceptionThrow(VMThread* pThread);

// Reports an argument of the wrong type for the current thread (s_vmWork.pCurThread).
void vmArgErr(void);

// The VM's own steps (yvm2.c): one thread's run until it waits or ends (3 when it ended); the size bytes (1, 2 or 4,
// big-endian) of the running code at pc; a call of a script function (thread, function, link, ?) (unnamed in the
// symbols; Switch 1 had it at 0x71006EE9A0).
int vmCodeExecSub(VMThread* pThread);
unsigned int vmDataGet(VMThread* pThread, int pc, unsigned int size);
void fn_7100BE0DE0(VMThread* pThread, int funcNo, unsigned short linkNo, int);

// The VM's assertion report (defined in WriteStr.cpp): message, file, line.
void vmMlAssert(const char* message, const char* file, int line);

#ifdef __cplusplus
}
#endif

#endif
