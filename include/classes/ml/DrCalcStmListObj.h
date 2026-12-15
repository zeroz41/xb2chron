#ifndef CLASSES_ML_DRCALCSTMLISTOBJ_H
#define CLASSES_ML_DRCALCSTMLISTOBJ_H

#include "classes/ml/IWorkEvent.h"
#include "mm/mtl/FixStr.h"
#include "ml/DrResMdoSeamMemMan.h"
#include "grlib/CGLibTextureBuffer.h"

namespace ml { class EventFileTh; }
namespace ml { class FileHandleTh; }
namespace ml { class DrCalcTexStmObj; }
namespace ml { class DrCalcTexStreamMan; }
namespace grlib { class CGLibTextureBuffer; }
namespace ml { class DrResMdoVertex; }

namespace ml {
// what DrCalcTexStreamMan::afterUpdate hands each stream list (the name is the symbols'; the fields' names are
// not the original's)
struct DrStmListAfterArg {
    bool m_reserved0;  // 0x0: zeroed by afterUpdate (the name is not the original's)
    bool m_memChk;   // 0x1: set while bit 1 of the manager's m_flags is
    int m_size;      // 0x4: the manager's m_errReadSize, less what the idle lists hold
};

// a stream's textures (Switch 2): 0x20 bytes, table lbl_7100E50D28 (constructor 0x71007DB960; the symbols name its
// slot 2 createWork). setupInfo news it, or the second form with table lbl_7100E50D90 (constructor 0x71007DEE90),
// by bit 0x400 of the stream's flags, and keeps it at DrCalcStmListObj 0xB8
// The interface both forms share (abstract: its constructor and destructor are inline and only store a table the
// derived ones overwrite, so no symbol carries its name; the name is not the original's). The slots are named by
// DrCalcStmWork's functions; DrCalcStmShareWork overrides each.
class DrCalcStmWorkBase {
public:
    virtual ~DrCalcStmWorkBase() {}
    // slot 2: takes num entries in buf and returns the bytes they take
    virtual int createWork(unsigned char* buf, unsigned int num) = 0;
    // slot 3: texture idx, null until the work is ready
    virtual grlib::CGLibTextureBuffer* fn_71007DBBA0(unsigned int idx) = 0;
    // slot 4: everything given back and the work emptied (the destructors call it)
    virtual void fn_71007DBAC0() = 0;
    // slot 5: the textures given back, the entries kept
    virtual void fn_71007DBB40() = 0;
    // slot 6: the work marked ready (fn_71007DC820 calls it once the entries are set)
    virtual void fn_71007DBBC0() = 0;
};

// a stream's own textures
class DrCalcStmWork : public DrCalcStmWorkBase {
public:
    // out of line on Switch 2 (0x71007DB960, setupInfo's call)
    DrCalcStmWork();
    virtual ~DrCalcStmWork();
    // constructs num textures in buf (0x78 bytes each) and returns the bytes they take
    virtual int createWork(unsigned char* buf, unsigned int num);
    virtual grlib::CGLibTextureBuffer* fn_71007DBBA0(unsigned int idx);
    virtual void fn_71007DBAC0();
    virtual void fn_71007DBB40();
    virtual void fn_71007DBBC0();
    // the bytes num textures take (setupInfo sizes the stream's memory with it before the work is made)
    static int fn_71007DBA30(unsigned int num);

    // (field names are not the original's)
    int m_num;                         // 0x8: the textures in m_pTex
    grlib::CGLibTextureBuffer* m_pTex;  // 0x10: createWork's buffer
    bool m_ready;                      // 0x18: fn_71007DBBA0 hands textures out once it is set
};

// one texture several streams share: 0xD8 bytes, table lbl_7100E50DD8 (constructor fn_71007DF250, destructor
// fn_71007DF440); DrCalcTexStreamMan::fn_71007DA6C0 finds or makes it by key and counts its users (the name is
// not the original's)
class DrCalcStmShareTex : public DrResChankList<DrCalcStmShareTex>::Node {
public:
    DrCalcStmShareTex();
    virtual ~DrCalcStmShareTex();

    // a state of the texture (the constructor starts it at fn_71007DF2B0)
    // (void: the states return nothing, fn_71007DF500 tail-calls them)
    typedef void (DrCalcStmShareTex::*Func)();
    // m_func run unless the texture is dropped (DrCalcTexStreamMan::fn_71007D8780's call)
    void fn_71007DF500();

