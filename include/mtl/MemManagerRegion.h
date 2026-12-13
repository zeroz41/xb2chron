#ifndef MTL_MEMMANAGERREGION_H
#define MTL_MEMMANAGERREGION_H

#include "mm/mtl/FixStr.h"
#include "mm/mtl/FixedVector.h"
#include "mm/mtl/FixedList.h"
#include "mm/mtl/FixedObjectAllocator.h"
#include "ml/CriticalSection.h"
#include "mtl/MemManager.h"
#include "classes/mtl/MemHandlebaseAllocator.h"
#include "classes/mtl/IMemAllocator.h"
#include "nn/os.h"

// Switch 2 calls into the code after this unit (0x7100BDDB40.., not split yet) that the names do not cover:
// initialize's last step, terminate's first, and fn_7100BD7BF0's tail call (sets up a 0xF00000000-byte range)
void fn_7100BDDB50();
void fn_7100BDDB80();
// Switch 2: more of that code. fn_7100BDDB40 sets the system allocator up (fn_7100BD7BF0's tail call), fn_7100BDDBC0
// reads its figures (allocate_section), fn_7100BDDC00 and fn_7100BDDCC0 are fn_7100BDAAE0's and fn_7100BDAAD0's
// tail calls
void fn_7100BDDB40();
void fn_7100BDDBC0();
float fn_7100BDDC00();
bool fn_7100BDDCC0();

namespace mtl {

// Switch 2: forwarders to the code after this unit (the names are not known): fn_7100BD7BF0 sets the system allocator
// up (nninitStartup, nnMain), fn_7100BDAAD0 and fn_7100BDAAE0 read it (ml::WorkRootMem::initialize,
// ml::ProcDesktop::fn_7100BC53D0)
void fn_7100BD7BF0();
bool fn_7100BDAAD0();
float fn_7100BDAAE0();

// Switch 2: the lock every allocation and deallocation holds to read the regions (MemManager::allocate,
// deallocate, the operators new and delete) and that a new region holds to write them (fn_7100BD8180): readers wait
// while a writer is in and writers while readers are, sleeping 1 ms and counting the waits. One instance,
// lbl_71018DD7C0 (the static initializer zeroes both counts). The class's and members' names are not the original's
class MemManagerLock {
public:
    MemManagerLock() {
        __atomic_store_n(&m_writers, 0, __ATOMIC_SEQ_CST);
        __atomic_store_n(&m_readers, 0, __ATOMIC_SEQ_CST);
    }
    void lockRead() {
        while (__atomic_load_n(&m_writers, __ATOMIC_ACQUIRE) != 0) {
            nn::os::SleepThread(nn::TimeSpan::FromMilliSeconds(1));
            m_waits++;
        }
        __atomic_fetch_add(&m_readers, 1, __ATOMIC_ACQUIRE);
    }
    void unlockRead() { __atomic_fetch_sub(&m_readers, 1, __ATOMIC_ACQUIRE); }
    void lockWrite() {
        while (__atomic_load_n(&m_readers, __ATOMIC_ACQUIRE) != 0) {
            nn::os::SleepThread(nn::TimeSpan::FromMilliSeconds(1));
            m_waits++;
        }
        __atomic_fetch_add(&m_writers, 1, __ATOMIC_ACQUIRE);
    }
    void unlockWrite() { __atomic_fetch_sub(&m_writers, 1, __ATOMIC_ACQUIRE); }

