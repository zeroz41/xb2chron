#include "mm/Aabb.h"
#include "mm/mtl/Hash.h"
#include "mm/mtl/IntrusiveList.h"
#include "mm/mtl/HeapAllocUtil.h"
#include "mm/MMStdBase.h"
#include <string.h>
#include <stddef.h>
#include <new>

namespace mm {

}  // namespace mm

namespace mm { namespace mtl {

// hashStrCrc's table
static const unsigned int s_crcTable[256] = {
    0x46D1E192, 0x66EDF9AA, 0x927FC9E5, 0xA53BAACC, 0x29B47658, 0x5A411A01,
    0x0E66D5BD, 0x0DD5B1DB, 0xCB38340E, 0x04D4EBB6, 0x98BC4F54, 0x36F20F2C,
    0x4A3047ED, 0x1EC1E0EB, 0x568C0C1F, 0x6A731432, 0x81367FC6, 0xE3E25237,
    0xE7F64884, 0x0FA59F64, 0x4F3109DE, 0xF02D61F5, 0x5DAEC03B, 0x7F740E83,
    0x056FF2D8, 0x2026CC0A, 0x7AC2112D, 0x82C55605, 0xB0911EF2, 0xA7B88E4C,
    0x89DCA282, 0x4B254D27, 0x7694A6D3, 0xD229EADD, 0x8E8F3738, 0x5BEE7A55,
    0x012EB6AB, 0x08DD28C8, 0xB5ABC274, 0xBC7931F0, 0xF2396ED5, 0xE4E43D97,
    0x943F4B7F, 0x85D0293D, 0xAED83A88, 0xC8F932FC, 0xC5496F20, 0xE9228173,
    0x9B465B7D, 0xFDA26680, 0x1DDEAB35, 0x0C4F25CB, 0x86E32FAF, 0xE59FA13A,
    0xE192E2C4, 0xF147DA1A, 0x67620A8D, 0x5C9A24C5, 0xFE6AFDE2, 0xACAD0250,
    0xD359730B, 0xF35203B3, 0x96A4B44D, 0xFBCACEA6, 0x41A165EC, 0xD71E53AC,
    0x835F39BF, 0x6B6BDE7E, 0xD07085BA, 0x79064E07, 0xEE5B20C3, 0x3B90BD65,
    0x5827AEF4, 0x4D12D31C, 0x9143496E, 0x6C485976, 0xD9552733, 0x220F6895,
    0xE69DEF19, 0xEB89CD70, 0xC9BB9644, 0x93EC7E0D, 0x2ACE3842, 0x2B6158DA,
    0x039E9178, 0xBB5367D7, 0x55682285, 0x4315D891, 0x19FD8906, 0x7D8D4448,
    0xB4168A03, 0x40B56A53, 0xAA3E69E0, 0xA25182FE, 0xAD34D16C, 0x720C4171,
    0x9DC3B961, 0x321DB563, 0x8B801B9E, 0xF5971893, 0x14CC1251, 0x8F4AE962,
    0xF65AFF1E, 0x13BD9DEE, 0x5E7C78C7, 0xDDB61731, 0x73832C15, 0xEFEBDD5B,
    0x1F959ACA, 0xE801FB22, 0xA89826CE, 0x30B7165D, 0x458A4077, 0x24FEC52A,
    0x849B065F, 0x3C6930CD, 0xA199A81D, 0xDB768F30, 0x2E45C64A, 0xFF2F0D94,
    0x4EA97917, 0x6F572ACF, 0x653A195C, 0x17A88C5A, 0x27E11FB5, 0x3F09C4C1,
    0x2F87E71B, 0xEA1493E4, 0xD4B3A55E, 0xBE6090BE, 0xAF6CD9D9, 0xDA58CA00,
    0x612B7034, 0x31711DAD, 0x6D7DB041, 0x8CA786B7, 0x09E8BF7A, 0xC3C4D7EA,
    0xA3CD77A8, 0x7700F608, 0xDF3DE559, 0x71C9353F, 0x9FD236FB, 0x1675D43E,
    0x390D9E9A, 0x21BA4C6B, 0xBD1371E8, 0x90338440, 0xD5F163D2, 0xB140FEF9,
    0x52F50B57, 0x3710CF67, 0x4C11A79C, 0xC6D6624E, 0x3DC7AFA9, 0x34A69969,
    0x70544A26, 0xF7D9EC98, 0x7C027496, 0x1BFB3BA3, 0xB3B1DC8F, 0x9A241039,
    0xF993F5A4, 0x15786B99, 0x26E704F7, 0x51503C04, 0x028BB3B8, 0xEDE5600C,
    0x9CB22B29, 0xB6FF339B, 0x7E771C43, 0xC71C05F1, 0x604CA924, 0x695EED60,
    0x688ED0BC, 0x3E0B232F, 0xF8A39C11, 0xBAE6E67C, 0xB8CF75E1, 0x970321A7,
    0x5328922B, 0xDEF3DF2E, 0x8D0443B0, 0x2885E3AE, 0x6435EED1, 0xCC375E81,
    0xA98495F6, 0xE0BFF114, 0xB2DA3E4F, 0xC01B5ADF, 0x507E0721, 0x6267A36A,
    0x181A6DF8, 0x7BAFF0C0, 0xFA6D6C13, 0x427250B2, 0xE2F742D6, 0xCD5CC723,
    0x2D218BE7, 0xB91FBBB1, 0x9EB946D0, 0x1C180810, 0xFC81D602, 0x0B9C3F52,
    0xC2EA456F, 0x1165B2C9, 0xABF4AD75, 0x0A56FC8C, 0x12E0F818, 0xCADBCBA1,
    0x2586BE56, 0x952C9B46, 0x07C6A43C, 0x78967DF3, 0x477B2E49, 0x2C5D7B6D,
    0x8A637272, 0x59ACBCB4, 0x74A0E447, 0xC1F8800F, 0x35C015DC, 0x230794C2,
    0x4405F328, 0xEC2ADBA5, 0xD832B845, 0x6E4ED287, 0x48E9F7A2, 0xA44BE89F,
    0x38CBB725, 0xBF6EF4E6, 0xDC0E83FA, 0x54238D12, 0xF4F0C1E3, 0xA60857FD,
    0xC43C64B9, 0x00C851EF, 0x33D75F36, 0x5FD39866, 0xD1EFA08A, 0xA0640089,
    0x877A978B, 0x99175D86, 0x57DFACBB, 0xCEB02DE9, 0xCF4D5C09, 0x3A8813D4,
    0xB7448816, 0x63FA5568, 0x06BE014B, 0xD642FA7B, 0x10AA7C90, 0x8082C88E,
    0x1AFCBA79, 0x7519549D, 0x490A87FF, 0x8820C3A0,
};

unsigned int hashStrCrc(const char* str) {
    if (str == nullptr || *str == '\0') {
        return 0;
    }
    unsigned int crc = 0;
    int length = 0;
    for (const char* p = str; *p != '\0' && length < 255; p++, length++) {
        crc = s_crcTable[(crc & 0xFF) ^ *p] ^ (crc >> 8);
    }
    return s_crcTable[length] ^ (crc >> 8);
}
}}  // namespace mm::mtl

