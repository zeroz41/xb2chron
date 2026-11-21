#ifndef CLASSES_MM_MTL_IALLOCATOR_H
#define CLASSES_MM_MTL_IALLOCATOR_H

namespace mm { namespace mtl {
// table none (its derived classes'): its destructor and getName are inline (weak in the module)
class IAllocator {
public:
    virtual ~IAllocator() {}  // slot 0
    virtual void* allocate(unsigned long size, unsigned long alignment) = 0;  // slot 2
    virtual void deallocate(void* memory) = 0;  // slot 3
    virtual const char* getName() const {  // slot 4
        return "IAllocator";
    }
};
}}  // namespace mm::mtl

// the source position a `new (allocator, alignment, file, line)` records (the macros' names are not the original's):
// the Switch 2 build passes "" and 0 at every call (ui::UIManager's constructor: x3 = the empty string 0x7100C0A041,
// x4 = xzr); Switch 1 the file and its line
#ifdef XC2_SW2
#define MM_NEW_FILE ""
#define MM_NEW_LINE 0
#define MM_NEW_LINE_SW1(line) 0
#else
#define MM_NEW_FILE __FILE__
#define MM_NEW_LINE __LINE__
// the line Switch 1 records where it is not the line of this file's call
#define MM_NEW_LINE_SW1(line) line
#endif

// `new (allocator, alignment, MM_NEW_FILE, MM_NEW_LINE) T(...)`
void* operator new(unsigned long size, mm::mtl::IAllocator* allocator, int alignment, const char* file,
                   unsigned long line);

#endif
