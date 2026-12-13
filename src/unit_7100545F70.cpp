// The vector<GfWaveBattlePadSlot*> length-error instance on its own: the split proposal ends GfWaveBattleHitWorld's
// unit (0x5439D0) with it; GfWaveBattlePadSlot's members follow in unit_7100545F70_7100545F90.cpp.
#include "classes/gf/unit_71005455F0.h"

template void std::vector<gf::GfWaveBattlePadSlot*, mm::mtl::StlAllocator<gf::GfWaveBattlePadSlot*> >::__throw_length_error() const;
