#ifndef ML_DRPIXLPOSTOBJBLOOM_H
#define ML_DRPIXLPOSTOBJBLOOM_H

#include "ml/DrPixlPostObj.h"

namespace ml { class DrPixlRenderTarget; }

namespace ml {
// the bloom pass (no table). Only what the defined functions use is declared; the field and enumerator names are not
// the original's.
class DrPixlPostObjBloom : public DrPixlPostObj {
public:
    enum DownScaleType { DownScale_Normal = 0, DownScale_2PassFirst = 1, DownScale_2PassSecond = 2 };

    static float BLOOMTEX_SCALE;

    DrPixlPostObjBloom(DrMan* drMan, DrPixlMan* pixlMan, DrPixlPostMan* postMan);
    // Switch 2: out of line (DrPixlPostMan's destructor calls 0x7100856B80)
    ~DrPixlPostObjBloom();
    void resetColorBuff(bool all);
    void releaseBloomTexture();
    void releaseColorBuff(bool all);
    void createBloomTexture(float width, float height, bool all);
    void calcRender();
    void calcCollectRender(bool);
    void calculateDownScaleImpl(DownScaleType type);
    void calculateGaussBlur();
    void calculateGaussBlurImplPS();
    void calculateFlareBuff();
    void calculateLensFlare();

    // 0x18, the constructor creates it and m_subBuff; createBloomTexture sets them up with
    // DrPixlFormat::s_BloomFormat. Switch 2 keeps it apart from the other three (Switch 1's m_bloomBuff[1..3]): the
    // constructor zeroes 0x18 and 0x30..0x40 but not the double-buffered pair between, and creates all six in address
    // order
    DrPixlRenderTarget* m_bloomBuff;
    // 0x20, by DrMan::s_nDblIdx: releaseColorBuff frees both when all or DrPixlPostParm::m_iblColorMode is 3
    DrPixlRenderTarget* m_dblBuff[2];
    // 0x30: the second pass target, then the flare targets (calculateFlareBuff renders [1], calculateLensFlare [2];
    // calculateGaussBlur scales [2] into m_compositeBuff)
    DrPixlRenderTarget* m_subBuff[3];
    // 0x48 and 0x70: releaseColorBuff frees them pairwise; calculateGaussBlur adds m_subBuff[2] into m_scaleBuff[2]
    DrPixlRenderTarget* m_scaleBuff[5];
    DrPixlRenderTarget* m_scaleWorkBuff[5];
    unsigned char pad_98[0x8];
    unsigned int m_perFrame;  // 0xA0, DrPixlPostMan::update clears it each frame (name inferred)
    // 0xA4 and 0xA8 (Switch 2): only the constructor writes them (2 and false); the names are not the original's
    int m_reserved0;
    bool m_reserved1;
    unsigned int m_flags;  // 0xAC, calcRender sets bit 0 after rebuilding the buffers
    int m_bloomType;  // 0xB0, the DrPixlPostParm::m_bloomType the buffers were made for
};
}  // namespace ml

#endif
