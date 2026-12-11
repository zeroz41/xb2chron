#ifndef ML_SCNOBJACCRESNODE_H
#define ML_SCNOBJACCRESNODE_H

namespace ml { class ScnObjModel; }
namespace ml { class DrMdlObj; }
namespace ml { class MdoNodeWork; }
namespace mm { class Vec4; }
namespace mm { class Quat; }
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
    // Switch 2 (no 2.0.0 copy): the draw model's node work (DrMdlObj::fn_71007D3DF0); fw::AnimPoseModifier's bind
    // and apply write the nodes' matrices and poses through it (0x71007AF3B0)
    MdoNodeWork* fn_71007AF3B0(int index);
    // Switch 2 (no 2.0.0 copy): DrMdlObj::fn_71007D3E00; GfAppendWire::updateWire calls it (0x71007AF3C0)
    void fn_71007AF3C0(int index, const mm::Vec4& trans, const mm::Quat& rot, const mm::Vec4& scale);
    // Switch 2: passes on to the draw model's fn_71007D3ED0 (bit 1 of its 16-bit flags at 0x470);
    // fw::ModelObject::update calls it beside ScnObjModel::fn_7100BBDA00 (0x71007AF3D0)
    void fn_71007AF3D0(bool on);

    DrMdlObj* m_drMdl;
};
}  // namespace ml

#endif