    // the states (Switch 2; their names are not known): fn_71007DF2B0 asks for memory and the read, fn_71007DF820
    // waits for it, fn_71007DF900 ... fn_71007DFD90 build the texture; fn_71007DF8F0 marks a failed texture
    void fn_71007DF2B0();
    void fn_71007DF820();
    void fn_71007DF8F0();
    void fn_71007DF900();
    void fn_71007DF930();
    void fn_71007DFC70();
    void fn_71007DFD90();

    // (field names are not the original's)
    Func m_func;                          // 0x18
    // 0x28: the read's memory and the second one fn_71007DF930's steps take (the destructor gives both back with
    // DrCalcTexStreamMan::fn_71007DA420)
    DrCalcTexStmObj* m_pMemObjs[2];
    unsigned int m_key;    // 0x38: what fn_71007DA6C0 finds it by (bucket key & 0xF) and the file's name ("%08x")
    unsigned int m_size;   // 0x3C: the read's size (fn_71007DF2B0 asks DrCalcTexStreamMan::fn_71007DA0F0 for it)
    unsigned int m_size2;  // 0x40: the size fn_71007DF930's steps hand on (zeroed when done)
    // 0x44: bit 0 set by DrCalcStmShareWork::fn_71007DF200, bits 1 and 9 the read asked for, bit 3 the read done,
    // bit 4 the read failed, bit 5 its data taken (m_pData), bit 6 the texture usable (DrCalcStmShareWork::
    // fn_71007DBBA0), bit 7 failed (fn_71007DF8F0), bit 8 dropped (fn_71007DA6C0 and fn_71007DF500 pass over it),
    // bit 10 handed to DrCalcTexStreamMan::fn_71007DB0A0
    unsigned int m_flags;
    short m_useCount;      // 0x48: the works holding it (fn_71007DA6C0 counts up, fn_71007DBB40 down)
    short m_waitFrame;     // 0x4A: frames a state waited (each state change clears it)
    signed char m_retry;   // 0x4C: fn_71007DFC70 and fn_71007DFD90 move on after 3
    unsigned char pad_4d[0x3];
    const void* m_pData;   // 0x50: the read's memory, taken by fn_71007DF820
    int m_dataSize;        // 0x58: its size
    unsigned char m_reserved5c;  // 0x5C: zeroed by the constructor (one 14-byte clear with m_pData: two bytes)
    unsigned char m_reserved5d;  // 0x5D: zeroed by the constructor
    unsigned char pad_5e[0x2];
    grlib::CGLibTextureBuffer m_tex;  // 0x60
};

// the second form (table lbl_7100E50D90, constructor 0x71007DEE90): the entries point to shared textures, each
// counted once per user (the name is not the original's)
class DrCalcStmShareWork : public DrCalcStmWorkBase {
public:
    DrCalcStmShareWork();
    virtual ~DrCalcStmShareWork();
    virtual int createWork(unsigned char* buf, unsigned int num);  // 0x71007DEF80
    virtual grlib::CGLibTextureBuffer* fn_71007DBBA0(unsigned int idx);  // 0x71007DEFC0
    virtual void fn_71007DBAC0();  // 0x71007DEFF0
    virtual void fn_71007DBB40();  // 0x71007DF040
    virtual void fn_71007DBBC0();  // 0x71007DFE00
    // the bytes num entries take (setupInfo's call)
    static int fn_71007DEF70(unsigned int num);
    // entry idx set (fn_71007DC820, from DrCalcTexStreamMan::fn_71007DA6C0)
    void fn_71007DEFE0(DrCalcStmShareTex* tex, unsigned int idx);
    // bit 0 of every entry's flags set (fn_71007DECF0's call)
    void fn_71007DF200();
    // whether every entry's texture is in (its flags 0xC0), each entry then marked 0x400 when mark is set
    // (DrCalcStmListObj::fn_71007DEC50's call with m_flags bit 19)
    bool fn_71007DF0C0(bool mark);

    // (field names are not the original's)
    int m_num;                   // 0x8: the entries
    DrCalcStmShareTex** m_ppTex;  // 0x10: createWork's buffer
    // 0x18: bit 1 = the work is ready (fn_71007DBBC0; the entries are counted)
    unsigned short m_flags;
};

// table lbl_7100E50D70 (Switch 2: the destructors only, no IWorkEvent slots; the read goes through the manager)
// the list links at 0x8/0x10 come from DrResChankList's Node: the constructor zeroes them before its table is
// stored, as DrCalcTexStmObj's does (m_next: DrCalcTexStreamMan::update walks the list from the manager's 0x28)
class DrCalcStmListObj : public DrResChankList<DrCalcStmListObj>::Node {
public:
    // a state of the stream (DrCalcTexStreamMan::update calls it until it returns false)
    typedef bool (DrCalcStmListObj::*StmFunc)();

