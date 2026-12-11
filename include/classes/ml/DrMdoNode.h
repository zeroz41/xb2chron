#ifndef CLASSES_ML_DRMDONODE_H
#define CLASSES_ML_DRMDONODE_H

#include "ml/DrMdoSetup.h"
#include "mm/Mat44.h"
#include "mm/Vec3.h"

namespace ml {
// table none in 3.0.1 (1.0.0: _ZTVN2ml9DrMdoNodeE; its DrMdoNode(int) stores DrMdoMat's table, then its own, then
// 0x188 and 0x180). DrMdoCtl derives from it; 3.0.1 keeps its node getters (getNodeName, getNodeIdx, getNodeMatrix...).
// It adds no fields: 0xE8..0x18C belong to DrMdoSetup, whose uniformBlock_*/unimate_* setters read them.
class DrMdoNode : public ::ml::DrMdoSetup {
public:
    // inline in DrMdoCtl's constructor
    explicit DrMdoNode(int viewNum) : DrMdoSetup(viewNum) {}
    virtual ~DrMdoNode() {}  // slot 0

    const char* getNodeName(int index) const;
    int getNodeIdx(const char* name) const;
    void setNodeMatrix(int index, const mm::Mat44& mat);
    const mm::Mat44& getNodeMatrix(int index) const;
    mm::Mat44* getNodeMatrixPtr(int index);
    // Switch 2 (no 2.0.0 copy): returns the node work's calculation copy (m_nodeWork.m_cpu), the index unused;
    // DrMdlObj::fn_71007D3DF0 passes it on (fw::AnimPoseModifier writes the nodes' poses through it)
    MdoNodeWork* fn_7100832B30(int index);
    // Switch 2 (no 2.0.0 copy): sets bit 0 of the node work's m_flags (the blend takes no ratio) and its m_reset;
    // GfComModel::fn_71005C7660 reaches it through ScnObjAccResNode and DrMdlObj (fn_71007AF3E0, fn_71007D41C0)
    void fn_7100832B40(bool noRatio, bool reset);
    void calcMdlNodeCheck();
    void updateMdlPos();
    void calcOfsMat();

};
}  // namespace ml

#endif
