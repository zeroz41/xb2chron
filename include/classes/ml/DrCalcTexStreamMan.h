#ifndef CLASSES_ML_DRCALCTEXSTREAMMAN_H
#define CLASSES_ML_DRCALCTEXSTREAMMAN_H

#include "classes/ml/IWorkEvent.h"
#include "classes/mm/mtl/PtrSingleton.h"
#include "classes/mm/threading/EventWait.h"
#include "mm/mtl/FixStr.h"
#include "mm/mtl/FixedVector.h"
#include "ml/DrResMdoSeamMemMan.h"
#include "classes/ml/DrCalcTexStmObj.h"

namespace ml { class DrCalcTexStreamMan; }
namespace ml { class DrCalcStmListObj; }
namespace ml { class DrCalcStmShareTex; }
namespace ml { class CriticalSection; }
namespace ml { class EventFileTh; }
namespace ml { class DevFileParamTh; }
namespace ml { class FileHandleTh; }
namespace mm { namespace threading { class Thread; }}

namespace ml {
// Switch 2's texture streamer (rewritten: it reads on a thread of its own, "testure stream", and takes the file
// events itself): 0x10E0 bytes, table lbl_7100E50C78 (IWorkEvent's slots, OnFileEvent at slot 9), PtrSingleton's at
// 0x8 (lbl_7100E50CE8); DrMan's constructor news it and calls setupMem
class DrCalcTexStreamMan : public IWorkEvent, public ::mm::mtl::PtrSingleton< ::ml::DrCalcTexStreamMan> {
public:
    enum { STOCK_MAX = 0x200 };  // Switch 1's stock lists' length (the name is not the original's)

    // a pending read and the object it is for (OnFileEvent finds the handle, release cancels it; the struct's and
    // fields' names are not the original's)
    struct FileRead {
        FileHandleTh* m_handle;
        void* m_target;
    };
    // a memory request: what reads it and its size (fn_71007DACC0 appends one; the names are not the original's)
    struct MemRequest {
        void* m_target;
        void* m_param;
        unsigned int m_size;  // the thread's step 7 copies it zero-extended
    };

    DrCalcTexStreamMan();
    virtual ~DrCalcTexStreamMan();  // slot 0
    // slot 9 (IWorkEvent's): a finished read's handle searched in the three read lists under the file lock
    virtual bool OnFileEvent(EventFileTh* pEvent);

    // the lock of the stream lists (the stream lists' release calls it out of line)
    static CriticalSection& getCriticalSection();
    // num memory objects (the first one covering all of the size bytes allocated) and the stream thread (the
    // parameter names are not the original's)
    void setupMem(int num, unsigned int size, unsigned int);

