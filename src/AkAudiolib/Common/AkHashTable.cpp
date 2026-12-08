#include "AkAudiolib/Common/AkHashTable.h"

#include "unit_7100A6DF60.h"

// fn_7100A21520 hands its arguments on unchanged.
void fn_7100A21520(unsigned long long* handle, unsigned long long dependency) {
    fn_7100A21020(handle, dependency);
}

void fn_7100A21770(AkJobBuilder* builder) {
    if (builder->m_deps) {
        if (builder->m_ownsDeps)
            fn_7100A6E430(&g_akJobAllocator, builder->m_deps);
        builder->m_deps = 0;
    }
}

void fn_7100A217C0(AkJobBuilder* builder, unsigned int index, unsigned int dependency) {
    if (builder->m_deps)
        fn_7100A21020(&builder->m_deps[index], builder->m_deps[dependency]);
}

void fn_7100A21880(AkJobResult* result) {
    result->m_result = 0;
    result->m_handle = -1;
}

void fn_7100A21890(AkJobResult* result, unsigned int code) {
    result->m_result = code;
    result->m_handle = -1;
}

// Takes the handle over from *handle (left -1) and passes a copy of it to fn_7100A20A00.
void fn_7100A218A0(AkJobResult* result, unsigned long long* handle, unsigned int code) {
    result->m_result = code;
    result->m_handle = *handle;
    unsigned long long run = *handle;
    *handle = -1;
    fn_7100A20A00(&run, 1, true);
}

void fn_7100A21960(AkJobResult* to, AkJobResult* from) {
    // the original stores -1 first and then the moved handle (a "none" initialiser followed by the move)
    to->m_handle = -1;
    to->m_handle = from->m_handle;
    to->m_result = from->m_result;
    from->m_handle = -1;
    from->m_result = 0;
}

void fn_7100A21990(AkJobResult* to, AkJobResult* from) {
    to->m_handle = from->m_handle;
    to->m_result = from->m_result;
    from->m_result = 0;
    from->m_handle = -1;
}
