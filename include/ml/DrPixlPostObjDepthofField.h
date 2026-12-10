#ifndef ML_DRPIXLPOSTOBJDEPTHOFFIELD_H
#define ML_DRPIXLPOSTOBJDEPTHOFFIELD_H

#include "ml/DrPixlPostObj.h"

namespace ml {
// the depth-of-field post object DrPixlPostMan::beginUpdate creates (0xD0 bytes: operator new there)
class DrPixlPostObjDepthofField : public DrPixlPostObj {
public:
    DrPixlPostObjDepthofField(DrMan* drMan, DrPixlMan* pixlMan, DrPixlPostMan* postMan);
    ~DrPixlPostObjDepthofField();
    void resetColorBuff();
    void update();
    void renderDepthSample();
    void renderDepthAllSample();
    void renderDofScaleDown();
    void renderDofPass();
    void renderCalc();

    // 0x18-0x58: the constructor creates the nine in this order (the destructor deletes them in it, m_calcSampBuff
    // before m_float2Buff); resetColorBuff sets them up with these DrPixlFormat formats (the names are not the
    // original's)
    // 0x18: s_DofCalcFormat. [0], [3], [4] use DrPixlMemMan's m_dofCalcOfs[0..2], [1], [2] (SW2 only) its
    // m_dofCalcExtOfs[0..1]; resetColorBuff sets up [1], [2] first
    DrPixlRenderTarget* m_calcBuff[5];
    DrPixlRenderTarget* m_lastBuff;     // 0x40: s_DofLastFormat
    DrPixlRenderTarget* m_autoBuff;     // 0x48: s_DofAutoFormat
    DrPixlRenderTarget* m_float2Buff;   // 0x50: the constructor gives it DrAPCache::TEXTYPE_FLOAT_X2
    DrPixlRenderTarget* m_calcSampBuff; // 0x58: s_DofCalcSampFormat
    int m_pixlLv;      // 0x60: update copies the post parameter's level here, at least 1 (name inferred)
    float m_pixlScale; // 0x64: 2 or 4 by m_pixlLv (name inferred)
    bool m_needClear;  // 0x68: the constructor sets it; renderDepthAllSample clears m_float2Buff once (name inferred)
    bool m_filterOn;   // 0x69: update sets it from DrPixlPostParm::m_colorFilterDof (name inferred)
    // 0x6A (SW2): the constructor and resetColorBuff set it (name inferred; no reader found yet)
    bool m_buffReset;
    // 0x6B (SW2): update sets it while DrMan 0x1F0B is 1, the pixel manager's table has flag 0x20 and the pixel
    // manager has its upscale object; fn_7100859F80 (DrPixlPostMan::render calls it) then renders into m_calcBuff[1 +
    // DrMan::s_nDblIdx] (name inferred)
    bool m_useDblCalcBuff;
    // 0x6C: twelve sample positions; renderDepthSample copies them into its "sapl" vectors (name inferred)
    float m_samplePos[12][2];
    unsigned char pad_cc[0x4];
};
}  // namespace ml

#endif
