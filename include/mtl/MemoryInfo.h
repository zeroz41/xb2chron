#ifndef MTL_MEMORYINFO_H
#define MTL_MEMORYINFO_H

namespace mtl {

enum AllocatorType : int;

// an allocator's figures (IMemAllocator::memoryInfo/log fill it). The struct name is the original's (the slots'
// signatures); the field names are inferred from DlAllocator's mspace walk (0x71006EB61C), which fills 0..0x2C
struct MemoryInfo {
    // every field zeroed, the alignment gap at 0x2C left alone (MemManager::Region::maxAllocSize's local, 1.0.0)
    MemoryInfo()
        : m_totalSize(0), m_freeSize(0), m_usedSize(0), m_maxFreeSize(0), m_usedRate(0), m_chunkUsedRate(0),
          m_footerCount(0), m_top(nullptr), m_name(nullptr), m_type(static_cast<AllocatorType>(0)), m_reserved(0) {}

    unsigned long m_totalSize;  // the mspace's max_footprint
    unsigned long m_freeSize;  // m_totalSize less the chunks in use
    unsigned long m_usedSize;  // footprint less the free chunks and top (MemoryManager::render converts it unsigned)
    unsigned long m_maxFreeSize;  // the largest free chunk (or untouched tail)
    float m_usedRate;  // m_usedSize in percent of m_totalSize
    float m_chunkUsedRate;  // the chunks in use in percent of all chunks
    int m_footerCount;  // the chunks in use that carry a DlAllocator footer
    void* m_top;  // +0x30: the region's first address (MemManager::Region::memoryInfo; the name is inferred)
    const char* m_name;  // +0x38: the allocator's getName (DlAllocator::memoryInfo)
    // +0x40: the allocator's kind (Switch 2: AssetAllocator<1024>::memoryInfo stores its getType value 2; the
    // constructor zeroes it as a 4-byte field)
    AllocatorType m_type;
    unsigned long m_reserved;  // +0x48: zeroed by the constructor; no kept code fills it (not the original's name)
};

}  // namespace mtl

#endif
