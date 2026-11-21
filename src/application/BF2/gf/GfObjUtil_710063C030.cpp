#include "gf/GfObjUtil.h"
#include "mm/mtl/Bitflag.h"
#include "classes/gf/GfObjManager.h"
#include "classes/gf/GfGameParty.h"
#include "gf/GfObjUtil.h"
#include "classes/gf/GfObjSetup.h"
#include "classes/gf/GfAssetManager.h"
#include "gf/GfObjUtil.h"
#include "gf/GfObjInfo.h"
#include "gf/GfObjAcc.h"
#include "mm/mtl/RTTI.h"
#include "classes/gf/GfObj.h"
#include "classes/gf/GfObjSetup.h"
#include "classes/gf/GfObjManager.h"
#include "classes/gf/GfMountManager.h"
#include "classes/gf/GfAssetManager.h"
#include "classes/gf/GfExtendPacking.h"
#include "classes/gf/GfComProperty.h"
#include "classes/gf/GfStatusProperty.h"
#include "classes/gf/GfGameParty.h"
#include "classes/gf/DataParamAcc.h"
#include "gf/MsgUnk_1000047.h"
#include "gf/MsgUnk_1000048.h"
#include "gf/MsgUnk_1000046.h"
#include "classes/gf/GfComModel.h"
#include "classes/gf/GfGamePlayerFormation.h"
#include "classes/gf/GfObjProperty.h"
#include "classes/gf/GfObjPropertyCharacter.h"
#include "gf/GfTargetProperty.h"
#include "classes/gf/GfManager.h"
#include "gf/GfDataDriver.h"
#include "classes/gf/GfObjSetupEnemy.h"
#include "classes/fw/PadResEventManager.h"
#include "classes/gf/GfComponent.h"
#include "classes/gf/GfComIK.h"
#include "classes/fw/SphericalCoordinatesIkSolver.h"
#include "classes/fw/BlowRotateIkSolver.h"
#include "classes/fw/RotateIkSolver.h"
#include "classes/fw/SpineRotateIKSolver.h"
#include "classes/fw/LookIkSolver.h"
#include "classes/fw/SpineIkSolver.h"
#include "classes/fw/LookAtIkSolver.h"
#include "classes/fw/PlacementGroundSolver.h"
#include "classes/fw/SlopeGroundSolver.h"
#include "classes/fw/TwoCharaGroundSolver.h"
#include "classes/gf/GfComTransform.h"
#include "classes/gf/GfComDynamics.h"
#include "gf/MsgUnk_1000007.h"
#include "classes/gf/GfComBehavior.h"
#include "classes/gf/GfComAsm.h"
#include "classes/gf/GfComEvtAnim.h"
#include "gf/GfObjUpdate.h"
#include "classes/gf/EyeBlinkPlugin.h"
#include "classes/gf/GfComPropertyPc.h"
#include "gf/GfAppend.h"
#include "classes/gf/GfObjSetupWeapon.h"
#include "classes/gf/GfComCollider.h"
#include "classes/fw/ColiObject.h"
#include "gf/GfDataUtil.h"
#include "classes/gf/GfGameMount.h"
#include "classes/gf/GfWeapon.h"
#include "gf/MsgObjectForceWeaponMount.h"
#include "classes/fw/TransLocalIkSolver.h"
#include "classes/fw/RotateLocalIkSolver.h"
#include "ml/MdlVtxParticle.h"
#include "ml/ScnObjAccMdlParticle.h"
#include "classes/fw/EffectManager.h"
#include <string.h>
#include "fw/PadRelay.h"
#include "gf/GfStaticRes.h"
#include "arc/CArcData.h"
#include "classes/fw/CommonResource.h"
#include "classes/gf/GfAllocator.h"
#include "gf/GfVolumeFade.h"
#include "classes/fw/ModelObject.h"
#include "ml/ScnObjAccEtcParams.h"
#include "gf/GfUtil.h"
#include "gf/GfDataFobj.h"
#include "gf/GfDataWeapon.h"
#include "classes/gf/GfObjSetupGimmick.h"
#include "fw/Transform.h"
#include "mm/Math.h"
#include "classes/gf/GfObjSetupDriver.h"
#include "classes/gf/GfObjSetupBlade.h"

namespace gf {

void bindPadResources() {
    if (fw::PadResEventManager* manager = fw::PadResEventManager::sys()) {
        manager->setup(5, getAllocator(ALLOCATOR(0)));
        if (fw::CommonResource* resource = GfStaticRes::search("/param/pad.pdp")) {
            arc::CArcData arc(resource->getAssetData());
            fw::PadResEventManager::setResource(0, fw::PadEventImporter::create(arc.getFileAdr("field.pad"),
                                                                               "T:/BF2/param/pad/data/field.pdml"));
            fw::PadResEventManager::setResource(1, fw::PadEventImporter::create(arc.getFileAdr("battle.pad"),
                                                                               "T:/BF2/param/pad/data/battle.pdml"));
            fw::PadResEventManager::setResource(2, fw::PadEventImporter::create(arc.getFileAdr("camera.pad"),
                                                                               "T:/BF2/param/pad/data/camera.pdml"));
            fw::PadResEventManager::setResource(3, fw::PadEventImporter::create(arc.getFileAdr("target.pad"),
                                                                               "T:/BF2/param/pad/data/target.pdml"));
            fw::PadResEventManager::setResource(4, fw::PadEventImporter::create(arc.getFileAdr("system.pad"),
                                                                               "T:/BF2/param/pad/data/system.pdml"));
        }
    }
}

void unbindPadResource() {
    if (fw::PadResEventManager* manager = fw::PadResEventManager::sys()) {
        for (unsigned int i = 0; i < 5; i++) {
            fw::PadResEventManager::setResource(i, nullptr);
        }
        manager->cleanup();
    }
}

}
