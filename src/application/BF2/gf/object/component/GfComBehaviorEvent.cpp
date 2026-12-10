#include "gf/FileStaticVec3.h"   // Switch 2: this unit constructs its two constants
#include "classes/gf/GfComBehaviorEvent.h"
#include "classes/gf/GfComBehavior.h"

namespace gf {

// Switch 2 builds the event behavior's RTTI in its own unit (unnamed: "")
mm::mtl::RTTI GfComBehaviorEvent::m_rtti("", &GfComBehavior::m_rtti, nullptr);

}  // namespace gf
