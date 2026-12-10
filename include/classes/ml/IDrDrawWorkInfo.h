#ifndef CLASSES_ML_IDRDRAWWORKINFO_H
#define CLASSES_ML_IDRDRAWWORKINFO_H
#include "mm/Vec3.h"
#include "mm/Mat44.h"

namespace ml {
// what ml's draw system hands each IDrDrawCallback stage; only what the code reads is named
class IDrDrawWorkInfo {
public:
    unsigned char pad_0[0xD0];  // SW2: layer::LayerObjManager::apply reads m_eyePos at 0xD0
    // layer::LayerObjManager::apply hands it to LayerSortMan::begin, which sorts the 3D objects by their distance to
    // it (the name is not the original's)
    mm::Vec3 m_eyePos;  // 0xD0
    unsigned char pad_E0[0x114];
    // 24 floats cloud::CloudObjReduction::update sends to its shader (6 x 4: the name and the reading as planes are
    // not the original's); SW2's CloudObjReduction::update reads them at 0x1F4
    float m_planes[24];  // 0x1F4
    unsigned char pad_254[0x1EC];
    // three matrices cloud::CloudObjFlow::update sends after its own (names not the original's); SW2's
    // CloudObjFlow::update reads them at 0x440, 0x480, 0x4C0 and m_flowVec at 0x500
    mm::Mat44 m_flowMat[3];  // 0x440
    float m_flowVec[3];      // 0x500, cloud::CloudObjFlow::update's second uniform
    // SW2 records are 0x5A0 bytes: DrMan::applyView stores m_subPass at 0x580, m_viewFlag at 0x588
    unsigned char pad_50C[0x74];
    // layer::LayerManager's apply and finalRender draw only when it is 0 (the name is not the original's)
    int m_subPass;  // DrMan::applyView stores the view index
    unsigned char pad_564[0x4];
    bool m_viewFlag;  // 0x568: DrMan::applyView copies DrMan::m_viewFlag here (the name is not the original's)
    unsigned char pad_569[0x10];
    bool m_viewFlag2;  // SW2 only: DrMan::applyView copies DrMan::m_viewFlag2 here (the name is not the original's)
    unsigned char pad_59A[0x6];  // sizeof 0x5A0
};
}  // namespace ml

#endif
