#ifndef ML_DRRESMDOSEAMWRKPOSMPF_H
#define ML_DRRESMDOSEAMWRKPOSMPF_H

namespace ml {
class DrResMdoSeamMemObj;
// The mpf base positions of a seam map (DrMdoCtlMpf::setupMpf sets it up from the mpf data; DrMdoCtlMpfInst::
// calcSeamInstMpf reads it). Field and struct names are not the original's.
class DrResMdoSeamWrkPosMpf {
public:
    struct MpfHeader {
        unsigned char pad_0[0xC];
        unsigned int m_posOfs;   // 0xC
        unsigned char pad_10[0x4];
        unsigned int m_infoOfs;  // 0x14
        unsigned int m_posNum;   // 0x18
    };

    // out of line on Switch 2 (DrResMdoSeamWrkMpf::setupWork calls it): only clears m_work
    DrResMdoSeamWrkPosMpf();
    void setupMpfBasePos(const unsigned char* data);

    const unsigned char* m_pos;   // 0x0: data + m_posOfs
    const unsigned char* m_info;  // 0x8: data + m_infoOfs
    const unsigned char* m_data;  // 0x10
    int m_posNum;                 // 0x18: also the count of m_info's 0x20-byte MdsMpfObjTreeData entries
    unsigned char pad_1C[0x4];
    // 0x20: the etc block DrResMdoSeamWrkMpf::setEtcMpfCache hands it (releaseCache gives it back); cleared by
    // setupMpfBasePos
    DrResMdoSeamMemObj* m_work;
    unsigned int m_workNum;       // 0x28: cleared by setupMpfBasePos
};
}  // namespace ml

#endif
