// Switch 2 only (Mercenaries Plus): GfWaveFieldUndulator::BdatInfo's constructor, alone in its unit (the undulator's
// constructor in unit_71005AA300 calls it and does not inline it). No symbol, RTTI or donor names the unit.
#include "classes/gf/GfWaveFieldUndulator.h"

namespace gf {

GfWaveFieldUndulator::BdatInfo::BdatInfo() : m_minX(0.0f), m_maxX(0.0f), m_minZ(0.0f), m_maxZ(0.0f), m_speed(0.0f) {
    m_flag.m_x = false;
    m_flag.m_z = false;
}

}  // namespace gf
