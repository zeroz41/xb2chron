#include "unit_7100A9FDC0.h"

TUnk_A9FDF0Iter TUnk_A9FDF0::fn_7100A9FC40() const {
    TUnk_A9FDF0Iter it(*this, 0, 0, 0, m_pBits[0]);
    AkUInt32 uBits = it.m_uBitsLeft;
    AkUInt32 uCols = it.m_uCols;
    while (uBits == 0) {
        it.m_uWord++;
        if (it.m_uWord >= (uCols * it.m_uRows + 31) / 32) {
            it.m_uRow = it.m_uRows;
            it.m_uCol = uCols;
            it.m_uBitsLeft = 0;
            return it;
        }
        uBits = it.m_pBits[it.m_uWord];
        it.m_uBitsLeft = uBits;
    }
    AkUInt32 uBit = __builtin_ctz(uBits);
    it.m_uBitsLeft = uBits & ~(1u << uBit);
    AkUInt32 uIndex = (it.m_uWord << 5) | uBit;
    it.m_uRow = uIndex / uCols;
    it.m_uCol = uIndex % uCols;
    return it;
}

void TUnk_A9FDF0Iter::fn_7100A9FD20() {
    AkUInt32 uRows = m_uRows;
    AkUInt32 uBits = m_uBitsLeft;
    AkUInt32 uCols = m_uCols;
    while (uBits == 0) {
        m_uWord++;
        if (m_uWord >= (uCols * uRows + 31) / 32) {
            m_uRow = uRows;
            m_uCol = uCols;
            m_uBitsLeft = 0;
            return;
        }
        uBits = m_pBits[m_uWord];
        m_uBitsLeft = uBits;
    }
    AkUInt32 uBit = __builtin_ctz(uBits);
    m_uBitsLeft = uBits & ~(1u << uBit);
    AkUInt32 uIndex = (m_uWord << 5) | uBit;
    m_uRow = uIndex / uCols;
    m_uCol = uIndex % uCols;
}

TUnk_A9FDF0Iter TUnk_A9FDF0::fn_7100A9FDA0() const {
    return TUnk_A9FDF0Iter(*this, m_uRows, m_uCols, (m_uCols * m_uRows + 31) / 32, 0);
}
