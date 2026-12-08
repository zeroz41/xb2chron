#include "fw/ParamBuilder.h"
#include "gf/GfParamIkReflection.h"
#include "gf/GfStaticRes.h"
#include "arc/CArcData.h"
#include "classes/fw/CommonResource.h"

namespace gf {

void createGfParameter() {
    if (fw::CommonResource* resource = GfStaticRes::search("/param/common.prm")) {
        arc::CArcData arc(resource->getAssetData());
        // the Switch 2 build passes "" as the name (x2 = the empty string 0x7100C0A041); Switch 1 passed the xml path
        fw::ParamBuilder::create(arc.getFileAdr("common_target.param"), 0, "");
        fw::ParamBuilder::create(arc.getFileAdr("common_look_at_ik.param"), 1, "");
        fw::ParamBuilder::create(arc.getFileAdr("common_spine_ik.param"), 2, "");
        fw::ParamBuilder::create(arc.getFileAdr("common_spc_ik.param"), 3, "");
        fw::ParamBuilder::create(arc.getFileAdr("common_foot_ik.param"), 4, "");
        fw::ParamBuilder::create(arc.getFileAdr("common_access.param"), 5, "");
        fw::ParamBuilder::create(arc.getFileAdr("common_battle.param"), 10, "");
        fw::ParamBuilder::create(arc.getFileAdr("common_formation.param"), 6, "");
        fw::ParamBuilder::create(arc.getFileAdr("common_lure.param"), 7, "");
        fw::ParamBuilder::create(arc.getFileAdr("common_env_sensor.param"), 8, "");
        fw::ParamBuilder::create(arc.getFileAdr("common_spine_rotate_ik.param"), 9, "");
        fw::ParamBuilder::create(arc.getFileAdr("common_eye.param"), 11, "");
        fw::ParamBuilder::create(arc.getFileAdr("common_unique_motion.param"), 12, "");
        fw::ParamBuilder::create(arc.getFileAdr("common_enemy.param"), 21, "");
    }
    if (fw::CommonResource* resource = GfStaticRes::search("/param/pc.prm")) {
        arc::CArcData arc(resource->getAssetData());
        fw::ParamBuilder::create(arc.getFileAdr("pc_common.param"), 13, "");
        fw::ParamBuilder::create(arc.getFileAdr("pc_act_field.param"), 14, "");
        fw::ParamBuilder::create(arc.getFileAdr("pc_act_ai_field.param"), 15, "");
        fw::ParamBuilder::create(arc.getFileAdr("pc_ai_field.param"), 16, "");
        fw::ParamBuilder::create(arc.getFileAdr("pc_coli.param"), 17, "");
        fw::ParamBuilder::create(arc.getFileAdr("pc_sound.param"), 18, "");
    }
    if (fw::CommonResource* resource = GfStaticRes::search("/param/camera.prm")) {
        arc::CArcData arc(resource->getAssetData());
        fw::ParamBuilder::create(arc.getFileAdr("camera.param"), 19, "");
    }
    if (fw::CommonResource* resource = GfStaticRes::search("/param/menu.prm")) {
        arc::CArcData arc(resource->getAssetData());
        fw::ParamBuilder::create(arc.getFileAdr("menu.param"), 20, "");
    }
    if (fw::CommonResource* resource = GfStaticRes::search("/param/event.prm")) {
        arc::CArcData arc(resource->getAssetData());
        fw::ParamBuilder::create(arc.getFileAdr("ev_look_at_ik.param"), 22, "");
        fw::ParamBuilder::create(arc.getFileAdr("ev_spine_ik.param"), 23, "");
    }
    if (fw::CommonResource* resource = GfStaticRes::search("/param/effect.prm")) {
        arc::CArcData arc(resource->getAssetData());
        fw::ParamBuilder::create(arc.getFileAdr("eff_footstep.param"), 24, "");
    }
}

void destroyGfParameter() {
    for (unsigned int i = 0; i < 25; i++) {
        fw::ParamBuilder::destroy(i);
    }
}

}  // namespace gf