    int m_writers;  // writers in
    int m_readers;  // readers in
    int m_waits;  // sleeps taken waiting (both sides)
};

// Switch 2's allocator kind 3 (getType() 3): createAllocator makes it in 0x80 bytes of the manager's heap with the
// constructor fn_7100BDDCD0 (table lbl_7100E654B8, 24 slots; its code follows MemManager's at 0x7100BDDB40..BDE228,
// the split gives it to yvm2 today). It hands out the system allocator's blocks (fn_7100B792A0, tagged with the
// allocator) and only counts them: the memory create gets is not used. The class's and members' names are not the
// original's
class Kind3Allocator : public IMemAllocator {
public:
    Kind3Allocator();
    virtual ~Kind3Allocator();  // slot 0: destroy's resets, then m_cs's destructor
    virtual void create(void* p, unsigned long size, const char* pszName);  // slot 2
    virtual void destroy();  // slot 3
    virtual AllocatorType getType() const { return static_cast<AllocatorType>(3); }  // slot 4
    virtual void* allocate(unsigned long size, unsigned long alignment);  // slot 5
    virtual void* allocate(unsigned long size, unsigned long alignment, const char* file, int line);  // slot 6
    virtual void deallocate(void* p, unsigned long size);  // slot 8
    virtual void* reallocate(void* p, unsigned long size) { return nullptr; }  // slot 9
    virtual void log(MemoryInfo* info, bool flag) const;  // slot 10
    virtual void log_callSTack(void* p) const;  // slot 11
    virtual void checkLeakMemory();  // slot 12
    virtual const char* getName() const { return m_name.m_str; }  // slot 13
    virtual bool hasMemory(const void* p) const;  // slot 14
    virtual unsigned long getAllocSize(const void* p) const;  // slot 15
    virtual unsigned long fn_7100BD7A30(const void* p) const;  // slot 16
    virtual void memoryInfo(MemoryInfo* info) const;  // slot 17
    virtual void getMemImage(MEMIMAGE_HEAD* head) const;  // slot 18
    virtual int getMemInfo1(MemoryInfo1* info, unsigned int flags) const;  // slot 19
    virtual bool empty() const { return false; }  // slot 20
    virtual bool valid() const { return true; }  // slot 21
    virtual bool dummy() const { return false; }  // slot 22
    virtual void fn_7100BDB6A0(MemManager::Region* region) { m_region = region; }  // slot 23

    ml::CriticalSectionNC m_cs;  // 0x8 (constructed and destroyed only)
    unsigned long m_usedSize;  // 0x30: bytes handed out (atomic)
    unsigned long m_totalSize;  // 0x38: create's size
    unsigned long m_limit;  // 0x40: create's size again; allocate refuses past it while m_anySwitchOff (atomic)
    int m_count;  // 0x48: blocks handed out (atomic)
    // setHaltAlloc, setWarnAlloc and setLogAlloc store whether any of the region's three switches is off
    bool m_anySwitchOff;  // 0x4C
    bool m_flag;  // 0x4D: cleared with m_anySwitchOff, never read here (role unproven)
    mm::mtl::FixStr<32> m_name;  // 0x50
    MemManager::Region* m_region;  // 0x78: told of every block given and taken back
};

// Switch 2: what a region holds of its allocator: the allocator, its memory and figures and the region's name
// (MemManager::Region's member at 0x30). The class name is the 2.0.0 symbols' (AllocatorWrapper::clear names the
// function Region's destructor calls on this member, 0x7100BD7BC0); the member names are not the original's
class AllocatorWrapper {
public:
    // empties every field (0x7100BD7BA0; out of line, the region's constructor calls it)
    AllocatorWrapper();
    // nothing to do in this build (0x7100BD7BC0, a ret, right after the constructor; the region's destructor calls
    // it on its member. The symbols name that address AllocatorWrapper::clear; the call is a member destructor's)
    ~AllocatorWrapper();
    // Switch 2: the allocator's slot 16 answer for p (DlAllocator::fn_7100BD7A30), 0 without an allocator. 0x7100BD7BD0,
    // right after the destructor, in 2.0.0's AllocatorWrapper forwarder form (getAllocSize, hasMemory: test, then
    // tail call); the callers in 0x710072FBB0.. pass a region's m_wrapper. The name is not known
    unsigned long fn_7100BD7BD0(const void* p) const;

    IMemAllocator* m_allocator;  // 0x0
    void* m_memory;  // 0x8 (initialize's p)
    unsigned long m_size;  // 0x10 (getTotalSize)
    unsigned long m_allocCount;  // 0x18: allocations handed out (allocate_section counts them)
    mm::mtl::FixStr<64> m_name;  // 0x20
};

// an allocator and its memory as the manager keeps it (FixedObjectAllocator<Region, 512>, 0x560 bytes on Switch 2:
// FixedObjectAllocator<Region, 512>'s used flags sit at 0xAC000, MemManager::getTopAdr indexes slots by index * 0xAC
// words). Switch 2 makes it polymorphic: table lbl_7100E652E0 (slot 0 the destructor 0x7100BDB530, slot 1 its
// deleting form 0x7100BDB580, slots 2 and 3 empty functions), stored by its constructor inlined into
// fn_7100BD8180. Member names other than initialize/destroy are not the original's
class MemManager::Region {
public:
    enum {
        FLAG_CREATED = 1 << 0,  // initialize's first flag (destroy gives m_top back to the parent while it is set)
        FLAG_LOCKED = 1 << 1,  // initialize's second flag: allocate_section takes m_cs unless told not to
        FLAG_RELEASED = 1 << 2,  // destroy sets it before it gives m_top back to the parent (the name is inferred)
        FLAG_HALT_ALLOC = 1 << 3,  // setHaltAlloc's bit
        FLAG_WARN_ALLOC = 1 << 4,  // setWarnAlloc's bit
        FLAG_LOG_ALLOC = 1 << 5,  // setLogAlloc's bit
        FLAG_OWN_MEMORY = 1 << 6,  // create(void*, ...) sets it: the memory was handed in, not taken from a parent
    };

