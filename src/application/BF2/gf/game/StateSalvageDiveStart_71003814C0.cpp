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

void StateSalvageSetupFadeIn::enter(GfGameSalvage* salvage, ai::State* prev) {
    ml::DevClock::getClockNow(m_clock);
    salvage->setPartyNpcMove(false);
    SCOM_FADE::create(0, 10, mm::Col4(0.0f, 0.0f, 0.0f, 0.0f));
    GfEvent::callSalvageStateChange(6);
}

void StateSalvageSetupFadeIn::leave(GfGameSalvage* salvage, ai::State* next) {}

void StateSalvageSetupFadeIn::update(GfGameSalvage* salvage, const fw::UpdateInfo& info) {
    float time = 0.0f;
    ml::DevClock::getTimeNow(time, m_clock);
    if (time >= 0.9f) {
        requestState(m_stateID + 1);
    }
    if (GfManager::isDestroyNow()) {
        requestState(SALVAGE_STATE_DESTROY);
    }
    // Switch 2: waits 30 ms more while less than 5,000,000 clocks have passed
    long clock = 0;
    ml::DevClock::getTimeNow(clock, m_clock);
    if (clock < 5000000) {
        nn::os::SleepThread(nn::TimeSpan::FromMilliSeconds(30));
    }
}

}
