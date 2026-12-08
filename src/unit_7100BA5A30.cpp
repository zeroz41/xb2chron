// one part of WriteChar.cpp (Switch 1: one unit; Switch 2 splits it at 0x7100BA5A30 / 0x7100BA5AC0 / 0x7100BA6290)
#include "ml/font/Color.h"
#include "ml/font/FontSys.h"
#include "ml/font/WriteChar.h"

WriteChar::WriteChar()
    : m_font(nullptr), m_alpha(0xFF), m_gradationMode(GradationMode(0)), m_scaleH(1.0f), m_scaleV(1.0f),
      m_fixedWidthEnabled(false), m_fixedWidth(0.0f), m_posX(0.0f), m_posY(0.0f), m_posZ(0.0f) {}

WriteChar::~WriteChar() {}
