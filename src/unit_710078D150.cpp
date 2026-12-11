// The length-error stubs of UIResource's three resource vectors (Switch 2: mm::mtl::Vector is a std::vector,
// expand() is reserve() and inlines into UIResource::load, which calls these on overflow). They belong to
// ui_resource.cpp (load's cold block calls them; the unit follows it at +0x8): a split lead, see NOTES.
#include "classes/ui/UIResource.h"

template void std::vector<ui::UIResource::ResourceInfo, mm::mtl::StlAllocator<ui::UIResource::ResourceInfo> >::__throw_length_error() const;
template void std::vector<ui::UIResource::RenderViewInfo, mm::mtl::StlAllocator<ui::UIResource::RenderViewInfo> >::__throw_length_error() const;
template void std::vector<ui::UIResource::CaptureInfo, mm::mtl::StlAllocator<ui::UIResource::CaptureInfo> >::__throw_length_error() const;