    // the stream of the named file; data is the stream's info (setupInfo; the parameter names are not the original's)
    DrCalcStmListObj(const char* name, const unsigned char* data, unsigned int);
    virtual ~DrCalcStmListObj();  // slot 0

    // the values (0..2) DrStmReadCheck::update passes have no recovered names
    enum DrTexUseMode {};

    void release();
    void afterUpdate(DrStmListAfterArg& arg);
    void memChkUpdate(DrStmListAfterArg& arg);
    // the entries of the stream's info read (the constructor ends with it)
    void setupInfo(const unsigned char* data, bool);
    // setupInfo(data, true) once FLAG_KEEPMEM is set (2.0.0's name; fn_71007D9840 calls it)
    void setHeaderInfo(const unsigned char* data);
    // the thread's step 0 on every list (2.0.0's name)
    void updateHeaderInfo();
    // the stream thread's step 2 on every list (2.0.0's name): the use mode taken from the stock's, then m_func
    // called until it returns false
    void update();
    // the stream's graphics API work, once per frame stocked (DrCalcTexStreamMan::apiUpdate)
    void apiUpdate();
    // the stream's flag bits of the frame stocked (DrMan::s_nDblStockIdx)
    bool isResTex() const;
    bool isResSub() const;
    // whether the stream's resources may be used (Switch 2; reads the flags, m_useCount and m_curUseMode)
    bool isResSafe() const;
    void setUseMode(DrTexUseMode mode);
    // the memory of m_pAddMemObj once flag 0x8000 is set, else null (the return type is not known)
    void* getAdder();
    // a low-resolution texture of the frame stocked: its memory and flags (the struct's and fields' names are not
    // the original's; getResLowTexObj picks entry 0x78 of the 0x18-byte array at 0x30 by DrMan::s_nDblStockIdx)
    struct ResTexObj {
        const unsigned char* m_pData;  // 0x0: DrResMdoTexList::texStmUpdate moves its textures here
        int m_size;                    // 0x8: the memory object's size (texstm_fastReadWait; the name is not the original's)
        unsigned int m_subFlags;       // 0xC: zeroed with m_flags whenever the memory is set (the read waits; the name is not the original's)
        unsigned int m_flags;          // 0x10: bit 0 = the memory is ready
        unsigned char pad_14[0x4];
    };
    ResTexObj* getResLowTexObj();
    // the streamed vertex resource (same shape: DrResMdoVertex::update reloads its buffers from m_pData once bit 0
    // of m_flags is set)
    ResTexObj* getResVertexObj();
    // the streamed shader resource (same shape)
    ResTexObj* getResShaderObj();
    // the stream's texture idx (m_pWorkTex's)
    grlib::CGLibTextureBuffer* getTexObj(unsigned int idx);

    // inline in every state that ends the stream (texstm_notfileWait, texstm_oldVerWait, ...): its memory given
    // back unless kept, the end state next (the name is not the original's)
    void end();
    // inline in the error waits: pMan hands the read size to callOptimization, the frames counted, the retry state
    // after 10 (Switch 2: the waits pass the manager they hold; the name is not the original's)
    bool errWait(DrCalcTexStreamMan* pMan, StmFunc retry);

