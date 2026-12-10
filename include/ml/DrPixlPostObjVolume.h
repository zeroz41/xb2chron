#ifndef ML_DRPIXLPOSTOBJVOLUME_H
#define ML_DRPIXLPOSTOBJVOLUME_H

#include "ml/DrPixlPostObj.h"
#include "mm/Vec3.h"

namespace ml { class DrPixlRenderTarget; }

namespace ml {
// DrPixlPostMan::m_volume. Only what DrPixlPostMan uses is declared.
class DrPixlPostObjVolume : public DrPixlPostObj {
public:
    DrPixlPostObjVolume(DrMan* drMan, DrPixlMan* pixlMan, DrPixlPostMan* postMan);
    ~DrPixlPostObjVolume();
    void calcColorBuff();
    void calculateSclDown_NonTemporal();
    void calculateSclDown_Temporal();
    void calculateVolume();
    void volumeRender();

    // 0x18, the constructor creates the three and sets them up with DrPixlFormat::s_VolumeFormat (name inferred)
    DrPixlRenderTarget* m_volumeBuff[3];
    mm::Vec3 m_pos;  // 0x30, DrPixlPostMan::setVolumePos (the name is not the original's)
    // 0x40, the constructor sets it; calculateSclDown_Temporal picks DECL_EXEC_CLEAR 1 while set, 2 after, and clears
    // it (name inferred)
    bool m_execClear;
    int m_counter;  // 0x44, zeroed by the constructor and volumeRender; nothing in the unit reads it (name inferred)
    bool m_clearBuff;  // 0x48, volumeRender clears m_volumeBuff[DrMan::s_nDblStockIdx] while set (name inferred)
};
}  // namespace ml

#endif
