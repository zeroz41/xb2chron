#ifndef CLASSES_ML_DRLIGHTOBJDIR_H
#define CLASSES_ML_DRLIGHTOBJDIR_H

#include "classes/ml/DrLightObj.h"
#include "mm/Col4.h"
#include "mm/Mat44.h"
#include "mm/Vec3.h"

namespace ml { class DrLightMan; }

namespace ml {
// table 0x7100B7B580
class DrLightObjDir : public ::ml::DrLightObj {
public:
    // DrLightMan::createDirLight's constructor (2.0.0 name; out of line, 0x71007F39A0)
    explicit DrLightObjDir(DrPixlMan* pixlMan);
    virtual ~DrLightObjDir();  // slot 0
    virtual void update(ml::DrLightMan*);  // slot 2

    // the constructor's defaults (2.0.0 has it out of line; Switch 2 has no symbol)
    void initDir() {
        m_color = mm::Col4(1.0f, 1.0f, 1.0f, 1.0f);
        m_dir = mm::Vec3(0.0f, 0.0f, -1.0f);
        m_shadowRate = 1.0f;
        // a copy-constructed temporary: Switch 2 copies the rows in q registers (the defaulted assignment uses x pairs)
        m_mat = mm::Mat44(mm::Mat44::identity);
        m_type = TYPE_DIR;
    }
    // 1.0.0 has both out of line; 3.0.1 only inlines them into the destructor
    void releaseDir();
    void deleteDirShadow();
    // DrEnvironmentObjLgt::setupLgt's copy of the resource's matrix
    void setMat(const float* mtx);

    // the names below are not the original's
    mm::Mat44 m_mat;  // 0x30, setMat copies it whole
    mm::Vec3 m_dir;  // 0x70, setMat's -z axis, normalized
    // 0x80: DrEnvironmentAnim::calcAnimDir writes the animated colour times the intensity to r, g, b; the
    // constructor sets all four to 1.0f (the name and the alpha are not the original's)
    mm::Col4 m_color;
    // 0x90: 1.0.0's initDir sets 1.0f; update picks shadow cache flag 0x4 when it is above 0, else 0x20 (the name
    // is not the original's)
    float m_shadowRate;
    unsigned char pad_94[0xC];  // setupLgt's array stride is 0xA0
};
}  // namespace ml

#endif
