// The memory manager's default hooks and term (inferred SDK AkMemoryMgr.cpp; see unit_71009691D0.h).
#include "unit_71009691D0.h"


// Memory category (id & 0x1FFFFFFF) to heap index (lbl_7100C37670; proposed name s_memIdToHeap).
static const AkUInt32 s_memIdToHeap[21] = {0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 2, 2, 0, 0, 0, 0, 0, 0};
// The two built-in heaps (lbl_71011C5E70, lbl_71011C7E70; proposed names s_heap0 / s_heap1).
static TUnk_1C5E70 s_heap0;
static TUnk_1C5E70 s_heap1;
// The heaps by index (lbl_7100E8FF88; proposed name s_pHeaps): the init clears an entry it does not set up.
static TUnk_1C5E70* s_pHeaps[4] = {&s_heap0, &s_heap1, NULL, NULL};

void fn_7100969650() {}

void fn_7100969660() {}

void fn_7100969670() {}

void* fn_7100969680(AkInt32 in_poolId, size_t in_uSize) {
    return s_pHeaps[s_memIdToHeap[in_poolId & 0x1FFFFFFF]]->fn_710096BAA0(in_uSize);
}

void* fn_71009696A0(AkInt32 in_poolId, size_t in_uSize, AkUInt32 in_uAlignment) {
    return s_pHeaps[s_memIdToHeap[in_poolId & 0x1FFFFFFF]]->fn_710096BCB0(in_uSize, in_uAlignment);
}

void* fn_71009696C0(AkInt32 in_poolId, void* in_pAddress, size_t in_uSize) {
    return s_pHeaps[s_memIdToHeap[in_poolId & 0x1FFFFFFF]]->fn_710096BEF0(in_pAddress, in_uSize);
}

void* fn_71009696E0(AkInt32 in_poolId, void* in_pAddress, size_t in_uSize, AkUInt32 in_uAlignment) {
    return s_pHeaps[s_memIdToHeap[in_poolId & 0x1FFFFFFF]]->fn_710096C110(in_pAddress, in_uSize, in_uAlignment);
}

void fn_7100969700(AkInt32 in_poolId, void* in_pAddress) {
    s_pHeaps[s_memIdToHeap[in_poolId & 0x1FFFFFFF]]->fn_710096BFA0(in_pAddress);
}

size_t fn_71009697D0(AkInt32 in_poolId, void* in_pAddress) {
    return s_pHeaps[s_memIdToHeap[in_poolId & 0x1FFFFFFF]]->fn_710096BA60(in_pAddress);
}

// fn_7100969720 (total reserved size) and fn_7100969810 (term) are in the lane's wip: they need the init
// fn_71009691D0 in this file (it writes s_pHeaps and the initialized flag; without it the compiler folds both).
