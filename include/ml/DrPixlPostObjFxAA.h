#ifndef ML_DRPIXLPOSTOBJFXAA_H
#define ML_DRPIXLPOSTOBJFXAA_H

#include "ml/DrPixlPostObj.h"
#include "ml/DrPixlRenderTarget.h"
#include "classes/ml/DrMan.h"
#include "mtl/MemManager.h"

namespace ml {
// DrPixlPostMan::m_fxaa (0x28 bytes, no table); the constructor is inline in DrPixlPostMan's. Only what
// DrPixlPostMan uses is declared; the field names are not the original's.
class DrPixlPostObjFxAA : public DrPixlPostObj {
public:
    // Switch 2: out of line (DrPixlPostMan's constructor calls 0x710085AB50 for m_fxaa, a 0x28-byte new)
    DrPixlPostObjFxAA(DrMan* drMan, DrPixlMan* pixlMan, DrPixlPostMan* postMan);
    // Switch 2: out of line (DrPixlPostMan's destructor calls 0x710085ABE0)
    ~DrPixlPostObjFxAA();
    void calcScale();

    DrPixlRenderTarget* m_target;  // 0x18, made by the constructor
    // 0x20: the view size; the constructor and DrPixlPostMan::resetColorBuff set it from DrMan::m_curViewInfo
    float m_width;
    float m_height;  // 0x24
};
}  // namespace ml

#endif
