// one part of WriteChar.cpp (Switch 1: one unit; Switch 2 splits it at 0x7100BA5A30 / 0x7100BA5AC0 / 0x7100BA6290)
#include "ml/font/Color.h"
#include "ml/font/FontSys.h"
#include "ml/font/WriteChar.h"

void WriteChar::set_pos(float x, float y) {
    m_posX = x;
    m_posY = y;
    m_posZ = 0.0f;
}

void WriteChar::set_pos_x(float x) {
    m_posX = x;
}

void WriteChar::set_pos_y(float y) {
    m_posY = y;
}

float WriteChar::get_pos_x() const {
    return m_posX;
}

float WriteChar::get_pos_y() const {
    return m_posY;
}