    // the stream list of the named texture stream (DrStmReadCheck's constructor; the parameter name is not the
    // original's)
    DrCalcStmListObj* createTexStmListObj(const char* name);
    // the reads canceled, the thread ended, the lists' objects deleted, the memory given back (the destructor's;
    // Switch 1's release, which its destructor calls likewise)
    void release();
    // DrMan::apply calls it where Switch 1's apply called entryJob: the thread woken (bit 1 of m_threadFlags set)
    void entryJob();
    // Switch 2: DrMan::fn_71007D2220 calls it (ScnRenderDrSys::fn_71007B02E0's call) where Switch 1's DrMan::tail
    // began with jobWait: it waits while bit 1 of m_threadFlags is set (sleeping between tests)
    void fn_71007D8420();
    // Switch 1's (Switch 2's DrMan does not call it)
    void jobWait();
    // the thread's function (setupMem hands it and the manager to mm::threading::Thread::create; Switch 1's
    // jobUpdate took two arguments): fn_71007D80E0 runs, 0 returned
    static unsigned int fn_71007D80C0(void* arg);
    // the thread's loop (waits for m_event, runs the stream steps until bit 2 of m_threadFlags is set)
    void fn_71007D80E0();
    // the thread's steps 0, 3, 4, 5, 6 and 8 (fn_71007D80E0 calls them by m_step)
    void fn_71007D8480();
    void fn_71007D8780();
    void fn_71007D89C0();
    void fn_71007D8AE0();
    void fn_71007D8E60();
    void fn_71007D9300();
    // the error waits add each list's read size (the name is the symbols')
    void callOptimization(unsigned int size);
    // the 0x18-byte memory requests' count limit: fewer than 0x40 taken
    bool fn_71007DAD60() const;
    // a memory request appended; its size added to m_reqSize
    void fn_71007DACC0(void* target, void* param, int size);
    // whether the requests' sizes fit in m_reqLimit
    bool fn_71007DA820() const;
    // bit 9 of m_flags
    bool fn_71007DA7E0() const;
    // m_reserved1018 set to 0xA0
    void fn_71007DA7D0();
    // the stream level lowered to level when it is not below it: whether level is at most the previous frame's
    // (Switch 1 inlined the same test into its stream states)
    bool fn_71007DA7F0(int level);
    DrCalcTexStmObj* createChildObj(DrCalcTexStmObj* obj, unsigned int);
    // obj given back: merged into a free neighbour (whose object goes to the spare list) (Switch 2's: its callers
    // are Switch 1's clearMemObj callers, the same merge of the previous then the next free object)
    void clearMemObj(DrCalcTexStmObj* obj);
    // obj given back unless bit 11 of its flags is set, then cleared (the stream lists' memory objects; Switch 1's
    // callers did the null test and the clear around clearMemObj themselves)
    void fn_71007DA420(DrCalcTexStmObj*& obj);
    // tex taken out of the manager's lists (DrCalcStmShareTex's destructor calls both before it gives its memory
    // back): its pending reads canceled and taken out of m_texReads, then of m_subReads
    void fn_71007DB280(DrCalcStmShareTex* tex);
    void fn_71007DB5A0(DrCalcStmShareTex* tex);
    // the pending list reads of obj canceled and taken out (under the read lock; ~DrCalcStmListObj's call)
    void fn_71007DAF40(DrCalcStmListObj* obj);
    // whether fewer list reads are pending than the limit (16 for the fast reads, else 8; under the read lock)
    bool fn_71007DAD70(bool fast);
    // the read of param asked for with the manager as its listener; its handle kept with obj in m_listReads (under
    // the read lock): whether the read was taken
    bool fn_71007DAE50(DrCalcStmListObj* obj, DevFileParamTh& param);
    // fn_71007DAD70 and fn_71007DAE50 for the shared textures' reads (m_texReads)
    bool fn_71007DB0A0(bool fast);
    bool fn_71007DB180(DrCalcStmShareTex* tex, DevFileParamTh& param);
    // the same for the third list (m_subReads; DrCalcStmShareTex::fn_71007DF930's read)
    bool fn_71007DB4A0(DrCalcStmShareTex* tex, DevFileParamTh& param);
    // the shared texture of key found in m_shareLists[key & 0xF], else made with the sizes; its users counted
    // (not written yet)
    DrCalcStmShareTex* fn_71007DA6C0(unsigned int key, unsigned int size, unsigned int size2);
    // a free memory object of size bytes: searched from the back when bit 0 or 11 of m_flags is set
    // (fn_71007DA120, below limit when one is given), else from the front (fn_71007DA2A0)
    DrCalcTexStmObj* fn_71007DA0F0(unsigned int size);
    DrCalcTexStmObj* fn_71007DA120(unsigned int size, void* limit);
    DrCalcTexStmObj* fn_71007DA2A0(unsigned int size);
    // fn_71007DA0F0's search, from the front for MEM_LARGE_SIZE bytes or more
    DrCalcTexStmObj* fn_71007DA3F0(unsigned int size);
    // whether size bytes can be had (below MEM_LARGE_SIZE always; else a free object of size bytes before the
    // first used one smaller than MEM_LARGE_SIZE); if not the wait for size bytes is set (bit 10 of m_flags)
    bool fn_71007DAD00(unsigned int size);
    // obj cut after size bytes: a spare object takes the rest (Switch 1's inline; the name is not the original's)
    static DrCalcTexStmObj* splitMemObj(DrCalcTexStmObj* obj, unsigned int size);
    // the reads' sizes are rounded up to it (0x1000, lbl_7100E8CE18)
    static unsigned int MEM_4K_ALIGNMENT;
    // 0x800000 (lbl_7100E8CE1C): the size from which memory is searched from the front (the name is not the
    // original's)
    static unsigned int MEM_LARGE_SIZE;