    bool texstm_stmchk_topheader();
    bool texstm_stmchk_topWait();
    bool texstm_checkTexStm();
    bool texstm_fastReadWait();
    // state 6 (Switch 1's, same state; Switch 2 points the resources into one memory of MEM_LARGE_SIZE or more)
    bool texstm_defReadWait();
    // state 9 (Switch 1's, same state)
    bool texstm_defMidTexWait();
    bool texstm_defMidTexUpdate();
    bool texstm_defHeightWait();
    bool texstm_defHeightRelease();
    // state 5: the read of m_readInfo[m_readIdx] asked for (2.0.0's name, same state number; the error wait
    // fn_71007DE370 retries it)
    bool texstm_defRead();
    // state 8: the read of m_readInfo[m_midTexIdx] asked for (2.0.0's name, same state number; fn_71007DE5F0
    // retries it)
    bool texstm_deTexCheck();
    bool texstm_notfileWait();
    bool texstm_stmchk_topLast();
    bool texstm_oldVerWait();
    bool texstm_stmchk_setWait();
    bool texstm_defErrWait();
    bool texstm_requestWait();
    bool texstm_defMidtexErrWait();
    bool texstm_fastErrWait();
    bool texstm_defupdate();
    // Switch 2's states with no symbol of their own; the Switch 1 state each one rewrites is named where the body
    // and state number tie it (inferred names, the symbols keep the placeholders)
    // Switch 1's texstm_notfileWait (state 22: Switch 2 numbers it with texstm_requestWait as Switch 1 did with 19):
    // the stream marked without a file (0x800), then end()
    bool fn_71007DDB40();
    // Switch 1's texstm_stmchk_setWait (state 3): end()
    bool fn_71007DDE90();
    // Switch 1's texstm_defErrWait (state 7): the stream level lowered to 0, then the error wait (retry texstm_defRead)
    bool fn_71007DE370();
    // Switch 1's texstm_requestWait (state 22): m_reqFunc next once m_reqWait counted down
    bool fn_71007DE3F0();
    // Switch 1's texstm_defMidtexErrWait (state 10): the error wait (retry texstm_deTexCheck)
    bool fn_71007DE5F0();
    // the state after texstm_deTexCheck's read (Switch 2's; not written yet)
    bool fn_71007DE660();
    // state 14, texstm_defReadWait's next with flag 0x400 (Switch 2): once used, each m_shareInfo entry's shared
    // texture found or made and set in the work, then the work marked ready
    bool fn_71007DC820();
    // state 15, the state after fn_71007DC820 (Switch 2): once the work's textures are all in, fn_71007DECF0 next
    bool fn_71007DEC50();
    // the state after fn_71007DEC50 (Switch 2; not written yet)
    bool fn_71007DECF0();
    // whether bit 0 or bit 28 of m_flags is set (DrCalcTexStreamMan::checkTexStmListObj inlines it)
    bool fn_71007DCCD0() const;

    // the flag bits (names not recovered; Switch 2 values): 0x1000 the memory kept (texstm_stmchk_topheader),
    // 0x4000 ended, 0x8000 the added memory ready (getAdder)
    enum {
        FLAG_KEEPMEM = 0x1000,
        FLAG_HEADER = 0x2000,   // the top header read (setHeaderInfo clears it with FLAG_KEEPMEM)
        FLAG_END = 0x4000,
        FLAG_ADDMEM = 0x8000,
        FLAG_UNUSED = 0x200000,  // no users (updateHeaderInfo; update then takes use mode 1)
    };  // the names are not the original's
    // m_readState's values (texstm_defRead sets READ_WAIT, the read waits test READ_ERROR first; the names are not the
    // original's)
    enum {
        READ_NONE = 0,
        READ_WAIT = 1,
        READ_ERROR = 2,
    };
    // the bits of m_stockFlags (Switch 2: Switch 1 kept them in m_flags shifted by the stock index)
    enum {
        STOCK_RESTEX = 0x1,
        STOCK_RESSUB = 0x2,
        STOCK_USEMODE = 0x10,
        STOCK_HEADER = 0x20,  // updateHeaderInfo's test
    };  // the names are not the original's

