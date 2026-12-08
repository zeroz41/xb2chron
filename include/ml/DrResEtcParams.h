#ifndef ML_DRRESETCPARAMS_H
#define ML_DRRESETCPARAMS_H

namespace ml {
// One etc parameter's value slots, 0x20 bytes (Switch 2).
class DrResEtcParams {
public:
    DrResEtcParams();
    float getParams() const;
    void setParams(float value);
    void setPreParams(float value);
    void setInitParams(float value);

    // the slots of DrMan::s_nDblStockIdx: the Switch 2 build keeps three (setPreParams sets bit 3 + idx and writes
    // 0x10 + 4 * idx, setInitParams fills seven floats, getParams reads 0x1C)
    enum { STOCK_NUM = 3 };
    enum { FLAG_PRE = 1 << STOCK_NUM };  // shifted by the slot; the value's bit is 1 << slot

    // Field names are not the original's. setParams/setPreParams write the slot of DrMan::s_nDblStockIdx and set
    // its bit in m_flags (bit idx for m_value, bit STOCK_NUM + idx for m_preValue).
    unsigned short m_flags;  // 0x00
    unsigned char pad_2[0x2];
    float m_value[STOCK_NUM];     // 0x04
    float m_preValue[STOCK_NUM];  // 0x10
    float m_params;  // 0x1C, returned by getParams (the name is not the original's)
};
}  // namespace ml

#endif
