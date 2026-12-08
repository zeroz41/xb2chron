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

Color::Color() : r(0xFF), g(0xFF), b(0xFF), a(0xFF) {}

Color::Color(const Color& other) {
    r = other.r;
    g = other.g;
    b = other.b;
    a = other.a;
}

Color::Color(unsigned char r, unsigned char g, unsigned char b, unsigned char a) : r(r), g(g), b(b), a(a) {}

Color::~Color() {}

// copies the four bytes as one word (out of line, but the compiler's memberwise copy)
Color& Color::operator=(const Color& other) = default;

Color::operator unsigned int() const {
    return (r << 24) | (g << 16) | (b << 8) | a;
}