    // (field names are not the original's)
    void* m_reserved18;          // 0x18: zeroed by the constructor (the name is not the original's)
    void* m_pWork;               // 0x20: freed by the destructor (the name is not the original's)
    // 0x28: one memory object per entry (the name is not the original's)
    DrCalcTexStmObj** m_texObjs;
    ResTexObj* m_pResObj[2];     // 0x30: by DrMan::s_nDblStockIdx, the 0x18-byte resource entries getResVertexObj,
                                 // getResShaderObj and getResLowTexObj index
    // (Switch 2 offsets, from the constructor, setupInfo, texstm_stmchk_topheader, release, isResSafe, setUseMode)
    DrCalcTexStmObj* m_pAddMemObj;  // 0x40: given back by release like m_pMemObj; getAdder returns its memory
    DrCalcTexStmObj* m_pMemObj;  // 0x48: given back by DrCalcTexStreamMan when the stream ends
    // 0x50: frames texstm_defHeightWait counted (the name is not the original's)
    signed char m_heightWait;
    unsigned char pad_51[0x1];
    short m_heightIdx;           // 0x52: the m_texObjs entry texstm_defHeightWait flags (the name is not the original's)
    unsigned char pad_54[0x4];
    // 0x58: 12-byte entries setupInfo copies; m_offset is where an entry's data ends in the read (Switch 2's
    // texstm_defReadWait and texstm_defMidTexWait split the read's memory by it; the struct's and fields' names are
    // not the original's)
    struct TexInfo {
        unsigned int m_offset;
        unsigned int m_size;  // the entry's size (texstm_defReadWait's resources in one large memory)
        unsigned short pad_8;
        unsigned char pad_a;
    };
    TexInfo* m_texInfo;
    // 0x60: where in the file each read starts and its size (texstm_defRead indexes it by m_readIdx,
    // texstm_deTexCheck by m_midTexIdx; the struct's and fields' names are not the original's)
    struct ReadInfo {
        unsigned int m_offset;
        unsigned int m_size;
    };
    ReadInfo* m_readInfo;
    // 0x68: the shared textures' entries setupInfo copies (Switch 2: m_reserved7e of them; fn_71007DC820 hands each
    // to DrCalcTexStreamMan::fn_71007DA6C0, which keeps them at DrCalcStmShareTex 0x38..0x40; the struct's and
    // fields' names are not the original's)
    struct ShareInfo {
        unsigned int m_key;
        unsigned int m_size;
        unsigned int m_size2;
    };
    ShareInfo* m_shareInfo;
    unsigned short m_readIdx;    // 0x70: texstm_defRead's m_readInfo entry (the name is not the original's)
    unsigned short m_midTexIdx;  // 0x72: texstm_deTexCheck's m_readInfo entry (the name is not the original's)
    unsigned short m_vertexIdx;  // 0x74: getResVertexObj's entry
    unsigned short m_shaderIdx;  // 0x76: getResShaderObj's entry
    unsigned short m_lowTexIdx;  // 0x78: getResLowTexObj's entry
    // 0x7A..0x7C: the m_texObjs entries texstm_defHeightRelease splits (the names are not the original's)
    unsigned short m_heightBegin;
    unsigned short m_heightEnd;
    unsigned short m_reserved7e; // 0x7E: set by setupInfo (the name is not the original's)
    unsigned int m_flags;        // 0x80
    unsigned short m_stockFlags[2];  // 0x84: by DrMan::s_nDblStockIdx (STOCK_* bits; the name is not the original's)
    int m_readSize;              // 0x88: what an error wait hands DrCalcTexStreamMan::callOptimization
    int m_stateNo;               // 0x8C: the state running (each state stores its number)
    // 0x90: frames the stream went unused (texstm_stmchk_topheader and setupInfo clear both)
    short m_idleFrame[2];
    short m_readMemSize;         // 0x94: zeroed by setupInfo; Switch 1 stores the read memory's size here (texstm_defReadWait; the name is not the original's)
    unsigned char pad_96[0x2];
    int m_filledSize;            // 0x98: zeroed by setupInfo; Switch 1 keeps the size of the memory a read filled (the name is not the original's)
    // 0x9C: zeroed by setupInfo and by the destructor once the textures are given back (Switch 1's 0x98, the size of
    // the memory a texture read filled; the name is not the original's)
    int m_texMemSize;
    int m_reservedA0;            // 0xA0: zeroed by the constructor (the name is not the original's)
    short m_entryNum;            // 0xA4: the entries of m_texObjs, m_pResObj and m_texInfo (the name is not the original's)
    short m_resNum;              // 0xA6: set by setupInfo; isResSafe tests it (the name is not the original's)
    short m_texNum;              // 0xA8: the stream's textures (DrResMdoTexList::createStmTexInfoList; the name is not the original's)
    // 0xAA: release counts it down to 0 (the name is not the original's)
    short m_useCount;
    short m_errWait;             // 0xAC: frames an error waits (10 before the read is tried again)
    short m_reqWait;             // 0xAE: frames texstm_requestWait waits
    // 0xB0: the read's state (READ_*; Switch 1's flags 0x4000000 and its error bit; the name is not the original's)
    unsigned char m_readState;
    unsigned char pad_b1[0x7];
    // 0xB8: the stream's textures, either form by flag 0x400 (getTexObj; the name is not the original's)
    DrCalcStmWorkBase* m_pWorkTex;
    int m_curUseMode;            // 0xC0: the use mode of the frame (isResSafe)
    int m_useMode[2];            // 0xC4: by DrMan::s_nDblStockIdx
    mm::mtl::FixStr<256> m_name;  // 0xCC: the file the stream reads (the constructor's name; the field name is not the original's)
    unsigned int m_param;        // 0x1D0: the constructor's third argument (the name is not the original's)
    unsigned char pad_1d4[0x4];
    StmFunc m_func;              // 0x1D8: the state DrCalcTexStreamMan::update runs
    StmFunc m_endFunc;           // 0x1E8: the state after the stream ends
    StmFunc m_reqFunc;           // 0x1F8: the state after texstm_requestWait
};
}  // namespace ml

#endif
