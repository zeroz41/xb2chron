#include "classes/gf/IEventZone.h"
#include "mm/mtl/FixStr.h"
#include "classes/gf/GfFieldZone.h"
#include "classes/gf/GfFieldZoneScript.h"
#include "classes/gf/SCOM_SCRIPT.h"
#include "classes/gf/GfGameManager.h"
#include "gf/GfDataMap.h"
#include "classes/gf/GfScriptManager.h"
#include "classes/gf/GfAllocator.h"
#include "gf/FileStaticVec3.h"   // Switch 2: these units construct its two constants

namespace gf {

GfFieldZoneScript::GfFieldZoneScript(const GfSetupParam& param) {
    initialize(param);
}

GfFieldZoneScript::~GfFieldZoneScript() {
    ;  // the original body has a statement the build compiles away; an empty one would drop the table store
}

void GfFieldZoneScript::build(const GfSetupParam& param) {
#line 42
    new (getAllocator(ALLOCATOR(1)), GF_NEW_FILE, GF_NEW_LINE, 8) GfFieldZoneScript(param);
}

void GfFieldZoneScript::destroy() {
    GfFieldZoneScript* script = get();
    script->finalize();
    delete script;
}

// runs the named script, or with no name the map's own ("fld_<resource>"); false when the map has none
bool GfFieldZoneScript::execScript(const char* name) {
    if (name == nullptr || *name == '\0') {
        const char* resource = GfDataMap::getMapResourceName(GfGameManager::getMapJumpID());
        if (resource == nullptr || *resource == '\0') {
            return false;
        }
        mm::mtl::FixStr<64> path;
        path.format("fld_%s", resource);
        SCOM_SCRIPT::create(1, path.m_str, false);
        return true;
    }
    SCOM_SCRIPT::create(1, name, false);
    return true;
}

void GfFieldZoneScript::destroyScript() {
    SCOM_SCRIPT::create(1, nullptr, false);
}

bool GfFieldZoneScript::isExecScriptBusy() {
    if (GfScriptManager::isScriptLoadError(1)) {
        return false;
    }
    return !GfScriptManager::isScriptActive(1);
}

bool GfFieldZoneScript::isDestroyScriptBusy() {
    if (GfScriptManager::isScriptLoadError(1)) {
        return false;
    }
    return GfScriptManager::isScriptActive(1);
}

}  // namespace gf