// Switch 2 builds mm_lib's TLSF heap (Switch 1's internal/heap.cpp) into this file, between hashStrCrc and the
// intrusive list
namespace mm { namespace mtl { namespace HeapAllocUtil {

// the bit scans, in portable C
inline int heap_fls_generic(unsigned int word) {
    int bit = 32;

    if (!word) bit -= 1;
    if (!(word & 0xffff0000)) { word <<= 16; bit -= 16; }
    if (!(word & 0xff000000)) { word <<= 8; bit -= 8; }
    if (!(word & 0xf0000000)) { word <<= 4; bit -= 4; }
    if (!(word & 0xc0000000)) { word <<= 2; bit -= 2; }
    if (!(word & 0x80000000)) { word <<= 1; bit -= 1; }

    return bit;
}

inline int heap_ffs(unsigned int word) {
    return heap_fls_generic(word & (~word + 1)) - 1;
}

inline int heap_fls(unsigned int word) {
    return heap_fls_generic(word) - 1;
}

inline int heap_fls_sizet(size_t size) {
    int high = (int)(size >> 32);
    int bits = 0;
    if (high) {
        bits = 32 + heap_fls(high);
    } else {
        bits = heap_fls((int)size & 0xffffffff);
    }
    return bits;
}

static const size_t block_header_free_bit = 1 << 0;
static const size_t block_header_prev_free_bit = 1 << 1;
static const size_t block_header_overhead = sizeof(size_t);
static const size_t block_start_offset = offsetof(block_header_t, size) + sizeof(size_t);
static const size_t block_size_min = sizeof(block_header_t) - sizeof(block_header_t*);
static const size_t block_size_max = static_cast<size_t>(1) << FL_INDEX_MAX;

// 1.0.0 keeps it as an empty function ahead of the helpers; whatever it held compiles to nothing
void buildChecker() {
}

size_t block_size(const block_header_t* block) {
    return block->size & ~(block_header_free_bit | block_header_prev_free_bit);
}

void block_set_size(block_header_t* block, size_t size) {
    const size_t oldsize = block->size;
    block->size = size | (oldsize & (block_header_free_bit | block_header_prev_free_bit));
}

int block_is_last(const block_header_t* block) {
    return block_size(block) == 0;
}

int block_is_free(const block_header_t* block) {
    return static_cast<int>(block->size & block_header_free_bit);
}

void block_set_free(block_header_t* block) {
    block->size |= block_header_free_bit;
}

void block_set_used(block_header_t* block) {
    block->size &= ~block_header_free_bit;
}

// bool, unlike its neighbours: 1.0.0's copy loads the byte and extracts the bit
bool block_is_prev_free(const block_header_t* block) {
    return (block->size & block_header_prev_free_bit) != 0;
}

void block_set_prev_free(block_header_t* block) {
    block->size |= block_header_prev_free_bit;
}

void block_set_prev_used(block_header_t* block) {
    block->size &= ~block_header_prev_free_bit;
}

block_header_t* block_from_ptr(const void* ptr) {
    return (block_header_t*)((unsigned char*)ptr - block_start_offset);
}

void* block_to_ptr(const block_header_t* block) {
    return (void*)((unsigned char*)block + block_start_offset);
}

// TLSF's integer address arithmetic (tlsfptr_t), as align_ptr: unsigned char* arithmetic changes heap_malloc,
// heap_memalign, heap_free and the block trims (the compiler reassociates the offsets differently)
block_header_t* offset_to_block(const void* ptr, long size) {
    const long address = (long)ptr + size;
    return (block_header_t*)address;
}

block_header_t* block_prev(const block_header_t* block) {
    return block->prev_phys_block;
}

block_header_t* block_next(const block_header_t* block) {
    block_header_t* next = offset_to_block(block_to_ptr(block), block_size(block) - block_header_overhead);
#line 161
    MM_ASSERT(!block_is_last(block));
    return next;
}

block_header_t* block_link_next(block_header_t* block) {
    block_header_t* next = block_next(block);
    next->prev_phys_block = block;
    return next;
}

void block_mark_as_free(block_header_t* block) {
    block_header_t* next = block_link_next(block);
    block_set_prev_free(next);
    block_set_free(block);
}

void block_mark_as_used(block_header_t* block) {
    block_header_t* next = block_next(block);
    block_set_prev_used(next);
    block_set_used(block);
}

size_t align_up(size_t x, size_t align) {
#line 188
    MM_ASSERT(0 == (align & (align - 1)) && "must align to a power of two");
    return (x + (align - 1)) & ~(align - 1);
}

size_t align_down(size_t x, size_t align) {
#line 194
    MM_ASSERT(0 == (align & (align - 1)) && "must align to a power of two");
    return x - (x & (align - 1));
}

// TLSF's integer arithmetic: __builtin_align_up changes heap_memalign
void* align_ptr(const void* ptr, size_t align) {
    const long aligned = ((long)ptr + (align - 1)) & ~(align - 1);
#line 202
    MM_ASSERT(0 == (align & (align - 1)) && "must align to a power of two");
    return (void*)aligned;
}

size_t adjust_request_size(size_t size, size_t align) {
    size_t adjust = 0;
    if (size && size < block_size_max) {
        const size_t aligned = align_up(size, align);
        // the call (not the constant): 1.0.0 emits heap_block_size_min right after this function, where its first use puts it
        adjust = aligned > heap_block_size_min() ? aligned : heap_block_size_min();
    }
    return adjust;
}

void mapping_insert(size_t size, int* fli, int* sli) {
    int fl, sl;
    if (size < SMALL_BLOCK_SIZE) {
        fl = 0;
        sl = (int)size / (SMALL_BLOCK_SIZE / SL_INDEX_COUNT);
    } else {
        fl = heap_fls_sizet(size);
        sl = (int)(size >> (fl - SL_INDEX_COUNT_LOG2)) ^ (1 << SL_INDEX_COUNT_LOG2);
        fl -= (FL_INDEX_SHIFT - 1);
    }
    *fli = fl;
    *sli = sl;
}

void mapping_search(size_t size, int* fli, int* sli) {
    if (size >= (1 << SL_INDEX_COUNT_LOG2)) {
        const size_t round = (1 << (heap_fls_sizet(size) - SL_INDEX_COUNT_LOG2)) - 1;
        size += round;
    }
    mapping_insert(size, fli, sli);
}

block_header_t* search_suitable_block(control_t* control, int* fli, int* sli) {
    int fl = *fli;
    int sl = *sli;

    unsigned int sl_map = control->sl_bitmap[fl] & (~0 << sl);
    if (!sl_map) {
        const unsigned int fl_map = control->fl_bitmap & (~0 << (fl + 1));
        if (!fl_map) {
            return 0;
        }
        fl = heap_ffs(fl_map);
        *fli = fl;
        sl_map = control->sl_bitmap[fl];
    }
#line 263
    MM_ASSERT(sl_map && "internal error - second level bitmap is null");
    sl = heap_ffs(sl_map);
    *sli = sl;

    return control->blocks[fl][sl];
}

void remove_free_block(control_t* control, block_header_t* block, int fl, int sl) {
    block_header_t* prev = block->prev_free;
    block_header_t* next = block->next_free;
#line 274
    MM_ASSERT(prev && "prev_free field can not be null");
    MM_ASSERT(next && "next_free field can not be null");
    next->prev_free = prev;
    prev->next_free = next;

    if (control->blocks[fl][sl] == block) {
        control->blocks[fl][sl] = next;

        if (next == &control->block_null) {
            control->sl_bitmap[fl] &= ~(1 << sl);

            if (!control->sl_bitmap[fl]) {
                control->fl_bitmap &= ~(1 << fl);
            }
        }
    }
}

void insert_free_block(control_t* control, block_header_t* block, int fl, int sl) {
    block_header_t* current = control->blocks[fl][sl];
#line 298
    MM_ASSERT(current && "free list cannot have a null entry");
    MM_ASSERT(block && "cannot insert a null entry into the free list");
    block->next_free = current;
    block->prev_free = &control->block_null;
    current->prev_free = block;

#line 305
    MM_ASSERT(block_to_ptr(block) == align_ptr(block_to_ptr(block), HeapAllocUtil::ALIGN_SIZE) && "block not aligned properly");
    control->blocks[fl][sl] = block;
    control->fl_bitmap |= (1 << fl);
    control->sl_bitmap[fl] |= (1 << sl);
}

void block_remove(control_t* control, block_header_t* block) {
    int fl, sl;
    mapping_insert(block_size(block), &fl, &sl);
    remove_free_block(control, block, fl, sl);
}

void block_insert(control_t* control, block_header_t* block) {
    int fl, sl;
    mapping_insert(block_size(block), &fl, &sl);
    insert_free_block(control, block, fl, sl);
}

int block_can_split(block_header_t* block, size_t size) {
    return block_size(block) >= sizeof(block_header_t) + size;
}

block_header_t* block_split(block_header_t* block, size_t size) {
    block_header_t* remaining = offset_to_block(block_to_ptr(block), size - block_header_overhead);

    const size_t remain_size = block_size(block) - (size + block_header_overhead);

#line 339
    MM_ASSERT(block_to_ptr(remaining) == align_ptr(block_to_ptr(remaining), HeapAllocUtil::ALIGN_SIZE) && "remaining block not aligned properly");

#line 341
    MM_ASSERT(block_size(block) == remain_size + size + block_header_overhead);
    block_set_size(remaining, remain_size);
#line 343
    MM_ASSERT(block_size(remaining) >= heap_block_size_min() && "block split with invalid size");

    block_set_size(block, size);
    block_mark_as_free(remaining);

    return remaining;
}

block_header_t* block_absorb(block_header_t* prev, block_header_t* block) {
#line 353
    MM_ASSERT(!block_is_last(prev) && "previous block can't be last!");
    prev->size += block_size(block) + block_header_overhead;
    block_link_next(prev);
    return prev;
}

block_header_t* block_merge_prev(control_t* control, block_header_t* block) {
    if (block_is_prev_free(block)) {
        block_header_t* prev = block_prev(block);
#line 365
        MM_ASSERT(prev && "prev physical block can't be null");
        MM_ASSERT(block_is_free(prev) && "prev block is not free though marked as such");
        block_remove(control, prev);
        block = block_absorb(prev, block);
    }

    return block;
}

block_header_t* block_merge_next(control_t* control, block_header_t* block) {
    block_header_t* next = block_next(block);
#line 377
    MM_ASSERT(next && "next physical block can't be null");

    if (block_is_free(next)) {
#line 381
        MM_ASSERT(!block_is_last(block) && "previous block can't be last!");
        block_remove(control, next);
        block = block_absorb(block, next);
    }

    return block;
}

void block_trim_free(control_t* control, block_header_t* block, size_t size) {
#line 391
    MM_ASSERT(block_is_free(block) && "block must be free");
    if (block_can_split(block, size)) {
        block_header_t* remaining_block = block_split(block, size);
        block_link_next(block);
        block_set_prev_free(remaining_block);
        block_insert(control, remaining_block);
    }
}

void block_trim_used(control_t* control, block_header_t* block, size_t size) {
#line 403
    MM_ASSERT(!block_is_free(block) && "block must be used");
    if (block_can_split(block, size)) {
        // if the next block is free, it must coalesce
        block_header_t* remaining_block = block_split(block, size);
        block_set_prev_used(remaining_block);

        remaining_block = block_merge_next(control, remaining_block);
        block_insert(control, remaining_block);
    }
}

block_header_t* block_trim_free_leading(control_t* control, block_header_t* block, size_t size) {
    block_header_t* remaining_block = block;
    if (block_can_split(block, size)) {
        remaining_block = block_split(block, size - block_header_overhead);
        block_set_prev_free(remaining_block);

        block_link_next(block);
        block_insert(control, block);
    }

    return remaining_block;
}

block_header_t* block_locate_free(control_t* control, size_t size) {
    int fl = 0, sl = 0;
    block_header_t* block = 0;

    if (size) {
        mapping_search(size, &fl, &sl);
        block = search_suitable_block(control, &fl, &sl);
    }

    if (block) {
#line 442
        MM_ASSERT(block_size(block) >= size);
        remove_free_block(control, block, fl, sl);
    }

    return block;
}

void* block_prepare_used(control_t* control, block_header_t* block, size_t size) {
    void* p = 0;
    if (block) {
        block_trim_free(control, block, size);
        block_mark_as_used(block);
        p = block_to_ptr(block);
    }
    return p;
}

void control_construct(control_t* control) {
    int i, j;

    control->block_null.next_free = &control->block_null;
    control->block_null.prev_free = &control->block_null;

    control->fl_bitmap = 0;
    for (i = 0; i < FL_INDEX_COUNT; ++i) {
        control->sl_bitmap[i] = 0;
        for (j = 0; j < SL_INDEX_COUNT; ++j) {
            control->blocks[i][j] = &control->block_null;
        }
    }
}

// TLSF's tlsf_insist: report a failed check and count it
#define heap_insist(x) { MM_ASSERT(x); if (!(x)) { status--; } }

void integrity_walker(void* ptr, size_t size, bool used, void* user, size_t index) {
    block_header_t* block = block_from_ptr(ptr);
    integrity_t* integ = (integrity_t*)user;
    const int this_prev_status = block_is_prev_free(block) ? 1 : 0;
    const int this_status = block_is_free(block) ? 1 : 0;
    const size_t this_block_size = block_size(block);

    int status = 0;
#line 499
    heap_insist(integ->prev_status == this_prev_status && "prev status incorrect");
    heap_insist(size == this_block_size && "block size incorrect");

    integ->prev_status = this_status;
    integ->status += status;
}

int heap_check(heap_t heap) {
    int i, j;

    control_t* control = heap_control(heap);
    int status = 0;

    // the free lists and bitmaps agree
    for (i = 0; i < FL_INDEX_COUNT; ++i) {
        for (j = 0; j < SL_INDEX_COUNT; ++j) {
            const int fl_map = control->fl_bitmap & (1 << i);
            const int sl_list = control->sl_bitmap[i];
            const int sl_map = sl_list & (1 << j);
            const block_header_t* block = control->blocks[i][j];

            // the first- and second-level lists agree
            if (!fl_map) {
#line 525
                heap_insist(!sl_map && "second-level map must be null");
            }

            if (!sl_map) {
#line 530
                heap_insist(block == &control->block_null && "block list must be null");
                continue;
            }

            // there is at least one free block
#line 534
            heap_insist(sl_list && "no free blocks in second-level map");
            heap_insist(block != &control->block_null && "block should not be null");

            while (block != &control->block_null) {
                int fli, sli;
#line 540
                heap_insist(block_is_free(block) && "block should be free");
                heap_insist(!block_is_prev_free(block) && "blocks should have coalesced");
                heap_insist(!block_is_free(block_next(block)) && "blocks should have coalesced");
                heap_insist(block_is_prev_free(block_next(block)) && "block should be free");
                heap_insist(block_size(block) >= heap_block_size_min() && "block not minimum size");

                mapping_insert(block_size(block), &fli, &sli);
#line 547
                heap_insist(fli == i && sli == j && "block size indexed in wrong list");
                block = block->next_free;
            }
        }
    }

    return status;
}

#undef heap_insist

void default_walker(void* ptr, size_t size, bool used, void* user, size_t index) {
    (void)user;
    MMStdBase::mmPrint("\tblk:%d %p %s size: %x (%p)\n", index, ptr, used ? "used" : "free", (unsigned int)size,
                       block_from_ptr(ptr));
}

size_t heap_walk_pool(pool_t pool, heap_walker walker, void* user) {
    heap_walker pool_walker = walker ? walker : default_walker;
    block_header_t* block = offset_to_block(pool, -(int)block_header_overhead);
    size_t index = 0;

    while (block && !block_is_last(block)) {
        pool_walker(block_to_ptr(block), block_size(block), !block_is_free(block), user, index);
        block = block_next(block);
        ++index;
    }

    return index;
}

size_t heap_block_size(const void* ptr) {
    size_t size = 0;
    if (ptr) {
        const block_header_t* block = block_from_ptr(ptr);
        size = block_size(block);
    }
    return size;
}

int heap_check_pool(pool_t pool) {
    // the blocks are physically correct
    integrity_t integ = {0, 0};
    heap_walk_pool(pool, integrity_walker, &integ);

    return integ.status;
}

size_t heap_size() {
    return sizeof(control_t);
}

size_t heap_align_size() {
    return ALIGN_SIZE;
}

size_t heap_block_size_min() {
    return block_size_min;
}

size_t heap_block_size_max() {
    return block_size_max;
}

size_t heap_pool_overhead() {
    return 2 * block_header_overhead;
}

size_t heap_alloc_overhead() {
    return block_header_overhead;
}

// 800, as 1.0.0 returns it (FL_INDEX_COUNT * SL_INDEX_COUNT is 800 too: the number of free lists)
size_t heap_alloc_max() {
    return 800;
}

pool_t heap_add_pool(heap_t heap, void* mem, size_t bytes) {
    block_header_t* block;
    block_header_t* next;

    const size_t pool_overhead = heap_pool_overhead();
    const size_t pool_bytes = align_down(bytes - pool_overhead, ALIGN_SIZE);

    // Switch 2 dropped Switch 1's prints of the misalignment and of the size range
    if (!__builtin_is_aligned(mem, (unsigned long)ALIGN_SIZE)) {
        return 0;
    }

    if (pool_bytes < block_size_min || pool_bytes > block_size_max) {
        return 0;
    }

    block = offset_to_block(mem, -(long)block_header_overhead);
    block_set_size(block, pool_bytes);
    block_set_free(block);
    block_set_prev_used(block);
    block_insert(heap_control(heap), block);

    next = block_link_next(block);
    block_set_size(next, 0);
    block_set_used(next);
    block_set_prev_free(next);

    return mem;
}

void heap_remove_pool(heap_t heap, pool_t pool) {
    control_t* control = heap_control(heap);
    block_header_t* block = offset_to_block(pool, -(int)block_header_overhead);

    int fl = 0, sl = 0;

#line 692
    MM_ASSERT(block_is_free(block) && "block should be free");
    MM_ASSERT(!block_is_free(block_next(block)) && "next block should not be free");
    MM_ASSERT(block_size(block_next(block)) == 0 && "next block size should be zero");

    mapping_insert(block_size(block), &fl, &sl);
    remove_free_block(control, block, fl, sl);
}

heap_t heap_create(void* mem) {
    // Switch 2 dropped Switch 1's print of the misalignment
    if (!__builtin_is_aligned(mem, (unsigned long)ALIGN_SIZE)) {
        return 0;
    }

    // the memory becomes the control block
    control_construct(new (mem) control_t);

    return mem;
}

void heap_destroy(heap_t heap) {
    (void)heap;
}

void* heap_malloc(heap_t heap, size_t size) {
    control_t* control = heap_control(heap);
    const size_t adjust = adjust_request_size(size, ALIGN_SIZE);
    block_header_t* block = block_locate_free(control, adjust);
    return block_prepare_used(control, block, adjust);
}

void* heap_memalign(heap_t heap, size_t align, size_t size) {
    control_t* control = heap_control(heap);
    const size_t adjust = adjust_request_size(size, ALIGN_SIZE);

    const size_t gap_minimum = sizeof(block_header_t);
    const size_t size_with_gap = adjust_request_size(adjust + align + gap_minimum, align);

    const size_t aligned_size = (align <= ALIGN_SIZE) ? adjust : size_with_gap;

    block_header_t* block = block_locate_free(control, aligned_size);

    if (block) {
        void* ptr = block_to_ptr(block);
        void* aligned = align_ptr(ptr, align);
        size_t gap = static_cast<unsigned char*>(aligned) - static_cast<unsigned char*>(ptr);

        if (gap && gap < gap_minimum) {
            const size_t gap_remain = gap_minimum - gap;
            const size_t offset = gap_remain > align ? gap_remain : align;
            const void* next_aligned = static_cast<unsigned char*>(aligned) + offset;

            aligned = align_ptr(next_aligned, align);
            gap = static_cast<unsigned char*>(aligned) - static_cast<unsigned char*>(ptr);
        }

        if (gap) {
#line 802
            MM_ASSERT(gap >= gap_minimum && "gap size too small");
            block = block_trim_free_leading(control, block, gap);
        }
    }

    return block_prepare_used(control, block, adjust);
}

void heap_free(heap_t heap, void* ptr) {
    if (ptr) {
        control_t* control = heap_control(heap);
        block_header_t* block = block_from_ptr(ptr);
#line 817
        MM_ASSERT(!block_is_free(block) && "block already marked as free");
        block_mark_as_free(block);
        block = block_merge_prev(control, block);
        block = block_merge_next(control, block);
        block_insert(control, block);
    }
}

void* heap_realloc(heap_t heap, void* ptr, size_t size) {
    control_t* control = heap_control(heap);
    void* p = 0;

    // a zero-size request frees
    if (ptr && size == 0) {
        heap_free(heap, ptr);
    }
    // a null pointer allocates
    else if (!ptr) {
        p = heap_malloc(heap, size);
    } else {
        block_header_t* block = block_from_ptr(ptr);
        block_header_t* next = block_next(block);

        const size_t cursize = block_size(block);
        const size_t combined = cursize + block_size(next) + block_header_overhead;
        const size_t adjust = adjust_request_size(size, ALIGN_SIZE);

#line 848
        MM_ASSERT(!block_is_free(block) && "block already marked as free");

        // the next block is used, or both together are too small: reallocate and copy
        if (adjust > cursize && (!block_is_free(next) || adjust > combined)) {
            p = heap_malloc(heap, size);
            if (p) {
                const size_t minsize = cursize < size ? cursize : size;
                memcpy(p, ptr, minsize);
                heap_free(heap, ptr);
            }
        } else {
            // expand into the next block
            if (adjust > cursize) {
                block_merge_next(control, block);
                block_mark_as_used(block);
            }

            // trim what is left and keep the pointer
            block_trim_used(control, block, adjust);
            p = ptr;
        }
    }

    return p;
}

// whether ptr is a used block of the pool
bool valid_ptr(pool_t pool, const void* ptr) {
    for (block_header_t* block = offset_to_block(pool, -(int)block_header_overhead); block && !block_is_last(block);
         block = block_next(block)) {
        if (block_to_ptr(block) == ptr) {
            return !block_is_free(block);
        }
    }
    return false;
}

}}}  // namespace mm::mtl::HeapAllocUtil

namespace mm { namespace mtl {

IntrusiveListBase::IntrusiveListBase() : m_size(0) {}

void IntrusiveListBase::linkNode(IntrusiveListNodeBase* node, IntrusiveListNodeBase* next) {
#line 36
    MM_ASSERT(!node->intoNode());
    IntrusiveListNodeBase* prev = next->m_prev;
    node->m_prev = prev;
    prev->m_next = node;
    next->m_prev = node;
    node->m_next = next;
}

void IntrusiveListBase::unlinkNode(IntrusiveListNodeBase* node) {
#line 45
    MM_ASSERT(node->intoNode());
    node->m_prev->m_next = node->m_next;
    node->m_next->m_prev = node->m_prev;
    node->m_next = node;
    node->m_prev = node;
}

}}  // namespace mm::mtl
