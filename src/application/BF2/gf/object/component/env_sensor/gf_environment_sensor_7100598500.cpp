#include "gf/FileStaticVec3.h"
#include "gf/EnviromentSensor.h"
#include "classes/gf/TFieldExecCmd.h"
#include "classes/gf/TFieldExecCmdTurn.h"
#include "classes/gf/GfComBehaviorEvent.h"
#include "classes/gf/FootIkControllerPlugin.h"
#include "mm/mtl/Delegate.h"
#include "mm/Col4.h"
#include "mm/Math.h"
#include "math.h"
#include "classes/gf/GfComponent.h"
#include "classes/gf/GfAllocator.h"
#include "fw/Allocator.h"
#include "fw/UpdateInfo.h"
#include "fw/Message.h"
#include "fw/ColiDamage.h"
#include "gf/CallBackCache.h"
#include "gf/PluginManager.h"
#include "classes/gf/GfComBehavior.h"
#include "classes/gf/GfComEvtAnim.h"
#include "classes/gf/GfComIK.h"
#include "classes/gf/GfComPropertyEvent.h"
#include "classes/gf/GfObj.h"
#include "fw/ColiCheck.h"
#include "algorithm"
#include <new>
#include "classes/gf/GfComEnvSensor.h"
#include "classes/gf/GfGameManager.h"
#include "classes/gf/GfComModel.h"
#include "classes/gmk/AGmkBase.h"
#include "gf/GfObjAcc.h"
#include "gf/GfObjUtil.h"
#include "gf/GfFieldUndulator.h"
#include "gf/MsgPcGetLookPoint.h"
#include "classes/gf/GfComBehaviorEnemy.h"
#include "classes/gf/GfComTransform.h"
#include "fw/Transform.h"
#include "classes/fw/LookIkSolver.h"
#include "classes/fw/LookAtIkSolver.h"
#include "classes/fw/SpineIkSolver.h"

namespace gf {

void GfEnemySensor::update(GF_OBJ_HANDLE* handle) {
    if (GfGameManager::isGameTypeIra()) {
        updateIra(handle);
    } else {
        updateMain(handle);
    }
}

}
