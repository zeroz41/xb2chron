#ifndef ML_SCNOBJACCRESNODE_H
#define ML_SCNOBJACCRESNODE_H

namespace ml { class ScnObjModel; }
namespace ml { class DrMdlObj; }
namespace mm { class Mat44; }
#include "mm/Mat44.h"
namespace ml {
class ScnObjAccResNode {
public:
    ScnObjAccResNode();
    explicit ScnObjAccResNode(ScnObjModel* model);
    void setDrMdl(DrMdlObj* mdl);
    int getBoneMax() const;
    int getBoneIndex(const char* name) const;
    const char* getBoneName(int index) const;
    void setBoneMat(int index, const mm::Mat44& mat);
    const mm::Mat44& getBoneMat(int index) const;
    mm::Mat44* getBoneMatPtr(int index);
    // Switch 2: passes on to the draw model's fn_71007D3ED0 (bit 1 of its 16-bit flags at 0x470);
    // fw::ModelObject::update calls it beside ScnObjModel::fn_7100BBDA00 (0x71007AF3D0)
    void fn_71007AF3D0(bool on);

    DrMdlObj* m_drMdl;
};
}  // namespace ml

#endif
