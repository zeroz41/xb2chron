// one part of WriteChar.cpp (Switch 1: one unit; Switch 2 splits it at 0x7100BA5A30 / 0x7100BA5AC0 / 0x7100BA6290)
#include "ml/font/Color.h"
#include "ml/font/FontSys.h"
#include "ml/font/WriteChar.h"

void WriteChar::set_font(FontSys* font) {
    m_font = font;
    if (font != nullptr) {
        m_fixedWidth = font->get_origin_width();
    }
}

FontSys* WriteChar::get_font() const {
    return m_font;
}

float WriteChar::get_origin_size() const {
    return m_font->get_font_size();
}

// print (0x71006F3E04) is not here yet

void WriteChar::set_color(Color color) {
    m_color = m_gradationEndColor = color;
}

void WriteChar::set_scale(float h, float v) {
    m_scaleH = h;
    m_scaleV = v;
}

float WriteChar::get_scale_h() const {
    return m_scaleH;
}

float WriteChar::get_font_width() const {
    return m_font->get_origin_width() * m_scaleH;
}

bool WriteChar::is_fixed_width() const {
    return m_fixedWidthEnabled;
}

float WriteChar::get_fixed_width() const {
    return m_fixedWidth;
}

