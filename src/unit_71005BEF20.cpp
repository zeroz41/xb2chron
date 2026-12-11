// Switch 2 only: the tail of the combo balls' code (WaveComboBall's constructor and destructor, WaveComboBallParam's
// constructor; see gf/WaveComboBalls.h) with the unit's static initializer of the two FileStaticVec3 constants. Split
// lead: it continues unit_71005BD540.cpp (one TU; the .init_array is this range's).
#include "gf/FileStaticVec3.h"  // Switch 2: this unit constructs its two constants
#include "classes/gf/WaveComboBalls.h"
#include "classes/gf/GfAllocator.h"
#include "classes/gf/GfDataBdat.h"
#include "plugin/Bdat.h"

namespace gf {

WaveComboBall::WaveComboBall(WaveComboBalls* balls, GfComPropertyWaveEnemy* owner)
    : m_balls(balls), m_owner(owner),
      m_effect(new (getAllocator(ALLOCATOR(0)), GF_NEW_FILE, GF_NEW_LINE, 8) WaveComboBallEffect(owner)), m_count(0),
      m_level(0), m_time(0.0f) {}

WaveComboBall::~WaveComboBall() {
    if (m_effect != nullptr) {
        delete m_effect;
        m_effect = nullptr;
    }
}

WaveComboBallParam::WaveComboBallParam() : m_level(0), m_duration(0.0f) {
    unsigned char* fp = GfDataBdat::getFP(BDAT_MP_Common);
    m_duration = static_cast<unsigned short>(Bdat::getValCheck(fp, "Value", 21, 2));
    m_level = static_cast<unsigned short>(Bdat::getValCheck(fp, "Value", 22, 2));
}

}  // namespace gf
