#include "classes/gf/GfAllocator.h"
#include "classes/gf/GfMenuKizunaring.h"
#include "classes/gf/GfBdatItem.h"
#include "classes/gf/GfItemBox.h"
#include "gf/GfDataBlade.h"
#include "gf/GfDataDriver.h"
#include "gf/GfDataHana.h"
#include "gf/GfDataItem.h"
#include "gf/GfDataUtil.h"
#include "gf/GfEquipUtil.h"
#include "gf/GfGameUtil.h"
#include "gf/GfItemUtil.h"
#include "gf/GfMenuBdat.h"
#include "gf/GfMenuItemUtil.h"
#include "gf/GfMenuObjUtil.h"
#include "gf/GfPartySelect.h"
#include "gf/GfRecipeOrbUtil.h"
#include "mm/mtl/FixedVector.h"
#include "plugin/Bdat.h"
#include "ui/UIStr.h"

namespace gf {

GfMenuKizunaring::GfMenuKizunaring(const GfSetupParam& param) {
    initialize(param);
}

GfMenuKizunaring::~GfMenuKizunaring() {}

void GfMenuKizunaring::build(const GfSetupParam& param) {
#line 41
    new (getAllocator(ALLOCATOR(1)), GF_NEW_FILE, GF_NEW_LINE, 8) GfMenuKizunaring(param);
}

void GfMenuKizunaring::destroy() {
    GfMenuKizunaring* menu = get();
    menu->finalize();
    delete menu;
}

bool GfMenuKizunaring::isInitialized() {
    GfMenuKizunaring* menu = get();
    if (menu != nullptr) {
        return menu->m_initialized;
    }
    return false;
}

void GfMenuKizunaring::postUpdate(const fw::UpdateInfo& info) {}

}
