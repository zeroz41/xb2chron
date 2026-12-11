#ifndef CLASSES_MM_MTL_IALLOCATOR_H
#define CLASSES_MM_MTL_IALLOCATOR_H

namespace mm { namespace mtl {
// table none (its derived classes'): its destructor is inline (weak in the module). Switch 2 dropped Switch 1's
// inline getName (slot 4): GfAllocator's and anm::TUnk_E4FB18's tables end after deallocate (0x30 bytes), and
// the allocators that name themselves (GfSlotAllocator, GfSlotBase, HeapAllocator, MemHandlebaseAllocator)
// declare their own getName in the same slot
class IAllocator {
public:
    virtual ~IAllocator() {}  // slot 0
    virtual void* allocate(unsigned long size, unsigned long alignment) = 0;  // slot 2
    virtual void deallocate(void* memory) = 0;  // slot 3
};
}}  // namespace mm::mtl

// the source position a `new (allocator, alignment, file, line)` records (the macros' names are not the original's):
// the Switch 2 build passes "" and 0 at every call (ui::UIManager's constructor: x3 = the empty string 0x7100C0A041,
// x4 = xzr); Switch 1 the file and its line
#define MM_NEW_FILE ""
#define MM_NEW_LINE 0
#define MM_NEW_LINE_SW1(line) 0

// `new (allocator, alignment, MM_NEW_FILE, MM_NEW_LINE) T(...)`
void* operator new(unsigned long size, mm::mtl::IAllocator* allocator, int alignment, const char* file,
                   unsigned long line);

#endif
