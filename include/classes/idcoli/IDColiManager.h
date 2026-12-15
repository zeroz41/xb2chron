#ifndef CLASSES_IDCOLI_IDCOLIMANAGER_H
#define CLASSES_IDCOLI_IDCOLIMANAGER_H

#include "classes/idcoli/IDColiMemHandleAllocator.h"
#include "classes/mm/mtl/PtrSingleton.h"
#include "idcoli/ColiLinkList.h"
#include "mtl/AllocHandle.h"

namespace ml { class Scn; }
namespace idcoli { class IDColiManager; class IDColiObj; class IDColiTreeTop; }

namespace idcoli {
// table 0x7100B7F068
// the collision objects' owner. The field names are not the original's.
class IDColiManager : public ::mm::mtl::PtrSingleton< ::idcoli::IDColiManager> {
public:
    // the object kinds, the order of m_objList/m_addList (the names are not the original's)
    enum Kind { KIND_GRAND, KIND_CHARACTER, KIND_PHANTOM, KIND_GRDCHAR, KIND_NUM };

    IDColiManager(ml::Scn* scn, mtl::ALLOC_HANDLE parent, unsigned int size);
    virtual ~IDColiManager();  // slot 0
    void release();
    void update();
    void addDelUpdate();
    void consistentUpdate();
    void updateConsistentList(ColiLinkList<IDColiObj>& list);
    void addList(ColiLinkList<IDColiObj>& list, ColiLinkList<IDColiObj>& add, bool sweep);
    void delList(ColiLinkList<IDColiObj>& list, bool sweep);
    // the first object of list still in the sweep lists (not deleted this frame, state bit 2 and flag 0x80 clear).
    // Inline everywhere; a member, since its callers keep `this` live (consistentUpdate sets x0 for
    // updateConsistentList, which reads nothing else of it). The name is not the original's.
    IDColiObj* getSweepTop(ColiLinkList<IDColiObj>& list);
    // a member: fw::ColiManager::tail hands it its collision system in x0
    void tail();
    IDColiObj* createColiGrand(const void* data);
    IDColiObj* createColiCharacter();
    IDColiObj* createColiPhantom();
    IDColiObj* createColiGrdChar();
    unsigned int isGblId(unsigned int id);
    void setGblId(unsigned int id, bool clear);

    // the frame's two halves (tail swaps them): objects mark requests in bits shifted by s_nStkIdx
    static int s_nStkIdx;
    static int s_nDebIdx;
    // Switch 2 keeps three m_subNum slots: setSubNum writes [s_nSubStkIdx], the grand objects' instance tests read
    // [s_nSubDebIdx], tail carries the written value into the next slot and advances both (mod 3). Proposed names,
    // not the original's (lbl_71011C50C4 in .bss beside s_nDebIdx, lbl_7100E8F574 = 1 in .data beside s_nStkIdx).
    static int s_nSubStkIdx;
    static int s_nSubDebIdx;

    ColiLinkList<IDColiObj> m_objList[KIND_NUM];  // 0x8, update calls each object's update
    ColiLinkList<IDColiObj> m_addList[KIND_NUM][2];  // 0x48, the createColi* functions add to [kind][s_nStkIdx]
    unsigned long m_reservedList[2];  // 0xC8, name is not the original's
    IDColiTreeTop* m_charTree;  // 0xD8, createColiCharacter's objects
    IDColiTreeTop* m_phantomTree;  // 0xE0, createColiPhantom's objects
    // m_gblIdBits' size in bytes: a bit for each of 0x2000 ids (the name is not the original's)
    static const unsigned int GBL_ID_BITS_SIZE = 0x400;
    unsigned int* m_gblIdBits;  // 0xE8, isGblId/setGblId's bits (GBL_ID_BITS_SIZE bytes)
    unsigned int m_subNum[3];  // 0xF0, IDColiAccMan::setSubNum's [s_nSubStkIdx]
    mtl::ALLOC_HANDLE m_allocHandle;  // 0xFC, the "Collision" heap
    IDColiMemHandleAllocator m_allocator;  // 0x100, allocates from m_allocHandle
};
}  // namespace idcoli

#endif
