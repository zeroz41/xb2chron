#ifndef ML_DRMDOCTLMPFINST_H
#define ML_DRMDOCTLMPFINST_H

#include "mm/Vec3.h"

namespace grlib { class CGLibVtxInstans; }
namespace ml { class DrCalcViewWork; class DrMdoCtlMpfWork; class DrResMdoSeamWrkPosMpf; struct MdsMpfObjData; }

namespace ml {
// One 0x20-byte entry of DrResMdoSeamWrkPosMpf::m_info (the type name is the symbols': calcMpfObjTree takes it).
// The field names are not the original's.
// calcMpfObjTree tests the node's sphere against the view, then hands its model list to fn_7100805220 or walks
// its children.
struct MdsMpfObjTreeData {
    float m_center[3];          // 0x0
    float m_radius;             // 0xC
    unsigned int m_mdlOfs;      // 0x10: offset of the model list (u32) from the position data
    unsigned int m_childOfs;    // 0x14: offset of the child node index table (u16) from the position data
    unsigned short m_mdlNum;    // 0x18
    unsigned short m_childNum;  // 0x1A
    unsigned short m_objIdx;  // 0x1C: its MdsMpfObjData (DrMdoCtlMpf::calcMpfRenderList)
    unsigned char pad_1E[0x2];

    // the clip tests take the centre as a vector
    const mm::Vec3& center() const { return reinterpret_cast<const mm::Vec3&>(m_center); }
};

// The instanced mpf part of a model control (its constructor is empty: no table). Field and type names are not
// the original's.
class DrMdoCtlMpfInst {
public:
    // the head of the instanced mpf resource setupInstMpf takes: its instance data sits m_instOfs bytes from it
    struct ResHeader {
        unsigned char pad_0[0x4];
        unsigned int m_instOfs;  // 0x4
    };

    DrMdoCtlMpfInst();
    void setupInstMpf(const unsigned char* data);
    void calcMpfObjTree(const MdsMpfObjTreeData* tree, DrCalcViewWork* view, float param);
    void calcSeamInstMpf(DrCalcViewWork* view, DrMdoCtlMpfWork* work, DrResMdoSeamWrkPosMpf* pos);
    void calcSeamMpfObjTree(const MdsMpfObjTreeData* tree, DrCalcViewWork* view, float param);
    // fn_7100805220 / fn_7100805580: calcMpfObjTree's / calcSeamMpfObjTree's model list pass (they take the
    // node's object index, its model list and count); 2.0.0 calls calcMpfObjMdlList / calcSeamMpfObjMdlList there
    void fn_7100805220(int objIdx, const unsigned int* mdl, int mdlNum, DrCalcViewWork* view);
    void fn_7100805580(int objIdx, const unsigned int* mdl, int mdlNum, DrCalcViewWork* view);

    const MdsMpfObjData* m_pInstData;  // 0x0
    DrMdoCtlMpfWork* m_pWork;  // 0x8: DrMdoCtlMpf::calcMpfRenderList sets it before the tree walk
    DrResMdoSeamWrkPosMpf* m_pPosMpf;  // 0x10: likewise
};
}  // namespace ml

#endif
