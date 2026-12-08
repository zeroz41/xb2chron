#ifndef AKAUDIOLIB_COMMON_AKHASHTABLE_H
#define AKAUDIOLIB_COMMON_AKHASHTABLE_H

// Wwise (Audiokinetic) sound engine code with no symbols, RTTI or donor; the unit is named after the
// "D:/wwise/SDK/source/SoundEngine/AkAudiolib/Common/AkHashTable.cpp" string it holds. The functions here belong
// to a lock-free job pool: 0x38-byte slots in a table of 0x1000 (pointer lbl_71011CAE10) addressed by 64-bit
// handles (low 12 bits slot index, high bits generation; -1 = none). No name for any of its types survives, so
// the type names below are roles (the names are not the original's) and the functions stay fn_<addr>.

// Allocator object at lbl_71011CAE80 (0x48 bytes) the pool takes its dependency blocks from.
struct AkJobAllocator;
extern AkJobAllocator g_akJobAllocator;  // lbl_71011CAE80 (the name is not the original's)

// A job handle with a result code beside it (the result is an AKRESULT: 52 = AK_InsufficientMemory).
// fn_7100A21880 / fn_7100A21890 / fn_7100A218A0 set one up, fn_7100A21960 / fn_7100A21990 move one (the source
// is left empty). Callers return it in memory (x8), so the original type has a non-trivial copy/move or destructor.
struct AkJobResult {
    unsigned int m_result;
    unsigned long long m_handle;
};

// A job being built (set up by fn_7100A21680, which takes a pool slot for it): its handle, the dependency handles
// it waits for and their count, the result it reports and whether it owns the dependency array (fn_7100A21770
// frees it then).
struct AkJobBuilder {
    unsigned long long m_handle;
    unsigned long long* m_deps;
    unsigned int m_depCount;
    unsigned int m_result;
    bool m_ownsDeps;
};

void fn_7100A20A00(unsigned long long* handles, unsigned int count, bool flag);
void fn_7100A21020(unsigned long long* handle, unsigned long long dependency);
void fn_7100A21520(unsigned long long* handle, unsigned long long dependency);
void fn_7100A21770(AkJobBuilder* builder);
void fn_7100A217C0(AkJobBuilder* builder, unsigned int index, unsigned int dependency);
void fn_7100A21880(AkJobResult* result);
void fn_7100A21890(AkJobResult* result, unsigned int code);
void fn_7100A218A0(AkJobResult* result, unsigned long long* handle, unsigned int code);
void fn_7100A21960(AkJobResult* to, AkJobResult* from);
void fn_7100A21990(AkJobResult* to, AkJobResult* from);

#endif
