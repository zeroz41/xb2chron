#ifndef CLASSES_GF_GFALLOCATOR_H
#define CLASSES_GF_GFALLOCATOR_H

#include "classes/mm/mtl/IAllocator.h"
#include "mtl/AllocHandle.h"
#include "mm/mtl/FixStr.h"

namespace gf {
// table 0x7100B59810; an mm::mtl::IAllocator (GfComTransform::setup gives a vector getAllocator's result)
class GfAllocator : public mm::mtl::IAllocator {
public:
    // inline: GfAllocatorManager's destructor destroys its 12 allocators without a call
    virtual ~GfAllocator() {}  // slot 0
    virtual void* allocate(unsigned long, unsigned long);  // slot 2
    virtual void deallocate(void*);  // slot 3
    virtual const char* getName() const;  // slot 4
    mtl::ALLOC_HANDLE getMemHandle() const;  // its memory's handle

    // the names are not the original's: getMemHandle returns the handle, getName the name (GfAllocatorManager's
    // constructor clears both for its 12 allocators, 0x50 apart)
    mtl::ALLOC_HANDLE m_hMem;  // GfAllocatorManager::buildAllocator sets it, destroyAllocator clears it
    mm::mtl::FixStr<64> m_name;
};

// which allocator: the code passes 0 (the battle managers) and 1 (the menus); the names are unknown. Unsigned:
// GfAllocatorManager::getAllocator/buildAllocator index the array with umaddl (a signed type gives smaddl)
enum ALLOCATOR : unsigned int {};
GfAllocator* getAllocator(ALLOCATOR allocator);
}  // namespace gf

// the source position a `new (allocator, file, line, alignment)` records (the macros' names are not the
// original's): the Switch 2 build passes "" and 0 at every call (BladeChangeManager::Create 0x71000175EC, the
// SCOM create functions: x2 = the empty string 0x7100C0A041, x3 = xzr); Switch 1 the file and its line
#ifdef XC2_SW2
#define GF_NEW_FILE ""
#define GF_NEW_LINE 0
#define GF_NEW_LINE_SW1(line) 0
#else
#define GF_NEW_FILE __FILE__
#define GF_NEW_LINE __LINE__
// the line Switch 1 records where it is not the line of this file's call
#define GF_NEW_LINE_SW1(line) line
#endif

// `new (allocator, GF_NEW_FILE, GF_NEW_LINE, alignment) T(...)`
void* operator new(unsigned long size, gf::GfAllocator* allocator, const char* file, unsigned long line, int alignment);
void* operator new[](unsigned long size, gf::GfAllocator* allocator, const char* file, unsigned long line,
                     int alignment);

#endif
