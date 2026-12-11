#ifndef CLASSES_ML_DRMDLOBJ_H
#define CLASSES_ML_DRMDLOBJ_H

#include "classes/ml/DrMdoCtl.h"
#include "mm/Vec3.h"
#include "mm/Mat44.h"
#include "mm/Col3.h"

namespace ml { class DrMdoSmlShadowMan; }
namespace ml { class DrResEtcParams; }
namespace ml { struct MdoRimBloomWrk; }

namespace ml {
// table 0x7100B7ABE0
class DrMdlObj : public ::ml::DrMdoCtl {
public:
    explicit DrMdlObj(int viewNum);
    virtual ~DrMdlObj() {}  // slot 0
    virtual void chageShadowObject(ml::DrMdoSmlShadowMan*);  // slot 14
    void setMatrix(const mm::Mat44& matrix);
    void setOffsetPos(const mm::Vec3& pos);
    // 2.0.0 names it; there it tail-calls DrMdoAnim::setMatAnmFrme
    void setFrame(float frame);
    int getNodeMax() const;
    void setAceVal(int index, float value);
    void setAlpha(float alpha);
    float getAlpha() const;
    void setWriteStencil(bool enable);
    void getInitialVertexAABBMax(mm::Vec3& out, bool scaled) const;
    void getInitialVertexAABBMin(mm::Vec3& out, bool scaled) const;
    void setAceColor(int index, const mm::Col3& color);
    // 2.0.0 names it; Switch 2 keeps only its static (no caller)
    const mm::Col3& getAceColor(int index) const;
    void setAlwaysTexStm(bool enable);
    void setDblBuffAlpha(bool enable);
    void setAlwaysMiddleTexStm(bool enable);
    void setGpuClip(bool enable);
    void setOcclusionQuery(bool enable);
    bool isGpuRender() const;
    void setSpAlphaMode(bool enable);
    void setCamCheckMode(bool enable);
    bool isCamCheckResl() const;
    bool isMdlTexStm() const;
    bool isMemTexStm() const;
    const mm::Vec3& getAABBMax() const;
    const mm::Vec3& getAABBMin() const;
    // ScnObjModelDrSys reads these fields directly (inline); the names are not the original's
    short getGroups() const { return m_groups; }
    void setGroups(int groups) { m_groups = groups; }
    const mm::Vec3& getCenter() const { return m_center; }
    float getLength() const { return m_length; }


    int getNodeIdx(const char* name) const;
    const char* getNodeName(int index) const;
    void setResBoneMat(int index, const mm::Mat44& mat);
    const mm::Mat44& getResBoneMat(int index) const;
    mm::Mat44* getResBoneMatPtr(int index);
    // Switch 2 (no 2.0.0 copy): DrMdoNode::fn_7100832B30, the node work's calculation copy (0x71007D3DF0)
    MdoNodeWork* fn_71007D3DF0(int index);
    // Switch 2 (no 2.0.0 copy): stores a node's translation, rotation and scale in the node work (0x71007D3E00;
    // ScnObjAccResNode::fn_71007AF3C0, which GfAppendWire::updateWire calls, passes on to it)
    void fn_71007D3E00(int index, const mm::Vec4& trans, const mm::Quat& rot, const mm::Vec4& scale);
    MdoRimBloomWrk* getRimBloomWrk(unsigned int bank);
};
}  // namespace ml

#endif
