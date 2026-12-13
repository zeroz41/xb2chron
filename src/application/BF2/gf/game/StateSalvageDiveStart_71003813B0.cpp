#include "classes/gf/GfGameSalvage.h"
#include "classes/ml/DevClock.h"
#include "ml/PadVibrationInfo.h"
#include "classes/fw/PadManager.h"
#include "gf/GfGameUtil.h"
#include "gf/GfItemUtil.h"
#include "classes/gf/GfGameSpeed.h"
#include "classes/gf/GfGameParty.h"
#include "classes/gf/PlayerCamera.h"
#include "classes/gf/GfMenuFieldSkill.h"
#include "classes/gf/GfMenuObjButtonChallenge2.h"
#include "classes/gf/GfMenuObjSalvage.h"
#include "classes/gf/SCOM_ACHIEV_INC.h"
#include "classes/gf/SCOM_QUEST_GIMMICK.h"
#include "classes/gf/GfFieldTime.h"
#include "classes/gf/GfEvent.h"
#include "classes/gf/StateSalvageWait.h"
#include "classes/gf/StateSalvageTBoxCheck.h"
#include "classes/gf/StateSalvageErrorMessage.h"
#include "classes/gf/StateSalvageItemSelect.h"
#include "classes/gf/StateSalvageSetupFadeOut.h"
#include "classes/gf/StateSalvageLoad.h"
#include "classes/gf/StateSalvageSetupFadeIn.h"
#include "classes/gf/StateSalvageSkillCheck.h"
#include "classes/gf/StateSalvageStartVoice.h"
#include "classes/gf/StateSalvageDiveStart.h"
#include "classes/gf/StateSalvageDiveWait.h"
#include "classes/gf/StateSalvageDiveEnd.h"
#include "classes/gf/StateSalvageDiveFadeOut.h"
#include "classes/gf/StateSalvageDiveFadeWait.h"
#include "classes/gf/StateSalvageDiveFadeIn.h"
#include "classes/gf/StateSalvageClimbStart.h"
#include "classes/gf/StateSalvageResult.h"
#include "classes/gf/StateSalvageResultUi.h"
#include "classes/gf/StateSalvagePartyFormDelay.h"
#include "classes/gf/StateSalvageCamWait.h"
#include "classes/gf/StateSalvageFinish.h"
#include "gf/GfDataSalvage.h"
#include "classes/gf/GfComBehaviorSalvage.h"
#include "classes/gf/GfDataBdat.h"
#include "classes/gf/GfManager.h"
#include "classes/gf/GfMenuCallContext.h"
#include "classes/gf/GfMenuObjCommonText.h"
#include "classes/gf/GfMenuObjCylinderSelect.h"
#include "classes/gf/SCOM_FADE.h"
#include "classes/gmk/AGmkBase.h"
#include "ml/MTRand.h"
#include "mm/Col4.h"
#include "mm/Mat44.h"
#include "mm/Vec3.h"
#include "mm/mtl/FixStr.h"
#include "mm/mtl/FixedVector.h"
#include "plugin/Bdat.h"
#include "math.h"
#include "nn/os.h"

namespace gf {

// the state the salvage game goes to when the game is being destroyed (the name is not the original's)
static const unsigned int SALVAGE_STATE_DESTROY = 20;

void StateSalvageLoad::enter(GfGameSalvage* salvage, ai::State* prev) {
    salvage->createModel();
}

void StateSalvageLoad::leave(GfGameSalvage* salvage, ai::State* next) {
    mm::Mat44 mtx;
    if (salvage->getEventOrigin(mtx) && salvage->isValidModel()) {
        mm::Vec3 pos(mtx.m[3][0], mtx.m[3][1], mtx.m[3][2]);
        float rotY = atan2f(mtx.m[2][0], mtx.m[2][2]);
        salvage->setModelTransform(pos, rotY * 57.295776f);
        salvage->createCameraDiveStart(pos, rotY);
    }
    GfGameParty::refreshPartyMemberPosition();
}

void StateSalvageLoad::update(GfGameSalvage* salvage, const fw::UpdateInfo& info) {
    if (salvage->isValidModel()) {
        requestState(m_stateID + 1);
    }
    if (GfManager::isDestroyNow()) {
        requestState(SALVAGE_STATE_DESTROY);
    }
}

}
