#ifndef ML_MDLVTXPARTICLE_H
#define ML_MDLVTXPARTICLE_H

namespace ml {
// a model's vertex particle parameters: ScnObjAccMdlParticle::setParams copies them to the model's vertex mesh
// (0x100-0x130). The field names are not the original's.
struct MdlVtxParticle {
    // three floats setParams copies as one 12-byte block (SW2 copies it with an 8-byte and a 4-byte integer move;
    // the name is not the original's)
    struct Triple {
        float m_first;
        float m_second;
        float m_third;
    };

    // the particle's parameters (GfObjUtil::setDeadParticle copies them from EffectManager's table)
    float m_val0;
    float m_val4;
    float m_val8;
    float m_valC;
    int m_val10;
    Triple m_val14;
    float m_val20;
    float m_val24;  // clamped to 0..1 by setParams
    float m_val28;  // clamped to 0..1 by setParams
    float m_val2C;
    float m_alpha;  // 0x30: GfObjUtil::setDeadParticle's alpha
};
}  // namespace ml

#endif