    // fn_7100BD8180 constructs one in a free slot: every handle 0, no top, alignment 1, no flags
    Region() : m_top(nullptr), m_alignment(1), m_flags(0) {}
    virtual ~Region() {}  // slot 0
    // slot 2: an allocator of this region's handed out p, size bytes with the footer (DlAllocator's allocate; the
    // last argument is 0 there). Empty in this build (the name is not known)
    virtual void fn_7100BDAAF0(IMemAllocator* allocator, void* p, unsigned long size, unsigned long extra);
    // slot 3: the allocator takes p back (DlAllocator's deallocate). Empty in this build (the name is not known)
    virtual void fn_7100BDAB00(IMemAllocator* allocator, void* p, unsigned long size, unsigned long extra);

    // takes the allocator, the memory and its size, the name ("no name" when none) and the two flags, then has the
    // allocator create itself in the memory
    void initialize(IMemAllocator* allocator, void* p, unsigned long size, const char* name, bool created, bool locked);
    void destroy();
    // rounds size up to m_alignment and has the allocator give it, under m_cs while FLAG_LOCKED is set unless told
    // not to; counts what it gives (3.0.1 inlines it into allocate_section; the name is inferred from deallocate's)
    void* allocate(unsigned long size, unsigned long alignment, bool flag, const char* file, int line);
    // gives p back to the allocator, under m_cs while FLAG_LOCKED is set unless told not to (1.0.0 has it out of
    // line; 3.0.1 only inside deallocate_section, so it is defined inline in mtl_mem_manager.cpp)
    void deallocate(void* p, unsigned long size, bool flag);
    // the allocator's reallocate, under m_cs unless told not to (1.0.0 has these out of line; 3.0.1 inlines them)
    void* reallocate(void* p, unsigned long size, bool flag);
    // the largest block the allocator can still give: its free tail less 0x38 bytes
    unsigned long maxAllocSize();
    // no allocator
    bool empty() const;
    // the allocator's figures and the region's first address, under m_cs
    void memoryInfo(MemoryInfo* info);
    // the allocator's log, for a named region
    void log(MemoryInfo* info, bool flag);
    // the allocator's checkLeakMemory while the region is named and has one, as log (MemManager::erase inlines it;
    // the name is inferred from the allocator's slot)
    void checkLeakMemory();

    ml::CriticalSectionNC m_cs;  // 0x8
    AllocatorWrapper m_wrapper;  // 0x30: the allocator, its memory and figures, the name
    // 0x98: the mm::mtl::IAllocator over this region's handle MemManager::getAllocator hands out (table
    // lbl_7100E652B0; fn_7100BD8180 stores the region's handle in it as in m_handle)
    MemHandlebaseAllocator m_handleAllocator;
    ALLOC_HANDLE m_handle;  // 0xA8: slot index + 1
    void* m_top;  // 0xB0 (getTopAdr; destroy gives it back to the parent)
    ALLOC_HANDLE m_parent;  // 0xB8 (destroy looks the parent up by it)
    unsigned long m_alignment;  // 0xC0 (allocate_section rounds sizes up to it; initialize sets 1)
    unsigned int m_flags;  // 0xC8
    // 0xCC: the regions create(ALLOC_HANDLE, ...) made inside this one (FixedList<ALLOC_HANDLE, 128>::erase/assign
    // are 3.0.1 symbols; 1.0.0 has Region::addChild/removeChild; the region's destructor clears it at 0xCC..0x560).
    // The member's name is inferred
    mm::mtl::FixedList<ALLOC_HANDLE, 128> m_children;
};

struct MemManager::HandleRegion {
    HandleRegion(unsigned int handle, Region* region) : m_region(region) {
        m_handle.m_handle = handle;
        m_allocator.m_handle.m_handle = handle;
    }

    ALLOC_HANDLE m_handle;  // 0x0
    Region* m_region;  // 0x8
    MemHandlebaseAllocator m_allocator;  // 0x10
};

}  // namespace mtl

#endif
