#ifndef ML_SCNOBJACCPARTSPOS_H
#define ML_SCNOBJACCPARTSPOS_H

#include "classes/ml/DrResMdoInstPartsObj.h"

namespace mm { class Mat44; }

namespace ml {
// access to one instanced part (ScnObjAccSeamPos::getObj returns it by value, through memory: not trivially copyable)
class ScnObjAccPartsPos {
public:
    // out of line after ScnObjAccSeamPos::getObj (ScnRenderDrSysParmAcc): getObj tail-calls it through the C1 alias,
    // which clang does not inline
    explicit ScnObjAccPartsPos(DrResMdoInstPartsObj* obj);
    ~ScnObjAccPartsPos() {}
    void setMatrix(const mm::Mat44& mat);
    // SW2 (0x71007AFDE0): passes a whole position to the object's slot 21 (placeholder name)
    void fn_71007AFDE0(const DrResMdoPosInstAnm::AnmPos& pos);
    void getMatrix(mm::Mat44& mat);
    const char* getName() const;
    unsigned int getID() const;
    bool isPosAnm() const;
    bool isNodeAnm() const;
    bool isPosMatrix() const;
    bool isRandomStart() const;
    bool isSwitch() const;
    bool isColiOff() const;
    bool isColiSkipData() const;
    void setAlpha(float alpha);
    bool isLoop() const;
    void setPosFrame(float frame, bool apply);  // SW2: the flag goes to the object's setPosFrame
    float getPosFrame() const;
    float getPosMaxFrame() const;
    float getPosStartFrame() const;
    // placeholder (0x71007AFF50): calls the object's slot 6 bool setter (GfFieldLodColiAnim::play passes true)
    void fn_71007AFF50(bool apply);
    void setNodeFrame(float frame, bool flag);  // SW2: the flag goes to the object's setNodeFrame
    float getNodeFrame() const;
    float getNodeMaxFrame() const;
    float getNodeStartFrame() const;
    void getAnmMatrix(DrResMdoPosInstAnm::AnmPos* pos) const;  // SW2: the whole position (SW1: the matrix)
    unsigned int getSwitchID() const;  // 32-bit: GfFieldLod::getLodSwitchId uses the result unmasked
    void setSwitchID(unsigned int id);

    DrResMdoInstPartsObj* m_obj;  // the name is not the original's
};
}  // namespace ml

#endif
