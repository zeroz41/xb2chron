#ifndef MTL_MEMORYINFO1_H
#define MTL_MEMORYINFO1_H

namespace mtl {

// one allocation as getMemInfo1 reports it, written into an array of the caller's (the struct name is the
// original's, from the slot's signature; the field names are inferred)
struct MemoryInfo1 {
    void* m_addr;
    unsigned long m_size;
    const char* m_file;  // the allocating file ("" or "noname" when unknown)
    unsigned int m_line;
    // +0x1C: Switch 2 grew the record to 0x60 bytes; both getMemInfo1s empty this string (strb wzr at 0x1C, the
    // caller's pointer steps by 0x60). Nothing kept fills it (the name is not the original's)
    char m_reserved[64];
};

}  // namespace mtl

#endif
