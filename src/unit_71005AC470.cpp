// Switch 2 only (Mercenaries Plus): the wave battle characters' move helpers and WaveAttackSe's constructor and
// destructor (see their headers)
#include "classes/gf/unit_71005AC450.h"
#include "classes/gf/unit_71005AC750.h"
#include "classes/gf/GfBdatMP.h"
#include "classes/gf/GfComAsm.h"
#include "classes/gf/GfDataBdat.h"
#include "plugin/Bdat.h"

namespace gf {

void fn_71005AC5C0(GfComAsm* com, const mm::Vec3& velocity) {
    float speed = ::sqrtf(velocity.x * velocity.x + velocity.z * velocity.z);
    com->setVariable("V_speed", speed * 60.0f * 60.0f / 1000.0f);
}

WaveAttackSe::WaveAttackSe(unsigned int id, unsigned int index, IWaveAttackSePlayer* player)
    : m_start(0.0f), m_end(0.0f), m_volume(0.0f), m_rate(0.0f), m_disabled(false), m_player(player) {
    GfBdatMP* mp = GfBdatMP::sys();
    unsigned int slot = mp->fn_71002380C0(id);
    if (slot == 0) {
        m_disabled = true;
        return;
    }
    const char* tag = reinterpret_cast<const char*>(Bdat::getValCheck(GfDataBdat::getFP(0x3B), "tag", mp->fn_71002380B0(id), 7));
    m_name.format("btl_%s_%03d", tag, slot);
    m_start = mp->fn_71002380D0(id);
    m_end = m_start + mp->fn_71002380E0(id);
    m_volume = mp->fn_71002380F0(id);
    mp->fn_71002380A0(id);
    m_rate = Bdat::getValCheckU16(GfDataBdat::getFP(500), "Value", 29) * 0.01f;
}

WaveAttackSe::~WaveAttackSe() {}

}  // namespace gf