    // (the field names are not the original's) 0x10: the memory objects covering m_mem; 0x20: the spare ones
    DrResChankList<DrCalcTexStmObj> m_memList;
    DrResChankList<DrCalcTexStmObj> m_spareList;
    // 0x30, 0x40, 0x60: lists of stream lists (release deletes their objects; the constructor clears the ones from
    // 0x40 twice)
    DrResChankList<DrCalcStmListObj> m_stmList;
    DrResChankList<DrCalcStmListObj> m_stmSubLists[2];
    // 0x60: the shared textures by key & 0xF (fn_71007DA6C0 finds or adds one; the name is not the original's)
    DrResChankList<DrCalcStmShareTex> m_shareLists[16];
    // 0x160, 0x268, 0x370: the pending reads (OnFileEvent; the first list's targets are stream lists)
    ::mm::mtl::FixedVector<FileRead, 16> m_listReads;
    ::mm::mtl::FixedVector<FileRead, 16> m_texReads;
    ::mm::mtl::FixedVector<FileRead, 6> m_subReads;
    // 0x3D8: the stream thread's step (fn_71007D80E0 switches on it, 11 ends a job; the constructor and entryJob
    // zero it; the name is not the original's)
    int m_step;
    unsigned int m_memSize;     // 0x3DC: setupMem's size
    unsigned int m_reqLimitMax;  // 0x3E0: setupMem's third argument
    unsigned int m_reqLimit;    // 0x3E4: setupMem's third argument; fn_71007DA820 compares m_reqSize with it
    unsigned int m_reqSize;     // 0x3E8: the memory requests' sizes added up
    // 0x3EC: how much of the last memory request step 7 copied so far (0x80000 at a time; the name is not the
    // original's)
    unsigned int m_copyOffset;
    unsigned int m_flags;       // 0x3F0: bits 0 and 11 pick the free-object search's direction, bit 10 a wait
    int m_reserved3f4;          // 0x3F4: zeroed by the constructor, setupMem and release
    unsigned char pad_3f8[0x4];
    unsigned int m_memObjNum;   // 0x3FC: setupMem's num
    unsigned int m_maxFreeSize;  // 0x400: the largest free memory object's size the search saw
    unsigned int m_waitSize;    // 0x404: the size a wait is for
    unsigned int m_reserved408;  // 0x408: zeroed by the constructor
    unsigned char pad_40c[0x4];
    DrCalcTexStmObj* m_memObjs;  // 0x410: the m_memObjNum memory objects
    void* m_mem;                // 0x418: the memory the objects share
    MemRequest m_requests[0x40];  // 0x420
    unsigned char pad_a20[0x1E0];
    int m_requestNum;           // 0xC00: m_requests taken
    int m_reservedC04;          // 0xC04: zeroed with m_requestNum by the constructor
    unsigned char m_reservedC08[0x200];  // 0xC08: zeroed by setupMem
    unsigned char pad_e08[0x200];
    unsigned long m_reserved1008;  // 0x1008: zeroed by setupMem
    int m_errReadSize;          // 0x1010: callOptimization adds to it
    short m_reserved1014;       // 0x1014: zeroed by the constructor
    short m_reserved1016;       // 0x1016: zeroed by setupMem
    short m_reserved1018;       // 0x1018: zeroed by the constructor, 0xA0 from fn_71007DA7D0
    short m_reserved101a;       // 0x101A: zeroed by the constructor
    int m_reserved101c;         // 0x101C: zeroed by the constructor
    unsigned char pad_1020[0x4];
    int m_stmLevel;             // 0x1024: 3 from the constructor; fn_71007DA7F0 lowers it
    int m_prevStmLevel;         // 0x1028: 3 from the constructor
    unsigned char pad_102c[0x4];
    ::mm::threading::Thread* m_thread;  // 0x1030: setupMem's stream thread, released by release
    ::mm::threading::EventWait m_event;  // 0x1038: wakes the thread (entryJob)
    // 0x1098, atomic: bit 1 the thread is asked to run (entryJob sets it, the thread clears it), bit 2 it is asked to
    // end (release)
    unsigned int m_threadFlags;
    ::mm::mtl::FixStr<64> m_texDir;  // 0x109C: "chr/tex/" from the constructor
};
}  // namespace ml

#endif
