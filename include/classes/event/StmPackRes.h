#ifndef CLASSES_EVENT_STMPACKRES_H
#define CLASSES_EVENT_STMPACKRES_H

namespace event {
// one read cut's region of StmPackMemory's buffer (no table, 0x58 bytes): 1.0.0 names the class and its constructor
// (0x71000A3A28), isLoading, loadCompleate and getFileAdr (0x71000A3A60..0x71000A3A7C); 3.0.1 inlines them. The
// field names are not the original's.
class StmPackRes {
public:
    StmPackRes(void* adr, unsigned long size, unsigned long dataOfs, unsigned long first, unsigned long last,
               unsigned long pageStart, unsigned long pageEnd, int prio, int id, unsigned long pack)
        : m_refCount(0), m_flags(1), m_wait(2), m_adr(reinterpret_cast<unsigned long>(adr)), m_size(size),
          m_dataOfs(dataOfs), m_first(first), m_last(last), m_pageStart(pageStart), m_pageEnd(pageEnd), m_prio(prio),
          m_id(id), m_pack(pack) {}
    // a user copy (the original's FixedVector::erase moves the cuts one by one, not in one memcpy)
    StmPackRes(const StmPackRes& other)
        : m_refCount(other.m_refCount), m_flags(other.m_flags), m_wait(other.m_wait), m_adr(other.m_adr),
          m_size(other.m_size), m_dataOfs(other.m_dataOfs), m_first(other.m_first), m_last(other.m_last),
          m_pageStart(other.m_pageStart), m_pageEnd(other.m_pageEnd), m_prio(other.m_prio), m_id(other.m_id),
          m_pack(other.m_pack) {}
    StmPackRes& operator=(const StmPackRes&) = default;
    bool isLoading() const { return m_flags & 1; }
    void loadCompleate() { m_flags &= ~1u; }
    // where the data at file offset ofs sits in the buffer
    void* getFileAdr(unsigned long ofs) const { return reinterpret_cast<void*>(ofs - m_dataOfs + m_adr); }

    int m_refCount;  // adr counts it up, free down
    unsigned int m_flags;  // bit 0: still reading (loadCompleate clears it); bit 1: set by free
    int m_wait;  // 2 from the constructor; StmPackMemory::update counts it down before dropping the cut
    unsigned char pad_c[4];
    unsigned long m_adr;  // address of the region (free's range start)
    unsigned long m_size;  // size of the region
    unsigned long m_dataOfs;  // file offset of its first entry's data
    unsigned long m_first;  // first entry index
    unsigned long m_last;  // last entry index
    unsigned long m_pageStart;  // first page of the buffer it uses
    unsigned long m_pageEnd;  // the page after its last
    int m_prio;  // its entries' priority (StmPackHeader::getPrio)
    int m_id;  // StmPackMemory's read counter at its read
    unsigned long m_pack;  // pack index adr compares with StmPackMemory's current pack
};
}  // namespace event

#endif
