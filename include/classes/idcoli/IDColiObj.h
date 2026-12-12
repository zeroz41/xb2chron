#ifndef CLASSES_IDCOLI_IDCOLIOBJ_H
#define CLASSES_IDCOLI_IDCOLIOBJ_H

#include "idcoli/IDColiGrandMesh.h"

namespace idcoli {
// table 0x7100B7F088
// the base of every collision object: IDColiManager keeps them in ColiLinkLists linked through m_prev/m_next and
// IDColiParmsBase reads and sets their bits. The field names are not the original's.
class IDColiObj {
public:
    IDColiObj();
    virtual ~IDColiObj() {}  // slot 0
    virtual void release();  // slot 2
    virtual void sizeUpdate() {}  // slot 3
    virtual void update() {}  // slot 4
    virtual bool SweepAndPruneUpdate() { return false; }  // slot 5
    virtual void consistentUpdate() {}  // slot 6
    void setDeleteCall();

    // 0.57735026 (1/sqrt(3)) in IDColiObjData's .rodata; IDColiPrimitive::createBaseSphere scales the length of
    // the matrix's summed axes by it
    static const float OBJ_CALC_RADIUS;

    IDColiObj* m_prev;  // 0x8
    IDColiObj* m_next;  // 0x10
    unsigned int m_state;  // 0x18, 1 << ColiState bits (IDColiParmsBase::isState/setState)
    // 0x1C, request bits: setDeleteCall's 1 and IDColiParmsBase::setMatrix's 8 shifted by IDColiManager::s_nStkIdx;
    // the shape creators set 0x20 (and 0x400 for their alternative shape)
    unsigned int m_flags;
    unsigned int m_attr;  // 0x20, 1 << ColiAtrr bits (IDColiParmsBase::isAttr)
    // 0x24, what kind of object it is: fw::ColiObject builds an IDColiParmsCharacter over 1, an IDColiParmsPhantom
    // over 2 and tests 3 for a ground (isChar, isGrand). The name is not the original's.
    int m_type;
    // 0x28..0x37: setStockParms reads &m_dummyPoli at offset 0x28 as a fallback IDCmfPoliData* (the names are not the original's)
    union {
        struct {
            unsigned int m_poliReserved;  // 0x28, zeroed in constructor (name is not the original's)
            unsigned int m_materialBit;  // 0x2C, IDColiParmsBase::setMaterialBit
            void* m_poliFlagsReserved;  // 0x30, zeroed in constructor (name is not the original's)
        };
        IDCmfPoliData m_dummyPoli;  // 0x28 (name is not the original's)
    };
    void* m_objReservedPtr;  // 0x38, zeroed in constructor (name is not the original's)
    unsigned int m_objReservedVal;  // 0x40, zeroed in constructor (name is not the original's)
    unsigned char pad_44[4];
    void* m_userData;  // 0x48, IDColiParmsBase::setUserData (release clears it)
};
}  // namespace idcoli

#endif
